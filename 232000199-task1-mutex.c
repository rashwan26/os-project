/* Ahmed Ali
   Registration number: 232000199 */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>
#define TOTAL 100
#define MAX_LINES 10000
#define FILE_NAME "numbers.txt"
sem_t mutex, file_ready;

FILE *open_file(const char *name, const char *mode) {
    FILE *f = fopen(name, mode);
    if (!f) { perror(name); exit(1); }
    return f;
}

void *creator(void *arg) {
    (void)arg;
    fclose(open_file(FILE_NAME, "w"));
    sem_post(&file_ready);
    sem_post(&file_ready); /* one signal for each file user */
    return NULL;
}
void *producer(void *arg) {
    (void)arg;
    unsigned seed = (unsigned)time(NULL) ^ (unsigned)getpid();
    sem_wait(&file_ready);
    for (int i = 0; i < TOTAL && i < MAX_LINES; i++) {
        int value = rand_r(&seed) % 100;
        sem_wait(&mutex);
        /* CRITICAL SECTION: write one complete line */
        FILE *f = open_file(FILE_NAME, "a");
        fprintf(f, "%d", value); fflush(f);
        usleep(500); /* the initial reader can see a partial line */
        fprintf(f, "\n"); fclose(f);
        /* END CRITICAL SECTION */
        sem_post(&mutex);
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
    sem_wait(&file_ready);
    while (count < TOTAL) {
        sem_wait(&mutex);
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
        sem_post(&mutex);
        usleep(200);
    }
    fclose(log);
    return NULL;
}
int main(void) {
    pthread_t t1, t2, t3;
    sem_init(&mutex, 0, 1); sem_init(&file_ready, 0, 0);
    pthread_create(&t1, NULL, creator, NULL);
    pthread_create(&t2, NULL, producer, NULL);
    pthread_create(&t3, NULL, consumer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL); pthread_join(t3, NULL);
    sem_destroy(&mutex); sem_destroy(&file_ready);
    return 0;
}
