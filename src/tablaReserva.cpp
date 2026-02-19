#include "../include/tablaReserva.h"

// Se debe implementar mediante una tabla de dispersión abierta (hash)

struct repNodoTabla {
    int isbn;
    TColaDePrioridadReservas cola_reservas;
    repNodoTabla *sig;
};

struct rep_tablaTablaReserva {
    repNodoTabla **Tabla;
    int capacidad;
    int N;
    int cantidad;
};


TTablaReserva crearTTablaReserva(int max, int N){
    TTablaReserva nueva = new rep_tablaTablaReserva;
    nueva->capacidad = max;
    nueva->cantidad = 0;
    nueva->N = N;

    nueva->Tabla = new repNodoTabla*[max];

    for (int i = 0; i < nueva->capacidad; i++){
        nueva->Tabla[i] = NULL;
    }

    return nueva;
}

static int funcionHash(int isbn, int capacidad){
    return (isbn % capacidad);
}


void insertarTTablaReserva(TTablaReserva &tabla, int isbn, TReserva reserva){
    int pos = funcionHash(isbn, tabla->capacidad);
    repNodoTabla* nodo = tabla->Tabla[pos];

    while (nodo != NULL && nodo->isbn != isbn){
        nodo = nodo->sig;
    }

    if (nodo != NULL){
        insertarTColaDePrioridadReservas(nodo->cola_reservas, reserva);
    } else {
        TColaDePrioridadReservas nuevaCola = crearTColaDePrioridadReservas(tabla->N);
        insertarTColaDePrioridadReservas(nuevaCola, reserva);

        repNodoTabla* nuevoNodo = new repNodoTabla;
        nuevoNodo->isbn = isbn;
        nuevoNodo->cola_reservas = nuevaCola;

        nuevoNodo->sig = tabla->Tabla[pos];
        tabla->Tabla[pos] = nuevoNodo;
        tabla->cantidad++;
    }
}


bool perteneceTTablaReserva(TTablaReserva tabla, int ciSocio, int isbnLibro) {
    int pos = funcionHash(isbnLibro, tabla->capacidad);
    repNodoTabla* nodo = tabla->Tabla[pos];

    while(nodo != NULL && nodo->isbn != isbnLibro){
        nodo = nodo->sig;
    }

    if (nodo == NULL) return false;
    else return estaTColaDePrioridadReservas(nodo->cola_reservas, ciSocio, isbnLibro);
}


TColaDePrioridadReservas obtenerReservaTTablaReserva(TTablaReserva tabla, int isbn){
    int pos = funcionHash(isbn, tabla->capacidad);
    repNodoTabla* nodo = tabla->Tabla[pos];

    while (nodo != NULL && nodo->isbn != isbn){
        nodo = nodo->sig;
    }
    return nodo->cola_reservas;
}

TReserva obtenerSigReservaTTablaReserva(TTablaReserva tabla, int isbn){
    int pos = funcionHash(isbn, tabla->capacidad);
    repNodoTabla* nodo = tabla->Tabla[pos];

    while (nodo != NULL && nodo->isbn != isbn){
        nodo = nodo->sig;
    }

    return prioritarioTColaDePrioridadReservas(nodo->cola_reservas);
}

void liberarTTablaReserva(TTablaReserva &tabla){
    if (tabla != NULL) {
        for (int i = 0; i < tabla->capacidad; i++){
            repNodoTabla* nodo = tabla->Tabla[i];

            while(nodo != NULL){
                repNodoTabla* eliminar = nodo;
                nodo = nodo->sig;
                liberarTColaDePrioridadReservas(eliminar->cola_reservas);
                delete eliminar;
            }
        }
        delete [] tabla->Tabla;

        delete tabla;
        tabla = NULL;
    }

}
