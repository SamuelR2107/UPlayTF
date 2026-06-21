#pragma once

#include <string>

using namespace std;

class Album
{
private:
	string codigo;
	string titulo;
	string artista;
	string genero;
	int anio;

public:
	Album()
		: anio(0)
	{
	}

	Album(
		const string& codigoValor,
		const string& tituloValor,
		const string& artistaValor,
		const string& generoValor,
		int anioValor)
		: codigo(codigoValor),
		titulo(tituloValor),
		artista(artistaValor),
		genero(generoValor),
		anio(anioValor)
	{
	}

	const string& getCodigo() const { return codigo; }
	const string& getTitulo() const { return titulo; }
	const string& getArtista() const { return artista; }
	const string& getGenero() const { return genero; }
	int getAnio() const { return anio; }

	void setCodigo(const string& valor) { codigo = valor; }
	void setTitulo(const string& valor) { titulo = valor; }
	void setArtista(const string& valor) { artista = valor; }
	void setGenero(const string& valor) { genero = valor; }
	void setAnio(int valor) { anio = valor; }
};
