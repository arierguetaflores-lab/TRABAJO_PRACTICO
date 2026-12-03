#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
sem_t plazas;
void *autoFuncion(void *arg){
    int id=*(int*)arg; sem_wait(&plazas);
    printf("Auto %d estacionado\n",id); sleep(2);
    printf("Auto %d saliendo\n",id); sem_post(&plazas); return NULL;
}
int main(){
    pthread_t autos[8]; int ids[8]; sem_init(&plazas,0,3);
    for(int i=0;i<8;i++){ids[i]=i+1;pthread_create(&autos[i],NULL,autoFuncion,&ids[i]);}
    for(int i=0;i<8;i++) pthread_join(autos[i],NULL);
    sem_destroy(&plazas);
    return 0;
}
