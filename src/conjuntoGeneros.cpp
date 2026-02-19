#include "../include/conjuntoGeneros.h"

struct rep_conjuntogeneros{
  bool* pertenece;
  int cantMaxima;
  int cantActual;
};

TConjuntoGeneros crearTConjuntoGeneros(int cantMax){
  TConjuntoGeneros nuevo = new rep_conjuntogeneros;
  nuevo->cantMaxima = cantMax;
  nuevo->cantActual = 0;
  nuevo->pertenece = new bool[cantMax];

  for (int i = 0; i < cantMax; i++){
    nuevo->pertenece[i] = false;
  }
  return nuevo;
}

bool esVacioTConjuntoGeneros(TConjuntoGeneros c){
  return c->cantActual == 0;
}

void insertarTConjuntoGeneros(TConjuntoGeneros &c, int id){
  if (id >= 0 && id < c->cantMaxima){
    if (!c->pertenece[id]){
      c->pertenece[id] = true;
      c->cantActual++;
    }
  }
}

void borrarDeTConjuntoGeneros(TConjuntoGeneros &c, int id){
  if (id >= 0 && id < c->cantMaxima){
    if (c->pertenece[id]){
      c->pertenece[id] = false;
      c->cantActual--;
    }
  }
}

bool perteneceTConjuntoGeneros(TConjuntoGeneros c, int id){
  if (id < 0 || id >= c->cantMaxima) return false;
  else return c->pertenece[id];
}

int cardinalTConjuntoGeneros(TConjuntoGeneros c){
  return c->cantActual;
}

int cantMaxTConjuntoGeneros(TConjuntoGeneros c){
  return c->cantMaxima;
}

void imprimirTConjuntoGeneros(TConjuntoGeneros c){
  bool primero = true;
  for (int i = 0; i < c->cantMaxima; i++){
    if (c->pertenece[i]){
      if (primero){
        printf("%d", i);
        primero = false;
      } else {
        printf(" %d", i);
      }
    }
    }
    printf("\n");
  }


void liberarTConjuntoGeneros(TConjuntoGeneros &c){
  if (c != NULL){
    delete [] c->pertenece;
    delete c;
    c = NULL;
  }
}

TConjuntoGeneros unionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  int max = c1->cantMaxima;

  TConjuntoGeneros nuevo = crearTConjuntoGeneros(max);
  for (int i = 0; i < max; i++){
    if (c1->pertenece[i] || c2->pertenece[i]){
      nuevo->pertenece[i] = true;
      nuevo->cantActual++;
    }
 }
  return nuevo;
}

TConjuntoGeneros interseccionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  int max = c1->cantMaxima;
  TConjuntoGeneros nuevo = crearTConjuntoGeneros(max);
  for(int i = 0; i < max; i++){
    if(c1->pertenece[i] && c2->pertenece[i]){
      nuevo->pertenece[i] = true;
      nuevo->cantActual++;
    }
  }
  return nuevo;
}

TConjuntoGeneros diferenciaTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  int max = c1->cantMaxima;
  TConjuntoGeneros nuevo = crearTConjuntoGeneros(max);
  for (int i = 0; i < max; i++){
    if (c1->pertenece[i] && !c2->pertenece[i]){
      nuevo->pertenece[i] = true;
      nuevo->cantActual++;
  }
  }
  return nuevo;
}
