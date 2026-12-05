#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ACCOUNTS 2          
#define INITIAL_BALANCE 1000000

typedef struct {
    long balance;
    pthread_mutex_t lock;
} account_t;

static account_t accounts[NUM_ACCOUNTS];
static int transfers_per_thread;

static void transfer(int from, int to, long amount)
{
    /* FIX always lock the account with lower id first (total ordering)
     * money still moves from from to to and only the locking order changes. */
    int first  = (from < to) ? from : to;
    int second = (from < to) ? to   : from;

    pthread_mutex_lock(&accounts[first].lock);
    for (volatile int i = 0; i < 50; i++) { /* a tiny spin here to mimick the real time window. DONT REMOVE */ }
    pthread_mutex_lock(&accounts[second].lock);

    accounts[from].balance -= amount;
    accounts[to].balance   += amount;

    pthread_mutex_unlock(&accounts[second].lock);
    pthread_mutex_unlock(&accounts[first].lock);
}

static void *worker(void *arg)
{
    unsigned int seed = (unsigned int)(long)arg;
    for (int i = 0; i < transfers_per_thread; i++) {
        int from = rand_r(&seed) % NUM_ACCOUNTS;
        int to   = (from + 1) % NUM_ACCOUNTS;
        long amt = rand_r(&seed) % 100;
        transfer(from, to, amt);
    }
    return NULL;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s <num_threads> <transfers_per_thread>\n", argv[0]);
        return 1;
    }
    int num_threads = atoi(argv[1]);
    transfers_per_thread = atoi(argv[2]);

    long expected_total = 0;
    for (int a = 0; a < NUM_ACCOUNTS; a++) {
        accounts[a].balance = INITIAL_BALANCE;
        expected_total += accounts[a].balance;
        pthread_mutex_init(&accounts[a].lock, NULL);
    }

    pthread_t *tids = malloc(sizeof(pthread_t) * num_threads);
    for (int t = 0; t < num_threads; t++)
        pthread_create(&tids[t], NULL, worker, (void *)(long)(t + 1));
    for (int t = 0; t < num_threads; t++)
        pthread_join(tids[t], NULL);

    long total = 0;
    for (int a = 0; a < NUM_ACCOUNTS; a++) {
        printf("account[%d] = %ld\n", a, accounts[a].balance);
        total += accounts[a].balance;
        pthread_mutex_destroy(&accounts[a].lock);
    }
    printf("All transfers completed. total=%ld (expected %ld) -> %s\n",
           total, expected_total,
           total == expected_total ? "CONSERVED" : "CORRUPTED");

    free(tids);
    return 0;
}