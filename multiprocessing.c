#define _GNU_SOURCE

#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/sysinfo.h>

int main(void)
{
    printf("Currently running on CPU: %d\n", sched_getcpu());

    cpu_set_t mask;

    int nproc = get_nprocs_conf();

    sched_getaffinity(0, sizeof(cpu_set_t), &mask);

    printf("\nCurrent Affinity:\n");

    for (int i = 0; i < nproc; i++)
    {
        printf("Processor %d = %d\n", i, CPU_ISSET(i, &mask));
    }

    CPU_ZERO(&mask);

    CPU_SET(3, &mask);

    sched_setaffinity(0, sizeof(cpu_set_t), &mask);

    printf("\nNew Affinity:\n");

    sched_getaffinity(0, sizeof(cpu_set_t), &mask);

    for (int i = 0; i < nproc; i++)
    {
        printf("Processor %d = %d\n", i, CPU_ISSET(i, &mask));
    }

    printf("\nCurrently running on CPU: %d\n", sched_getcpu());

    return EXIT_SUCCESS;
}