#include <stdio.h>      
#include <stdlib.h>     
#include <time.h>       
#include <pthread.h>    
#include <semaphore.h>  

#define TAM 5           
#define CANTIDAD 5      

int buffer[TAM];        
int entrada = 0;        
int salida = 0;         

sem_t espacios;         
sem_t datos;            
pthread_mutex_t mutex_buffer;  

void *producir(void *arg)       
{
    int id = *(int *)arg;      
    int i;                     
    int numero;                

    for (i = 0; i < CANTIDAD; i++) 
    {
        sem_wait(&espacios);        
        pthread_mutex_lock(&mutex_buffer);  

        numero = rand() % 100 + 1;   
        buffer[entrada] = numero;   
        entrada = (entrada + 1) % TAM;  

        printf("Productor %d inserto %d\n", id, numero);  

        pthread_mutex_unlock(&mutex_buffer);  
        sem_post(&datos);          
    }

    return NULL;                    
}

void *consumir(void *arg)            
{
    int id = *(int *)arg;           
    int i;                         
    int numero;                   

    for (i = 0; i < CANTIDAD; i++)  
    {
        sem_wait(&datos);           
        pthread_mutex_lock(&mutex_buffer);  

        numero = buffer[salida];    
        salida = (salida + 1) % TAM;  

        printf("Consumidor %d extrajo %d\n", id, numero);  

        pthread_mutex_unlock(&mutex_buffer);  
        sem_post(&espacios);       
    }

    return NULL;                  
}

int main(void)                      
{
    pthread_t productores[2];       
    pthread_t consumidores[2];     
    int id[2] = {1, 2};             
    int i;                         

    srand(time(NULL));              

    sem_init(&espacios, 0, TAM);   
    sem_init(&datos, 0, 0);         
    pthread_mutex_init(&mutex_buffer, NULL);  

    for (i = 0; i < 2; i++)       
    {
        pthread_create(&productores[i], NULL, producir, &id[i]);

        pthread_create(&consumidores[i], NULL, consumir, &id[i]);
    }

    for (i = 0; i < 2; i++)         
    {
        pthread_join(productores[i], NULL);  
        pthread_join(consumidores[i], NULL); 
    }

    sem_destroy(&espacios);         
    sem_destroy(&datos);            
    pthread_mutex_destroy(&mutex_buffer);  

    return 0;                     
}