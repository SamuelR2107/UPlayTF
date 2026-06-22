#include "GestorMusical.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

namespace
{
	string normalizarTexto(const string& texto)
	{
		string resultado = texto;
		transform(resultado.begin(), resultado.end(), resultado.begin(),
			[](unsigned char caracter) { return static_cast<char>(tolower(caracter)); });
		return resultado;
	}

	string obtenerMarcaTiempoActual()
	{
		time_t ahora = time(nullptr);
		tm tiempoLocal{};
#ifdef _WIN32
		localtime_s(&tiempoLocal, &ahora);
#else
		tiempoLocal = *localtime(&ahora);
#endif

		ostringstream salida;
		salida << setw(2) << setfill('0') << tiempoLocal.tm_mday
			<< "/"
			<< setw(2) << setfill('0') << (tiempoLocal.tm_mon + 1)
			<< "/"
			<< (tiempoLocal.tm_year + 1900)
			<< " "
			<< setw(2) << setfill('0') << tiempoLocal.tm_hour
			<< ":"
			<< setw(2) << setfill('0') << tiempoLocal.tm_min;
		return salida.str();
	}
}

GestorMusical::GestorMusical()
	: rankingReproducciones([](const Cancion& cancionA, const Cancion& cancionB)
		{
			return cancionA.getReproducciones() > cancionB.getReproducciones();
		}),
	hayCancionActual(false)
{
}

void GestorMusical::agregarCancionDemo(
	const string& codigo,
	const string& titulo,
	const string& artista,
	const string& album,
	const string& genero,
	int duracionSegundos,
	int anio,
	int reproducciones)
{
	canciones.agregarFinal(Cancion(
		codigo,
		titulo,
		artista,
		album,
		genero,
		duracionSegundos,
		anio,
		reproducciones,
		"Assets/logo_uplay.png",
		"",
		false));
}

void GestorMusical::agregarPlaylistDemo(const string& nombre, const string& descripcion)
{
	ostringstream codigo;
	codigo << "PL" << setw(3) << setfill('0') << (playlists.contar() + 1);
	playlists.agregarFinal(Playlist(codigo.str(), nombre, descripcion));
}

void GestorMusical::actualizarFavoritosInternos()
{
	favoritos.limpiar();

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && cancion->getEsFavorita())
		{
			favoritos.agregarFinal(*cancion);
		}
	}
}

void GestorMusical::sincronizarPlaylistsConCanciones()
{
	for (int indicePlaylist = 0; indicePlaylist < playlists.contar(); ++indicePlaylist)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indicePlaylist);
		if (playlist == nullptr)
		{
			continue;
		}

		ListaDoble<Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indiceCancion = 0; indiceCancion < cancionesPlaylist.contar(); ++indiceCancion)
		{
			Cancion* cancionPlaylist = cancionesPlaylist.obtenerPorPosicion(indiceCancion);
			if (cancionPlaylist == nullptr)
			{
				continue;
			}

			Cancion* cancionBase = buscarCancionPorCodigoInterno(cancionPlaylist->getCodigo());
			if (cancionBase != nullptr)
			{
				*cancionPlaylist = *cancionBase;
			}
		}
	}
}

Cancion* GestorMusical::buscarCancionPorCodigoInterno(const string& codigo)
{
	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && textosIguales(cancion->getCodigo(), codigo))
		{
			return cancion;
		}
	}

	return nullptr;
}

Cancion* GestorMusical::buscarCancionPorTituloInterno(const string& titulo)
{
	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && textosIguales(cancion->getTitulo(), titulo))
		{
			return cancion;
		}
	}

	return nullptr;
}

Playlist* GestorMusical::buscarPlaylistPorCodigoInterno(const string& codigo)
{
	for (int indice = 0; indice < playlists.contar(); ++indice)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indice);
		if (playlist != nullptr && textosIguales(playlist->getCodigo(), codigo))
		{
			return playlist;
		}
	}

	return nullptr;
}

Playlist* GestorMusical::buscarPlaylistPorNombreInterno(const string& nombre)
{
	for (int indice = 0; indice < playlists.contar(); ++indice)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indice);
		if (playlist != nullptr && textosIguales(playlist->getNombre(), nombre))
		{
			return playlist;
		}
	}

	return nullptr;
}

void GestorMusical::establecerCancionActual(Cancion* cancion)
{
	if (cancion == nullptr)
	{
		return;
	}

	cancion->aumentarReproduccion();
	cancionActual = *cancion;
	hayCancionActual = true;
	registrarReproduccion(*cancion);
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	reconstruirRanking();
}

void GestorMusical::registrarReproduccion(const Cancion& cancion)
{
	historial.apilar(Reproduccion(
		cancion.getCodigo(),
		cancion.getTitulo(),
		cancion.getArtista(),
		cancion.getAlbum(),
		cancion.getGenero(),
		cancion.getDuracionSegundos(),
		obtenerMarcaTiempoActual()));
}

bool GestorMusical::textosIguales(const string& textoA, const string& textoB)
{
	return normalizarTexto(textoA) == normalizarTexto(textoB);
}

void GestorMusical::cargarDatosIniciales()
{
	canciones.limpiar();
	favoritos.limpiar();
	playlists.limpiar();
	historial.limpiar();
	colaReproduccion.limpiar();
	cancionActual = Cancion();
	hayCancionActual = false;
	usuarioActivo = PerfilUsuario("USR001", "Samuel Rodriguez", "Samuel Rodriguez");

	agregarCancionDemo("C001", "Sayonara", "Alvaro Diaz", "Sayonara", "Urbano", 176, 2024, 18);
	agregarCancionDemo("C002", "Monaco", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 267, 2023, 24);
	agregarCancionDemo("C003", "Blinding Lights", "The Weeknd", "After Hours", "Pop", 200, 2020, 31);
	agregarCancionDemo("C004", "Save Your Tears", "The Weeknd", "After Hours", "Pop", 215, 2020, 22);
	agregarCancionDemo("C005", "As It Was", "Harry Styles", "Harry's House", "Pop", 167, 2022, 15);
	agregarCancionDemo("C006", "Bohemian Rhapsody", "Queen", "A Night at the Opera", "Rock", 354, 1975, 27);
	agregarCancionDemo("C007", "De Musica Ligera", "Soda Stereo", "Cancion Animal", "Rock", 212, 1990, 19);
	agregarCancionDemo("C008", "Tragos Amargos", "Ramon Ayala", "Antologia", "Regional", 223, 2005, 13);
	agregarCancionDemo("C009", "Levitating", "Dua Lipa", "Future Nostalgia", "Pop", 203, 2020, 17);
	agregarCancionDemo("C010", "Shape of You", "Ed Sheeran", "Divide", "Pop", 233, 2017, 29);
	agregarCancionDemo("C011", "Signos", "Soda Stereo", "Signos", "Rock", 305, 1986, 11);
	agregarCancionDemo("C012", "Ojitos Lindos", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 258, 2022, 21);
	agregarCancionDemo("C013", "Viva La Vida", "Coldplay", "Viva La Vida", "Pop", 242, 2008, 16);
	agregarCancionDemo("C014", "Hotel California", "Eagles", "Hotel California", "Rock", 390, 1976, 20);

	actualizarFavoritosInternos();
	cargarPlaylistsIniciales();
	sincronizarPlaylistsConCanciones();
	reconstruirRanking();
}

void GestorMusical::cargarPlaylistsIniciales()
{
	playlists.limpiar();

	agregarPlaylistDemo("Para programar", "Mezcla enfocada para estudiar y programar.");
	agregarPlaylistDemo("Urbano favorito", "Temas urbanos para mantener energia alta.");
	agregarPlaylistDemo("Pop internacional", "Seleccion pop de distintos momentos.");
	agregarPlaylistDemo("Rock y clasicos", "Canciones esenciales para volver a escuchar.");
	agregarPlaylistDemo("Relajado", "Una seleccion suave para bajar el ritmo.");

	agregarCancionAPlaylist("PL001", "C003");
	agregarCancionAPlaylist("PL001", "C004");
	agregarCancionAPlaylist("PL001", "C013");
	agregarCancionAPlaylist("PL002", "C001");
	agregarCancionAPlaylist("PL002", "C002");
	agregarCancionAPlaylist("PL002", "C012");
	agregarCancionAPlaylist("PL003", "C003");
	agregarCancionAPlaylist("PL003", "C005");
	agregarCancionAPlaylist("PL003", "C009");
	agregarCancionAPlaylist("PL003", "C010");
	agregarCancionAPlaylist("PL004", "C006");
	agregarCancionAPlaylist("PL004", "C007");
	agregarCancionAPlaylist("PL004", "C011");
	agregarCancionAPlaylist("PL004", "C014");
	agregarCancionAPlaylist("PL005", "C004");
	agregarCancionAPlaylist("PL005", "C008");
	agregarCancionAPlaylist("PL005", "C013");
}

PerfilUsuario& GestorMusical::obtenerUsuarioActivo()
{
	return usuarioActivo;
}

ListaSimple<Cancion>& GestorMusical::obtenerCanciones()
{
	return canciones;
}

ListaSimple<Cancion> GestorMusical::buscarCancionesPorTexto(const string& texto)
{
	ListaSimple<Cancion> resultados;

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && cancion->coincideConTexto(texto))
		{
			resultados.agregarFinal(*cancion);
		}
	}

	return resultados;
}

ListaSimple<Cancion>& GestorMusical::obtenerFavoritos()
{
	return favoritos;
}

ListaSimple<Playlist>& GestorMusical::obtenerPlaylists()
{
	return playlists;
}

Cola<Cancion>& GestorMusical::obtenerColaReproduccion()
{
	return colaReproduccion;
}

Pila<Reproduccion>& GestorMusical::obtenerHistorial()
{
	return historial;
}

int GestorMusical::contarPlaylists() const
{
	return playlists.contar();
}

int GestorMusical::contarFavoritos() const
{
	return favoritos.contar();
}

int GestorMusical::contarCola() const
{
	return colaReproduccion.contar();
}

int GestorMusical::contarHistorial() const
{
	return historial.contar();
}

ListaSimple<Cancion> GestorMusical::obtenerRankingPorReproducciones()
{
	reconstruirRanking();
	return rankingReproducciones.heapSort();
}

ListaSimple<Cancion> GestorMusical::obtenerTopCanciones(int cantidad)
{
	ListaSimple<Cancion> resultado;
	if (cantidad <= 0)
	{
		return resultado;
	}

	reconstruirRanking();
	Heap<Cancion> copia(rankingReproducciones);
	while (!copia.estaVacio() && resultado.contar() < cantidad)
	{
		resultado.agregarFinal(copia.extraerMax());
	}

	return resultado;
}

void GestorMusical::reconstruirRanking()
{
	// El ranking se mantiene con un MaxHeap propio y se reconstruye desde el catalogo actual.
	rankingReproducciones.construirDesdeLista(canciones);
}

bool GestorMusical::crearPlaylist(const string& nombre, const string& descripcion)
{
	if (nombre.empty() || buscarPlaylistPorNombreInterno(nombre) != nullptr)
	{
		return false;
	}

	agregarPlaylistDemo(nombre, descripcion);
	return true;
}

Playlist* GestorMusical::buscarPlaylistPorCodigo(const string& codigo)
{
	return buscarPlaylistPorCodigoInterno(codigo);
}

Playlist* GestorMusical::buscarPlaylistPorNombre(const string& nombre)
{
	return buscarPlaylistPorNombreInterno(nombre);
}

bool GestorMusical::agregarCancionAPlaylist(const string& codigoPlaylist, const string& codigoCancion)
{
	Playlist* playlist = buscarPlaylistPorCodigoInterno(codigoPlaylist);
	Cancion* cancion = buscarCancionPorCodigoInterno(codigoCancion);
	if (playlist == nullptr || cancion == nullptr)
	{
		return false;
	}

	return playlist->agregarCancion(*cancion);
}

bool GestorMusical::quitarCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion)
{
	Playlist* playlist = buscarPlaylistPorCodigoInterno(codigoPlaylist);
	if (playlist == nullptr)
	{
		return false;
	}

	return playlist->quitarCancionPorCodigo(codigoCancion);
}

ListaDoble<Cancion>* GestorMusical::obtenerCancionesDePlaylist(const string& codigoPlaylist)
{
	Playlist* playlist = buscarPlaylistPorCodigoInterno(codigoPlaylist);
	if (playlist == nullptr)
	{
		return nullptr;
	}

	return &playlist->obtenerCanciones();
}

bool GestorMusical::reproducirCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion)
{
	Playlist* playlist = buscarPlaylistPorCodigoInterno(codigoPlaylist);
	if (playlist == nullptr || !playlist->contieneCancion(codigoCancion))
	{
		return false;
	}

	return reproducirCancionPorCodigo(codigoCancion);
}

bool GestorMusical::agregarAColaPorCodigo(const string& codigoCancion)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigoCancion);
	if (cancion == nullptr)
	{
		return false;
	}

	colaReproduccion.encolar(*cancion);
	return true;
}

bool GestorMusical::agregarAColaPorTitulo(const string& titulo)
{
	Cancion* cancion = buscarCancionPorTituloInterno(titulo);
	if (cancion == nullptr)
	{
		return false;
	}

	colaReproduccion.encolar(*cancion);
	return true;
}

bool GestorMusical::reproducirSiguienteEnCola()
{
	Cancion* siguiente = colaReproduccion.frente();
	if (siguiente == nullptr)
	{
		return false;
	}

	const string codigo = siguiente->getCodigo();
	colaReproduccion.desencolar();
	return reproducirCancionPorCodigo(codigo);
}

ListaSimple<Reproduccion> GestorMusical::obtenerUltimasReproducciones(int cantidad)
{
	ListaSimple<Reproduccion> resultado;
	if (cantidad <= 0)
	{
		return resultado;
	}

	for (int indice = 0; indice < historial.contar() && indice < cantidad; ++indice)
	{
		Reproduccion* reproduccion = historial.obtenerPorPosicion(indice);
		if (reproduccion != nullptr)
		{
			resultado.agregarFinal(*reproduccion);
		}
	}

	return resultado;
}

void GestorMusical::limpiarColaReproduccion()
{
	colaReproduccion.limpiar();
}

void GestorMusical::limpiarHistorial()
{
	historial.limpiar();
}

bool GestorMusical::reproducirCancionPorTitulo(const string& titulo)
{
	Cancion* cancion = buscarCancionPorTituloInterno(titulo);
	if (cancion == nullptr)
	{
		return false;
	}

	establecerCancionActual(cancion);
	return true;
}

bool GestorMusical::reproducirCancionPorCodigo(const string& codigo)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigo);
	if (cancion == nullptr)
	{
		return false;
	}

	establecerCancionActual(cancion);
	return true;
}

bool GestorMusical::alternarFavoritoPorTitulo(const string& titulo)
{
	Cancion* cancion = buscarCancionPorTituloInterno(titulo);
	if (cancion == nullptr)
	{
		return false;
	}

	cancion->alternarFavorito();
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	return true;
}

bool GestorMusical::alternarFavoritoPorCodigo(const string& codigo)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigo);
	if (cancion == nullptr)
	{
		return false;
	}

	cancion->alternarFavorito();
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	return true;
}

Cancion GestorMusical::obtenerCancionActual() const
{
	return cancionActual;
}

bool GestorMusical::existeCancionActual() const
{
	return hayCancionActual;
}
