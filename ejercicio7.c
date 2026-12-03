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

        strftime(texto, sizeof(texto),
                 "%d/%m/%Y %H:%M:%S", &fecha);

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

        strftime(texto, sizeof(texto),
                 "%d/%m/%Y %H:%M:%S", &fecha);

        FILE *archivo = fopen("fechas.txt", "a");

        if (archivo != NULL) {

            fprintf(archivo, "Fecha guardada: %s\n", texto);

            fclose(archivo);

            printf("Fecha guardada en fechas.txt\n");

        } else {

            perror("Error al abrir el archivo");
        }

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
    fflush(stdout);

    if (scanf("%d", &x) != 1) {

        printf("Entrada no valida.\n");
        return 1;
    }

    srand(time(NULL));

    printf("\nGenerando arreglo de 10 millones de numeros...\n");

    for (int i = 0; i < TOTAL; i++) {

        numeros[i] = rand() % 1000000;
    }

    printf("Arreglo generado correctamente.\n");

    fflush(stdout);

    pid1 = fork();

    if (pid1 < 0) {

        perror("Error al crear primer proceso");
        return 1;
    }

    if (pid1 == 0) {

        pthread_t hilo1, hilo2;

        printf("\n========== PROCESO HIJO 1 ==========\n");
        printf("Creando dos hilos para trabajar con fechas.\n");

        if (pthread_create(&hilo1, NULL, mostrarFecha, NULL) != 0 ||
            pthread_create(&hilo2, NULL, guardarFecha, NULL) != 0) {

            printf("Error al crear los hilos.\n");
            exit(1);
        }

        pthread_join(hilo1, NULL);
        pthread_join(hilo2, NULL);

        printf("\nProceso hijo 1 terminado.\n");

        exit(0);
    }

    pid2 = fork();

    if (pid2 < 0) {

        perror("Error al crear segundo proceso");

        waitpid(pid1, NULL, 0);

        return 1;
    }

    if (pid2 == 0) {

        pthread_t hilos[2];

        Datos datos[2];

        printf("\n========== PROCESO HIJO 2 ==========\n");
        printf("Buscando numero en 10 millones de datos.\n");

        for (int i = 0; i < 2; i++) {

            datos[i].inicio = i * (TOTAL / 2);

            datos[i].fin = (i + 1) * (TOTAL / 2);

            datos[i].id = i + 1;

            if (pthread_create(&hilos[i], NULL,
                               buscarNumero, &datos[i]) != 0) {

                printf("Error al crear hilo %d.\n", i + 1);
                exit(1);
            }
        }

        for (int i = 0; i < 2; i++) {

            pthread_join(hilos[i], NULL);
        }

        printf("\nBusqueda terminada.\n");

        sleep(22);

        printf("Proceso hijo 2 terminado.\n");

        exit(0);
    }

    printf("\n========== PROCESO PADRE ==========\n");

    printf("PID del padre: %d\n", getpid());

    printf("Esperando que terminen los dos procesos hijos...\n");

    waitpid(pid1, NULL, 0);

    waitpid(pid2, NULL, 0);

    printf("\n====================================\n");
    printf("TODOS LOS PROCESOS TERMINARON.\n");
    printf("====================================\n");

    return 0;
}
