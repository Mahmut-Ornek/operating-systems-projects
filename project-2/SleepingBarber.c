#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_CUSTOMERS 7
#define NUM_CHAIRS 4

int waiting = 0;
int served = 0;

sem_t customers;
sem_t barber_ready;
pthread_mutex_t mutex;

void* barber(void* arg) {
    while (1){
        if (served == NUM_CUSTOMERS){
            printf("Barber: All customers served. Barber stops.\n");
            break;
        }

        if (waiting == 0){
            printf("Barber goes to sleep. No customers waiting.\n");
        }

        sem_wait(&customers);

        pthread_mutex_lock(&mutex);
        waiting--;
        printf("Barber taking a customer. Waiting: %d/%d\n", waiting, NUM_CHAIRS);
        pthread_mutex_unlock(&mutex);

        sem_post(&barber_ready);

        printf("Barber: Cutting hair...\n");
        usleep((rand() % 4 + 2) * 900000);
        printf("Barber: Finished haircut.\n\n");
        served++;
    }
    return NULL;
}

void* customer(void* arg){
    int id = *(int*)arg;
    printf("\nCustomer %d arrives.\n", id);

    pthread_mutex_lock(&mutex);
    if (waiting < NUM_CHAIRS){
        waiting++;
        printf("Customer %d sits in waiting room (%d/%d).\n", id, waiting, NUM_CHAIRS);
        pthread_mutex_unlock(&mutex);

        sem_post(&customers);
        sem_wait(&barber_ready);
        printf("Customer %d is getting a haircut.\n", id);
        usleep(3000000);
    } else {
        pthread_mutex_unlock(&mutex);
        printf("Customer %d leaves (no available chairs).\n", id);
    }
    return NULL;
}

int main(){
    srand(time(NULL));
    pthread_t barber_thread;
    pthread_t customer_threads[NUM_CUSTOMERS];
    int ids[NUM_CUSTOMERS];

    sem_init(&customers, 0, 0);
    sem_init(&barber_ready, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    pthread_create(&barber_thread, NULL, barber, NULL);

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        ids[i] = i + 1;
        usleep((rand() % 5 + 1) * 200000);
        pthread_create(&customer_threads[i], NULL, customer, &ids[i]);
    }

    for (int i = 0; i < NUM_CUSTOMERS; i++){
        pthread_join(customer_threads[i], NULL);
    }

    pthread_join(barber_thread, NULL);

    return 0;
}