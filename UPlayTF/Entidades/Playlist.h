#pragma once

#include <string>

class Playlist
{
private:
	std::string codigo;
	std::string nombre;
	std::string descripcion;
	int cantidadCanciones;

public:
	Playlist()
		: cantidadCanciones(0)
	{
	}

	Playlist(
		const std::string& codigoValor,
		const std::string& nombreValor,
		const std::string& descripcionValor,
		int cantidadCancionesValor = 0)
		: codigo(codigoValor),
		nombre(nombreValor),
		descripcion(descripcionValor),
		cantidadCanciones(cantidadCancionesValor)
	{
	}

	const std::string& getCodigo() const { return codigo; }
	const std::string& getNombre() const { return nombre; }
	const std::string& getDescripcion() const { return descripcion; }
	int getCantidadCanciones() const { return cantidadCanciones; }

	void setCodigo(const std::string& valor) { codigo = valor; }
	void setNombre(const std::string& valor) { nombre = valor; }
	void setDescripcion(const std::string& valor) { descripcion = valor; }
	void setCantidadCanciones(int valor) { cantidadCanciones = valor; }
};
