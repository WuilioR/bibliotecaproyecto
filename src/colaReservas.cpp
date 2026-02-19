#include "../include/colaReservas.h"

struct nodoReserva {
  TReserva reserva;
  nodoReserva* sig;
};
struct rep_colaReservas {
  nodoReserva* frente;
  nodoReserva* fondo;
  nat cantidad;
};

TColaReservas crearTColaReservas(){
  TColaReservas nueva = new rep_colaReservas;
  nueva->frente = NULL;
  nueva->fondo = NULL;
  nueva->cantidad = 0;
  return nueva;
}

void encolarTColaReservas(TColaReservas &colaReservas, TReserva reserva){
  nodoReserva* nuevoNodo = new nodoReserva;
  nuevoNodo->reserva = reserva;
  nuevoNodo->sig = NULL;


  if (colaReservas->frente == NULL ){
    colaReservas->frente = nuevoNodo;
    colaReservas->fondo = nuevoNodo;
  } else {
    colaReservas->fondo->sig = nuevoNodo;
    colaReservas->fondo = nuevoNodo;
  }
  colaReservas->cantidad++;
}

void desencolarTColaReservas(TColaReservas &colaReservas) {
  nodoReserva* aBorrar = colaReservas->frente;
  colaReservas->frente = aBorrar->sig;
  colaReservas->cantidad--;

  if (colaReservas->frente == NULL){
    colaReservas->fondo = NULL;
  }
  liberarTReserva(aBorrar->reserva);
  delete aBorrar;
}

TReserva frenteTColaReservas(TColaReservas colaReservas) {
    return colaReservas->frente->reserva;
}

nat cantidadTColaReservas(TColaReservas colaReservas){
    return colaReservas->cantidad;
}

void imprimirTColaReservas(TColaReservas colaReservas){
  printf("Cola de Reservas:\n");
  nodoReserva *actual = colaReservas->frente;
  while(actual != NULL){
    imprimirTReserva(actual->reserva);
    actual = actual->sig;
  }
}

void liberarTColaReservas(TColaReservas &colaReservas){
  if (colaReservas != NULL){
    nodoReserva* actual = colaReservas->frente;
  
    while (actual != NULL){
    nodoReserva* aBorrar = actual;
    actual = actual->sig;
    liberarTReserva(aBorrar->reserva);
    delete aBorrar;
  }

  delete colaReservas;
  colaReservas = NULL;
}
}

TReserva extraerFrenteTColaReservas(TColaReservas &colaReservas) {
  nodoReserva* extraer = colaReservas->frente;
  TReserva reserva = extraer->reserva;
  colaReservas->frente = extraer->sig;
  colaReservas->cantidad--;

  if (colaReservas->frente == NULL){
    colaReservas->fondo = NULL;
  }

  delete extraer;
  return reserva;
}

void liberarTColaReservasSoloEstructura(TColaReservas &colaReservas){
  if (colaReservas != NULL){
    nodoReserva* actual = colaReservas->frente;

    while (actual != NULL){
      nodoReserva* aBorrar = actual;
      actual = actual->sig;
      liberarTReservaSoloEstructura(aBorrar->reserva);
      delete aBorrar;
    }
    delete colaReservas;
    colaReservas = NULL;
  }
}
