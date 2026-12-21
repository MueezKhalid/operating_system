
#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sched.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Please enter numbers\n");
        return 1;
    }

    int n = argc - 1;
    int arr[n];
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        arr[i] = atoi(argv[i + 1]);
        sum += arr[i];
    }

    cpu_set_t available;
    CPU_ZERO(&available);
    sched_getaffinity(0, sizeof(available), &available);

    int cpus[3];
    int count = 0;

    for (int i = 0; i < CPU_SETSIZE && count < 3; i++)
    {
        if (CPU_ISSET(i, &available))
            cpus[count++] = i;
    }

    if (count < 3)
    {
        printf("Three available CPUs are required\n");
        return 1;
    }

    for (int child = 0; child < 3; child++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork");
            return 1;
        }

        if (pid == 0)
        {
            cpu_set_t mask;
            CPU_ZERO(&mask);
            CPU_SET(cpus[child], &mask);

            if (sched_setaffinity(0, sizeof(mask), &mask) == -1)
            {
                perror("sched_setaffinity");
                exit(1);
            }

            if (child == 0)
            {
                printf("Average value is %d\n", sum / n);
            }
            else if (child == 1)
            {
                int min = arr[0];
                int max = arr[0];

                for (int i = 1; i < n; i++)
                {
                    if (arr[i] < min)
                        min = arr[i];

                    if (arr[i] > max)
                        max = arr[i];
                }

                printf("Minimum = %d and Maximum = %d\n", min, max);
            }
            else
            {
                for (int i = 0; i < n - 1; i++)
                {
                    for (int j = 0; j < n - i - 1; j++)
                    {
                        if (arr[j] > arr[j + 1])
                        {
                            int temp = arr[j];
                            arr[j] = arr[j + 1];
                            arr[j + 1] = temp;
                        }
                    }
                }

                printf("Sorted list: ");

                for (int i = 0; i < n; i++)
                    printf("%d ", arr[i]);

                printf("\n");
            }

            exit(0);
        }
    }

    for (int i = 0; i < 3; i++)
        wait(NULL);

    return 0;
}
