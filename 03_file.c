/* Leçon Files : un capteur rapide, un traitement lent, et une file entre les deux. */
#include "base.h"
typedef struct { int numero; TickType_t date; } Mesure;
static QueueHandle_t file;
static volatile int perdues;

static void capteur(void *p) {                          /* une mesure toutes les 5 ms, par paquets */
    (void)p;
    for (int n = 1; n <= 24; n++) {
        Mesure m = {n, xTaskGetTickCount()};
        if (xQueueSend(file, &m, 0) != pdPASS) perdues++;   /* 0 : ne jamais attendre dans un capteur */
        vTaskDelay(MS(n % 12 ? 5 : 150));
    }
    vTaskDelay(MS(200));
    DIRE("mesures perdues : %d\n", perdues);
    FIN();
}
static void traitement(void *p) {                       /* 15 ms par mesure */
    (void)p;
    Mesure m; int recues = 0, max = 0;
    for (;;) {
        if (xQueueReceive(file, &m, portMAX_DELAY) == pdPASS) {     /* dort tant que la file est vide */
            int age = xTaskGetTickCount() - m.date, reste = uxQueueMessagesWaiting(file);
            if (reste > max) max = reste;
            if (++recues % 4 == 0) DIRE("mesure %2d traitee, vieille de %3d ms, %d en attente\n", m.numero, age, reste);
            travailler(15);
        }
    }
}
int main(void) {
    file = xQueueCreate(8, sizeof(Mesure));
    creer(capteur, "capteur", 3, NULL); creer(traitement, "traitement", 2, NULL);
    vTaskStartScheduler();
}
