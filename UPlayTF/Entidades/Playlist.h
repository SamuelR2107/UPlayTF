#pragma once

#include <sstream>
#include <string>
#include <vector>

#include "../Estructuras/ListaDoble.h"
#include "Cancion.h"

using namespace std;

class Playlist
{
private:
	string codigo;
	string nombre;
	string descripcion;
	ListaDoble<Cancion> canciones;

public:
	Playlist() = default;

	Playlist(
		const string& codigoValor,
		const string& nombreValor,
		const string& descripcionValor)
		: codigo(codigoValor),
		nombre(nombreValor),
		descripcion(descripcionValor)
	{
	}

	const string& getCodigo() const { return codigo; }
	const string& getNombre() const { return nombre; }
	const string& getDescripcion() const { return descripcion; }
	int getCantidadCanciones() const { return canciones.contar(); }
	int cantidadCanciones() const { return canciones.contar(); }
	ListaDoble<Cancion>& obtenerCanciones() { return canciones; }
	const ListaDoble<Cancion>& obtenerCanciones() const { return canciones; }

	void setCodigo(const string& valor) { codigo = valor; }
	void setNombre(const string& valor) { nombre = valor; }
	void setDescripcion(const string& valor) { descripcion = valor; }

	bool agregarCancion(const Cancion& cancion)
	{
		if (contieneCancion(cancion.getCodigo()))
		{
			return false;
		}

		canciones.agregarFinal(cancion);
		return true;
	}

	bool quitarCancionPorCodigo(const string& codigoCancion)
	{
		return canciones.eliminarSi([&codigoCancion](Cancion& cancion)
			{
				return cancion.getCodigo() == codigoCancion;
			});
	}

	bool contieneCancion(const string& codigoCancion)
	{
		return canciones.contieneSi([&codigoCancion](Cancion& cancion)
			{
				return cancion.getCodigo() == codigoCancion;
			});
	}

	void actualizarCancion(const Cancion& cancionActualizada)
	{
		canciones.paraCada([&cancionActualizada](Cancion& cancion)
			{
				if (cancion.getCodigo() == cancionActualizada.getCodigo())
				{
					cancion = cancionActualizada;
				}
			});
	}

	string convertirARegistro() const
	{
		ostringstream salida;
		salida << codigo << "|" << nombre << "|" << descripcion << "|";

		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			const Cancion* cancion = canciones.obtenerPorPosicion(indice);
			if (cancion == nullptr)
			{
				continue;
			}

			if (indice > 0)
			{
				salida << ",";
			}

			salida << cancion->getCodigo();
		}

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

		if (campos.size() < 3)
		{
			return;
		}

		codigo = campos[0];
		nombre = campos[1];
		descripcion = campos[2];
		canciones.limpiar();
	}
};
