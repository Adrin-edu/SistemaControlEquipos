// Menu principal del sistema
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVO "equipos.txt"

typedef struct {
    int codigo;
    char nombre[50];
    char marca[50];
    char responsable[50];
    char estado[30];
    float precio;
} Equipo;

void registrarEquipo();
void mostrarEquipos();
void buscarEquipo();
void modificarEquipo();
void eliminarEquipo();

int main() {
    int opcion;

    do {
        printf("\n===== SISTEMA CONTROL DE EQUIPOS =====\n");
        printf("1. Registrar equipo\n");
        printf("2. Mostrar equipos\n");
        printf("3. Buscar equipo\n");
        printf("4. Modificar equipo\n");
        printf("5. Eliminar equipo\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                registrarEquipo();
                break;
            case 2:
                mostrarEquipos();
                break;
            case 3:
                buscarEquipo();
                break;
            case 4:
                modificarEquipo();
                break;
            case 5:
                eliminarEquipo();
                break;
            case 6:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }

    } while(opcion != 6);

    return 0;
}

void registrarEquipo() {
    FILE *archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL) {
        printf("Error al abrir archivo.\n");
        return;
    }

    Equipo e;

    printf("Codigo: ");
    scanf("%d", &e.codigo);

    printf("Nombre: ");
    scanf(" %[^\n]", e.nombre);

    printf("Marca: ");
    scanf(" %[^\n]", e.marca);

    printf("Responsable: ");
    scanf(" %[^\n]", e.responsable);

    printf("Estado: ");
    scanf(" %[^\n]", e.estado);

    printf("Precio: ");
    scanf("%f", &e.precio);

    fprintf(archivo,
        "%d|%s|%s|%s|%s|%.2f\n",
        e.codigo,
        e.nombre,
        e.marca,
        e.responsable,
        e.estado,
        e.precio);

    fclose(archivo);

    printf("Equipo registrado correctamente.\n");
}

void mostrarEquipos() {
    FILE *archivo = fopen(ARCHIVO, "r");

    if (archivo == NULL) {
        printf("No existen registros.\n");
        return;
    }

    Equipo e;

    printf("\n===== LISTA DE EQUIPOS =====\n");

    while(fscanf(archivo,
          "%d|%49[^|]|%49[^|]|%49[^|]|%29[^|]|%f\n",
          &e.codigo,
          e.nombre,
          e.marca,
          e.responsable,
          e.estado,
          &e.precio) == 6) {

        printf("\nCodigo: %d", e.codigo);
        printf("\nNombre: %s", e.nombre);
        printf("\nMarca: %s", e.marca);
        printf("\nResponsable: %s", e.responsable);
        printf("\nEstado: %s", e.estado);
        printf("\nPrecio: %.2f\n", e.precio);
    }

    fclose(archivo);
}

void buscarEquipo() {
    FILE *archivo = fopen(ARCHIVO, "r");

    if (archivo == NULL) {
        printf("No existen registros.\n");
        return;
    }

    int codigoBuscar;
    int encontrado = 0;

    printf("Ingrese codigo a buscar: ");
    scanf("%d", &codigoBuscar);

    Equipo e;

    while(fscanf(archivo,
          "%d|%49[^|]|%49[^|]|%49[^|]|%29[^|]|%f\n",
          &e.codigo,
          e.nombre,
          e.marca,
          e.responsable,
          e.estado,
          &e.precio) == 6) {

        if(e.codigo == codigoBuscar) {

            printf("\nEquipo encontrado\n");
            printf("Nombre: %s\n", e.nombre);
            printf("Marca: %s\n", e.marca);
            printf("Responsable: %s\n", e.responsable);
            printf("Estado: %s\n", e.estado);
            printf("Precio: %.2f\n", e.precio);

            encontrado = 1;
            break;
        }
    }

    if(!encontrado)
        printf("Equipo no encontrado.\n");

    fclose(archivo);
}

void modificarEquipo() {

    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (archivo == NULL || temp == NULL) {
        printf("Error al abrir archivos.\n");
        return;
    }

    int codigo;
    int encontrado = 0;

    printf("Codigo a modificar: ");
    scanf("%d", &codigo);

    Equipo e;

    while(fscanf(archivo,
          "%d|%49[^|]|%49[^|]|%49[^|]|%29[^|]|%f\n",
          &e.codigo,
          e.nombre,
          e.marca,
          e.responsable,
          e.estado,
          &e.precio) == 6) {

        if(e.codigo == codigo) {

            encontrado = 1;

            printf("Nuevo nombre: ");
            scanf(" %[^\n]", e.nombre);

            printf("Nueva marca: ");
            scanf(" %[^\n]", e.marca);

            printf("Nuevo responsable: ");
            scanf(" %[^\n]", e.responsable);

            printf("Nuevo estado: ");
            scanf(" %[^\n]", e.estado);

            printf("Nuevo precio: ");
            scanf("%f", &e.precio);
        }

        fprintf(temp,
            "%d|%s|%s|%s|%s|%.2f\n",
            e.codigo,
            e.nombre,
            e.marca,
            e.responsable,
            e.estado,
            e.precio);
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename("temp.txt", ARCHIVO);

    if(encontrado)
        printf("Equipo modificado.\n");
    else
        printf("Equipo no encontrado.\n");
}

void eliminarEquipo() {

    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (archivo == NULL || temp == NULL) {
        printf("Error al abrir archivos.\n");
        return;
    }

    int codigo;
    int encontrado = 0;

    printf("Codigo a eliminar: ");
    scanf("%d", &codigo);

    Equipo e;

    while(fscanf(archivo,
          "%d|%49[^|]|%49[^|]|%49[^|]|%29[^|]|%f\n",
          &e.codigo,
          e.nombre,
          e.marca,
          e.responsable,
          e.estado,
          &e.precio) == 6) {

        if(e.codigo == codigo) {
            encontrado = 1;
            continue;
        }

        fprintf(temp,
            "%d|%s|%s|%s|%s|%.2f\n",
            e.codigo,
            e.nombre,
            e.marca,
            e.responsable,
            e.estado,
            e.precio);
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCHIVO);
    rename("temp.txt", ARCHIVO);

    if(encontrado)
        printf("Equipo eliminado.\n");
    else
        printf("Equipo no encontrado.\n");
}