#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

void *task(void *arg)
{
    int id = *(int *)arg;
    printf("Thread %d is running\n", id);
    return NULL;
}

int main(void)
{
    pthread_t workers[NUM_THREADS];
    int ids[NUM_THREADS];
    
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&workers[i], NULL, task, &ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(workers[i], NULL);
    printf("All threads completed\n");
    return 0;
}