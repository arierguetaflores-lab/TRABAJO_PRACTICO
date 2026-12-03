#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main() {
    int t1[2],t2[2],n[10]; float promedio; pid_t pid;
    printf("Ingrese 10 numeros:\n");
    for(int i=0;i<10;i++) scanf("%d",&n[i]);
    if(pipe(t1)==-1 || pipe(t2)==-1){perror("pipe");return 1;}
    pid=fork();
    if(pid<0){perror("fork");return 1;}
    if(pid==0){
        close(t1[1]); close(t2[0]);
        read(t1[0],n,sizeof(n));
        int suma=0; for(int i=0;i<10;i++) suma+=n[i];
        promedio=suma/10.0;
        write(t2[1],&promedio,sizeof(promedio));
        close(t1[0]); close(t2[1]); exit(0);
    }
    close(t1[0]); close(t2[1]);
    write(t1[1],n,sizeof(n)); close(t1[1]);
    read(t2[0],&promedio,sizeof(promedio));
    printf("Promedio recibido: %.2f\n",promedio);
    close(t2[0]); wait(NULL); 
    return 0;
}
