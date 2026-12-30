/* Petits outils communs aux programmes du cours. */
#ifndef BASE_H
#define BASE_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "timers.h"

/* Occuper le processeur pendant ms millisecondes de calcul reel, meme si l'on est interrompu. */
static inline void travailler(double ms) {
    struct timespec t; double debut, n;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t); debut = t.tv_sec * 1e3 + t.tv_nsec / 1e6;
    do { clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t); n = t.tv_sec * 1e3 + t.tv_nsec / 1e6; } while (n - debut < ms);
}
/* Ecrire une ligne sans etre coupe */
#define DIRE(...) do { taskENTER_CRITICAL(); printf(__VA_ARGS__); fflush(stdout); taskEXIT_CRITICAL(); } while (0)
static inline void creer(TaskFunction_t f, const char *nom, int priorite, void *p) {
    configASSERT(xTaskCreate(f, nom, 4096, p, priorite, NULL) == pdPASS);
}
#define FIN() do { fflush(stdout); _exit(0); } while (0)
#define MS(x) pdMS_TO_TICKS(x)
#endif
