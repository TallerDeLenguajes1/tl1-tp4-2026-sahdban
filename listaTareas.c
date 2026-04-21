#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarea
{
    int TareaID;
    char *Descripcion;
    int Duracion; 
} Tarea;

typedef struct Nodo
{
    Tarea T;
    struct Nodo *Siguiente;
} Nodo;

Tarea crearTarea(int id);
Nodo *crearNodo(Tarea t);
void insertarNodo(Nodo **inicio, Nodo *n);
void inseratarFinal(Nodo *inicio, Nodo *n);

int main(){

    Nodo *ListaPendientes;
    Nodo *ListaCompletas;
    ListaPendientes = NULL;
    ListaCompletas = NULL;
    int opcion = 1;
    int id = 1000;
    insertarNodo(&ListaPendientes, crearNodo(crearTarea(id)));
    printf("Desea agregar otra tarea?\n1-Si\n2-No\n");
    scanf("%d", &opcion);
    while (opcion == 1)
    {
        id++;
        inseratarFinal(ListaPendientes, crearNodo(crearTarea(id)));
        printf("Desea agregar otra tarea?\n1-Si\n2-No\n");
        scanf("%d", &opcion);
    }
    


    return 0;
}

Tarea crearTarea(int id){
    printf("Ingresar la descripcion de la tarea: ");
    fflush(stdin);
    char buffer[50];
    fgets(buffer, 50, stdin);
    Tarea t;
    t.Descripcion = malloc(sizeof(char)*strlen(buffer));
    strcpy(t.Descripcion, buffer);
    printf("\nIngrese la duracion de la tarea: ");
    scanf("%d", &t.Duracion);
    t.TareaID = id;
    return t;
}

Nodo *crearNodo(Tarea t){
    Nodo *n;
    n = (Nodo *)malloc(sizeof(Nodo));
    n->T = t;
    n->Siguiente = NULL;
    return n;
}

void insertarNodo(Nodo **inicio, Nodo *n){
    n->Siguiente = *inicio;
    *inicio = n;
}

void inseratarFinal(Nodo *inicio, Nodo *n){
    Nodo * Aux = inicio;
    while (Aux->Siguiente)
    {
        Aux = Aux->Siguiente;
    }
    Aux->Siguiente = n;
}