#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int numbers[100];
    int count = 0;

    printf("Enter numbers:\n");

    while (1)
    {
        scanf("%d", &numbers[count]);
        count++;

        if (getchar() == '\n')
            break;
    }

    int *data = mmap(NULL, sizeof(int) * 2,
                     PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_ANONYMOUS,
                     -1, 0);

    data[0] = numbers[0];
    data[1] = numbers[count - 1];

    pid_t pid = fork();

    if (pid == 0)
    {
        int first = data[0];
        int last = data[1];

        if (last == 0)
        {
            printf("Error: division by zero\n");
        }
        else
        {
            printf("Result: %d\n", first / last);
        }
    }
    else
    {
        wait(NULL);
    }

    return 0;
}