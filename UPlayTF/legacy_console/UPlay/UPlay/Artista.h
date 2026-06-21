#pragma once
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Artista
{
public:
	Artista(string codigo, string nombre, string pais, int oyentes, string generoPrincipal);
	Artista();

	~Artista();



	string getCodigo();
	string getNombre();
	string getPais();
	int getOyentes();
	string getGeneroPrincipal();

	void setOyentes(int oyentes);
	void setPais(string pais);
	void setNombre(string nombre);
	void setGeneroPrincipal(string generoPrincipal);


	void mostrarDatos();
	void mostrarResumen();

	bool esIgualPorCodigo(string codigo);
	bool coincideConNombre(string nombre);
	bool coincideConPais(string pais);
	bool coincideConGenero(string genero);


	string convertirARegistro();
	void cargarDesdeRegistro(string registro);

private:

	string nombre;
	string codigo;
	string pais;
	int oyentes;
	string generoPrincipal;









};

Artista::Artista(string codigo, string nombre, string pais, int oyentes, string generoPrincipal)
{

	this->codigo = codigo;
	this->nombre = nombre;
	this->pais = pais;
	this->oyentes = oyentes;
	this->generoPrincipal = generoPrincipal;


}

Artista::~Artista()
{
}

Artista::Artista()
{

	codigo = "";
	nombre = "";
	pais = "";
	oyentes = 0;
	generoPrincipal = "";
}

string Artista::getCodigo()
{
	return this->codigo;

}

string Artista::getNombre()
{
	return this->nombre;
}
string Artista::getPais()
{
	return this->pais;
}
string Artista::getGeneroPrincipal()
{
	return this->generoPrincipal;
}


int Artista::getOyentes()
{
	return this->oyentes;

}


void Artista::setNombre(string nombre)
{
	this->nombre = nombre;
}

void Artista::setGeneroPrincipal(string generoPrincipal)
{

	this->generoPrincipal = generoPrincipal;

}

void Artista::setPais(string pais)
{
	this->pais = pais;


}

void Artista::setOyentes(int oyentes)
{

	this->oyentes = oyentes;

}


void Artista::mostrarDatos()
{

	cout << "Codigo: " << codigo << endl;
	cout << "Nombre: " << nombre << endl;
	cout << "Pais: " << pais << endl;
	cout << "Genero Principal: " << generoPrincipal << endl;
	cout << "Oyentes: " << oyentes << endl;

}


void Artista::mostrarResumen() {


	cout << codigo << "|" << nombre << "|" << pais << "|" << generoPrincipal << "|" << oyentes << endl;


}


bool Artista::esIgualPorCodigo(string codigo)
{

	if (codigo == this->codigo) {

		return true;

	}

	else
		return false;
}

bool Artista::coincideConNombre(string nombre)
{

	if (nombre == this->nombre) {

		return true;

	}
	else
		return false;
}

bool Artista::coincideConPais(string pais)
{

	if (pais == this->pais) {

		return true;


	}
	else
		return false;
}

bool Artista::coincideConGenero(string genero)
{


	if (genero == this->generoPrincipal) {

		return true;


	}
	else
		return false;
}

string Artista::convertirARegistro()
{


	return codigo + "|" + nombre + "|" + pais + "|" + generoPrincipal + "|" + to_string(oyentes);
}

void Artista::cargarDesdeRegistro(string registro)
{

	stringstream ss(registro);
	string oyentesMensuales;

	getline(ss, codigo, '|');
	getline(ss, nombre, '|');
	getline(ss, pais, '|');
	getline(ss, generoPrincipal, '|');
	getline(ss, oyentesMensuales, '|');


	oyentes = stoi(oyentesMensuales);


}

