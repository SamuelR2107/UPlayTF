#pragma once

#include <string>

class PerfilUsuario
{
private:
	std::string codigoInterno;
	std::string nombreCompleto;
	std::string nombreVisible;

public:
	PerfilUsuario()
		: codigoInterno("USR001"),
		nombreCompleto("Samuel Rodriguez"),
		nombreVisible("Samuel Rodriguez")
	{
	}

	PerfilUsuario(
		const std::string& codigoInternoValor,
		const std::string& nombreCompletoValor,
		const std::string& nombreVisibleValor)
		: codigoInterno(codigoInternoValor),
		nombreCompleto(nombreCompletoValor),
		nombreVisible(nombreVisibleValor)
	{
	}

	const std::string& getCodigoInterno() const { return codigoInterno; }
	const std::string& getNombreCompleto() const { return nombreCompleto; }
	const std::string& getNombreVisible() const { return nombreVisible; }

	void setCodigoInterno(const std::string& valor) { codigoInterno = valor; }
	void setNombreCompleto(const std::string& valor) { nombreCompleto = valor; }
	void setNombreVisible(const std::string& valor) { nombreVisible = valor; }
};
