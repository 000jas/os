#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, head, total_seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n];

    printf("Enter request sequence:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for (i = 0; i < n; i++)
    {
        total_seek += abs(req[i] - head);
        head = req[i];
    }

    printf("Total Seek Time = %d\n", total_seek);

    return 0;
}

/*
Input=
Enter number of requests: 5
Request sequence: 98 183 37 122 14
Initial head position: 53

Output=
Total Seek Time = 640
*/

// SSTF (Shortest Seek Time First)
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, head, total_seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n], visited[n];

    printf("Enter request sequence:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &req[i]);
        visited[i] = 0;
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for (i = 0; i < n; i++)
    {
        int min = 9999, index = -1;

        for (int j = 0; j < n; j++)
        {
            if (!visited[j])
            {
                int dist = abs(req[j] - head);
                if (dist < min)
                {
                    min = dist;
                    index = j;
                }
            }
        }

        total_seek += min;
        head = req[index];
        visited[index] = 1;
    }

    printf("Total Seek Time = %d\n", total_seek);

    return 0;
}

/*
Input=
Enter number of requests: 5
Request sequence: 98 183 37 122 14
Initial head position: 53

Output=
Total Seek Time = 236
*/