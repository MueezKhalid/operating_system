#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

struct data{
    int a;
    int b;
};

void *sum(void* arg){

    struct data *original = (struct data *)arg;
    int sum = original->a + original->b;
    printf("SUM IS: %d\n", sum);
    return NULL;
}
int main (){

    struct data d1 = {10,20};
    pthread_t t1;

    pthread_create(&t1,NULL, sum, &d1);
    pthread_join(t1,NULL);
    return 0;
}