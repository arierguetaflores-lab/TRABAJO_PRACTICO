#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>

#define TOTAL 10000000

int numeros[TOTAL];
int x;

typedef struct {
    int inicio;
    int fin;
    int id;
} Datos;

void *mostrarFecha(void *arg) {
    for (int i = 0; i < 11; i++) {
        time_t ahora = time(NULL);
        struct tm fecha;
        localtime_r(&ahora, &fecha);

        char texto[100];
        strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M:%S", &fecha);

        printf("Fecha por consola: %s\n", texto);
        fflush(stdout);

        sleep(2);
    }
    return NULL;
}

void *guardarFecha(void *arg) {
    for (int i = 0; i < 8; i++) {
        time_t ahora = time(NULL);
        struct tm fecha;
        localtime_r(&ahora, &fecha);

        char texto[100];
        strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M:%S", &fecha);

        FILE *archivo = fopen("fechas.txt", "a");

        if (archivo != NULL) {
            fprintf(archivo, "Fecha guardada: %s\n", texto);
            fclose(archivo);
        }

        printf("Fecha guardada en archivo.\n");
        fflush(stdout);

        sleep(3);
    }
    return NULL;
}

void *buscarNumero(void *arg) {
    Datos *d = (Datos *)arg;
    int encontrado = 0;

    for (int i = d->inicio; i < d->fin; i++) {
        if (numeros[i] == x) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado) {
        printf("Hilo %d: numero %d encontrado.\n",
               d->id, x);
    } else {
        printf("Hilo %d: numero %d no encontrado.\n",
               d->id, x);
    }

    return NULL;
}

int main() {
    pid_t pid1, pid2;

    printf("Ingrese el numero que desea buscar: ");
    scanf("%d", &x);

    srand(time(NULL));

    for (int i = 0; i < TOTAL; i++) {
        numeros[i] = rand() % 1000000;
    }

    printf("\nArreglo de 10 millones generado.\n");
    fflush(stdout);

    pid1 = fork();

    if (pid1 < 0) {
        perror("Error al crear primer proceso");
        return 1;
    }

    if (pid1 == 0) {
        pthread_t hilo1, hilo2;

        printf("\nPROCESO HIJO 1\n");
        printf("Creando dos hilos...\n");

        pthread_create(&hilo1, NULL, mostrarFecha, NULL);
        pthread_create(&hilo2, NULL, guardarFecha, NULL);

        pthread_join(hilo1, NULL);
        pthread_join(hilo2, NULL);

        printf("Proceso hijo 1 terminado.\n");
        exit(0);
    }

    pid2 = fork();

    if (pid2 < 0) {
        perror("Error al crear segundo proceso");
        return 1;
    }

    if (pid2 == 0) {
        pthread_t hilos[2];
        Datos datos[2];

        printf("\nPROCESO HIJO 2\n");
        printf("Buscando numero en 10 millones de datos...\n");

        for (int i = 0; i < 2; i++) {
            datos[i].inicio = i * (TOTAL / 2);
            datos[i].fin = (i + 1) * (TOTAL / 2);
            datos[i].id = i + 1;

            pthread_create(&hilos[i], NULL,
                           buscarNumero, &datos[i]);
        }

        for (int i = 0; i < 2; i++) {
            pthread_join(hilos[i], NULL);
        }

        printf("Busqueda terminada.\n");

        sleep(22);

        printf("Proceso hijo 2 terminado.\n");
        exit(0);
    }

    printf("\nPADRE ESPERANDO A LOS DOS PROCESOS...\n");

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    printf("\nTODOS LOS PROCESOS TERMINARON.\n");

    return 0;
}
