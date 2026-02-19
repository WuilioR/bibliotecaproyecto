
#include "../include/reserva.h"

struct rep_reserva {
  TSocio socio;
  TLibro libro;
};

TReserva crearTReserva(TSocio socio, TLibro libro){
  TReserva nuevaReserva = new rep_reserva;
  nuevaReserva->socio = socio;
  nuevaReserva->libro = libro;
  return nuevaReserva;
}

void imprimirTReserva(TReserva reserva){
  printf("Reserva de libro %s por %s %s.\n", tituloTLibro(reserva->libro), nombreTSocio(reserva->socio), apellidoTSocio(reserva->socio));
}

void liberarTReserva(TReserva &reserva){
  if (reserva != NULL){
    liberarTSocio(reserva->socio);
    liberarTLibro(reserva->libro);
    delete reserva;
    reserva = NULL;
  }
}

TSocio socioTReserva(TReserva reserva){
  return reserva->socio;
}

TLibro libroTReserva(TReserva reserva){
  return reserva->libro;
}

TReserva copiarTReserva(TReserva reserva){
  TSocio copiaSocio = copiarTSocio(reserva->socio);
  TLibro copiaLibro = copiarTLibro(reserva->libro);

  TReserva copia = crearTReserva(copiaSocio, copiaLibro);

  return copia;
}

void liberarTReservaSoloEstructura(TReserva &reserva) {
    if (reserva != NULL){
      delete reserva;
      reserva = NULL;
    }
}
