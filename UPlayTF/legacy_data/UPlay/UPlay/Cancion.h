#pragma once
#include <iostream>
#include <string>
#include <sstream>

using namespace std;
class Cancion
{
public:
	Cancion(string codigo, string titulo, string album, string genero, string artista, int reproducciones, int duracion, string rutaArchivo);
	~Cancion();
	Cancion();


	void mostrarDatos();
	void mostrarResumen();
	void aumentarReproduccion();
	string obtenerDuracionS();


	bool esIgualPorCodigo(string codigo);
	bool coincideConTitulo(string titulo);
	bool coincideConArtista(string artista);
	bool coincideConGenero(string genero);

	string convertirARegistro();
	void cargarDesdeRegistro(string registro);


	string getCodigo();
	string getTitulo();
	string getArtista();
	string getGenero();
	string getRuta();
	string getAlbum();
	int getReproducciones();
	int getDuracion();

	void setReproducciones(int reproducciones);
	void setDuracion(int duracion);
	void setAlbum(string album);
	void setRuta(string rutaArchivo);
	void setGenero(string genero);
	void setArtista(string artista);
	void setTitulo(string titulo);


private:


	string codigo;
	string titulo;
	string album;
	string genero;
	string artista;
	int reproducciones;
	int duracion;
	string rutaArchivo;



};

Cancion::Cancion(string codigo, string titulo, string album, string genero, string artista, int reproducciones, int duracion, string rutaArchivo)
{

	this->codigo = codigo;
	this->titulo = titulo;
	this->album = album;
	this->genero = genero;
	this->artista = artista;
	this->reproducciones = reproducciones;
	this->duracion = duracion;
	this->rutaArchivo = rutaArchivo;


}

Cancion::Cancion()
{

	codigo = "";
	titulo = "";
	artista = "";
	album = "";
	genero = "";
	duracion = 0;
	rutaArchivo = "";
	reproducciones = 0;
}



Cancion::~Cancion()
{
}




string Cancion::getCodigo()
{
	return this->codigo;

}

string Cancion::getArtista()
{
	return this->artista;
}
string Cancion::getTitulo()
{
	return this->titulo;
}
string Cancion::getGenero()
{
	return this->genero;
}
string Cancion::getRuta()
{
	return this->rutaArchivo;
}
string Cancion::getAlbum()
{
	return this->album;
}
int Cancion::getReproducciones()
{
	return this->reproducciones;
}
int Cancion::getDuracion()
{
	return this->duracion;

}

void Cancion::setReproducciones(int reproducciones)
{
	this->reproducciones = reproducciones;
}

void Cancion::setDuracion(int duracion)
{
	this->duracion = duracion;


}

void Cancion::setAlbum(string album)
{

	this->album = album;

}

void Cancion::setRuta(string rutaArchivo)
{

	this->rutaArchivo = rutaArchivo;

}

void Cancion::setGenero(string genero)
{
	this->genero = genero;

}

void Cancion::setArtista(string artista)
{

	this->artista = artista;


}

void Cancion::setTitulo(string titulo)
{

	this->titulo = titulo;

}


void Cancion::mostrarDatos()
{
	cout << "Codigo: " << codigo << endl;
	cout << "Titulo: " << titulo << endl;
	cout << "Artista: " << artista << endl;
	cout << "Album: " << album << endl;
	cout << "Genero: " << genero << endl;
	cout << "Duracion: " << duracion << endl;
	cout << "Reproducciones: " << reproducciones << endl;


}

void Cancion::mostrarResumen()
{
	cout << codigo << "|" << titulo << "|" << artista << "|" << obtenerDuracionS() << endl;



}

void Cancion::aumentarReproduccion()
{

	reproducciones++;


}

string Cancion::obtenerDuracionS()
{
	int minutos;
	int segundos;
	string tiempo = "";

	minutos = duracion / 60;
	segundos = duracion % 60;



	if (minutos < 10)
		tiempo += "0";

	tiempo += to_string(minutos);
	tiempo += ":";


	if (segundos < 10) {

		tiempo += "0";



	}
	tiempo += to_string(segundos);

	return tiempo;


}

bool Cancion::esIgualPorCodigo(string codigo)
{

	if (codigo == this->codigo) {

		return true;

	}

	else
		return false;
}

bool Cancion::coincideConTitulo(string titulo)
{

	if (titulo == this->titulo) {

		return true;

	}
	else
		return false;
}

bool Cancion::coincideConArtista(string artista)
{

	if (artista == this->artista) {

		return true;


	}
	else
		return false;
}

bool Cancion::coincideConGenero(string genero)
{


	if (genero == this->genero) {

		return true;


	}
	else
		return false;
}

string Cancion::convertirARegistro()
{


	return codigo + "|" + titulo + "|" + artista + "|" + genero + "|" + album + "|" + to_string(duracion) + "|" + to_string(reproducciones) + "|" + rutaArchivo;
}

void Cancion::cargarDesdeRegistro(string registro)
{

	stringstream ss(registro);
	string duracionTexto;
	string reproduccionesTexto;

	getline(ss, codigo, '|');
	getline(ss, titulo, '|');
	getline(ss, artista, '|');
	getline(ss, genero, '|');
	getline(ss, album, '|');
	getline(ss, duracionTexto, '|');
	getline(ss, reproduccionesTexto, '|');
	getline(ss, rutaArchivo, '|');

	duracion = stoi(duracionTexto);
	reproducciones = stoi(reproduccionesTexto);



}

