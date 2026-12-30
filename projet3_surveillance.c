/* Projet 3 : un chien de garde qui surveille chaque tache, et pas seulement la boucle. */
#include "base.h"
enum { MOTEUR, CAPTEUR, RADIO, N };
static const char *NOM[N] = {"moteur", "capteur", "radio"};
static const int PERIODE[N] = {10, 20, 100}, DELAI[N] = {30, 60, 400}, VITALE[N] = {1, 1, 0};
static volatile TickType_t signe[N];                    /* dernier signe de vie */
static volatile int panne = -1, securite, generation[N];

static void tache(void *p) {
    int n = (int)(long)p, moi = generation[n];
    TickType_t reveil = xTaskGetTickCount();
    while (moi == generation[n]) {
        travailler(1);
        while (panne == n && moi == generation[n]) vTaskDelay(MS(5));     /* la panne : bloquee, sans bruit */
        signe[n] = xTaskGetTickCount();                 /* a la FIN du travail, jamais au debut */
        vTaskDelayUntil(&reveil, MS(PERIODE[n]));
    }
    vTaskDelete(NULL);
}
static void lancer(int n) { signe[n] = xTaskGetTickCount(); creer(tache, NOM[n], 4 - n, (void *)(long)n); }

static void gardien(void *p) {                          /* la plus prioritaire, tres courte */
    (void)p;
    int relances[N] = {0};
    TickType_t reveil = xTaskGetTickCount();
    for (;;) {
        for (int n = 0; n < N && !securite; n++) {
            TickType_t age = xTaskGetTickCount() - signe[n];
            if (age <= (TickType_t)DELAI[n]) continue;
            DIRE("%5u ms  %s muette depuis %u ms : ", (unsigned)xTaskGetTickCount(), NOM[n], (unsigned)age);
            if (VITALE[n]) { securite = 1; DIRE("tache vitale, moteurs coupes\n"); }
            else if (++relances[n] <= 2) { generation[n]++; panne = -1; DIRE("relance %d\n", relances[n]); lancer(n); }
            else { DIRE("abandon, on continue sans elle\n"); signe[n] = portMAX_DELAY / 2; }
        }
        if (!securite) { /* ici, et seulement ici : nourrir le chien de garde materiel */ }
        vTaskDelayUntil(&reveil, MS(10));
    }
}
static void saboteur(void *p) {
    (void)p;
    vTaskDelay(MS(1000)); DIRE("%5u ms  -> on bloque la radio\n", (unsigned)xTaskGetTickCount()); panne = RADIO;
    vTaskDelay(MS(1500)); DIRE("%5u ms  -> on bloque le capteur\n", (unsigned)xTaskGetTickCount()); panne = CAPTEUR;
    vTaskDelay(MS(500));  DIRE("%5u ms  etat final : %s\n", (unsigned)xTaskGetTickCount(), securite ? "SECURITE" : "en marche");
    FIN();
}
int main(void) {
    for (int n = 0; n < N; n++) lancer(n);
    creer(gardien, "gardien", 6, NULL); creer(saboteur, "saboteur", 5, NULL);
    vTaskStartScheduler();
}
