
#include "../include/abbLibros.h"

struct rep_abbLibros {
    TLibro libro;
    rep_abbLibros *izq;
    rep_abbLibros *der;
};

TABBLibros crearTABBLibrosVacio(){
    return NULL;
}

void insertarLibroTABBLibros(TABBLibros &abbLibros, TLibro libro){
    if (abbLibros == NULL) {
        abbLibros = new rep_abbLibros;
        abbLibros->libro = libro;
        abbLibros->izq = NULL;
        abbLibros->der = NULL;
    } else {
        if (isbnTLibro(libro) < isbnTLibro(abbLibros->libro)) {
            insertarLibroTABBLibros(abbLibros->izq, libro);
        } else {
            insertarLibroTABBLibros(abbLibros->der, libro);
        }
    }
}

void imprimirTABBLibros(TABBLibros abbLibros){
    if (abbLibros != NULL) {
        imprimirTABBLibros(abbLibros->izq);
        imprimirTLibro(abbLibros->libro);
        imprimirTABBLibros(abbLibros->der);
    }
}

void liberarTABBLibros(TABBLibros &abbLibros){
    if (abbLibros != NULL) {
        liberarTABBLibros(abbLibros->izq);
        liberarTABBLibros(abbLibros->der);
        liberarTLibro(abbLibros->libro);
        delete abbLibros;
        abbLibros = NULL;
    }
}

bool existeLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (abbLibros == NULL) {
        return false;
    } else if (isbn == isbnTLibro(abbLibros->libro)) {
        return true;
    } else if (isbn < isbnTLibro(abbLibros->libro)) {
        return existeLibroTABBLibros(abbLibros->izq, isbn);
    } else {
        return existeLibroTABBLibros(abbLibros->der, isbn);
}
}

TLibro obtenerLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (isbnTLibro(abbLibros->libro) == isbn) {
        return abbLibros->libro;
    } else if (isbn < isbnTLibro(abbLibros->libro)) {
        return obtenerLibroTABBLibros(abbLibros->izq, isbn);
    } else {
        return obtenerLibroTABBLibros(abbLibros->der, isbn);
    }
}

nat alturaTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL) {
        return 0;
    } else {
        nat alturaIzq = alturaTABBLibros(abbLibros->izq);
        nat alturaDer = alturaTABBLibros(abbLibros->der);
        return (alturaIzq > alturaDer ? alturaIzq : alturaDer) + 1;
    }
}

TLibro maxISBNLibroTABBLibros(TABBLibros abbLibros){
    TLibro maxLibro = abbLibros->libro;

    
    if (abbLibros->izq != NULL){
        TLibro temp = maxISBNLibroTABBLibros(abbLibros->izq);
        if (isbnTLibro(temp) > isbnTLibro(maxLibro))
        maxLibro = temp;
    }

    if (abbLibros->der != NULL){
        TLibro temp = maxISBNLibroTABBLibros(abbLibros->der);
        if (isbnTLibro(temp) > isbnTLibro(maxLibro))
        maxLibro = temp;
    }

    return maxLibro;   
}

void removerLibroTABBLibros(TABBLibros &abbLibros, int isbn){
    if (abbLibros == NULL) return;

    if (isbn < isbnTLibro(abbLibros->libro)) {
        removerLibroTABBLibros(abbLibros->izq, isbn);
    } else if (isbn > isbnTLibro(abbLibros->libro)) {
        removerLibroTABBLibros(abbLibros->der, isbn);
    } else {

        if (abbLibros->izq == NULL && abbLibros->der == NULL) {

            liberarTLibro(abbLibros->libro);
            delete abbLibros;
            abbLibros = NULL;
        } else if (abbLibros->izq == NULL) {

            TABBLibros temp = abbLibros;
            abbLibros = abbLibros->der;
            liberarTLibro(temp->libro);
            delete temp;
        } else if (abbLibros->der == NULL) {

            TABBLibros temp = abbLibros;
            abbLibros = abbLibros->izq;
            liberarTLibro(temp->libro);
            delete temp;
        } else {
            TABBLibros padre = abbLibros;
            TABBLibros mayor = abbLibros->izq;
            while (mayor->der != NULL) {
                padre = mayor;
                mayor = mayor->der;
            }

            liberarTLibro(abbLibros->libro);
            abbLibros->libro = copiarTLibro(mayor->libro);

            if (padre == abbLibros) {
                padre->izq = mayor->izq;
            } else {
                padre->der = mayor->izq;
            }
            liberarTLibro(mayor->libro);
            delete mayor;
        }
    }
}

int cantidadTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL) return 0;
    return 1 + cantidadTABBLibros(abbLibros->izq) + cantidadTABBLibros(abbLibros->der);
}

void obtenerNesimoLibroTABBLibrosAux(TABBLibros abbLibros, int n, int &k, TLibro &res){
    if (abbLibros == NULL || res != NULL) return;

    obtenerNesimoLibroTABBLibrosAux(abbLibros->izq, n, k, res);

    k++;
    if (k == n) {
        res = abbLibros->libro;
        return;
}

    obtenerNesimoLibroTABBLibrosAux(abbLibros->der, n, k, res);
}

TLibro obtenerNesimoLibroTABBLibros(TABBLibros abbLibros, int n){
    int k = 0;
    TLibro res = NULL;
    obtenerNesimoLibroTABBLibrosAux(abbLibros, n, k, res);
    return res;
}

static void auxFiltrado(TABBLibros abbLibros, int genero, TABBLibros &resultado) {
    if (abbLibros == NULL) {
        return;
    }
    auxFiltrado(abbLibros->izq, genero, resultado);
    if (idGeneroTLibro(abbLibros->libro) == genero) {
        insertarLibroTABBLibros(resultado, copiarTLibro(abbLibros->libro));
    }
    auxFiltrado(abbLibros->der, genero, resultado);
}

TABBLibros filtradoPorGeneroTABBLibros(TABBLibros abbLibros, int genero) {
    TABBLibros res = crearTABBLibrosVacio();
    auxFiltrado(abbLibros, genero, res);
    return res;
}
