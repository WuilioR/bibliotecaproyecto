#include "../include/colaDePrioridadReservas.h"

// La cola de prioridad debe implementarse con un HEAP.

// NOTA IMPORTANTE: Para evitar diferencias con las salidas esperadas de los tests:
// * El filtrado ascendente debe parar cuando se encuentra un elemento igual o más prioritario que el elemento filtrado.
// * El filtrado descendente debe parar cuando los hijos del elemento filtrado sean igual o menos prioritarios que el.
// * Si se dan empates de prioridad entre los hijos durante el filtrado descendente y corresponde continuar filtrando,
// se debe seguir el filtrado hacia la rama izquierda.

struct rep_colaDePrioridadReservas {
    TReserva* heap;
    nat capacidad;
    nat cantidad;
    bool esMinHeap;
};

TColaDePrioridadReservas crearTColaDePrioridadReservas(nat N) {
    TColaDePrioridadReservas nuevo = new rep_colaDePrioridadReservas;
    nuevo->capacidad = N;
    nuevo->cantidad = 0;
    nuevo->esMinHeap = true;
    nuevo->heap = new TReserva[N + 1];

    for (nat i = 0; i <= N; i++){
        nuevo->heap[i] = NULL;
    }
    return nuevo;
}

//auxiliares

static bool esPrioritario(TColaDePrioridadReservas cp, TReserva res1, TReserva res2){
    if (res1 == NULL || res2 == NULL) {
        fprintf(stderr, "ERROR: esPrioritario recibió NULL\n");
        return false;
    }
    
    TSocio s1 = socioTReserva(res1);
    TSocio s2 = socioTReserva(res2);
    
    if (s1 == NULL || s2 == NULL) {
        fprintf(stderr, "ERROR: Socio NULL en reserva\n");
        return false;
    }
    
    nat rango1 = rangoTSocio(s1);
    nat rango2 = rangoTSocio(s2);

    if (cp->esMinHeap) {
        return rango1 < rango2;
    } else {
        return rango1 > rango2;
    }
}

static void intercambiar(TColaDePrioridadReservas cp, nat i, nat j){
    TReserva temp = cp->heap[i];
    cp->heap[i] = cp->heap[j];
    cp->heap[j] = temp;
}


static void filtradoAscendente(TColaDePrioridadReservas cp, nat k){
    while (k > 1 && esPrioritario(cp, cp->heap[k], cp->heap[k / 2])) {
        intercambiar(cp, k, k / 2);
        k = k / 2;
    }
}


static void filtradoDescendente(TColaDePrioridadReservas cp, nat k){
    bool seguir = (2 * k <= cp->cantidad);

    while (seguir) {
        nat hijo_izq = 2 * k;
        nat hijo_prioritario = hijo_izq;
        if (hijo_izq + 1 <= cp->cantidad) {

            if (esPrioritario(cp, cp->heap[hijo_izq + 1], cp->heap[hijo_izq])) {
                hijo_prioritario = hijo_izq + 1;
            }
        }

        if (esPrioritario(cp, cp->heap[hijo_prioritario], cp->heap[k])) {
            intercambiar(cp, k, hijo_prioritario);
            k = hijo_prioritario;
            seguir = (2 * k <= cp->cantidad);
        } else {
            seguir = false;
        }
    }
}

//fin funciones auxiliares

void invertirPrioridadTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    cp->esMinHeap = !cp->esMinHeap;

    for (nat i = cp->cantidad / 2; i > 0; i--) {
        filtradoDescendente(cp, i);
    }
}


void liberarTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    if (cp != NULL){
        for (nat i = 1; i <= cp->cantidad; i++){
            liberarTReserva(cp->heap[i]);
        }

        delete [] cp->heap;
        delete cp;
        cp = NULL;
    }
}

void insertarTColaDePrioridadReservas(TColaDePrioridadReservas &cp, TReserva reserva) {
    cp->cantidad++;
    cp->heap[cp->cantidad] = reserva;
    filtradoAscendente(cp, cp->cantidad);
}

bool estaVaciaTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    return (cp->cantidad == 0);
}

TReserva prioritarioTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    return cp->heap[1];
}

void eliminarPrioritarioTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    if (!estaVaciaTColaDePrioridadReservas(cp)) {
        TReserva prioritarioAEliminar = cp->heap[1];

        cp->heap[1] = cp->heap[cp->cantidad];

        cp->heap[cp->cantidad] = NULL;
        cp->cantidad--;
        if (cp->cantidad > 0) {
            filtradoDescendente(cp, 1);
        }
        liberarTReserva(prioritarioAEliminar);
    }
}

bool estaTColaDePrioridadReservas(TColaDePrioridadReservas cp, int ciSocio, int isbnLibro) {
    bool encontrado = false;
    nat i = 1;
    
    while (i <= cp->cantidad && !encontrado) {
        TReserva res = cp->heap[i];
        
        TSocio socioDeReserva = socioTReserva(res);
        TLibro libroDeReserva = libroTReserva(res);
        
        if (ciTSocio(socioDeReserva) == ciSocio && isbnTLibro(libroDeReserva) == isbnLibro) {
            encontrado = true;
        }
        i++;
    }
    return encontrado;
}

nat prioridadTColaDePrioridadReservas(TColaDePrioridadReservas cp, int ciSocio, int isbnLibro) {
    nat i = 1;
    bool encontrado = false;
    nat rango = 0; 

    while (i <= cp->cantidad && !encontrado) {
        TReserva res = cp->heap[i];
        
        TSocio socioDeReserva = socioTReserva(res);
        TLibro libroDeReserva = libroTReserva(res);

        if (ciTSocio(socioDeReserva) == ciSocio && isbnTLibro(libroDeReserva) == isbnLibro) {
            encontrado = true;
            rango = rangoTSocio(socioDeReserva);
        }
        i++;
    }
    
    return rango;
}


TColaDePrioridadReservas copiarTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    TColaDePrioridadReservas copia = new rep_colaDePrioridadReservas;

    copia->capacidad = cp->capacidad;
    copia->cantidad = cp->cantidad;
    copia->esMinHeap = cp->esMinHeap;

    copia->heap = new TReserva[copia->capacidad + 1];

    copia->heap[0] = NULL;

    for (nat i = 1; i <= copia->cantidad; i++) {
        copia->heap[i] = copiarTReserva(cp->heap[i]);
    }

    for (nat i = copia->cantidad + 1; i <= copia->capacidad; i++) {
        copia->heap[i] = NULL;
    }

    return copia;
}

void imprimirTColaDePrioridad(TColaDePrioridadReservas cp) {
    TColaDePrioridadReservas copia = copiarTColaDePrioridadReservas(cp);

    while (!estaVaciaTColaDePrioridadReservas(copia)) {
        TReserva prioritario = prioritarioTColaDePrioridadReservas(copia);
        imprimirTReserva(prioritario);
        eliminarPrioritarioTColaDePrioridadReservas(copia);
    }

    liberarTColaDePrioridadReservas(copia);
}

