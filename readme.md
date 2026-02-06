# RTOS Multi-Tasking Avionics Framework

A real-time firmware framework designed to manage concurrent mission-critical tasks within an avionics environment. This project utilizes POSIX threads to simulate a FreeRTOS-like environment, focusing on task determinism, thread-safety, and latency management.

## Project Overview
The framework executes 4 concurrent tasks that simulate essential flight computer functions. It demonstrates the use of synchronization primitives to manage shared resources and maintain system stability under real-time constraints.

## Technical Specifications
* Language: C (C99 Standard)
* Concurrency: POSIX Threads (pthreads)
* Synchronization: Mutexes and Semaphores
* Performance Target: < 10ms task latency
* Efficiency Goal: 25% reduction in CPU idle time via multi-tasking

## Core Framework Tasks
1. Sensor Polling: High-frequency data acquisition from redundant inputs.
2. Navigation Logic: Computational task for processing telemetry and coordinates.
3. Communication Task: Manages data transmission and external system handshaking.
4. System Monitor: A high-priority supervisor task ensuring timing requirements are met.

## Implementation Details
* Thread-Safe Resource Sharing: Implemented Mutexes to protect shared telemetry data, preventing race conditions and data corruption.
* Deterministic Scheduling: Utilized periodic task execution logic to simulate a fixed-priority preemptive scheduler.
* Latency Monitoring: Integrated microsecond-level timing checks to validate that task execution remains below the 10ms threshold.

## Installation and Execution
1. Clone the repository:
   git clone https://github.com/Gerardoruiz1/Triple-Redundant-Fault-Detection-System.git

2. Navigate to the project directory:
   cd fault-detection-system

3. Compile the source code using the pthread library:
   gcc avionics_rtos.c -o avionics_rtos -lpthread

4. Run the framework:
   ./avionics_rtos

## Future Enhancements
* Implementation of Priority Inheritance Protocols to further mitigate priority inversion.
* Integration of a hardware abstraction layer for ARM-based microcontrollers.
* Transition from pthreads to a native FreeRTOS kernel for bare-metal deployment.