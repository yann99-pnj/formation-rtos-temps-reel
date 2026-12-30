/* Leçon Interblocage : deux verrous pris dans l'ordre inverse, puis dans le meme ordre. */
#include "base.h"
static SemaphoreHandle_t bras, camera;
static volatile int reussites, blocages;

static void tache(void *p) {
    SemaphoreHandle_t premier = p ? camera : bras, second = p ? bras : camera;
    for (int i = 0; i < 20; i++) {
        xSemaphoreTake(premier, portMAX_DELAY);
        vTaskDelay(MS(1));                              /* l'autre tache passe pile ici */
        if (xSemaphoreTake(second, MS(20)) == pdPASS) { reussites++; xSemaphoreGive(second); }
        else blocages++;                                /* sans delai maximal : bloque pour toujours */
        xSemaphoreGive(premier);
        vTaskDelay(MS(1));
    }
    vTaskDelete(NULL);
}
static void chef(void *p) {
    (void)p;
    bras = xSemaphoreCreateMutex(); camera = xSemaphoreCreateMutex();
    creer(tache, "A", 2, NULL); creer(tache, "B", 2, (void *)1);
    vTaskDelay(MS(2000));
    DIRE("ordres differents : %d reussites, %d blocages evites par le delai\n", reussites, blocages);
    reussites = blocages = 0;
    creer(tache, "A", 2, NULL); creer(tache, "B", 2, NULL);
    vTaskDelay(MS(2000));
    DIRE("meme ordre        : %d reussites, %d blocages\n", reussites, blocages);
    FIN();
}
int main(void) { creer(chef, "chef", 6, NULL); vTaskStartScheduler(); }
