#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, head, size, direction;
    int i, j, temp, total_seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n];

    printf("Enter request sequence:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &size);

    printf("Enter direction (0 = left, 1 = right): ");
    scanf("%d", &direction);

    // Sort requests
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (req[i] > req[j])
            {
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }
        }
    }

    int index;
    for (i = 0; i < n; i++)
    {
        if (head < req[i])
        {
            index = i;
            break;
        }
    }

    // Move right
    if (direction == 1)
    {
        for (i = index; i < n; i++)
        {
            total_seek += abs(req[i] - head);
            head = req[i];
        }

        // Go to end
        total_seek += abs((size - 1) - head);
        head = size - 1;

        // Move left
        for (i = index - 1; i >= 0; i--)
        {
            total_seek += abs(req[i] - head);
            head = req[i];
        }
    }
    // Move left
    else
    {
        for (i = index - 1; i >= 0; i--)
        {
            total_seek += abs(req[i] - head);
            head = req[i];
        }

        // Go to start
        total_seek += abs(0 - head);
        head = 0;

        // Move right
        for (i = index; i < n; i++)
        {
            total_seek += abs(req[i] - head);
            head = req[i];
        }
    }

    printf("Total Seek Time = %d\n", total_seek);

    return 0;
}

/*
▶️ Sample Input
Enter number of requests: 5
Request sequence: 98 183 37 122 14
Initial head position: 53
Disk size: 200
Direction: 1
▶️ Output
Total Seek Time = 331
*/