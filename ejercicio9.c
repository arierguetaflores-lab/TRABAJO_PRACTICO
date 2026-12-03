#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIN_SLOT SIZE_MAX

typedef struct {
    size_t indice;
    size_t generacion;
} Clave;

typedef struct {
    size_t generacion;
    size_t siguiente_libre;
    bool ocupado;
} Slot;

typedef struct {
    unsigned char *valores;
    Slot *slots;
    size_t tam_elemento;
    size_t capacidad;
    size_t usados;
    size_t primer_libre;
} SlotMap;

SlotMap init(size_t tam_elemento)
{
    return (SlotMap){
        .tam_elemento = tam_elemento,
        .primer_libre = SIN_SLOT
    };
}

static bool ampliar(SlotMap *mapa)
{
    size_t anterior = mapa->capacidad;

    if (anterior > SIZE_MAX / 2)
        return false;

    size_t nueva = anterior == 0 ? 4 : anterior * 2;

    if (nueva > SIZE_MAX / sizeof(Slot) ||
        nueva > SIZE_MAX / mapa->tam_elemento)
        return false;

    Slot *slots = malloc(nueva * sizeof *slots);
    unsigned char *valores = malloc(nueva * mapa->tam_elemento);

    if (slots == NULL || valores == NULL) {
        free(slots);
        free(valores);
        return false;
    }

    if (anterior > 0) {
        memcpy(slots, mapa->slots, anterior * sizeof *slots);
        memcpy(valores, mapa->valores, anterior * mapa->tam_elemento);
    }

    for (size_t i = anterior; i < nueva; i++) {
        slots[i].generacion = 1;
        slots[i].ocupado = false;
        slots[i].siguiente_libre = i + 1 < nueva ? i + 1 : SIN_SLOT;
    }

    free(mapa->slots);
    free(mapa->valores);
    mapa->slots = slots;
    mapa->valores = valores;
    mapa->capacidad = nueva;
    mapa->primer_libre = anterior;

    return true;
}

bool insert(SlotMap *mapa, const void *valor, Clave *clave)
{
    if (valor == NULL || clave == NULL || mapa->tam_elemento == 0)
        return false;

    if (mapa->primer_libre == SIN_SLOT && !ampliar(mapa))
        return false;

    size_t i = mapa->primer_libre;
    Slot *slot = &mapa->slots[i];
    mapa->primer_libre = slot->siguiente_libre;

    memcpy(mapa->valores + i * mapa->tam_elemento,
           valor, mapa->tam_elemento);

    slot->ocupado = true;
    mapa->usados++;
    *clave = (Clave){i, slot->generacion};

    return true;
}

static bool clave_valida(const SlotMap *mapa, Clave clave)
{
    return clave.indice < mapa->capacidad &&
           mapa->slots[clave.indice].ocupado &&
           mapa->slots[clave.indice].generacion == clave.generacion;
}

bool get(const SlotMap *mapa, Clave clave, void *resultado)
{
    if (resultado == NULL || !clave_valida(mapa, clave))
        return false;

    memcpy(resultado, mapa->valores + clave.indice * mapa->tam_elemento,
           mapa->tam_elemento);

    return true;
}

bool erase(SlotMap *mapa, Clave clave)
{
    if (!clave_valida(mapa, clave))
        return false;

    Slot *slot = &mapa->slots[clave.indice];
    slot->ocupado = false;
    mapa->usados--;

    if (slot->generacion < SIZE_MAX) {
        slot->generacion++;
        slot->siguiente_libre = mapa->primer_libre;
        mapa->primer_libre = clave.indice;
    } else {
        slot->generacion = 0;
    }

    return true;
}

void destroy(SlotMap *mapa)
{
    free(mapa->valores);
    free(mapa->slots);
    *mapa = init(0);
}

void visualizar(const SlotMap *mapa)
{
    printf("\nSlots ocupados: %zu de %zu\n", mapa->usados, mapa->capacidad);
    printf("Indice | Generacion | Estado\n");

    for (size_t i = 0; i < mapa->capacidad; i++) {
        const Slot *slot = &mapa->slots[i];
        const char *estado = "libre";
        const char color = "\033[33m";  / Amarillo */

        if (slot->ocupado) {
            estado = "ocupado";
            color = "\033[32m";        
        } else if (slot->generacion == 0) {
            estado = "retirado";
            color = "\033[31m";          
        }

        printf("%6zu | %10zu | %s%s\033[0m\n",
               i, slot->generacion, color, estado);
    }
}

int main(void)
{
    SlotMap mapa = init(sizeof(int));
    Clave primera, segunda, nueva;
    int a = 27, b = 45, c = 90;
    int resultado;

    if (!insert(&mapa, &a, &primera) || !insert(&mapa, &b, &segunda)) {
        fprintf(stderr, "No se pudieron insertar los numeros.\n");
        destroy(&mapa);
        return EXIT_FAILURE;
    }

    puts("Despues de insertar 27 y 45:");
    visualizar(&mapa);

    erase(&mapa, primera);
    puts("\nDespues de borrar 27:");
    visualizar(&mapa);

    if (!insert(&mapa, &c, &nueva)) {
        fprintf(stderr, "No se pudo insertar 90.\n");
        destroy(&mapa);
        return EXIT_FAILURE;
    }

    puts("\nDespues de insertar 90:");
    visualizar(&mapa);

    if (get(&mapa, nueva, &resultado))
        printf("\nValor de la clave nueva: %d\n", resultado);

    if (!get(&mapa, primera, &resultado))
        puts("La clave anterior ya no es valida.");

    destroy(&mapa);
    return EXIT_SUCCESS;
}