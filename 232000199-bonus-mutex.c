/* Ahmed Ali
   Registration number: 232000199 */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <semaphore.h>
#define TOTAL 100
#define FILES 2
#define MAX_LINES 3
char names[FILES][64];
int produced_log[TOTAL], consumed_log[TOTAL], produced, consumed;
sem_t mutex, empty, full;

FILE *open_file(const char *name, const char *mode) {
    FILE *f = fopen(name, mode);
    if (!f) { perror(name); exit(1); }
    return f;
}

void *creator(void *arg) {
    (void)arg;
    for (int i = 0; i < FILES; i++) {
        usleep(20000);
        snprintf(names[i], sizeof names[i], "bonus_file_%d.txt", i + 1);
        fclose(open_file(names[i], "w"));
    }
    sem_post(&mutex); /* open the gate after both names are ready */
    return NULL;
}
void *producer(void *arg) {
    (void)arg;
    unsigned seed = (unsigned)time(NULL) ^ (unsigned)getpid();
    int idx = 0, lines = 0;
    char local[FILES][64];
    sem_wait(&mutex); memcpy(local, names, sizeof local); sem_post(&mutex);
    sem_wait(&empty);
    for (int i = 0; i < TOTAL; i++) {
        int value = rand_r(&seed) % 100;
        sem_wait(&mutex);
        /* CRITICAL SECTION: append to the claimed file */
        FILE *f = open_file(local[idx], "a");
        fprintf(f, "%d\n", value); fclose(f);
        produced_log[produced++] = value;
        /* END CRITICAL SECTION */
        sem_post(&mutex);
        if (++lines == MAX_LINES || i == TOTAL - 1) {
            sem_post(&full); /* include the final batch of one number */
            lines = 0; idx = (idx + 1) % FILES;
            if (i < TOTAL - 1) sem_wait(&empty);
        }
        usleep(500);
    }
    return NULL;
}
void *consumer(void *arg) {
    (void)arg;
    int idx = 0, value;
    char local[FILES][64];
    sem_wait(&mutex); memcpy(local, names, sizeof local); sem_post(&mutex);
    while (consumed < TOTAL) {
        sem_wait(&full); /* always wait for data BEFORE taking the mutex */
        sem_wait(&mutex);
        /* CRITICAL SECTION: read this batch once, then empty its file */
        FILE *f = open_file(local[idx], "r");
        while (consumed < TOTAL && fscanf(f, "%d", &value) == 1) {
            printf("%d\n", value); consumed_log[consumed++] = value;
        }
        fclose(f); fclose(open_file(local[idx], "w"));
        /* END CRITICAL SECTION */
        sem_post(&mutex); sem_post(&empty);
        idx = (idx + 1) % FILES;
    }
    return NULL;
}
int main(void) {
    pthread_t t1, t2, t3;
    sem_init(&mutex, 0, 0); sem_init(&empty, 0, FILES); sem_init(&full, 0, 0);
    pthread_create(&t1, NULL, creator, NULL);
    pthread_create(&t2, NULL, producer, NULL);
    pthread_create(&t3, NULL, consumer, NULL);
    pthread_join(t1, NULL); pthread_join(t2, NULL); pthread_join(t3, NULL);
    FILE *p = open_file("produced.txt", "w"), *c = open_file("consumed.txt", "w");
    int ok = produced == TOTAL && consumed == TOTAL, sp = 0, sc = 0;
    for (int i = 0; i < produced; i++) { fprintf(p, "%d\n", produced_log[i]); sp += produced_log[i]; }
    for (int i = 0; i < consumed; i++) { fprintf(c, "%d\n", consumed_log[i]); sc += consumed_log[i]; }
    for (int i = 0; i < produced && i < consumed; i++)
        if (produced_log[i] != consumed_log[i]) ok = 0;
    fclose(p); fclose(c);
    FILE *v = open_file("verification.txt", "w");
    fprintf(v, "produced=%d consumed=%d sum(prod)=%d sum(cons)=%d %s\n",
            produced, consumed, sp, sc, ok ? "VERIFIED" : "MISMATCH"); fclose(v);
    sem_destroy(&mutex); sem_destroy(&empty); sem_destroy(&full);
    return ok ? 0 : 1;
}
