#pragma once

#include <string>

#include "../Entidades/Cancion.h"
#include "../Entidades/PerfilUsuario.h"
#include "../Entidades/Playlist.h"
#include "../Entidades/Reproduccion.h"
#include "../Estructuras/ArbolBinario.h"
#include "../Estructuras/AVL.h"
#include "../Estructuras/Cola.h"
#include "../Estructuras/HashTable.h"
#include "../Estructuras/ListaDoble.h"
#include "../Estructuras/ListaSimple.h"
#include "../Estructuras/Grafo.h"
#include "../Estructuras/Heap.h"
#include "../Estructuras/Pila.h"
#include "../Estructuras/Ordenamientos.h"

using namespace std;

struct RecomendacionCancion
{
	Cancion cancion;
	string motivo;
	int puntaje;

	RecomendacionCancion()
		: puntaje(0)
	{
	}

	RecomendacionCancion(const Cancion& cancionValor, const string& motivoValor, int puntajeValor = 0)
		: cancion(cancionValor), motivo(motivoValor), puntaje(puntajeValor)
	{
	}
};

class GestorMusical
{
private:
	PerfilUsuario usuarioActivo;
	ListaSimple<Cancion> canciones;
	ListaSimple<Cancion> favoritos;
	ListaSimple<Playlist> playlists;
	Pila<Reproduccion> historial;
	Cola<Cancion> colaReproduccion;
	HashTable<Cancion> indiceBusquedaRapida;
	ArbolBinario<Cancion> arbolPorReproducciones;
	AVL<Cancion> avlPorTitulo;
	AVL<Cancion> avlPorArtista;
	Heap<Cancion> rankingReproducciones;
	Grafo<Cancion> grafoRecomendaciones;
	Cancion cancionActual;
	bool hayCancionActual;
	bool indiceHashListo;
	bool avlListos;
	bool arbolReproduccionesListo;
	bool arbolReproduccionesDesactualizado;
	bool rankingListo;
	bool rankingDesactualizado;
	bool grafoListo;
	bool recomendacionesDesactualizadas;
	bool guardadoAutomaticoHabilitado;

	void agregarCancionDemo(
		const string& codigo,
		const string& titulo,
		const string& artista,
		const string& album,
		const string& genero,
		int duracionSegundos,
		int anio,
		int reproducciones,
		bool esFavorita = false);
	void agregarPlaylistDemo(const string& nombre, const string& descripcion);
	void actualizarFavoritosInternos();
	void sincronizarPlaylistsConCanciones();
	void indexarCancionEnHash(const Cancion& cancion);
	void agregarRelacionCanciones(const string& codigoOrigen, const string& codigoDestino, const string& motivo);
	void agregarRecomendacionUnica(ListaSimple<RecomendacionCancion>& lista, const Cancion& cancion, const string& motivo, int puntaje = 0);
	void agregarCodigoUnico(ListaSimple<string>& codigos, const string& codigo);
	bool contieneCodigo(const ListaSimple<string>& codigos, const string& codigo) const;
	int calcularPuntajeMotivo(const string& motivo, const Cancion& cancion) const;
	void acumularRelacionadasDesdeBase(
		ListaSimple<RecomendacionCancion>& acumulado,
		ListaSimple<string>& excluidos,
		const string& codigoBase,
		const string& motivoBase,
		int bonoBase);
	ListaSimple<RecomendacionCancion> ordenarYLimitarRecomendaciones(
		const ListaSimple<RecomendacionCancion>& recomendaciones,
		int limite,
		bool priorizarPocoReproducidas,
		const ListaSimple<string>* codigosRecientes = nullptr,
		bool evitarFavoritas = false);
	Cancion* buscarCancionPorCodigoInterno(const string& codigo);
	Cancion* buscarCancionPorTituloInterno(const string& titulo);
	Playlist* buscarPlaylistPorCodigoInterno(const string& codigo);
	Playlist* buscarPlaylistPorNombreInterno(const string& nombre);
	void establecerCancionActual(Cancion* cancion);
	void registrarReproduccion(const Cancion& cancion);
	void asegurarRankingActualizado();
	void asegurarGrafoActualizado();
	void asegurarArbolesActualizados();
	void asegurarCarpetaData();
	string obtenerRutaData(const string& nombreArchivo) const;
	string obtenerRutaCancionesBase() const;
	string obtenerRutaPlaylistsUsuario() const;
	bool cargarCancionesDesdeArchivo();
	void guardarCancionesBaseEnArchivo();
	void guardarEstadoCanciones();
	void cargarEstadoCanciones();
	void guardarPlaylists();
	bool cargarPlaylists();
	void guardarHistorial();
	void cargarHistorial();
	static bool textosIguales(const string& textoA, const string& textoB);

public:
	GestorMusical();

	void cargarDatosIniciales();
	void cargarDatosDesdeArchivos();
	void guardarDatosEnArchivos();
	void cargarPlaylistsIniciales();
	PerfilUsuario& obtenerUsuarioActivo();
	ListaSimple<Cancion>& obtenerCanciones();
	ListaSimple<Cancion> buscarCancionesPorTexto(const string& texto);
	void construirIndiceBusquedaRapida();
	void reconstruirIndiceBusquedaRapida();
	ListaSimple<Cancion> buscarCancionesHash(const string& texto);
	void construirIndicesArboles();
	void reconstruirIndicesArboles();
	ListaSimple<Cancion> obtenerCancionesOrdenadasPorReproduccionesArbol();
	ListaSimple<Cancion> obtenerCancionesOrdenadasPorTituloAVL();
	ListaSimple<Cancion> obtenerCancionesOrdenadasPorArtistaAVL();
	ListaSimple<Cancion> buscarCancionesPorTituloAVL(const string& titulo);
	ListaSimple<Cancion> buscarCancionesPorArtistaAVL(const string& artista);
	ListaSimple<Cancion> obtenerCancionesPlaylistOrdenadas(const string& codigoPlaylist, const string& criterio);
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
	void construirGrafoRecomendaciones();
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesParaTi(int limite);
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesPorCancion(const string& codigoCancion);
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesPorFavoritos(int limite);
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesPorHistorial(int limite);
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesGenerales(int limite);
	ListaSimple<RecomendacionCancion> obtenerRecomendacionesDescubrimiento(int limite);
	bool recomendacionesNecesitanActualizacion() const;
	void marcarRecomendacionesActualizadas();
	bool crearPlaylist(const string& nombre, const string& descripcion);
	Playlist* buscarPlaylistPorCodigo(const string& codigo);
	Playlist* buscarPlaylistPorNombre(const string& nombre);
	bool eliminarPlaylist(const string& codigoPlaylist);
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
	bool esFavoritaPorCodigo(const string& codigo) const;
	bool marcarFavoritoPorCodigo(const string& codigo, bool favorito);
	Cancion obtenerCancionPorCodigo(const string& codigo) const;
	bool alternarFavoritoPorTitulo(const string& titulo);
	bool alternarFavoritoPorCodigo(const string& codigo);
	Cancion obtenerCancionActual() const;
	bool existeCancionActual() const;
};
