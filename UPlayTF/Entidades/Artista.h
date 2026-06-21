#pragma once

#include <string>

class Artista
{
private:
	std::string codigo;
	std::string nombre;
	std::string generoPrincipal;
	std::string pais;
	int cancionesRegistradas;

public:
	Artista()
		: cancionesRegistradas(0)
	{
	}

	Artista(
		const std::string& codigoValor,
		const std::string& nombreValor,
		const std::string& generoPrincipalValor,
		const std::string& paisValor,
		int cancionesRegistradasValor = 0)
		: codigo(codigoValor),
		nombre(nombreValor),
		generoPrincipal(generoPrincipalValor),
		pais(paisValor),
		cancionesRegistradas(cancionesRegistradasValor)
	{
	}

	const std::string& getCodigo() const { return codigo; }
	const std::string& getNombre() const { return nombre; }
	const std::string& getGeneroPrincipal() const { return generoPrincipal; }
	const std::string& getPais() const { return pais; }
	int getCancionesRegistradas() const { return cancionesRegistradas; }

	void setCodigo(const std::string& valor) { codigo = valor; }
	void setNombre(const std::string& valor) { nombre = valor; }
	void setGeneroPrincipal(const std::string& valor) { generoPrincipal = valor; }
	void setPais(const std::string& valor) { pais = valor; }
	void setCancionesRegistradas(int valor) { cancionesRegistradas = valor; }
};
