#pragma once

#include <string>

#include "../Entidades/Cancion.h"
#include "../Entidades/PerfilUsuario.h"
#include "../Entidades/Playlist.h"
#include "../Entidades/Reproduccion.h"
#include "../Estructuras/Cola.h"
#include "../Estructuras/ListaDoble.h"
#include "../Estructuras/ListaSimple.h"
#include "../Estructuras/Heap.h"
#include "../Estructuras/Pila.h"

using namespace std;

class GestorMusical
{
private:
	PerfilUsuario usuarioActivo;
	ListaSimple<Cancion> canciones;
	ListaSimple<Cancion> favoritos;
	ListaSimple<Playlist> playlists;
	Pila<Reproduccion> historial;
	Cola<Cancion> colaReproduccion;
	Heap<Cancion> rankingReproducciones;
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
	void registrarReproduccion(const Cancion& cancion);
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
	Cola<Cancion>& obtenerColaReproduccion();
	Pila<Reproduccion>& obtenerHistorial();
	int contarPlaylists() const;
	int contarFavoritos() const;
	int contarCola() const;
	int contarHistorial() const;
	ListaSimple<Cancion> obtenerRankingPorReproducciones();
	ListaSimple<Cancion> obtenerTopCanciones(int cantidad);
	void reconstruirRanking();
	bool crearPlaylist(const string& nombre, const string& descripcion);
	Playlist* buscarPlaylistPorCodigo(const string& codigo);
	Playlist* buscarPlaylistPorNombre(const string& nombre);
	bool agregarCancionAPlaylist(const string& codigoPlaylist, const string& codigoCancion);
	bool quitarCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion);
	ListaDoble<Cancion>* obtenerCancionesDePlaylist(const string& codigoPlaylist);
	bool reproducirCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion);
	bool agregarAColaPorCodigo(const string& codigoCancion);
	bool agregarAColaPorTitulo(const string& titulo);
	bool reproducirSiguienteEnCola();
	ListaSimple<Reproduccion> obtenerUltimasReproducciones(int cantidad);
	void limpiarColaReproduccion();
	void limpiarHistorial();
	bool reproducirCancionPorTitulo(const string& titulo);
	bool reproducirCancionPorCodigo(const string& codigo);
	bool alternarFavoritoPorTitulo(const string& titulo);
	bool alternarFavoritoPorCodigo(const string& codigo);
	Cancion obtenerCancionActual() const;
	bool existeCancionActual() const;
};
