#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#define TOTAL 10000000
#define HILOS 4
long long primos=0; pthread_mutex_t mutex; int numeros[TOTAL];
typedef struct { int inicio,fin; } Datos;
int esPrimo(int n){
    if(n<2)return 0;
    for(int i=2;i<=n/i;i++) if(n%i==0)return 0;
    return 1;
}
void *contarPrimos(void *arg){
    Datos *d=(Datos*)arg; long long cantidad=0;
    for(int i=d->inicio;i<d->fin;i++) if(esPrimo(numeros[i])) cantidad++;
    pthread_mutex_lock(&mutex); primos+=cantidad; pthread_mutex_unlock(&mutex);
    return NULL;
}
int main(){
    pthread_t hilos[HILOS]; Datos datos[HILOS]; srand(time(NULL));
    for(int i=0;i<TOTAL;i++) numeros[i]=rand()%1000000;
    pthread_mutex_init(&mutex,NULL);
    for(int i=0;i<HILOS;i++){
        datos[i].inicio=i*(TOTAL/HILOS); datos[i].fin=(i+1)*(TOTAL/HILOS);
        pthread_create(&hilos[i],NULL,contarPrimos,&datos[i]);
    }
    for(int i=0;i<HILOS;i++) pthread_join(hilos[i],NULL);
    printf("Cantidad de primos: %lld\n",primos);
    pthread_mutex_destroy(&mutex); 
    return 0;
}
