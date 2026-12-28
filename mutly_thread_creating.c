#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *task(void *arg)
{
    int id = *(int *)arg;
    printf("Thread %d is running\n", id);
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;
    pthread_create(&t1, NULL, task, &id1);
    pthread_create(&t2, NULL, task, &id2);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Both threads completed\n");
    return 0;
}