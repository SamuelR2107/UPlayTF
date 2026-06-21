#pragma once

#include <string>

using namespace std;

class PerfilUsuario
{
private:
	string codigoInterno;
	string nombreCompleto;
	string nombreVisible;

public:
	PerfilUsuario()
		: codigoInterno("USR001"),
		nombreCompleto("Samuel Rodriguez"),
		nombreVisible("Samuel Rodriguez")
	{
	}

	PerfilUsuario(
		const string& codigoInternoValor,
		const string& nombreCompletoValor,
		const string& nombreVisibleValor)
		: codigoInterno(codigoInternoValor),
		nombreCompleto(nombreCompletoValor),
		nombreVisible(nombreVisibleValor)
	{
	}

	const string& getCodigoInterno() const { return codigoInterno; }
	const string& getNombreCompleto() const { return nombreCompleto; }
	const string& getNombreVisible() const { return nombreVisible; }

	void setCodigoInterno(const string& valor) { codigoInterno = valor; }
	void setNombreCompleto(const string& valor) { nombreCompleto = valor; }
	void setNombreVisible(const string& valor) { nombreVisible = valor; }
};
