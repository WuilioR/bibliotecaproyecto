#include "../include/biblioteca.h"
#include <assert.h>

struct rep_biblioteca {
  TAGGeneros arbolGeneros;
  TLDEPrestamos listaPrestamos;
  TColaReservas colaReservas;

  TABBLibros arbolLibros;
  TLSESocios listaSocios;
};

TBiblioteca crearTBiblioteca(){
  TBiblioteca nueva = new rep_biblioteca;

  nueva->arbolGeneros = crearTAGGeneros();
  nueva->listaPrestamos = crearTLDEPrestamosVacia();
  nueva->colaReservas = crearTColaReservas();

  nueva->arbolLibros = crearTABBLibrosVacio();
  nueva->listaSocios = crearTLSESociosVacia();
  return nueva;
}

void agregarLibroTBiblioteca(TBiblioteca biblioteca, TLibro libro){
  insertarLibroTABBLibros(biblioteca->arbolLibros, libro);
}

void agregarSocioTBiblioteca(TBiblioteca biblioteca, TSocio socio){
  insertarTLSESocios(biblioteca->listaSocios, socio);
}

void prestarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo){
  TSocio socio = obtenerSocioTLSESocios(biblioteca->listaSocios, ciSocio);
  TLibro libro = obtenerLibroTABBLibros(biblioteca->arbolLibros, isbnLibro);
  TPrestamo nuevoPrestamo = crearTPrestamo(socio, libro, fechaPrestamo);
  insertarTLDEPrestamos(biblioteca->listaPrestamos, nuevoPrestamo);
}


bool disponibleLibroTBiblioteca(TBiblioteca biblioteca, int isbnLibro){
  TLibro libro = obtenerLibroTABBLibros(biblioteca->arbolLibros, isbnLibro);
  if (libro == NULL){
   return false;
  }

  nat cantPrestamos = cantidadTLDEPrestamos(biblioteca->listaPrestamos);
  for (nat i = 1; i <= cantPrestamos; i++){
    TPrestamo prestamoActual = obtenerNesimoTLDEPrestamos(biblioteca->listaPrestamos, i);
    TLibro libroPrestamo = libroTPrestamo(prestamoActual);

    if(isbnTLibro(libroPrestamo) == isbnLibro){
      if (!fueRetornadoTPrestamo(prestamoActual)){
        return false;
      }
    }
  }
  return true;
}

void reservarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro){
  TSocio socio = obtenerSocioTLSESocios(biblioteca->listaSocios, ciSocio);
  TLibro libro = obtenerLibroTABBLibros(biblioteca->arbolLibros, isbnLibro);
  TReserva reserva = crearTReserva(socio, libro);
  encolarTColaReservas(biblioteca->colaReservas, reserva);
}

void devolverLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo, TFecha fechaDevolucion){
  nat cantPrestamos = cantidadTLDEPrestamos(biblioteca->listaPrestamos);
  for (nat i = 1; i <= cantPrestamos; i++){
    TPrestamo prestamoActual = obtenerNesimoTLDEPrestamos(biblioteca->listaPrestamos, i);
    TSocio socio = socioTPrestamo(prestamoActual);
    TLibro libro = libroTPrestamo(prestamoActual);
    TFecha fecha = fechaRetiroTPrestamo(prestamoActual);

    int ciActual = ciTSocio(socio);
    int isbnActual = isbnTLibro(libro);

    bool fechasIguales = (compararTFechas(fecha, fechaPrestamo) == 0);
    
    if (ciActual == ciSocio && isbnActual == isbnLibro && fechasIguales){
      if (!fueRetornadoTPrestamo(prestamoActual)){
        actualizarFechaDevolucionTPrestamo(prestamoActual, fechaDevolucion);
        return;
      }
    }
  }
}

void imprimirSociosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLSESocios(biblioteca->listaSocios);
}

void imprimirLibrosTBiblioteca(TBiblioteca biblioteca){
  imprimirTABBLibros(biblioteca->arbolLibros);
}

void imprimirReservasTBiblioteca(TBiblioteca biblioteca){
  imprimirTColaReservas(biblioteca->colaReservas);
}

void imprimirPrestamosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLDEPrestamos(biblioteca->listaPrestamos);
}

void agregarGeneroABiblioteca(TBiblioteca biblioteca, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE]) {
  insertarGeneroTAGGeneros(biblioteca->arbolGeneros, idGeneroPadre, idGenero, nombreGenero);
}

TABBLibros obtenerLibrosDeGenero(TBiblioteca biblioteca, int idGenero) {
  TConjuntoGeneros setDeGeneros = obtenerConjuntoGeneros(biblioteca->arbolGeneros, idGenero);
  TABBLibros arbolResultado = crearTABBLibrosVacio();
  nat cantLibros = cantidadTABBLibros(biblioteca->arbolLibros); 

  for (nat i = 1; i <= cantLibros; i++) {
    TLibro libroActual = obtenerNesimoLibroTABBLibros(biblioteca->arbolLibros, i);
    int idGenLibro = idGeneroTLibro(libroActual); 
    if (perteneceTConjuntoGeneros(setDeGeneros, idGenLibro)) {
      TLibro libroCopia = copiarTLibro(libroActual);
      insertarLibroTABBLibros(arbolResultado, libroCopia);
      }
  }
  liberarTConjuntoGeneros(setDeGeneros);

  return arbolResultado;
}

void liberarTBiblioteca(TBiblioteca &biblioteca) {
  if (biblioteca != NULL){
    liberarTLDEPrestamosSoloEstructura(biblioteca->listaPrestamos);
    liberarTColaReservasSoloEstructura(biblioteca->colaReservas);

    liberarTLSESocios(biblioteca->listaSocios);
    liberarTABBLibros(biblioteca->arbolLibros);
    liberarTAGGeneros(biblioteca->arbolGeneros);
    delete biblioteca;
    biblioteca = NULL;
  }
}
