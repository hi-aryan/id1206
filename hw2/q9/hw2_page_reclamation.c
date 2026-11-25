#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_REFERENCES 10000
#define PLAYER_SLEEP_US 10
#define WATERMARK_PERCENT 70

typedef struct list List;

typedef struct page {
     int page_id;
     int reference_bit;
     struct page *next;
     struct page *prev;
     List *owner;          // list the page currently belongs to, NULL if none
     int checker_count;    // references observed by the checker
} Node;

struct list {
     Node *head;           // front: least recently referenced
     Node *tail;           // rear: most recently referenced
     int size;
};

typedef struct {
     Node *pages;
     int num_pages;
     int *references;
     int num_references;
     int watermark;
     useconds_t checker_sleep_us;
     List active;
     List inactive;
     bool done;
     pthread_mutex_t lock;
} Simulation;

static void list_push_back(List *list, Node *page) {
     page->prev = list->tail;
     page->next = NULL;
     if (list->tail) list->tail->next = page;
     else list->head = page;
     list->tail = page;
     page->owner = list;
     list->size++;
}

static void list_remove(List *list, Node *page) {
     if (page->prev) page->prev->next = page->next;
     else list->head = page->next;
     if (page->next) page->next->prev = page->prev;
     else list->tail = page->prev;
     page->prev = page->next = NULL;
     page->owner = NULL;
     list->size--;
}

static void list_move_to_rear(List *dst, Node *page) {
     if (page->owner) list_remove(page->owner, page);
     list_push_back(dst, page);
}

static void list_print(const char *label, const List *list) {
     printf("%s", label);
     for (const Node *p = list->head; p; p = p->next)
          printf("%d%s", p->page_id, p->next ? ", " : "");
     printf("\n");
}

static void *player_thread_func(void *arg) {
     Simulation *sim = arg;
     for (int i = 0; i < sim->num_references; i++) {
          Node *page = &sim->pages[sim->references[i]];
          pthread_mutex_lock(&sim->lock);
          page->reference_bit = 1;
          list_move_to_rear(&sim->active, page);
          while (sim->active.size > sim->watermark)
               list_move_to_rear(&sim->inactive, sim->active.head);
          pthread_mutex_unlock(&sim->lock);
          usleep(PLAYER_SLEEP_US);
     }
     pthread_mutex_lock(&sim->lock);
     sim->done = true;
     pthread_mutex_unlock(&sim->lock);
     pthread_exit(0);
}

static void checker_scan(Simulation *sim) {
     for (Node *p = sim->active.head; p; p = p->next) {
          if (p->reference_bit) {
               p->checker_count++;
               p->reference_bit = 0;
          }
     }
}

static void *checker_thread_func(void *arg) {
     Simulation *sim = arg;
     bool done = false;
     while (!done) {
          usleep(sim->checker_sleep_us);
          pthread_mutex_lock(&sim->lock);
          checker_scan(sim);
          done = sim->done;
          pthread_mutex_unlock(&sim->lock);
     }
     pthread_exit(0);
}

int main(int argc, char *argv[])
{
     if (argc != 3) {
          fprintf(stderr, "Usage: %s N M\n", argv[0]);
          return 1;
     }

     int n = atoi(argv[1]);
     int m = atoi(argv[2]);
     
     if (n < 1 || m < 0) {
          fprintf(stderr, "N must be >= 1 and M >= 0\n");
          return 1;
     }

     Simulation sim = {
          .pages = calloc(n, sizeof(Node)),
          .num_pages = n,
          .references = malloc(NUM_REFERENCES * sizeof(int)),
          .num_references = NUM_REFERENCES,
          .watermark = n * WATERMARK_PERCENT / 100 > 0 ? n * WATERMARK_PERCENT / 100 : 1,
          .checker_sleep_us = (useconds_t)m,
     };
     if (!sim.pages || !sim.references) {
          perror("allocation");
          free(sim.pages);
          free(sim.references);
          return 1;
     }
     pthread_mutex_init(&sim.lock, NULL);

     for (int i = 0; i < n; i++)
          sim.pages[i].page_id = i;

     srand((unsigned)time(NULL));
     for (int i = 0; i < NUM_REFERENCES; i++)
          sim.references[i] = rand() % n;

     /* Create two workers */
     pthread_t player;
     pthread_t checker;

     pthread_create(&player, NULL, player_thread_func, &sim);
     pthread_create(&checker, NULL, checker_thread_func, &sim);

     pthread_join(player, NULL);
     pthread_join(checker, NULL);

     printf("Page_Id, Total_Referenced\n");
     for (int i = 0; i < n; i++)
          printf("%d, %d\n", sim.pages[i].page_id, sim.pages[i].checker_count);

     list_print("Pages in active list: ", &sim.active);
     list_print("Pages in inactive list: ", &sim.inactive);

     /* free up resources properly */
     pthread_mutex_destroy(&sim.lock);
     free(sim.references);
     free(sim.pages);
     return 0;
}
