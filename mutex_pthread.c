#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

typedef struct {
    char message[100];
    int value;
} SharedData;

SharedData shared_data;
pthread_mutex_t mutex;

// Thread 1: Writer - writes information to shared variable
void* thread1_writer(void* arg) {
    printf("Thread 1 (Writer): Starting...\n");
    
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&mutex);
        
        sprintf(shared_data.message, "Message from Thread 1 - iteration %d", i);
        shared_data.value = i * 10;
        
        printf("Thread 1 (Writer): Wrote '%s', value = %d\n", 
               shared_data.message, shared_data.value);
        
        pthread_mutex_unlock(&mutex);
        
        sleep(1); 
    }
    
    printf("Thread 1 (Writer): Finished\n");
    return NULL;
}
// Thread 2: Reader - reads information from shared variable
void* thread2_reader(void* arg) {
    printf("Thread 2 (Reader): Starting...\n");
    
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&mutex);
        
        printf("Thread 2 (Reader): Read '%s', value = %d\n", 
               shared_data.message, shared_data.value);
        
        pthread_mutex_unlock(&mutex);
        
        sleep(1); 
    }
    
    printf("Thread 2 (Reader): Finished\n");
    return NULL;
}

int main() {
    pthread_t t1, t2;
    
    strcpy(shared_data.message, "Initial message");
    shared_data.value = 0;
    
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }
    
    printf("=== Mutex and Pthread Demo ===\n");
    printf("Main: Creating threads...\n\n");
    
    if (pthread_create(&t1, NULL, thread1_writer, NULL) != 0) {
        printf("Failed to create Thread 1\n");
        return 1;
    }
    
    if (pthread_create(&t2, NULL, thread2_reader, NULL) != 0) {
        printf("Failed to create Thread 2\n");
        return 1;
    }
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&mutex);
    
    printf("\nMain: All threads completed. Program exiting.\n");
    return 0;
}

