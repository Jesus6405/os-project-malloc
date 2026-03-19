#include <unistd.h> // Para sbrk
#include "mm_malloc.h"

// Inicio de la lista enlazada del heap
void *base = NULL;

// Esta función recibe un tamaño size y utiliza sbrk para solicitar al sistema operativo un espacio de size + META_SIZE
// Retorna un apuntador al nuevo bloque o NULL si sbrk falla
block_meta *request_space(size_t size)
{
    void *request = sbrk(size + META_SIZE);

    if (request == (void*)-1)
    {
        return NULL;
    }

    block_meta *new_block = request;

    new_block->size = size;
    new_block->next = NULL;
    new_block->free = 0; 
    new_block->magic = 0x12345678;

    return new_block;
}

void *my_malloc(size_t size) 
{
    if (size <= 0)
    {
        return NULL; 
    }

    block_meta *block = NULL; 
    block_meta *actual_block = base;
    block_meta *last = NULL; 

    // First-Fit
    while (actual_block)
    {
        if (actual_block->free)
        {
            if (actual_block->size >= size)
            {
                block = actual_block; 
                break; 
            }
        }

        last = actual_block; 
        actual_block = actual_block->next;
    }

    if (!block)
    {
        block = request_space(size);

        if (!base)
        {
            base = block; 
        }
        else
        {
            last->next = block; 
        }

        if (!block)
        {
            return NULL; 
        }
    }
    else
    {
        block->free = 0; 
        block->size = size; 
    }

    return block + 1;
}

void my_free(void *ptr) {
    // TODO: Marcar el bloque como libre.
    // TODO: Fusionar bloques adyacentes (Coalescing).
}

void *my_calloc(size_t nmemb, size_t size) {
    // TODO: Usar my_malloc y luego memset a 0.
    return NULL;
}

void *my_realloc(void *ptr, size_t size) {
    // TODO: Redimensionar el bloque o moverlo a uno nuevo.
    return NULL;
}
