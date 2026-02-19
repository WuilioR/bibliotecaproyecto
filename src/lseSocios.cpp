
#include "../include/lseSocios.h"

struct rep_lseSocios {
	TSocio socio;
	rep_lseSocios* sig;
};

TLSESocios crearTLSESociosVacia(){
   return NULL;
}

bool esVaciaTLSESocios(TLSESocios lseSocios){
	if (lseSocios == NULL) return true;
	else {
		return false;
	}
}


void imprimirTLSESocios(TLSESocios lseSocios){
		printf("Lista de Socios:\n");

		TLSESocios aux = lseSocios;
		while (aux != NULL){
			imprimirTSocio(aux->socio);
			aux = aux->sig;
		}
}

void liberarTLSESocios(TLSESocios &lseSocios){
	if (lseSocios == NULL) return;
	else {
		while (lseSocios != NULL){
			TLSESocios temp = lseSocios;
			lseSocios = lseSocios->sig;
			liberarTSocio(temp->socio);
			delete temp;
		}
	}
}

void insertarTLSESocios(TLSESocios &lseSocios, TSocio socio){
	TLSESocios nuevo = new rep_lseSocios;
	nuevo->socio = socio;
	nuevo->sig = NULL;

	if (lseSocios == NULL){
		lseSocios = nuevo;
		return;
	}

	if (compararTFechas(fechaAltaTSocio(socio), fechaAltaTSocio(lseSocios->socio)) < 0){
		nuevo->sig = lseSocios;
		lseSocios = nuevo;
		return;
	}
	
	TLSESocios actual = lseSocios;
	while (actual->sig != NULL && compararTFechas(fechaAltaTSocio(socio), fechaAltaTSocio(actual->sig->socio)) >= 0){
		actual = actual->sig;
	}
	nuevo->sig = actual->sig;
	actual->sig = nuevo;
}

bool existeSocioTLSESocios(TLSESocios lseSocios, int ci){
	if (lseSocios == NULL) return false;
	else {
		TLSESocios aux = lseSocios;
		while (aux != NULL && ciTSocio(aux->socio) != ci) {
			aux = aux->sig;
		}
		if (aux != NULL) return true;
		else return false;
	}
}

TSocio obtenerSocioTLSESocios(TLSESocios lseSocios, int ci){
    TLSESocios aux = lseSocios;
	while (aux != NULL && ciTSocio(aux->socio) != ci) {
		aux = aux->sig;
		}
		if (aux != NULL) return aux->socio;
		else return NULL;
}


TSocio obtenerNesimoTLSESocios(TLSESocios lseSocios, int n){
	if (n == 1) {
		return lseSocios->socio;
	}
	else {
		while (lseSocios != NULL && n > 1) {
			lseSocios = lseSocios->sig;
			n--;
		}
		if (lseSocios != NULL) {
			return lseSocios->socio;
		}
		else return NULL;
	}
}

nat cantidadTLSESocios(TLSESocios lseSocios){
	nat cont = 0;
	if (lseSocios == NULL) return cont;
	else {
		TLSESocios aux = lseSocios;
		while (aux != NULL){
			cont++;
			aux = aux->sig;
		}
		return cont;
	}
}

void removerSocioTLSESocios(TLSESocios &lseSocios, int ci){
	TLSESocios aux = lseSocios;

	if (ciTSocio(lseSocios->socio) == ci){
		lseSocios = lseSocios->sig;
		liberarTSocio(aux->socio);
		delete aux;
		return;
	}
	else {
		while (aux->sig != NULL && ciTSocio(aux->sig->socio) != ci){
			aux = aux->sig;
		}
		if (aux->sig != NULL){
			TLSESocios temp = aux->sig;
			aux->sig = temp->sig;
			liberarTSocio(temp->socio);
			delete temp;
		}
	}
}