
# Preemptive Multitasking and Thread Synchronization

**Platform:** LPC1768 ARM Cortex-M3  
**Language:** Embedded C  
**RTOS:** CMSIS-RTX  
**Development Environment:** Keil µVision 5  
**Course:** COE718 – Embedded Systems Design  
**University:** Toronto Metropolitan University | Fall 2026

---

## Introduction

The purpose of this lab was to understand how preemptive scheduling works in an embedded system using Keil RTX. Preemptive scheduling essentially allows higher-priority tasks to execute before lower-priority tasks. The lab also focused on task synchronization and communication using signals and mutexes.

---

## Methodology

### Part 1 – Priority-Based Task Scheduling

In the first part of the lab, we created five tasks (A–E), each performing different mathematical calculations. Each task was assigned a priority based on the instructions. We also disabled round-robin scheduling in the RTX configuration. The program was run in the Keil simulator, and the Event Viewer was used to observe the execution order. The Watch Window was used to verify calculated results.

### Part 2 – Multithreaded Operating System Simulation

In the second part of the lab, we created five tasks representing different operating system functions. Each task was assigned a priority based on the instructions. We used signals to synchronize tasks and a mutex to control access to the shared logger. Bit-banding was implemented in the Memory Task and a bitwise operation in the CPU Task.

---

## Results

### Priority-Based Task Scheduling

![Priority-Based Task Execution](results/Priority-Based-Task-Execution.png)

*Figure 1: Keil µVision simulation showing the execution order of Tasks A–E in the Event Viewer, the Performance Analyzer, and the calculated values in the Watch Window.*

As shown in Figure 1, Task C executes first since it has the highest priority, followed by Tasks A and D, then Tasks B and E. All five tasks completed their calculations successfully, as shown by the values in the Watch Window.

### Multithreaded Operating System Simulation

![Multithreaded OS Execution](results/Multithreaded-OS-Execution.png)

*Figure 2: Keil µVision simulation showing the execution of the five OS tasks in the Event Viewer, along with the Performance Analyzer and Watch Window results.*

Figure 2 shows the five tasks executing with their assigned priorities. The Watch Window confirms that each task ran once and that the bit-banding and CPU operations produced the expected results. Signals were used for communication between tasks, while a mutex controlled access to the shared logger.

---

## Challenges

Initially, I had an issue with the bit-banding operation in Q2 as the memory address being used was also assigned to another variable. This caused the memory counter to display an incorrect value. The issue was fixed by creating a separate variable for the bit-banding operation.

---

## Conclusion

Both implementations were successfully compiled and simulated using Keil µVision 5. In Question 1, Task C executed first because it had the highest priority, followed by the remaining tasks based on their assigned priorities. In Question 2, all five tasks executed successfully, and the signals and mutex were used for synchronization.

The Watch Window confirmed that the calculations and operations produced the expected results. Overall, the lab helped demonstrate how task priorities and synchronization affect the execution of tasks in a real-time operating system.

---

## References

[1] Toronto Metropolitan University, COE718 Embedded Systems Design – Lab 3b: Preemptive Scheduling with RTX.
