#pragma once

#include <string>

class Album
{
private:
	std::string codigo;
	std::string titulo;
	std::string artista;
	std::string genero;
	int anio;

public:
	Album()
		: anio(0)
	{
	}

	Album(
		const std::string& codigoValor,
		const std::string& tituloValor,
		const std::string& artistaValor,
		const std::string& generoValor,
		int anioValor)
		: codigo(codigoValor),
		titulo(tituloValor),
		artista(artistaValor),
		genero(generoValor),
		anio(anioValor)
	{
	}

	const std::string& getCodigo() const { return codigo; }
	const std::string& getTitulo() const { return titulo; }
	const std::string& getArtista() const { return artista; }
	const std::string& getGenero() const { return genero; }
	int getAnio() const { return anio; }

	void setCodigo(const std::string& valor) { codigo = valor; }
	void setTitulo(const std::string& valor) { titulo = valor; }
	void setArtista(const std::string& valor) { artista = valor; }
	void setGenero(const std::string& valor) { genero = valor; }
	void setAnio(int valor) { anio = valor; }
};
