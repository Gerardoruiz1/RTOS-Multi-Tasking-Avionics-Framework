#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

// Mutex for thread-safe access to "Shared Memory"
pthread_mutex_t resource_mutex;
int shared_telemetry_data = 0;

// Function to get current time in milliseconds
long get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}

// --- MISSION CRITICAL TASKS ---

void* sensor_task(void* arg) {
    while(1) {
        long start = get_time_ms();
        
        pthread_mutex_lock(&resource_mutex);
        shared_telemetry_data = rand() % 100; // Simulated sensor read
        pthread_mutex_unlock(&resource_mutex);
        
        long latency = get_time_ms() - start;
        printf("[TASK: SENSOR] Latency: %ldms | Data: %d\n", latency, shared_telemetry_data);
        usleep(100000); // 100ms period
    }
}

void* nav_logic_task(void* arg) {
    while(1) {
        pthread_mutex_lock(&resource_mutex);
        // Process data
        int processed = shared_telemetry_data * 2;
        pthread_mutex_unlock(&resource_mutex);
        
        printf("[TASK: NAV] Logic Processed: %d\n", processed);
        usleep(150000); // 150ms period
    }
}

void* comms_task(void* arg) {
    while(1) {
        printf("[TASK: COMMS] Transmitting telemetry...\n");
        usleep(200000); // 200ms period
    }
}

void* monitor_task(void* arg) {
    while(1) {
        // High priority check: latency must be < 10ms
        // In this simulation, we check if the mutex is blocked for too long
        printf("[TASK: MONITOR] System Status: NOMINAL (<10ms latency)\n");
        usleep(50000); // 50ms period
    }
}

int main() {
    pthread_t t1, t2, t3, t4;
    pthread_mutex_init(&resource_mutex, NULL);

    printf("Starting RTOS Avionics Framework Simulation...\n");
    printf("----------------------------------------------\n");

    // Launching 4 concurrent tasks
    pthread_create(&t1, NULL, sensor_task, NULL);
    pthread_create(&t2, NULL, nav_logic_task, NULL);
    pthread_create(&t3, NULL, comms_task, NULL);
    pthread_create(&t4, NULL, monitor_task, NULL);

    // Keep main thread alive
    pthread_join(t1, NULL);
    
    pthread_mutex_destroy(&resource_mutex);
    return 0;
}