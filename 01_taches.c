/* Leçon Tâches : la plus prioritaire prend le processeur des qu'elle est prete. */
#include "base.h"

static void urgente(void *p) {
    (void)p;
    for (;;) {
        DIRE("%4u ms   URGENTE : 2 ms de calcul\n", (unsigned)xTaskGetTickCount());
        travailler(2);
        vTaskDelay(MS(20));                     /* bloquee : elle rend le processeur */
    }
}
static void longue(void *p) {
    (void)p;
    for (int n = 1; n <= 3; n++) {
        DIRE("%4u ms   longue  : commence le calcul %d (30 ms)\n", (unsigned)xTaskGetTickCount(), n);
        travailler(30);
        DIRE("%4u ms   longue  : calcul %d fini\n", (unsigned)xTaskGetTickCount(), n);
    }
    FIN();
}
int main(void) {
    creer(longue, "longue", 1, NULL);
    creer(urgente, "urgente", 3, NULL);         /* grand nombre = grande priorite */
    vTaskStartScheduler();                      /* ne revient jamais */
}
