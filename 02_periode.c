/* Leçon Temps : vTaskDelay derive, vTaskDelayUntil tient le rythme. */
#include "base.h"
#define TOURS 50

static void naive(void *p) {
    (void)p;
    TickType_t debut = xTaskGetTickCount();
    for (int i = 0; i < TOURS; i++) { travailler(3); vTaskDelay(MS(10)); }
    DIRE("vTaskDelay(10)      : %d tours en %u ms, au lieu de %d\n", TOURS, (unsigned)(xTaskGetTickCount() - debut), TOURS * 10);
    vTaskDelete(NULL);
}
static void juste(void *p) {
    (void)p;
    vTaskDelay(MS(1000));
    TickType_t reveil = xTaskGetTickCount(), debut = reveil;
    for (int i = 0; i < TOURS; i++) { travailler(3); vTaskDelayUntil(&reveil, MS(10)); }
    DIRE("vTaskDelayUntil(10) : %d tours en %u ms\n", TOURS, (unsigned)(xTaskGetTickCount() - debut));
    FIN();
}
int main(void) { creer(naive, "naive", 2, NULL); creer(juste, "juste", 2, NULL); vTaskStartScheduler(); }
