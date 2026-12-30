/* Leçon Exclusion : inversion de priorite, avec un semaphore puis avec un mutex. */
#include "base.h"
static SemaphoreHandle_t verrou;

static void basse(void *p) {                            /* tient la ressource 10 ms */
    (void)p;
    xSemaphoreTake(verrou, portMAX_DELAY);
    travailler(10);
    xSemaphoreGive(verrou);
    vTaskDelete(NULL);
}
static void moyenne(void *p) { (void)p; vTaskDelay(MS(5)); travailler(100); vTaskDelete(NULL); }
static void haute(void *p) {
    vTaskDelay(MS(3));
    TickType_t t = xTaskGetTickCount();
    xSemaphoreTake(verrou, portMAX_DELAY);
    DIRE("%-28s : la tache haute a attendu %u ms\n", (char *)p, (unsigned)(xTaskGetTickCount() - t));
    xSemaphoreGive(verrou);
    vTaskDelete(NULL);
}
static void chef(void *p) {
    (void)p;
    verrou = xSemaphoreCreateBinary(); xSemaphoreGive(verrou);
    creer(basse, "basse", 1, NULL); creer(moyenne, "moyenne", 2, NULL); creer(haute, "haute", 3, "semaphore binaire");
    vTaskDelay(MS(300));
    verrou = xSemaphoreCreateMutex();                   /* lui connait son proprietaire */
    creer(basse, "basse", 1, NULL); creer(moyenne, "moyenne", 2, NULL); creer(haute, "haute", 3, "mutex (heritage)");
    vTaskDelay(MS(300));
    FIN();
}
int main(void) { creer(chef, "chef", 6, NULL); vTaskStartScheduler(); }
