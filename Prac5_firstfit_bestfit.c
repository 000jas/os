//first fit
#include <stdio.h>

int main()
{
    int nb, np, i, j;

    printf("Enter number of memory blocks: ");
    scanf("%d", &nb);

    int block[nb];
    printf("Enter block sizes:\n");
    for (i = 0; i < nb; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &np);

    int process[np], allocation[np];

    printf("Enter process sizes:\n");
    for (i = 0; i < np; i++)
    {
        scanf("%d", &process[i]);
        allocation[i] = -1;
    }

    // First Fit allocation
    for (i = 0; i < np; i++)
    {
        for (j = 0; j < nb; j++)
        {
            if (block[j] >= process[i])
            {
                allocation[i] = j;
                block[j] -= process[i];
                break;
            }
        }
    }

    printf("\nProcess\tSize\tBlock\n");
    for (i = 0; i < np; i++)
    {
        if (allocation[i] != -1)
            printf("P%d\t%d\t%d\n", i + 1, process[i], allocation[i] + 1);
        else
            printf("P%d\t%d\tNot Allocated\n", i + 1, process[i]);
    }

    return 0;
}

/*
Input
Enter number of memory blocks: 3
Block sizes: 100 500 200
Enter number of processes: 3
Process sizes: 120 50 230

Output
Process Size Block
P1      120  2
P2      50   1
P3      230  2
*/

//best fit

#include <stdio.h>

int main()
{
    int nb, np, i, j;

    printf("Enter number of memory blocks: ");
    scanf("%d", &nb);

    int block[nb];
    printf("Enter block sizes:\n");
    for (i = 0; i < nb; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &np);

    int process[np], allocation[np];

    printf("Enter process sizes:\n");
    for (i = 0; i < np; i++)
    {
        scanf("%d", &process[i]);
        allocation[i] = -1;
    }

    // Best Fit allocation
    for (i = 0; i < np; i++)
    {
        int best = -1;
        for (j = 0; j < nb; j++)
        {
            if (block[j] >= process[i])
            {
                if (best == -1 || block[j] < block[best])
                    best = j;
            }
        }

        if (best != -1)
        {
            allocation[i] = best;
            block[best] -= process[i];
        }
    }

    printf("\nProcess\tSize\tBlock\n");
    for (i = 0; i < np; i++)
    {
        if (allocation[i] != -1)
            printf("P%d\t%d\t%d\n", i + 1, process[i], allocation[i] + 1);
        else
            printf("P%d\t%d\tNot Allocated\n", i + 1, process[i]);
    }

    return 0;
}

/*
▶️ Sample Input
Enter number of memory blocks: 3
Block sizes: 100 500 200
Enter number of processes: 3
Process sizes: 120 50 230
▶️ Output
Process Size Block
P1      120  3
P2      50   1
P3      230  2
*/