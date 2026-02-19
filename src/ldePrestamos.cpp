#include "../include/ldePrestamos.h"

struct nodoDoble{
    TPrestamo prestamo;
    nodoDoble* sig;
    nodoDoble* ant;
};

struct rep_ldePrestamos {
    nodoDoble* primero;
    nodoDoble* ultimo;
    nat cantidad;
};

TLDEPrestamos crearTLDEPrestamosVacia(){
    TLDEPrestamos nueva = new rep_ldePrestamos;
    nueva->primero = NULL;
    nueva->ultimo = NULL;
    nueva->cantidad = 0;
    return nueva;
}

void insertarTLDEPrestamos(TLDEPrestamos &ldePrestamos, TPrestamo prestamo){
    nodoDoble* nuevoNodo = new nodoDoble;
    nuevoNodo->prestamo = prestamo;
    nuevoNodo->sig = NULL;
    nuevoNodo->ant = NULL;

    if (ldePrestamos->primero == NULL) {
        ldePrestamos->primero = nuevoNodo;
        ldePrestamos->ultimo = nuevoNodo;
        ldePrestamos->cantidad++;
        return;
    }

    nodoDoble* actual = ldePrestamos->primero;
    while (actual != NULL) {
        int compare = compararTFechas(fechaRetiroTPrestamo(prestamo),
                                      fechaRetiroTPrestamo(actual->prestamo));

        if (compare == -1) {
            nuevoNodo->sig = actual;
            nuevoNodo->ant = actual->ant;

            if (actual->ant != NULL)
                actual->ant->sig = nuevoNodo;
            else
                ldePrestamos->primero = nuevoNodo;

            actual->ant = nuevoNodo;
            ldePrestamos->cantidad++;
            return;
        }
        else if (compare == 0) {
            while (actual->sig != NULL &&
                   compararTFechas(fechaRetiroTPrestamo(prestamo),
                                   fechaRetiroTPrestamo(actual->sig->prestamo)) == 0) {
                actual = actual->sig;
            }

            nuevoNodo->sig = actual->sig;
            nuevoNodo->ant = actual;
            if (actual->sig != NULL)
                actual->sig->ant = nuevoNodo;
            else
                ldePrestamos->ultimo = nuevoNodo;

            actual->sig = nuevoNodo;
            ldePrestamos->cantidad++;
            return;
        }

        actual = actual->sig;
    }
    nuevoNodo->ant = ldePrestamos->ultimo;
    ldePrestamos->ultimo->sig = nuevoNodo;
    ldePrestamos->ultimo = nuevoNodo;
    ldePrestamos->cantidad++;
}

void liberarTLDEPrestamos(TLDEPrestamos &ldePrestamos){

    nodoDoble* actual = ldePrestamos->primero;
    while (actual != NULL){
        nodoDoble* borrar = actual;
        actual = actual->sig;
        liberarTPrestamo(borrar->prestamo);
        delete borrar;
    }
    delete ldePrestamos;
    ldePrestamos = NULL;
}

void imprimirTLDEPrestamos(TLDEPrestamos ldePrestamos){
    nodoDoble* aux = ldePrestamos->primero;
    nat cont = ldePrestamos->cantidad;
    printf("LDE Préstamos:\n");
    while (cont > 0 && aux != NULL){
        imprimirTPrestamo(aux->prestamo);
        aux = aux->sig;
        cont--;
    }
}

void imprimirInvertidoTLDEPrestamos(TLDEPrestamos ldePrestamos){
    nodoDoble* aux = ldePrestamos->ultimo;
    nat cont = ldePrestamos->cantidad;
    printf("LDE Préstamos:\n");
    while (cont > 0 && aux != NULL){
        imprimirTPrestamo(aux->prestamo);
        aux = aux->ant;
        cont--;
    }
}


nat cantidadTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->cantidad;
}

TPrestamo obtenerPrimeroTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->primero->prestamo;
}

TPrestamo obtenerUltimoTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->ultimo->prestamo;
}

TPrestamo obtenerNesimoTLDEPrestamos(TLDEPrestamos &ldePrestamos, int n){
    nodoDoble* actual = ldePrestamos->primero;
    while (n > 1 && actual != NULL){
        actual = actual->sig;
        n--;
    }
    if (n >= 1 && actual != NULL)
        return actual->prestamo;
    else return NULL;
}

// criterio = 0 -> prestamos retornados
// criterio = 1 -> prestamos no retornados
TLDEPrestamos filtrarPrestamosTLDEPrestamos(TLDEPrestamos &ldePrestamos, int criterio){
    TLDEPrestamos nuevo = crearTLDEPrestamosVacia();
    nodoDoble* actual = ldePrestamos->primero;
    while (actual != NULL){
        bool incluir = false;

        if (criterio == 0 && fueRetornadoTPrestamo(actual->prestamo)) 
            incluir = true;
        if (criterio == 1 && !fueRetornadoTPrestamo(actual->prestamo)) 
            incluir = true;

        if (incluir) {
            nodoDoble* nuevoNodo = new nodoDoble;
            nuevoNodo->prestamo = copiarTPrestamo(actual->prestamo);
            nuevoNodo->sig = NULL;
            nuevoNodo->ant = nuevo->ultimo;

            if (!nuevo->ultimo)
                nuevo->primero = nuevoNodo;
            else
                nuevo->ultimo->sig = nuevoNodo;

            nuevo->ultimo = nuevoNodo;
            nuevo->cantidad++;
        }

        actual = actual->sig;
    }
    return nuevo;
}

void liberarTLDEPrestamosSoloEstructura(TLDEPrestamos &ldePrestamos){
    if (ldePrestamos != NULL){
    nodoDoble *actual = ldePrestamos->primero;
    while (actual != NULL){ 
        nodoDoble* borrar = actual;
        actual = actual->sig;
        liberarTPrestamoSoloEstructura(borrar->prestamo);

        delete borrar;
    }
    delete ldePrestamos;
    ldePrestamos = NULL;
}
}
