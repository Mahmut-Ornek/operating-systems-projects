#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 25
int produce_even(){
    return ((rand() % 2500) + 1) * 2;
}

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

void* producer(void* arg) {
    while(1){
        int item = produce_even();
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        printf("Producer produced: %d\n", item);

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        usleep(300000);
    }
    return NULL;
}

void* consumer(void* arg){
    while(1){
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        printf("Consumer consumed: %d\n", item);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        usleep(300000);
    }
    return NULL;
}

int main(){
    pthread_t prod, cons;
    int producer_ids, consumer_ids;
    srand(time(NULL));

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    producer_ids = 1;
    pthread_create(&prod, NULL, producer, &producer_ids);
    consumer_ids = 1;
    pthread_create(&cons, NULL, consumer, &consumer_ids);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    return 0;
}