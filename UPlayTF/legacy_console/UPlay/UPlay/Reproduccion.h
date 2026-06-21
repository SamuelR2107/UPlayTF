#pragma once
#include <iostream>
#include <string>
#include <sstream>

using namespace std;
class Reproduccion
{
public:
	Reproduccion(string codigoCancion, string tituloCancion, string artista, int duracionEscuchada, string fecha);
	~Reproduccion();	
    Reproduccion();


    string getCodigoCancion();
    string getTituloCancion();
    string getArtista();
    int getDuracionEscuchada();
    string getFecha();

    void setDuracionEscuchada(int duracionEscuchada);
    void setFecha(string fecha);

    void mostrarDatos();
    void mostrarResumen();

    bool esIgualPorCodigo(string codigoCancion);

    string convertirARegistro();
    void cargarDesdeRegistro(string registro);


private:
	string codigoCancion;
	string tituloCancion;
	string artista;
	int duracionEscuchada;
	string fecha;


};

Reproduccion::Reproduccion()
{
    codigoCancion = "";
    tituloCancion = "";
    artista = "";
    duracionEscuchada = 0;
    fecha = "";
}

Reproduccion::Reproduccion(string codigoCancion, string tituloCancion, string artista, int duracionEscuchada, string fecha)
{
    this->codigoCancion = codigoCancion;
    this->tituloCancion = tituloCancion;
    this->artista = artista;
    this->duracionEscuchada = duracionEscuchada;
    this->fecha = fecha;
}

Reproduccion::~Reproduccion()
{
}

string Reproduccion::getCodigoCancion()
{
    return codigoCancion;
}

string Reproduccion::getTituloCancion()
{
    return tituloCancion;
}

string Reproduccion::getArtista()
{
    return artista;
}

int Reproduccion::getDuracionEscuchada()
{
    return duracionEscuchada;
}

string Reproduccion::getFecha()
{
    return fecha;
}

void Reproduccion::setDuracionEscuchada(int duracionEscuchada)
{
    this->duracionEscuchada = duracionEscuchada;
}

void Reproduccion::setFecha(string fecha)
{
    this->fecha = fecha;
}

void Reproduccion::mostrarDatos()
{
    cout << "Codigo de cancion: " << codigoCancion << endl;
    cout << "Titulo: " << tituloCancion << endl;
    cout << "Artista: " << artista << endl;
    cout << "Duracion escuchada: " << duracionEscuchada << " segundos" << endl;
    cout << "Fecha: " << fecha << endl;
}

void Reproduccion::mostrarResumen()
{
    cout << codigoCancion << " | "
        << tituloCancion << " | "
        << artista << " | "
        << duracionEscuchada << " segundos | "
        << fecha << endl;
}

bool Reproduccion::esIgualPorCodigo(string codigoCancion)
{
    return this->codigoCancion == codigoCancion;
}

string Reproduccion::convertirARegistro()
{
    return codigoCancion + "|" +
        tituloCancion + "|" +
        artista + "|" +
        to_string(duracionEscuchada) + "|" +
        fecha;
}

void Reproduccion::cargarDesdeRegistro(string registro)
{
    stringstream ss(registro);
    string duracionTexto;

    getline(ss, codigoCancion, '|');
    getline(ss, tituloCancion, '|');
    getline(ss, artista, '|');
    getline(ss, duracionTexto, '|');
    getline(ss, fecha, '|');

    duracionEscuchada = stoi(duracionTexto);
}