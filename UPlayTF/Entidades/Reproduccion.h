#pragma once

#include <string>

using namespace std;

class Reproduccion
{
private:
	string codigoCancion;
	string tituloCancion;
	string artista;
	string duracionTexto;
	int numeroSesion;

public:
	Reproduccion()
		: numeroSesion(0)
	{
	}

	Reproduccion(
		const string& codigoCancionValor,
		const string& tituloCancionValor,
		const string& artistaValor,
		const string& duracionTextoValor,
		int numeroSesionValor = 0)
		: codigoCancion(codigoCancionValor),
		tituloCancion(tituloCancionValor),
		artista(artistaValor),
		duracionTexto(duracionTextoValor),
		numeroSesion(numeroSesionValor)
	{
	}

	const string& getCodigoCancion() const { return codigoCancion; }
	const string& getTituloCancion() const { return tituloCancion; }
	const string& getArtista() const { return artista; }
	const string& getDuracionTexto() const { return duracionTexto; }
	int getNumeroSesion() const { return numeroSesion; }

	void setCodigoCancion(const string& valor) { codigoCancion = valor; }
	void setTituloCancion(const string& valor) { tituloCancion = valor; }
	void setArtista(const string& valor) { artista = valor; }
	void setDuracionTexto(const string& valor) { duracionTexto = valor; }
	void setNumeroSesion(int valor) { numeroSesion = valor; }
};
