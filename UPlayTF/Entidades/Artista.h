#pragma once

#include <string>

using namespace std;

class Artista
{
private:
	string codigo;
	string nombre;
	string generoPrincipal;
	string pais;
	int cancionesRegistradas;

public:
	Artista()
		: cancionesRegistradas(0)
	{
	}

	Artista(
		const string& codigoValor,
		const string& nombreValor,
		const string& generoPrincipalValor,
		const string& paisValor,
		int cancionesRegistradasValor = 0)
		: codigo(codigoValor),
		nombre(nombreValor),
		generoPrincipal(generoPrincipalValor),
		pais(paisValor),
		cancionesRegistradas(cancionesRegistradasValor)
	{
	}

	const string& getCodigo() const { return codigo; }
	const string& getNombre() const { return nombre; }
	const string& getGeneroPrincipal() const { return generoPrincipal; }
	const string& getPais() const { return pais; }
	int getCancionesRegistradas() const { return cancionesRegistradas; }

	void setCodigo(const string& valor) { codigo = valor; }
	void setNombre(const string& valor) { nombre = valor; }
	void setGeneroPrincipal(const string& valor) { generoPrincipal = valor; }
	void setPais(const string& valor) { pais = valor; }
	void setCancionesRegistradas(int valor) { cancionesRegistradas = valor; }
};
