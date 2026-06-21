#pragma once

#include <string>

#include "../Entidades/Cancion.h"
#include "../Entidades/PerfilUsuario.h"
#include "../Estructuras/ListaSimple.h"

class GestorMusical
{
private:
	PerfilUsuario usuarioActivo;
	ListaSimple<Cancion> canciones;
	ListaSimple<Cancion> favoritos;
	Cancion cancionActual;
	bool hayCancionActual;

	void agregarCancionDemo(
		const std::string& codigo,
		const std::string& titulo,
		const std::string& artista,
		const std::string& album,
		const std::string& genero,
		int duracionSegundos,
		int anio,
		int reproducciones);
	void actualizarFavoritosInternos();
	Cancion* buscarCancionPorCodigoInterno(const std::string& codigo);
	Cancion* buscarCancionPorTituloInterno(const std::string& titulo);
	void establecerCancionActual(Cancion* cancion);
	static bool textosIguales(const std::string& textoA, const std::string& textoB);

public:
	GestorMusical();

	void cargarDatosIniciales();
	PerfilUsuario& obtenerUsuarioActivo();
	ListaSimple<Cancion>& obtenerCanciones();
	ListaSimple<Cancion> buscarCancionesPorTexto(const std::string& texto);
	ListaSimple<Cancion>& obtenerFavoritos();
	bool reproducirCancionPorTitulo(const std::string& titulo);
	bool reproducirCancionPorCodigo(const std::string& codigo);
	bool alternarFavoritoPorTitulo(const std::string& titulo);
	bool alternarFavoritoPorCodigo(const std::string& codigo);
	Cancion obtenerCancionActual() const;
	bool existeCancionActual() const;
};
