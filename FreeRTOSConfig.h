/* Configuration minimale de FreeRTOS pour ce cours (portage Linux). */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H
#define configUSE_PREEMPTION                1       /* la plus prioritaire coupe les autres */
#define configUSE_TIME_SLICING              1       /* a priorite egale, chacun son tour */
#define configTICK_RATE_HZ                  1000    /* un tic par milliseconde */
#define configTICK_TYPE_WIDTH_IN_BITS       TICK_TYPE_WIDTH_32_BITS
#define configMAX_PRIORITIES                8
#define configMINIMAL_STACK_SIZE            4096
#define configTOTAL_HEAP_SIZE               ((size_t)(4 * 1024 * 1024))
#define configMAX_TASK_NAME_LEN             16
#define configUSE_IDLE_HOOK                 0
#define configUSE_TICK_HOOK                 0
#define configCHECK_FOR_STACK_OVERFLOW      0
#define configUSE_MALLOC_FAILED_HOOK        0
#define configUSE_MUTEXES                   1       /* avec heritage de priorite */
#define configUSE_RECURSIVE_MUTEXES         1
#define configUSE_COUNTING_SEMAPHORES       1
#define configUSE_TASK_NOTIFICATIONS        1
#define configUSE_TIMERS                    1
#define configTIMER_TASK_PRIORITY           7
#define configTIMER_QUEUE_LENGTH            10
#define configTIMER_TASK_STACK_DEPTH        4096
#define configSUPPORT_DYNAMIC_ALLOCATION    1
#define configSUPPORT_STATIC_ALLOCATION     0
#define INCLUDE_vTaskDelay                  1
#define INCLUDE_xTaskDelayUntil             1
#define INCLUDE_vTaskSuspend                1
#define INCLUDE_vTaskDelete                 1
#define INCLUDE_vTaskPrioritySet            1
#define INCLUDE_uxTaskPriorityGet           1
#define configASSERT(x) do { if (!(x)) { printf("ASSERT %s:%d\n", __FILE__, __LINE__); _exit(1); } } while (0)
#include <stdio.h>
#include <unistd.h>
#endif
