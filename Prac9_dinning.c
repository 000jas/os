#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t fork[N];

void *philosopher(void *num)
{
    int id = *(int *)num;

    printf("Philosopher %d is thinking\n", id);
    sleep(1);

    sem_wait(&fork[id]);
    sem_wait(&fork[(id + 1) % N]);

    printf("Philosopher %d is eating\n", id);
    sleep(1);

    sem_post(&fork[id]);
    sem_post(&fork[(id + 1) % N]);

    printf("Philosopher %d finished eating\n", id);

    return NULL;
}

int main()
{
    pthread_t p[N];
    int id[N];

    for (int i = 0; i < N; i++)
        sem_init(&fork[i], 0, 1);

    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(p[i], NULL);

    return 0;
}

/*
▶️ Sample output
    Philosopher 0 is thinking
    Philosopher 1 is thinking
    Philosopher 2 is thinking
    Philosopher 0 is eating
    Philosopher 0 finished eating
    Philosopher 1 is eating
    Philosopher 1 finished eating
    Philosopher 2 is eating
    ...
*/