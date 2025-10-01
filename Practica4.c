#include <stdio.h>
#include <stdlib.h>

int* CreadorArreglosMalloc(size_t tam)
{
    int* p = (int*) malloc(tam * sizeof(int));
    if (p == NULL) {
        printf("Error asignando memoria\n");
        return NULL;
    }
    return p;
}

int* CreadorArreglosCalloc(size_t tam)
{
    int* p = (int*) calloc(tam, sizeof(int));
    if (p == NULL) {
        printf("Error asignando memoria\n");
        return NULL;
    }
    return p;
}


void Destruir(int* p)
{
    if (p != NULL) {
        free(p);
        printf("Memoria liberada correctamente.\n");
    }
}


void ImprimirArreglo(int* arr, size_t tam)
{
    if (arr == NULL) {
        printf("Arreglo vacío.\n");
        return;
    }

    printf("Contenido del arreglo (%zu elementos):\n", tam);
    for (size_t i = 0; i < tam; i++) {
        printf("%zu) %d\n", i + 1, arr[i]);
    }
}
int* RedimensionarArreglo(int* arr, size_t tam_actual, size_t* tam_nuevo)
{
    printf("¿Nuevo tamaño del arreglo? ");
    scanf("%zu", tam_nuevo);

    int* temp = (int*) realloc(arr, (*tam_nuevo) * sizeof(int));
    if (temp == NULL) {
        printf("Error al redimensionar memoria\n");
        free(arr);
        return NULL;
    }
    arr = temp;


    if (*tam_nuevo > tam_actual) {
        for (size_t i = tam_actual; i < *tam_nuevo; i++) {
            printf("Ingresa el nuevo elemento %zu: ", i + 1);
            scanf("%d", &arr[i]);
        }
    }

    return arr;
}

int main()
{
    size_t tam;

    printf("¿De qué tamaño quieres tu primer arreglo?\n");
    scanf("%zu", &tam);

    int* arr = CreadorArreglosMalloc(tam);
    if (arr == NULL) return 1;

    ImprimirArreglo(arr, tam);

    printf("¿De qué tamaño quieres el segundo arreglo?\n");
    scanf("%zu", &tam);

    int* arr2 = CreadorArreglosCalloc(tam);
    if (arr2 == NULL) {
        Destruir(arr);
        return 1;
    }

    printf("Ingresa %zu elementos:\n", tam);
    for (size_t i = 0; i < tam; i++) {
        printf("Ingresa el elemento número %zu: ", i + 1);
        scanf("%d", &arr2[i]);
    }

    ImprimirArreglo(arr2, tam);


    arr2 = RedimensionarArreglo(arr2, tam, &tam);
    if (arr2 == NULL) {
        Destruir(arr);
        return 1;
    }


    ImprimirArreglo(arr2, tam);


    Destruir(arr);
    Destruir(arr2);

    return 0;
}
