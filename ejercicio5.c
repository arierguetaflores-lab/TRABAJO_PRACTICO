#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    printf("Proceso 1\n");
    fflush(stdout);

    pid = fork();

    if (pid < 0) {
        perror("Error al crear proceso");
        return 1;
    }

    if (pid == 0) {
        execlp("ls", "ls", "-l", NULL);
        perror("Error al ejecutar ls");
        exit(1);
    }

    wait(NULL);

    pid = fork();

    if (pid < 0) {
        perror("Error al crear proceso");
        return 1;
    }

    if (pid == 0) {
        execlp("touch", "touch", "texto.txt", NULL);
        perror("Error al ejecutar touch");
        exit(1);
    }

    wait(NULL);

    pid = fork();

    if (pid < 0) {
        perror("Error al crear proceso");
        return 1;
    }

    if (pid == 0) {
        execlp("sh", "sh", "-c", "cat *.c", NULL);
        perror("Error al ejecutar cat");
        exit(1);
    }

    wait(NULL);

    printf("\nTodos los procesos terminaron.\n");

    return 0;
}
