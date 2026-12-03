#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
int main() {
    pid_t pid;
    int estado;
    int tiempo;
    printf("PROCESO PADRE\n");
    printf("PID del padre: %d\n", getpid());
    fflush(stdout);
    for (int i = 1; i <= 3; i++) {
        pid = fork();
        if (pid < 0) {
            perror("Error al crear proceso");
            exit(1);
        }
        if (pid == 0) {
            srand(time(NULL) ^ getpid());
            tiempo = rand() % 3 + 1;
            printf("\nHijo %d iniciado\n", i);
            printf("Mi PID: %d\n", getpid());
            printf("PID de mi padre: %d\n", getppid());
            printf("Dormire %d segundos\n", tiempo);
            fflush(stdout);

            sleep(tiempo);

            printf("Hijo %d finalizado\n", i);
            fflush(stdout);

            exit(10 + i);
        }
    }
    printf("\nPADRE ESPERANDO A LOS HIJOS...\n");
    for (int i = 1; i <= 3; i++) {
        pid = wait(&estado);
        if (pid > 0 && WIFEXITED(estado)) {

            printf("\nOrden de finalizacion: %d\n", i);
            printf("PID del hijo: %d\n", pid);
            printf("Codigo de salida: %d\n",
                   WEXITSTATUS(estado));
        }
    }
    printf("\nTodos los hijos terminaron.\n");
    return 0;
}
