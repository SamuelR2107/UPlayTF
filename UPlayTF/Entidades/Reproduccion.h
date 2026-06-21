#pragma once

#include <string>

class Reproduccion
{
private:
	std::string codigoCancion;
	std::string tituloCancion;
	std::string artista;
	std::string duracionTexto;
	int numeroSesion;

public:
	Reproduccion()
		: numeroSesion(0)
	{
	}

	Reproduccion(
		const std::string& codigoCancionValor,
		const std::string& tituloCancionValor,
		const std::string& artistaValor,
		const std::string& duracionTextoValor,
		int numeroSesionValor = 0)
		: codigoCancion(codigoCancionValor),
		tituloCancion(tituloCancionValor),
		artista(artistaValor),
		duracionTexto(duracionTextoValor),
		numeroSesion(numeroSesionValor)
	{
	}

	const std::string& getCodigoCancion() const { return codigoCancion; }
	const std::string& getTituloCancion() const { return tituloCancion; }
	const std::string& getArtista() const { return artista; }
	const std::string& getDuracionTexto() const { return duracionTexto; }
	int getNumeroSesion() const { return numeroSesion; }

	void setCodigoCancion(const std::string& valor) { codigoCancion = valor; }
	void setTituloCancion(const std::string& valor) { tituloCancion = valor; }
	void setArtista(const std::string& valor) { artista = valor; }
	void setDuracionTexto(const std::string& valor) { duracionTexto = valor; }
	void setNumeroSesion(int valor) { numeroSesion = valor; }
};
