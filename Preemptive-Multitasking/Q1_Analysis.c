
#include "cmsis_os.h"

volatile unsigned int A = 0;
volatile double B = 0;
volatile double C = 0;
volatile double D = 0;
volatile double E = 0;

void TaskA(void const *argument) {
    int x;

    for (x = 0; x <= 256; x++) {
        A += x + (x + 2);
    }

    osThreadTerminate(osThreadGetId());
}

void TaskB(void const *argument) {
    int n;
    double factorial = 1;
    double power = 1;

    for (n = 1; n <= 16; n++) {
        factorial *= n;
        power *= 2;
        B += power / factorial;
    }

    osThreadTerminate(osThreadGetId());
}

void TaskC(void const *argument) {
    int n;

    for (n = 1; n <= 16; n++) {
        C += (double)(n + 1) / n;
    }

    osThreadTerminate(osThreadGetId());
}

void TaskD(void const *argument) {
    int n;
    double factorial = 1;
    double power = 1;

    D = 1;

    for (n = 1; n <= 5; n++) {
        factorial *= n;
        power *= 5;
        D += power / factorial;
    }

    osThreadTerminate(osThreadGetId());
}

void TaskE(void const *argument) {
    int n;
    double pi = 3.14159265;
    double r = 2;

    for (n = 1; n <= 12; n++) {
        E += n * pi * r * r;
    }

    osThreadTerminate(osThreadGetId());
}

osThreadDef(TaskA, osPriorityAboveNormal, 1, 0);
osThreadDef(TaskB, osPriorityNormal, 1, 0);
osThreadDef(TaskC, osPriorityHigh, 1, 0);
osThreadDef(TaskD, osPriorityAboveNormal, 1, 0);
osThreadDef(TaskE, osPriorityNormal, 1, 0);

int main(void) {
    osKernelInitialize();

    osThreadCreate(osThread(TaskA), NULL);
    osThreadCreate(osThread(TaskB), NULL);
    osThreadCreate(osThread(TaskC), NULL);
    osThreadCreate(osThread(TaskD), NULL);
    osThreadCreate(osThread(TaskE), NULL);

    osKernelStart();

    while (1) {
    }
}
