#pragma once

#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Reproduccion
{
private:
	string codigoCancion;
	string titulo;
	string artista;
	string album;
	string genero;
	int duracionSegundos;
	string fechaHoraTexto;

public:
	Reproduccion()
		: duracionSegundos(0)
	{
	}

	Reproduccion(
		const string& codigoCancionValor,
		const string& tituloValor,
		const string& artistaValor,
		const string& albumValor,
		const string& generoValor,
		int duracionSegundosValor,
		const string& fechaHoraTextoValor)
		: codigoCancion(codigoCancionValor),
		titulo(tituloValor),
		artista(artistaValor),
		album(albumValor),
		genero(generoValor),
		duracionSegundos(duracionSegundosValor),
		fechaHoraTexto(fechaHoraTextoValor)
	{
	}

	const string& getCodigoCancion() const { return codigoCancion; }
	const string& getTitulo() const { return titulo; }
	const string& getArtista() const { return artista; }
	const string& getAlbum() const { return album; }
	const string& getGenero() const { return genero; }
	int getDuracionSegundos() const { return duracionSegundos; }
	const string& getFechaHoraTexto() const { return fechaHoraTexto; }

	void setCodigoCancion(const string& valor) { codigoCancion = valor; }
	void setTitulo(const string& valor) { titulo = valor; }
	void setArtista(const string& valor) { artista = valor; }
	void setAlbum(const string& valor) { album = valor; }
	void setGenero(const string& valor) { genero = valor; }
	void setDuracionSegundos(int valor) { duracionSegundos = valor; }
	void setFechaHoraTexto(const string& valor) { fechaHoraTexto = valor; }

	string convertirDuracionTexto() const
	{
		const int minutos = duracionSegundos / 60;
		const int segundos = duracionSegundos % 60;

		ostringstream salida;
		salida << setw(2) << setfill('0') << minutos
			<< ":"
			<< setw(2) << setfill('0') << segundos;
		return salida.str();
	}

	string convertirARegistro() const
	{
		ostringstream salida;
		salida
			<< codigoCancion << "|"
			<< titulo << "|"
			<< artista << "|"
			<< album << "|"
			<< genero << "|"
			<< duracionSegundos << "|"
			<< fechaHoraTexto;
		return salida.str();
	}

	void cargarDesdeRegistro(const string& registro)
	{
		stringstream origen(registro);
		string campo;
		vector<string> campos;

		while (getline(origen, campo, '|'))
		{
			campos.push_back(campo);
		}

		if (campos.size() < 7)
		{
			return;
		}

		codigoCancion = campos[0];
		titulo = campos[1];
		artista = campos[2];
		album = campos[3];
		genero = campos[4];
		duracionSegundos = stoi(campos[5]);
		fechaHoraTexto = campos[6];
	}
};
