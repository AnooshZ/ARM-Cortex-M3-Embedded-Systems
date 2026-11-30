
#include "cmsis_os.h"
#include <string.h>

volatile int memoryCount = 0;
volatile int cpuCount = 0;
volatile int appCount = 0;
volatile int deviceCount = 0;
volatile int userCount = 0;

volatile unsigned int cpuResult = 0;
volatile unsigned int bitResult = 0;
volatile unsigned int bitData = 0;

char logger[100] = "";

osThreadId memoryID;
osThreadId appID;
osMutexId loggerMutex;

void MemoryTask(void const *argument);
void CPUTask(void const *argument);
void ApplicationTask(void const *argument);
void DeviceTask(void const *argument);
void UserTask(void const *argument);

osThreadDef(MemoryTask, osPriorityHigh, 1, 0);
osThreadDef(CPUTask, osPriorityHigh, 1, 0);
osThreadDef(ApplicationTask, osPriorityAboveNormal, 1, 0);
osThreadDef(DeviceTask, osPriorityAboveNormal, 1, 0);
osThreadDef(UserTask, osPriorityLow, 1, 0);

osMutexDef(loggerMutex);

void MemoryTask(void const *argument) {
    volatile unsigned int *memory;
    volatile unsigned int *bitAlias;

    memoryCount++;

    memory = &bitData;
    bitAlias = (volatile unsigned int *)
			(0x22000000 + (((unsigned int)memory - 0x20000000) * 32) + 12);

    *memory = 0;
    *bitAlias = 1;
    bitResult = *memory;

    osThreadCreate(osThread(CPUTask), NULL);

    osSignalWait(0x01, osWaitForever);

    osDelay(1);
    osThreadTerminate(osThreadGetId());
}

void CPUTask(void const *argument) {
    unsigned int value = 5;

    cpuCount++;

    if (value > 0) {
        cpuResult = (value >> 2) | (value << 30);
    }

    osSignalSet(memoryID, 0x01);

    osThreadTerminate(osThreadGetId());
}

void ApplicationTask(void const *argument) {
    osMutexWait(loggerMutex, osWaitForever);
    strcpy(logger, "Application started, ");
    osMutexRelease(loggerMutex);

    osThreadCreate(osThread(DeviceTask), NULL);

    osSignalWait(0x02, osWaitForever);

    appCount++;

    osDelay(1);
    osThreadTerminate(osThreadGetId());
}

void DeviceTask(void const *argument) {
    osMutexWait(loggerMutex, osWaitForever);
    strcat(logger, "Device finished.");
    osMutexRelease(loggerMutex);

    osSignalSet(appID, 0x02);

    deviceCount++;

    osDelay(1);
    osThreadTerminate(osThreadGetId());
}

void UserTask(void const *argument) {
    userCount++;

    osDelay(1);
    osThreadTerminate(osThreadGetId());
}

int main(void) {
    osKernelInitialize();

    loggerMutex = osMutexCreate(osMutex(loggerMutex));

    memoryID = osThreadCreate(osThread(MemoryTask), NULL);
    appID = osThreadCreate(osThread(ApplicationTask), NULL);
    osThreadCreate(osThread(UserTask), NULL);

		osKernelStart();

		osThreadTerminate(osThreadGetId());
}
