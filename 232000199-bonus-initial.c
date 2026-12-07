/* Ahmed Ali
   Registration number: 232000199 */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <stdatomic.h>
#define TOTAL 100
#define FILES 2
#define MAX_LINES 3
char names[FILES][64];
int produced_log[TOTAL], consumed_log[TOTAL], produced, consumed;
atomic_int name_ready[FILES]; /* publication only, no waiting or file lock */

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
        atomic_store(&name_ready[i], 1);
    }
    return NULL;
}
void *producer(void *arg) {
    (void)arg;
    unsigned seed = (unsigned)time(NULL) ^ (unsigned)getpid();
    int idx = 0, lines = 0;
    for (int i = 0; i < TOTAL; i++) {
        int value = rand_r(&seed) % 100;
        /* CRITICAL SECTION WITHOUT A LOCK: a name can still be unavailable */
        if (atomic_load(&name_ready[idx])) {
            FILE *f = open_file(names[idx], lines == 0 ? "w" : "a");
            fprintf(f, "%d\n", value); fclose(f); /* may overwrite unread data */
            produced_log[produced++] = value;
        }
        /* END CRITICAL SECTION */
        if (++lines == MAX_LINES) { lines = 0; idx = (idx + 1) % FILES; }
        usleep(1000);
    }
    return NULL;
}
void *consumer(void *arg) {
    (void)arg;
    int idx = 0, value;
    for (int attempt = 0; attempt < 2000 && consumed < TOTAL; attempt++) {
        /* CRITICAL SECTION WITHOUT A LOCK: old data may be read again */
        if (atomic_load(&name_ready[idx])) {
            FILE *f = open_file(names[idx], "r");
            while (consumed < TOTAL && fscanf(f, "%d", &value) == 1) {
                printf("%d\n", value); consumed_log[consumed++] = value;
            }
            fclose(f);
        }
        /* END CRITICAL SECTION */
        idx = (idx + 1) % FILES; usleep(1500);
    }
    return NULL;
}
int main(void) {
    pthread_t t1, t2, t3;
    for (int i = 0; i < FILES; i++) atomic_init(&name_ready[i], 0);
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
    return ok ? 0 : 1;
}
