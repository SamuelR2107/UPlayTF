#pragma once
#include "iostream"
#include <string>
#include <sstream>

#include "ListaSimple.h"
#include "Cancion.h"

using namespace std;


class Album
{
public:
	Album(string codigo, string titulo, string codigoArtista, string nombreArtista,
		int anioLanzamiento, string generoPrincipal);


	~Album();
	Album();

	string getCodigo();
	string getTitulo();
	string getCodigoArtista();
	string getArtista();
	int getAñoLanzamiento();
	string getGeneroPrincipal();
	int getCantidadCanciones();
	void setTitulo(string titulo);
	void setCodigoArtista(string codigoArtista);
	void setArtista(string artista);
	void setAñoLanzamiento(int añoLanzamiento);
	void setGeneroPrincipal(string generoPrincipal);



	void mostrarDatos();
	void mostrarResumen();
	void mostrarCanciones();

	bool agregarCancion(Cancion cancion);
	bool quitarCancion(string codigoCancion);
	Cancion* buscarCancion(string codigoCancion);

	void actualizarCantidadCanciones();
	int calcularDuracionTotal();

	bool perteneceAArtista(string codigoArtista);
	bool esIgualPorCodigo(string codigo);

	string convertirARegistro();
	void cargarDesdeRegistro(string registro);


private:

	string codigoArtista;
	string nombreArtista;
	string titulo;
	string codigo;
	int cantidadCanciones;
	int añoLanzamiento;
	string generoPrincipal;

	ListaSimple<Cancion> listaCanciones;



};

Album::Album(string codigo, string titulo, string codigoArtista, string nombreArtista,
	int anioLanzamiento, string generoPrincipal)
{
	this->codigo = codigo;
	this->titulo = titulo;
	this->codigoArtista = codigoArtista;
	this->nombreArtista = nombreArtista;
	this->añoLanzamiento = añoLanzamiento;
	this->generoPrincipal = generoPrincipal;
	this->cantidadCanciones = 0;


}

Album::~Album()
{






}

Album::Album()
{

	codigo = "";
	titulo = "";
	codigoArtista = "";
	nombreArtista = "";
	añoLanzamiento = 0;
	generoPrincipal = "";
	cantidadCanciones = 0;
}


string Album::getCodigo()
{
	return codigo;
}

string Album::getTitulo()
{
	return titulo;
}

string Album::getCodigoArtista()
{
	return codigoArtista;
}

string Album::getArtista()
{
	return nombreArtista;
}

int Album::getAñoLanzamiento()
{
	return añoLanzamiento;
}

string Album::getGeneroPrincipal()
{
	return generoPrincipal;
}

int Album::getCantidadCanciones()
{
	return cantidadCanciones;
}

void Album::setTitulo(string titulo)
{
	this->titulo = titulo;
}

void Album::setCodigoArtista(string codigoArtista)
{
	this->codigoArtista = codigoArtista;
}

void Album::setArtista(string nombreArtista)
{
	this->nombreArtista = nombreArtista;
}

void Album::setAñoLanzamiento(int añoLanzamiento)
{
	this->añoLanzamiento = añoLanzamiento;
}

void Album::setGeneroPrincipal(string generoPrincipal)
{
	this->generoPrincipal = generoPrincipal;
}

void Album::mostrarDatos()
{
	cout << "Codigo: " << codigo << endl;
	cout << "Titulo: " << titulo << endl;
	cout << "Codigo del artista: " << codigoArtista << endl;
	cout << "Nombre del artista: " << nombreArtista << endl;
	cout << "Anio de lanzamiento: " << añoLanzamiento << endl;
	cout << "Genero principal: " << generoPrincipal << endl;
	cout << "Cantidad de canciones: " << cantidadCanciones << endl;
	cout << "Duracion total: " << calcularDuracionTotal() << " segundos" << endl;
}

void Album::mostrarResumen()
{
	cout << codigo << " | "
		<< titulo << " | "
		<< nombreArtista << " | "
		<< añoLanzamiento << " | "
		<< generoPrincipal << " | "
		<< cantidadCanciones << " canciones"
		<< endl;
}

void Album::mostrarCanciones()
{
	cout << "Canciones del album: " << titulo << endl;

	if (listaCanciones.estaVacia())
	{
		cout << "Este album no tiene canciones registradas." << endl;
		return;
	}

	listaCanciones.mostrar();
}

bool Album::agregarCancion(Cancion cancion)
{
	if (listaCanciones.existeCodigo(cancion.getCodigo()))
	{
		return false;
	}

	listaCanciones.agregarFinal(cancion);
	actualizarCantidadCanciones();

	return true;
}

bool Album::quitarCancion(string codigoCancion)
{
	bool eliminado = listaCanciones.eliminarPorCodigo(codigoCancion);

	if (eliminado)
	{
		actualizarCantidadCanciones();
	}

	return eliminado;
}

Cancion* Album::buscarCancion(string codigoCancion)
{
	return listaCanciones.buscarPorCodigo(codigoCancion);
}

void Album::actualizarCantidadCanciones()
{
	cantidadCanciones = listaCanciones.contar();
}

int Album::calcularDuracionTotal()
{
	return listaCanciones.calcularDuracionTotal();
}

bool Album::perteneceAArtista(string codigoArtista)
{
	return this->codigoArtista == codigoArtista;
}

bool Album::esIgualPorCodigo(string codigo)
{
	return this->codigo == codigo;
}

string Album::convertirARegistro()
{
	return codigo + "|" +
		titulo + "|" +
		codigoArtista + "|" +
		nombreArtista + "|" +
		to_string(añoLanzamiento) + "|" +
		generoPrincipal + "|" +
		to_string(cantidadCanciones);
}

void Album::cargarDesdeRegistro(string registro)
{
	stringstream ss(registro);
	string añoTexto;
	string cantidadTexto;

	getline(ss, codigo, '|');
	getline(ss, titulo, '|');
	getline(ss, codigoArtista, '|');
	getline(ss, nombreArtista, '|');
	getline(ss, añoTexto, '|');
	getline(ss, generoPrincipal, '|');
	getline(ss, cantidadTexto, '|');

	añoLanzamiento = stoi(añoTexto);
	cantidadCanciones = stoi(cantidadTexto);
}


