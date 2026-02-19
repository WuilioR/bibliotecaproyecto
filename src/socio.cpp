#include "../include/socio.h"

struct rep_socio {
    int ci;
    char nombre[MAX_NOMBRE_SOCIO];
    char apellido[MAX_APELLIDO_SOCIO];
    TFecha fechaAlta;
    int generosFavoritos[MAX_GENEROS_FAVORITOS];
    int cantidadGeneros;
    nat rangoDelSocio;
};
 
TSocio crearTSocio(int ci, const char nombre[MAX_NOMBRE_SOCIO], const char apellido[MAX_APELLIDO_SOCIO], nat diaAlta, nat mesAlta, nat anioAlta, nat rango){
    TSocio nuevo = new rep_socio;
    nuevo->ci = ci;
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->apellido, apellido);
    nuevo->fechaAlta = crearTFecha(diaAlta, mesAlta, anioAlta);
    nuevo->cantidadGeneros = 0;
    nuevo->rangoDelSocio = rango;
    return nuevo;
}

void imprimirTSocio(TSocio socio){
    printf("Socio %d: %s %s\n", socio->ci, socio->nombre, socio->apellido);
    printf("Fecha de alta: ");
    imprimirTFecha(socio->fechaAlta);
    printf("Géneros favoritos: ");
    for (int i = 0; i < socio->cantidadGeneros; i++) {
        printf("%d ", socio->generosFavoritos[i]);
    }
    printf("\n");
}

void liberarTSocio(TSocio &socio){
    if (socio !=NULL){ 
    liberarTFecha(socio->fechaAlta);
    delete socio; 
      }
    socio = NULL;
}


int ciTSocio(TSocio socio){
    return socio->ci;
}

nat rangoTSocio(TSocio socio){
    return socio->rangoDelSocio;
}

char* nombreTSocio(TSocio socio){
    return socio->nombre;
}

char* apellidoTSocio(TSocio socio){
    return socio->apellido;
}

TFecha fechaAltaTSocio(TSocio socio){
    return socio->fechaAlta;
}

void agregarGeneroFavoritoTSocio(TSocio &socio, int idGenero){
    if (socio->cantidadGeneros < MAX_GENEROS_FAVORITOS) {
        socio->generosFavoritos[socio->cantidadGeneros] = idGenero;
        socio->cantidadGeneros++;
    }
}

bool tieneGeneroFavoritoTSocio(TSocio socio, int idGenero){
    for (int i = 0; i < socio->cantidadGeneros; i++) {
        if (socio->generosFavoritos[i] == idGenero) {
            return true;
        }
    }
    return false;
}

int cantidadGenerosFavoritosTSocio(TSocio socio){
    return socio->cantidadGeneros;
}

TSocio copiarTSocio(TSocio socio){
   if (socio == NULL) {
    return NULL;
   } else {
    TSocio copia = new rep_socio;
    copia->ci = socio->ci;
    strcpy(copia->nombre, socio->nombre);
    strcpy(copia->apellido, socio->apellido);
    copia->fechaAlta = copiarTFecha(socio->fechaAlta);
    copia->cantidadGeneros = socio->cantidadGeneros;
    copia->rangoDelSocio = socio->rangoDelSocio;
    for (int i = 0; i < socio->cantidadGeneros; i++) {
        copia->generosFavoritos[i] = socio->generosFavoritos[i];
    }
    return copia;
   }
}
