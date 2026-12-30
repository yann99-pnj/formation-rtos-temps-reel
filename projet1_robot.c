/* Projet 1 : quatre taches d'un robot, et l'effet des priorites sur la regularite. */
#include "base.h"
typedef struct { const char *nom; double calcul; int periode, priorite; volatile int rates; volatile int pire; } Tache;
static Tache bien[] = {{"asservissement", 2, 10, 5, 0, 0}, {"capteurs", 4, 20, 4, 0, 0}, {"navigation", 25, 100, 3, 0, 0}, {"telemetrie", 40, 500, 2, 0, 0}};
static Tache mal[]  = {{"asservissement", 2, 10, 2, 0, 0}, {"capteurs", 4, 20, 3, 0, 0}, {"navigation", 25, 100, 4, 0, 0}, {"telemetrie", 40, 500, 5, 0, 0}};
static volatile int actif;

static void periodique(void *p) {
    Tache *t = p;
    TickType_t prevu = xTaskGetTickCount();
    while (actif) {
        travailler(t->calcul);
        int reponse = xTaskGetTickCount() - prevu;      /* de l'instant prevu a la fin du calcul */
        if (reponse > t->pire) t->pire = reponse;
        if (reponse > t->periode) t->rates++;
        vTaskDelayUntil(&prevu, MS(t->periode));
    }
    vTaskDelete(NULL);
}
static void essai(const char *titre, Tache *t) {
    actif = 1;
    for (int i = 0; i < 4; i++) creer(periodique, t[i].nom, t[i].priorite, &t[i]);
    vTaskDelay(MS(5000));
    actif = 0;
    vTaskDelay(MS(600));
    DIRE("%s\n", titre);
    for (int i = 0; i < 4; i++)
        DIRE("  %-15s priorite %d, toutes les %3d ms : pire reponse %3d ms, echeances ratees %d\n", t[i].nom, t[i].priorite, t[i].periode, t[i].pire, t[i].rates);
}
static void chef(void *p) {
    (void)p;
    essai("Priorite selon la periode (la plus courte d'abord)", bien);
    essai("Priorite selon l'importance ressentie", mal);
    FIN();
}
int main(void) { creer(chef, "chef", 7, NULL); vTaskStartScheduler(); }
