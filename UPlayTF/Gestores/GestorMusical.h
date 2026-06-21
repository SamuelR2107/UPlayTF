#pragma once

#include <string>

#include "../Entidades/Cancion.h"
#include "../Entidades/PerfilUsuario.h"
#include "../Estructuras/ListaSimple.h"

using namespace std;

class GestorMusical
{
private:
	PerfilUsuario usuarioActivo;
	ListaSimple<Cancion> canciones;
	ListaSimple<Cancion> favoritos;
	Cancion cancionActual;
	bool hayCancionActual;

	void agregarCancionDemo(
		const string& codigo,
		const string& titulo,
		const string& artista,
		const string& album,
		const string& genero,
		int duracionSegundos,
		int anio,
		int reproducciones);
	void actualizarFavoritosInternos();
	Cancion* buscarCancionPorCodigoInterno(const string& codigo);
	Cancion* buscarCancionPorTituloInterno(const string& titulo);
	void establecerCancionActual(Cancion* cancion);
	static bool textosIguales(const string& textoA, const string& textoB);

public:
	GestorMusical();

	void cargarDatosIniciales();
	PerfilUsuario& obtenerUsuarioActivo();
	ListaSimple<Cancion>& obtenerCanciones();
	ListaSimple<Cancion> buscarCancionesPorTexto(const string& texto);
	ListaSimple<Cancion>& obtenerFavoritos();
	bool reproducirCancionPorTitulo(const string& titulo);
	bool reproducirCancionPorCodigo(const string& codigo);
	bool alternarFavoritoPorTitulo(const string& titulo);
	bool alternarFavoritoPorCodigo(const string& codigo);
	Cancion obtenerCancionActual() const;
	bool existeCancionActual() const;
};
