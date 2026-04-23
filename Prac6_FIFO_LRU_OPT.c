//FIFO
#include <stdio.h>

int main()
{
    int frames, pages, i, j, k, faults = 0;

    printf("Enter number of pages: ");
    scanf("%d", &pages);

    int ref[pages];
    printf("Enter reference string:\n");
    for (i = 0; i < pages; i++)
        scanf("%d", &ref[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int frame[frames];
    for (i = 0; i < frames; i++)
        frame[i] = -1;

    int index = 0;

    for (i = 0; i < pages; i++)
    {
        int found = 0;
        for (j = 0; j < frames; j++)
        {
            if (frame[j] == ref[i])
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            frame[index] = ref[i];
            index = (index + 1) % frames;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);

    return 0;
}
/*
▶️ Sample Input
Pages: 7
Reference string: 1 3 0 3 5 6 3
Frames: 3
▶️ Output
Total Page Faults = 6
*/

// LRU
#include <stdio.h>

int main()
{
    int frames, pages, i, j, k, faults = 0;

    printf("Enter number of pages: ");
    scanf("%d", &pages);

    int ref[pages];
    printf("Enter reference string:\n");
    for (i = 0; i < pages; i++)
        scanf("%d", &ref[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int frame[frames], time[frames];
    for (i = 0; i < frames; i++)
    {
        frame[i] = -1;
        time[i] = 0;
    }

    int counter = 0;

    for (i = 0; i < pages; i++)
    {
        int found = 0;

        for (j = 0; j < frames; j++)
        {
            if (frame[j] == ref[i])
            {
                counter++;
                time[j] = counter;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            int min = 0;
            for (j = 1; j < frames; j++)
            {
                if (time[j] < time[min])
                    min = j;
            }

            counter++;
            frame[min] = ref[i];
            time[min] = counter;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);

    return 0;
}
/*▶️ Sample Input
Pages: 7
Reference string: 1 3 0 3 5 6 3
Frames: 3
▶️ Output
Total Page Faults = 5
*/

// Optimal
#include <stdio.h>

int main()
{
    int frames, pages, i, j, k, faults = 0;

    printf("Enter number of pages: ");
    scanf("%d", &pages);

    int ref[pages];
    printf("Enter reference string:\n");
    for (i = 0; i < pages; i++)
        scanf("%d", &ref[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int frame[frames];
    for (i = 0; i < frames; i++)
        frame[i] = -1;

    for (i = 0; i < pages; i++)
    {
        int found = 0;

        for (j = 0; j < frames; j++)
        {
            if (frame[j] == ref[i])
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            int pos = -1, farthest = i;

            for (j = 0; j < frames; j++)
            {
                int k;
                for (k = i + 1; k < pages; k++)
                {
                    if (frame[j] == ref[k])
                    {
                        if (k > farthest)
                        {
                            farthest = k;
                            pos = j;
                        }
                        break;
                    }
                }

                if (k == pages)
                {
                    pos = j;
                    break;
                }
            }

            if (pos == -1)
                pos = 0;

            frame[pos] = ref[i];
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);

    return 0;
}
/*
▶️ Sample Input
Pages: 7
Reference string: 1 3 0 3 5 6 3
Frames: 3
▶️ Output
Total Page Faults = 4
*/