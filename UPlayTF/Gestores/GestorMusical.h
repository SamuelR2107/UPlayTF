#pragma once

#include <string>

#include "../Entidades/Cancion.h"
#include "../Entidades/PerfilUsuario.h"
#include "../Entidades/Playlist.h"
#include "../Estructuras/ListaDoble.h"
#include "../Estructuras/ListaSimple.h"

using namespace std;

class GestorMusical
{
private:
	PerfilUsuario usuarioActivo;
	ListaSimple<Cancion> canciones;
	ListaSimple<Cancion> favoritos;
	ListaSimple<Playlist> playlists;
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
	void agregarPlaylistDemo(const string& nombre, const string& descripcion);
	void actualizarFavoritosInternos();
	void sincronizarPlaylistsConCanciones();
	Cancion* buscarCancionPorCodigoInterno(const string& codigo);
	Cancion* buscarCancionPorTituloInterno(const string& titulo);
	Playlist* buscarPlaylistPorCodigoInterno(const string& codigo);
	Playlist* buscarPlaylistPorNombreInterno(const string& nombre);
	void establecerCancionActual(Cancion* cancion);
	static bool textosIguales(const string& textoA, const string& textoB);

public:
	GestorMusical();

	void cargarDatosIniciales();
	void cargarPlaylistsIniciales();
	PerfilUsuario& obtenerUsuarioActivo();
	ListaSimple<Cancion>& obtenerCanciones();
	ListaSimple<Cancion> buscarCancionesPorTexto(const string& texto);
	ListaSimple<Cancion>& obtenerFavoritos();
	ListaSimple<Playlist>& obtenerPlaylists();
	bool crearPlaylist(const string& nombre, const string& descripcion);
	Playlist* buscarPlaylistPorCodigo(const string& codigo);
	Playlist* buscarPlaylistPorNombre(const string& nombre);
	bool agregarCancionAPlaylist(const string& codigoPlaylist, const string& codigoCancion);
	bool quitarCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion);
	ListaDoble<Cancion>* obtenerCancionesDePlaylist(const string& codigoPlaylist);
	bool reproducirCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion);
	bool reproducirCancionPorTitulo(const string& titulo);
	bool reproducirCancionPorCodigo(const string& codigo);
	bool alternarFavoritoPorTitulo(const string& titulo);
	bool alternarFavoritoPorCodigo(const string& codigo);
	Cancion obtenerCancionActual() const;
	bool existeCancionActual() const;
};
