#pragma once

#include <string>

using namespace std;

class Playlist
{
private:
	string codigo;
	string nombre;
	string descripcion;
	int cantidadCanciones;

public:
	Playlist()
		: cantidadCanciones(0)
	{
	}

	Playlist(
		const string& codigoValor,
		const string& nombreValor,
		const string& descripcionValor,
		int cantidadCancionesValor = 0)
		: codigo(codigoValor),
		nombre(nombreValor),
		descripcion(descripcionValor),
		cantidadCanciones(cantidadCancionesValor)
	{
	}

	const string& getCodigo() const { return codigo; }
	const string& getNombre() const { return nombre; }
	const string& getDescripcion() const { return descripcion; }
	int getCantidadCanciones() const { return cantidadCanciones; }

	void setCodigo(const string& valor) { codigo = valor; }
	void setNombre(const string& valor) { nombre = valor; }
	void setDescripcion(const string& valor) { descripcion = valor; }
	void setCantidadCanciones(int valor) { cantidadCanciones = valor; }
};
