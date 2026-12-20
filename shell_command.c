#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <sys/sysinfo.h>

int main(void)
{
    int nproc = get_nprocs();

    printf("Available CPUs: %d\n", nproc);

    int cpu;
    printf("Select CPU: ");
    scanf("%d", &cpu);

    if (cpu < 0 || cpu >= nproc)
    {
        printf("Invalid CPU\n");
        return 1;
    }

    cpu_set_t set;

    CPU_ZERO(&set);
    CPU_SET(cpu, &set);

    if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1)
    {
        perror("sched_setaffinity");
        return 1;
    }

    char command[100];

    printf("Enter command: ");
    scanf(" %99[^\n]", command);

    system(command);

    return 0;
}