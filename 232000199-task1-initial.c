/* Ahmed Ali
   Registration number: 232000199 */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#define TOTAL 100
#define MAX_LINES 10000
#define FILE_NAME "numbers.txt"

FILE *open_file(const char *name, const char *mode) {
    FILE *f = fopen(name, mode);
    if (!f) { perror(name); exit(1); }
    return f;
}

void *creator(void *arg) {
    (void)arg;
    fclose(open_file(FILE_NAME, "w"));
    return NULL;
}
void *producer(void *arg) {
    (void)arg;
    unsigned seed = (unsigned)time(NULL) ^ (unsigned)getpid();
    for (int i = 0; i < TOTAL && i < MAX_LINES; i++) {
        int value = rand_r(&seed) % 100;
        /* CRITICAL SECTION: write one complete line */
        FILE *f = open_file(FILE_NAME, "a");
        fprintf(f, "%d", value); fflush(f);
        usleep(500); /* the initial reader can see a partial line */
        fprintf(f, "\n"); fclose(f);
        /* END CRITICAL SECTION */
        usleep(500);
    }
    return NULL;
}
void *consumer(void *arg) {
    (void)arg;
    long offset = 0;
    int count = 0;
    char line[32];
    FILE *log = open_file("consumed.txt", "w");
    while (count < TOTAL) {
        /* CRITICAL SECTION: read new data and remember its position */
        FILE *f = open_file(FILE_NAME, "r");
        fseek(f, offset, SEEK_SET);
        while (count < TOTAL && fgets(line, sizeof line, f)) {
            int value = atoi(line);
            printf("%d\n", value); fprintf(log, "%d\n", value);
            count++;
        }
        offset = ftell(f); fclose(f);
        /* END CRITICAL SECTION */
        usleep(200);
    }
    fclose(log);
    return NULL;
}
int main(void) {
    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, creator, NULL);
    pthread_join(t1, NULL); /* initial: create the file first */
    pthread_create(&t2, NULL, producer, NULL);
    pthread_create(&t3, NULL, consumer, NULL);
    pthread_join(t2, NULL); pthread_join(t3, NULL);
    return 0;
}
