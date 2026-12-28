#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* task(void* arg)
{
    printf("I AM THREAD\n");
    return NULL;
}

int main()
{
    pthread_t t1;

    pthread_create(&t1, NULL, task, NULL);

    pthread_join(t1, NULL);

    printf("I AM MAIN THREAD\n");

    return 0;
}