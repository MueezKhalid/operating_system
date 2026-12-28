#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

void* square(void* arg) {
    int num = *((int*)arg);
    int* result = malloc(sizeof(int));
    if(result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    *result = num * num;
    return result;
}

int main (){

    int num = 5;
    pthread_t t1;
    int* result;

    pthread_create(&t1, NULL, square, &num);
    pthread_join(t1, &result);

    if(result != NULL) {
        printf("SQUARE IS: %d\n", *result);
        free(result);
    } else {
        fprintf(stderr, "Thread returned NULL\n");
    }

    return 0;
}