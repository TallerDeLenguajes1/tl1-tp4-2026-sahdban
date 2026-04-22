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
Nodo *completarTarea(Nodo **pendiente, int id);
int idExistente(Nodo *inicio, int id);
Nodo *buscarID(Nodo *inicio, int id);
Nodo *buscarClave(Nodo *inicio, char *clave);
void mostrarNodo(Nodo *n);
void mostrarLista(Nodo *n);

int main(){

    Nodo *ListaPendientes;
    Nodo *ListaCompletas;
    ListaPendientes = NULL;
    ListaCompletas = NULL;
    int opcion = 0;
    int id = 1000;
    while (opcion != 5)
    {
        printf("Que desea realizar: \n1-agregar una tarea\n2-buscar una tarea\n3-ver todas la tareas\n4-Completar una tarea\n5-Salir\n");
        scanf("%d", &opcion);
        if (opcion == 1)
        {
            if (ListaPendientes == NULL)
            {
                insertarNodo(&ListaPendientes, crearNodo(crearTarea(id)));
            } else {
                inseratarFinal(ListaPendientes, crearNodo(crearTarea(id)));
            }      
            id++;
        }
        if (opcion == 2)
        {
            printf("Buscar por: \n1-Id\n2-Clave");
            int eleccion;
            scanf("%d", &eleccion);
            if (eleccion == 1)
            {
                int IDbuscar;
                printf("Ingrese la id a buscar: ");
                scanf("%d", &IDbuscar);
                if (buscarID(ListaCompletas, IDbuscar)){
                        printf("La tarea buscada esta completada: \n");
                        Nodo *encontrado = buscarID(ListaCompletas, IDbuscar);
                        mostrarNodo(encontrado);
                } else if (buscarID(ListaPendientes, IDbuscar)){
                        printf("La tarea buscada esta pendiente: \n");
                        Nodo *encontrado = buscarID(ListaPendientes, IDbuscar);
                        mostrarNodo(encontrado);
                } else {
                    printf("Tarea no encontrada");
                }   
            }
            if (eleccion == 2)
            {
                char clave[50];
                printf("Ingresar la palabra a buscar: ");
                fflush(stdin);
                fgets(clave, 50, stdin);
                if (buscarClave(ListaCompletas, clave)){
                    Nodo *encontrado = buscarClave(ListaCompletas, clave);
                    mostrarNodo(encontrado);
                } else if (buscarClave(ListaPendientes, clave))
                {
                    Nodo *encontrado = buscarClave(ListaPendientes, clave);
                    mostrarNodo(encontrado);
                } else {
                    printf("Tarea no encontrada");
                }
            }   
        }
        
        if (opcion == 4)
        {
            printf("Tareas que puede completar: \n");
            mostrarLista(ListaPendientes);
            printf("Ingresar el id de la tarea: ");
            int IDcompletar;
            scanf("%d", &IDcompletar);
            if (idExistente(ListaPendientes, IDcompletar) == 1)
            {
                if (ListaCompletas == NULL)
                {
                    insertarNodo(&ListaCompletas, completarTarea(&ListaPendientes, IDcompletar));
                } else {
                    inseratarFinal(ListaCompletas, completarTarea(&ListaPendientes, IDcompletar));
                }    
            } else {
                printf("Id no encontrada entre las tareas...\n");
            }
        }
        if (opcion == 3)
        {
            if (ListaPendientes)
            {
                printf("Tareas pendientes a realizar: \n");
                mostrarLista(ListaPendientes);
            } else {
                printf("No hay ninguna tarea pendiente\n");
            }
            if (ListaCompletas)
            {
                printf("Tarea completadas: \n");
                mostrarLista(ListaCompletas);
            } else {
                printf("No hay ninguna tarea completada\n");
            }
        }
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

Nodo *buscarID(Nodo *inicio, int id){
    Nodo *aux = inicio;
    while (aux && aux->T.TareaID != id)
    {
        aux = aux->Siguiente;
    }
    return aux;
}

Nodo *buscarClave(Nodo *inicio, char *clave){
    Nodo *aux = inicio;
    if (aux != NULL){
        if (strstr(aux->T.Descripcion, clave) != NULL)
        {
            return aux;
        } 
        aux = aux->Siguiente;
    }
    return NULL;
}

int idExistente(Nodo *inicio, int id){
    int existe = 0;
    if (buscarID(inicio, id)){
        existe = 1;
    }
    return existe;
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

void mostrarNodo(Nodo *n){
        printf("Tarea id: %d\n", n->T.TareaID);
        printf("Tarea descripcion: %s\n", n->T.Descripcion);
        printf("Tarea duracion: %d\n", n->T.Duracion);
}

void mostrarLista(Nodo *n){
    Nodo *aux;
    aux = n;
    while (aux != NULL)
    {
        mostrarNodo(aux);
        aux = aux->Siguiente;
    }
}

Nodo *completarTarea(Nodo **pendiente, int id){
    Nodo *aux;
    aux = (*pendiente);
    Nodo *anterior = NULL;
    while (aux != NULL && aux->T.TareaID != id)
    {
        anterior = aux;
        aux = aux->Siguiente;
    }
     if (aux != NULL)
     {
        if (aux == (*pendiente))
        {
            (*pendiente) = aux->Siguiente;
        } else {
            anterior->Siguiente = aux->Siguiente;
        }
        aux->Siguiente = NULL;
     }
     return aux;
}