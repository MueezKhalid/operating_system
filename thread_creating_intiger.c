#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

void* square(void* arg){
    int num = *(int *)arg;
    printf("Square of %d is %d\n", num, num * num);
    return NULL;
}

int main(){

    pthread_t t1;
    int num = 5;

    pthread_create(&t1, NULL, square, &num);
    pthread_join(t1,NULL);

    return 0;
}