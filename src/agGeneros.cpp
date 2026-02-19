
#include "../include/agGeneros.h"
#include <assert.h>


struct rep_agGeneros {
  int id;
  char nombre[MAX_NOMBRE + 1];
  TAGGeneros pH;
  TAGGeneros sH;
};

TAGGeneros crearTAGGeneros(){
  return NULL;
}

TAGGeneros buscarNodo(TAGGeneros arbol, int idBuscado){
  if (arbol == NULL) return NULL;

  if (arbol->id == idBuscado){
    return arbol;
  } 

  TAGGeneros encontrado = buscarNodo(arbol->pH, idBuscado);

  if (encontrado != NULL) return encontrado;
  else return buscarNodo(arbol->sH, idBuscado);
}

void insertarGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE] ){
TAGGeneros nodo = new rep_agGeneros;
  nodo->id = idGenero;
  strcpy(nodo->nombre, nombreGenero);
  nodo->pH = NULL;
  nodo->sH = NULL;

  if (idGeneroPadre == -1){ 
    arbolGeneros = nodo;
  }else {
    TAGGeneros padre = buscarNodo(arbolGeneros, idGeneroPadre);

    if (padre != NULL) {
      nodo->sH = padre->pH;
      padre->pH = nodo;
    } else {
      delete nodo;
    }
  }
}

void imprimirRecursivo(TAGGeneros nodo, int nivel){
  if (nodo == NULL) return;

  for(int i = 0; i < nivel; i++){
    printf("    ");
  }
  printf("%d - %s\n", nodo->id, nodo->nombre);

  imprimirRecursivo(nodo->pH, nivel + 1);
  imprimirRecursivo(nodo->sH, nivel);
}

void imprimirTAGGeneros(TAGGeneros arbolGeneros){
  printf("Árbol de géneros:\n");
  imprimirRecursivo(arbolGeneros, 0);
}

void liberarTAGGeneros(TAGGeneros &arbolGeneros){
  if (arbolGeneros == NULL) return;

  liberarTAGGeneros(arbolGeneros->pH);
  liberarTAGGeneros(arbolGeneros->sH);
  
  delete arbolGeneros;
  arbolGeneros = NULL;

}

bool existeGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
  if (arbolGeneros == NULL) return false;
  if (arbolGeneros->id == idGenero) return true;

  bool encontrado = existeGeneroTAGGeneros(arbolGeneros->pH, idGenero);
  if(encontrado) return true;
  return existeGeneroTAGGeneros(arbolGeneros->sH, idGenero);
}

char* nombreGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
  TAGGeneros encontrado = buscarNodo(arbolGeneros, idGenero);
  if (encontrado != NULL) return encontrado->nombre;
  else return NULL;
}

nat alturaTAGGeneros(TAGGeneros arbolGeneros){
  if (arbolGeneros == NULL) return 0;
  nat altHijos = 1 + alturaTAGGeneros(arbolGeneros->pH);
  nat altHermanos = alturaTAGGeneros(arbolGeneros->sH);

  return (altHijos > altHermanos ? altHijos : altHermanos);
}

nat cantidadTAGGeneros(TAGGeneros arbolGeneros){
  if (arbolGeneros == NULL) return 0;
  else return 1 + cantidadTAGGeneros(arbolGeneros->pH) + cantidadTAGGeneros(arbolGeneros->sH);
}

TAGGeneros obtenerSubarbolTAGGeneros(TAGGeneros arbolGeneros, int idGenero) {
  if (arbolGeneros == NULL) return NULL;
  if (arbolGeneros->id == idGenero) return arbolGeneros;

  TAGGeneros subar = obtenerSubarbolTAGGeneros(arbolGeneros->pH, idGenero);
  if (subar != NULL) return subar;
  else return obtenerSubarbolTAGGeneros(arbolGeneros->sH, idGenero);
}

void conjuntoGeneRecursivo(TAGGeneros subarbol, TConjuntoGeneros &conjunto){
  if (subarbol == NULL) return;

  insertarTConjuntoGeneros(conjunto, subarbol->id);
  conjuntoGeneRecursivo(subarbol->pH, conjunto);
  conjuntoGeneRecursivo(subarbol->sH, conjunto);
}

TConjuntoGeneros obtenerConjuntoGeneros(TAGGeneros arbolGeneros, int idGenero) {
  int maxId = 0;
  if (arbolGeneros != NULL){
    maxId = obtenerMaxTAGGeneros(arbolGeneros);
  }

  TConjuntoGeneros conjunto = crearTConjuntoGeneros(maxId + 1);
  TAGGeneros subarbol = obtenerSubarbolTAGGeneros(arbolGeneros, idGenero);
  conjuntoGeneRecursivo(subarbol, conjunto);
  return conjunto;
}

int obtenerMaxTAGGeneros(TAGGeneros arbolGeneros) {
  if (arbolGeneros == NULL) return 0;
  int maxHijos = obtenerMaxTAGGeneros(arbolGeneros->pH);
  int maxHermanos = obtenerMaxTAGGeneros(arbolGeneros->sH);

  int maxAux = (maxHijos > maxHermanos ? maxHijos : maxHermanos);

  return (arbolGeneros->id > maxAux ? arbolGeneros->id : maxAux);
}

void removerRecursivo(TAGGeneros &nodo, int idGenero){
    if (nodo == NULL) return;

  if (nodo->pH != NULL && nodo->pH->id == idGenero){
    TAGGeneros aBorrar = nodo->pH;
    nodo->pH = aBorrar->sH;
    aBorrar->sH = NULL;
    liberarTAGGeneros(aBorrar);
  }

  if (nodo->sH != NULL && nodo->sH->id == idGenero){
    TAGGeneros aBorrar = nodo->sH;
    nodo->sH = aBorrar->sH;
    aBorrar->sH = NULL;
    liberarTAGGeneros(aBorrar);
    return;
  }

  removerRecursivo(nodo->pH, idGenero);
  removerRecursivo(nodo->sH, idGenero);
}
void removerGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGenero){
  if (arbolGeneros != NULL && arbolGeneros->id == idGenero){
    liberarTAGGeneros(arbolGeneros);
    return;
  }

  if (arbolGeneros != NULL ){
    removerRecursivo(arbolGeneros, idGenero);
  }
}
