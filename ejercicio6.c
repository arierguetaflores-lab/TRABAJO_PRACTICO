#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define TOTAL 10000000
#define HILOS 4

long double resultados[HILOS];

typedef struct {
    long inicio;
    long fin;
    int id;
} Datos;

void *calcularPi(void *arg) {
    Datos *d = (Datos *)arg;
    long double suma = 0.0;

    for (long i = d->inicio; i < d->fin; i++) {
        if (i % 2 == 0) {
            suma += 1.0L / (2 * i + 1);
        } else {
            suma -= 1.0L / (2 * i + 1);
        }
    }

    resultados[d->id] = suma;

    printf("Hilo %d termino.\n", d->id + 1);

    return NULL;
}

int main() {
    pthread_t hilos[HILOS];
    Datos datos[HILOS];

    long double sumaTotal = 0.0;
    long double pi;

    printf("CALCULO DE PI CON 4 HILOS\n");
    printf("Serie de Leibniz\n\n");

    for (int i = 0; i < HILOS; i++) {
        datos[i].inicio = i * (TOTAL / HILOS);
        datos[i].fin = (i + 1) * (TOTAL / HILOS);
        datos[i].id = i;

        pthread_create(&hilos[i], NULL, calcularPi, &datos[i]);
    }

    for (int i = 0; i < HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    for (int i = 0; i < HILOS; i++) {
        sumaTotal += resultados[i];
    }

    pi = 4.0L * sumaTotal;

    printf("\nValor aproximado de PI: %.15Lf\n", pi);

    return 0;
}
