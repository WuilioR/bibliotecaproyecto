#include "../include/fecha.h"

struct rep_fecha {
    /************ Parte 2.1 ************/
    /*Escriba el código a continuación */
    nat dia, mes, anio;
    /****** Fin de parte Parte 2.1 *****/
};

TFecha crearTFecha(nat dia, nat mes, nat anio) {

    /************ Parte 3.1 ************/
    /*Escriba el código a continuación */
    TFecha nuevaFecha = new rep_fecha;
    nuevaFecha->dia = dia;
    nuevaFecha->mes = mes;
    nuevaFecha->anio = anio;

    /****** Fin de parte Parte 3.1 *****/
    return nuevaFecha;
}

void liberarTFecha(TFecha &fecha) {
    /************ Parte 3.3 ************/
    /*Escriba el código a continuación */
    delete fecha;
    fecha = NULL;

    /****** Fin de parte Parte 3.3 *****/
}
void imprimirTFecha(TFecha fecha) {
    /************ Parte 3.5 ************/
    /*Escriba el código a continuación */
    printf("%d/%d/%d\n", fecha->dia, fecha->mes, fecha->anio);

    /****** Fin de parte Parte 3.5 *****/
}

TFecha copiarTFecha(TFecha fecha) {
/************ Parte 3.9 ************/
/*Escriba el código a continuación */
    TFecha copia = new rep_fecha;
    copia->dia = fecha->dia;
    copia->mes = fecha->mes;
    copia->anio = fecha->anio;

    return copia;
}
/*Recuerde que las funciones auxiliares
  deben declararse antes de ser utilizadas*/
static int esBisiesto(nat anio){
    if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0)){
        return 1;
      }  else return 0;
 
}

static nat diasMes(nat mes, nat anio){
    if (mes == 1 || mes == 3 || mes == 5 || mes == 7 ||
        mes == 8 || mes == 10 || mes == 12) {
            return 31;
        }
    else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        return 30;
    } else if (mes == 2) {
        if (esBisiesto(anio)){
            return 29;
        } else {
            return 28;
        }
    } else { return 0;
    }
}



void aumentarTFecha(TFecha &fecha, nat dias) {
fecha->dia += dias;
while (fecha->dia > diasMes(fecha->mes, fecha->anio)){
    fecha->dia -= diasMes(fecha->mes, fecha->anio);
    fecha->mes++;
    if (fecha->mes > 12) {
        fecha->mes = 1;
        fecha->anio++;
    }
}
}

/****** Fin de parte Parte 3.9 *****/

int compararTFechas(TFecha fecha1, TFecha fecha2) {
    int res = 0;
    /************ Parte 3.10 ************/
    /*Escriba el código a continuación */
        if (fecha1->anio > fecha2->anio) {
        res = 1;
    } else if (fecha1->anio < fecha2->anio) {
        res = -1;
    } else {
        if (fecha1->mes > fecha2->mes) {
            res = 1;
        } else if (fecha1->mes < fecha2->mes) {
            res = -1;
        } else {
            if (fecha1->dia > fecha2->dia) {
                res = 1;
            } else if (fecha1->dia < fecha2->dia) {
                res = -1;
            }
        }
    }
    /****** Fin de parte Parte 3.10 *****/
    return res;
}
