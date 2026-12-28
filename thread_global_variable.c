#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

int result;

void* square(void* arg){
    int number = *(int *)arg;
    result = number*number;
    return NULL;
}

int main(){

    int num = 5;
    pthread_t t1;

    pthread_create(&t1,NULL,square,&num);
    pthread_join(t1,NULL);

    printf("SQUAREIS: %d\n", result);

    return 0;
}