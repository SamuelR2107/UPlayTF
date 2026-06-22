#include "GestorMusical.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <direct.h>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>
#include <vector>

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

	bool contieneTextoNormalizado(const ListaSimple<string>& lista, const string& texto)
	{
		const string textoNormalizado = normalizarTexto(texto);
		for (int indice = 0; indice < lista.contar(); ++indice)
		{
			const string* actual = lista.obtenerPorPosicion(indice);
			if (actual != nullptr && normalizarTexto(*actual) == textoNormalizado)
			{
				return true;
			}
		}

		return false;
	}

	void agregarTextoUnico(ListaSimple<string>& lista, const string& texto)
	{
		if (!texto.empty() && !contieneTextoNormalizado(lista, texto))
		{
			lista.agregarFinal(texto);
		}
	}

	void agregarPalabrasUnicas(ListaSimple<string>& lista, const string& texto)
	{
		istringstream entrada(texto);
		string palabra;

		while (entrada >> palabra)
		{
			agregarTextoUnico(lista, palabra);
		}
	}

	ListaSimple<Cancion> invertirListaCanciones(const ListaSimple<Cancion>& lista)
	{
		ListaSimple<Cancion> resultado;
		for (int indice = lista.contar() - 1; indice >= 0; --indice)
		{
			const Cancion* cancion = lista.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				resultado.agregarFinal(*cancion);
			}
		}

		return resultado;
	}

	bool archivoExiste(const string& ruta)
	{
		ifstream archivo(ruta);
		return archivo.good();
	}

	vector<string> dividirTexto(const string& texto, char separador)
	{
		vector<string> partes;
		string parte;
		stringstream origen(texto);

		while (getline(origen, parte, separador))
		{
			partes.push_back(parte);
		}

		return partes;
	}
}

GestorMusical::GestorMusical()
	: indiceBusquedaRapida(211),
	arbolPorReproducciones([](const Cancion& cancionA, const Cancion& cancionB)
		{
			if (cancionA.getReproducciones() != cancionB.getReproducciones())
			{
				return cancionA.getReproducciones() < cancionB.getReproducciones();
			}

			if (cancionA.getTitulo() != cancionB.getTitulo())
			{
				return cancionA.getTitulo() < cancionB.getTitulo();
			}

			return cancionA.getCodigo() < cancionB.getCodigo();
		}),
	avlPorTitulo([](const Cancion& cancion)
		{
			return cancion.getTitulo();
		}, [](const Cancion& cancion)
		{
			return cancion.getCodigo();
		}),
	avlPorArtista([](const Cancion& cancion)
		{
			return cancion.getArtista();
		}, [](const Cancion& cancion)
		{
			return cancion.getCodigo();
		}),
	rankingReproducciones([](const Cancion& cancionA, const Cancion& cancionB)
		{
			return cancionA.getReproducciones() > cancionB.getReproducciones();
		}),
	grafoRecomendaciones([](const Cancion& cancion)
		{
			return cancion.getCodigo();
		}),
	hayCancionActual(false),
	indiceHashListo(false),
	avlListos(false),
	arbolReproduccionesListo(false),
	arbolReproduccionesDesactualizado(false),
	rankingListo(false),
	rankingDesactualizado(false),
	grafoListo(false),
	recomendacionesDesactualizadas(false),
	guardadoAutomaticoHabilitado(false)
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
	int reproducciones,
	bool esFavorita)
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
		esFavorita));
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

void GestorMusical::indexarCancionEnHash(const Cancion& cancion)
{
	ListaSimple<string> claves;

	agregarTextoUnico(claves, cancion.getCodigo());
	agregarTextoUnico(claves, cancion.getTitulo());
	agregarTextoUnico(claves, cancion.getArtista());
	agregarTextoUnico(claves, cancion.getAlbum());
	agregarTextoUnico(claves, cancion.getGenero());

	agregarPalabrasUnicas(claves, cancion.getTitulo());
	agregarPalabrasUnicas(claves, cancion.getArtista());
	agregarPalabrasUnicas(claves, cancion.getAlbum());
	agregarPalabrasUnicas(claves, cancion.getGenero());

	for (int indice = 0; indice < claves.contar(); ++indice)
	{
		string* clave = claves.obtenerPorPosicion(indice);
		if (clave != nullptr)
		{
			indiceBusquedaRapida.insertar(*clave, cancion);
		}
	}
}

void GestorMusical::agregarRelacionCanciones(const string& codigoOrigen, const string& codigoDestino, const string& motivo)
{
	grafoRecomendaciones.agregarArista(codigoOrigen, codigoDestino, motivo);
	grafoRecomendaciones.agregarArista(codigoDestino, codigoOrigen, motivo);
}

void GestorMusical::agregarRecomendacionUnica(ListaSimple<RecomendacionCancion>& lista, const Cancion& cancion, const string& motivo, int puntaje)
{
	for (int indice = 0; indice < lista.contar(); ++indice)
	{
		RecomendacionCancion* recomendacion = lista.obtenerPorPosicion(indice);
		if (recomendacion == nullptr || !textosIguales(recomendacion->cancion.getCodigo(), cancion.getCodigo()))
		{
			continue;
		}

		if (recomendacion->motivo.find(motivo) == string::npos)
		{
			if (!recomendacion->motivo.empty())
			{
				recomendacion->motivo += " | ";
			}

			recomendacion->motivo += motivo;
		}

		recomendacion->puntaje += puntaje;

		return;
	}

	lista.agregarFinal(RecomendacionCancion(cancion, motivo, puntaje));
}

void GestorMusical::agregarCodigoUnico(ListaSimple<string>& codigos, const string& codigo)
{
	if (!codigo.empty() && !contieneCodigo(codigos, codigo))
	{
		codigos.agregarFinal(codigo);
	}
}

bool GestorMusical::contieneCodigo(const ListaSimple<string>& codigos, const string& codigo) const
{
	for (int indice = 0; indice < codigos.contar(); ++indice)
	{
		const string* codigoActual = codigos.obtenerPorPosicion(indice);
		if (codigoActual != nullptr && textosIguales(*codigoActual, codigo))
		{
			return true;
		}
	}

	return false;
}

int GestorMusical::calcularPuntajeMotivo(const string& motivo, const Cancion& cancion) const
{
	int puntaje = 0;
	const string motivoNormalizado = normalizarTexto(motivo);

	if (motivoNormalizado.find("mismo artista") != string::npos)
	{
		puntaje += 5;
	}

	if (motivoNormalizado.find("mismo album") != string::npos)
	{
		puntaje += 4;
	}

	if (motivoNormalizado.find("mismo genero") != string::npos)
	{
		puntaje += 3;
	}

	if (motivoNormalizado.find("misma playlist") != string::npos)
	{
		puntaje += 3;
	}

	if (motivoNormalizado.find("favorito") != string::npos)
	{
		puntaje += 3;
	}

	if (motivoNormalizado.find("historial") != string::npos)
	{
		puntaje += 2;
	}

	if (motivoNormalizado.find("playlist") != string::npos)
	{
		puntaje += 3;
	}

	if (motivoNormalizado.find("descubrimiento") != string::npos)
	{
		puntaje += 1;
	}

	if (motivoNormalizado.find("popular en uplay") != string::npos)
	{
		puntaje += 1;
	}

	if (cancion.getReproducciones() <= 5)
	{
		puntaje += 1;
	}
	else if (cancion.getReproducciones() <= 12)
	{
		puntaje += 1;
	}

	return puntaje;
}

void GestorMusical::acumularRelacionadasDesdeBase(
	ListaSimple<RecomendacionCancion>& acumulado,
	ListaSimple<string>& excluidos,
	const string& codigoBase,
	const string& motivoBase,
	int bonoBase)
{
	if (codigoBase.empty())
	{
		return;
	}

	ListaSimple<RelacionGrafo<Cancion>> relacionadas = grafoRecomendaciones.bfs(codigoBase, 2);
	for (int indice = 0; indice < relacionadas.contar(); ++indice)
	{
		RelacionGrafo<Cancion>* relacionada = relacionadas.obtenerPorPosicion(indice);
		if (relacionada == nullptr)
		{
			continue;
		}

		const string codigoRelacionada = relacionada->dato.getCodigo();
		if (contieneCodigo(excluidos, codigoRelacionada))
		{
			continue;
		}

		const string motivo = relacionada->motivo + " | " + motivoBase;
		const int puntaje = calcularPuntajeMotivo(relacionada->motivo, relacionada->dato) + bonoBase;
		agregarRecomendacionUnica(acumulado, relacionada->dato, motivo, puntaje);
	}
}

ListaSimple<RecomendacionCancion> GestorMusical::ordenarYLimitarRecomendaciones(const ListaSimple<RecomendacionCancion>& recomendaciones, int limite, bool priorizarPocoReproducidas)
{
	ListaSimple<RecomendacionCancion> ordenadas;
	if (limite <= 0)
	{
		return ordenadas;
	}

	vector<RecomendacionCancion> datos;
	datos.reserve(recomendaciones.contar());

	for (int indice = 0; indice < recomendaciones.contar(); ++indice)
	{
		const RecomendacionCancion* recomendacion = recomendaciones.obtenerPorPosicion(indice);
		if (recomendacion != nullptr)
		{
			datos.push_back(*recomendacion);
		}
	}

	// Comparador lambda para priorizar recomendaciones con MergeSort propio.
	Ordenamientos<RecomendacionCancion>::mergeSort(datos, [priorizarPocoReproducidas](const RecomendacionCancion& izquierda, const RecomendacionCancion& derecha)
		{
			if (izquierda.puntaje != derecha.puntaje)
			{
				return izquierda.puntaje > derecha.puntaje;
			}

			if (izquierda.cancion.getReproducciones() != derecha.cancion.getReproducciones())
			{
				return priorizarPocoReproducidas
					? izquierda.cancion.getReproducciones() < derecha.cancion.getReproducciones()
					: izquierda.cancion.getReproducciones() > derecha.cancion.getReproducciones();
			}

			return izquierda.cancion.getTitulo() < derecha.cancion.getTitulo();
		});

	for (size_t indice = 0; indice < datos.size() && ordenadas.contar() < limite; ++indice)
	{
		ordenadas.agregarFinal(datos[indice]);
	}

	return ordenadas;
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
	rankingDesactualizado = true;
	arbolReproduccionesDesactualizado = true;
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarEstadoCanciones();
		guardarHistorial();
	}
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

void GestorMusical::asegurarRankingActualizado()
{
	if (!rankingListo || rankingDesactualizado)
	{
		reconstruirRanking();
	}
}

void GestorMusical::asegurarGrafoActualizado()
{
	if (!grafoListo || recomendacionesDesactualizadas)
	{
		construirGrafoRecomendaciones();
	}
}

void GestorMusical::asegurarArbolesActualizados()
{
	if (!avlListos || !arbolReproduccionesListo || arbolReproduccionesDesactualizado)
	{
		reconstruirIndicesArboles();
	}
}

void GestorMusical::asegurarCarpetaData()
{
	struct _stat informacion {};
	if (_stat("data", &informacion) != 0)
	{
		_mkdir("data");
	}
}

string GestorMusical::obtenerRutaData(const string& nombreArchivo) const
{
	return "data/" + nombreArchivo;
}

void GestorMusical::guardarEstadoCanciones()
{
	// Persistencia simple en texto para conservar reproducciones y favoritos del usuario.
	asegurarCarpetaData();
	ofstream archivo(obtenerRutaData("estado_canciones.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			archivo
				<< cancion->getCodigo() << "|"
				<< cancion->getReproducciones() << "|"
				<< (cancion->getEsFavorita() ? 1 : 0)
				<< '\n';
		}
	}
}

void GestorMusical::cargarEstadoCanciones()
{
	ifstream archivo(obtenerRutaData("estado_canciones.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	string linea;
	while (getline(archivo, linea))
	{
		if (linea.empty())
		{
			continue;
		}

		vector<string> campos = dividirTexto(linea, '|');
		if (campos.size() < 3)
		{
			continue;
		}

		Cancion* cancion = buscarCancionPorCodigoInterno(campos[0]);
		if (cancion == nullptr)
		{
			continue;
		}

		try
		{
			cancion->setReproducciones(stoi(campos[1]));
			cancion->setEsFavorita(campos[2] == "1");
		}
		catch (...)
		{
		}
	}

	actualizarFavoritosInternos();
}

void GestorMusical::guardarPlaylists()
{
	asegurarCarpetaData();
	ofstream archivo(obtenerRutaData("playlists_usuario.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	for (int indicePlaylist = 0; indicePlaylist < playlists.contar(); ++indicePlaylist)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indicePlaylist);
		if (playlist == nullptr)
		{
			continue;
		}

		archivo
			<< "PLAYLIST|"
			<< playlist->getCodigo() << "|"
			<< playlist->getNombre() << "|"
			<< playlist->getDescripcion()
			<< '\n';

		ListaDoble<Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indiceCancion = 0; indiceCancion < cancionesPlaylist.contar(); ++indiceCancion)
		{
			Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indiceCancion);
			if (cancion != nullptr)
			{
				archivo << "CANCION|" << playlist->getCodigo() << "|" << cancion->getCodigo() << '\n';
			}
		}

		archivo << "ENDPLAYLIST" << '\n';
	}
}

void GestorMusical::cargarPlaylists()
{
	ifstream archivo(obtenerRutaData("playlists_usuario.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	playlists.limpiar();

	string linea;
	Playlist* playlistActual = nullptr;
	while (getline(archivo, linea))
	{
		if (linea.empty())
		{
			continue;
		}

		vector<string> campos = dividirTexto(linea, '|');
		if (campos.empty())
		{
			continue;
		}

		if (campos[0] == "PLAYLIST" && campos.size() >= 4)
		{
			playlists.agregarFinal(Playlist(campos[1], campos[2], campos[3]));
			playlistActual = playlists.obtenerPorPosicion(playlists.contar() - 1);
			continue;
		}

		if (campos[0] == "CANCION" && campos.size() >= 3)
		{
			Playlist* playlistDestino = playlistActual;
			if (playlistDestino == nullptr || !textosIguales(playlistDestino->getCodigo(), campos[1]))
			{
				playlistDestino = buscarPlaylistPorCodigoInterno(campos[1]);
			}

			Cancion* cancion = buscarCancionPorCodigoInterno(campos[2]);
			if (playlistDestino != nullptr && cancion != nullptr)
			{
				playlistDestino->agregarCancion(*cancion);
			}
			continue;
		}

		if (campos[0] == "ENDPLAYLIST")
		{
			playlistActual = nullptr;
		}
	}

	sincronizarPlaylistsConCanciones();
}

void GestorMusical::guardarHistorial()
{
	asegurarCarpetaData();
	ofstream archivo(obtenerRutaData("historial.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	for (int indice = historial.contar() - 1; indice >= 0; --indice)
	{
		Reproduccion* reproduccion = historial.obtenerPorPosicion(indice);
		if (reproduccion != nullptr)
		{
			archivo << reproduccion->convertirARegistro() << '\n';
		}
	}
}

void GestorMusical::cargarHistorial()
{
	ifstream archivo(obtenerRutaData("historial.txt"));
	if (!archivo.is_open())
	{
		return;
	}

	historial.limpiar();

	string linea;
	while (getline(archivo, linea))
	{
		if (linea.empty())
		{
			continue;
		}

		Reproduccion reproduccion;
		reproduccion.cargarDesdeRegistro(linea);
		if (reproduccion.getCodigoCancion().empty())
		{
			continue;
		}

		Cancion* cancion = buscarCancionPorCodigoInterno(reproduccion.getCodigoCancion());
		if (cancion == nullptr)
		{
			continue;
		}

		historial.apilar(Reproduccion(
			cancion->getCodigo(),
			cancion->getTitulo(),
			cancion->getArtista(),
			cancion->getAlbum(),
			cancion->getGenero(),
			cancion->getDuracionSegundos(),
			reproduccion.getFechaHoraTexto()));
	}
}

void GestorMusical::cargarDatosDesdeArchivos()
{
	// Se reconstruye el estado del usuario desde archivos de texto sin reemplazar el dataset base.
	asegurarCarpetaData();
	cargarEstadoCanciones();
	cargarPlaylists();
	cargarHistorial();
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	rankingListo = false;
	rankingDesactualizado = true;
	arbolReproduccionesListo = false;
	arbolReproduccionesDesactualizado = true;
	grafoListo = false;
	recomendacionesDesactualizadas = true;
}

void GestorMusical::guardarDatosEnArchivos()
{
	asegurarCarpetaData();
	guardarEstadoCanciones();
	guardarPlaylists();
	guardarHistorial();
}

void GestorMusical::cargarDatosIniciales()
{
	canciones.limpiar();
	favoritos.limpiar();
	playlists.limpiar();
	historial.limpiar();
	colaReproduccion.limpiar();
	indiceBusquedaRapida.limpiar();
	arbolPorReproducciones.limpiar();
	avlPorTitulo.limpiar();
	avlPorArtista.limpiar();
	rankingReproducciones.limpiar();
	grafoRecomendaciones.limpiar();
	cancionActual = Cancion();
	hayCancionActual = false;
	indiceHashListo = false;
	avlListos = false;
	arbolReproduccionesListo = false;
	arbolReproduccionesDesactualizado = false;
	rankingListo = false;
	rankingDesactualizado = false;
	grafoListo = false;
	recomendacionesDesactualizadas = false;
	guardadoAutomaticoHabilitado = false;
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
	agregarCancionDemo("C015", "Blank Space", "Taylor Swift", "1989", "Pop", 231, 2014, 118, true);
	agregarCancionDemo("C016", "Style", "Taylor Swift", "1989", "Pop", 231, 2014, 104);
	agregarCancionDemo("C017", "Out Of The Woods", "Taylor Swift", "1989", "Pop", 235, 2014, 72);
	agregarCancionDemo("C018", "Shake It Off", "Taylor Swift", "1989", "Pop", 219, 2014, 152);
	agregarCancionDemo("C019", "Wildest Dreams", "Taylor Swift", "1989", "Pop", 220, 2014, 98);
	agregarCancionDemo("C020", "Clean", "Taylor Swift", "1989", "Pop", 271, 2014, 47);
	agregarCancionDemo("C021", "Dont Start Now", "Dua Lipa", "Future Nostalgia", "Pop", 183, 2020, 134, true);
	agregarCancionDemo("C022", "Physical", "Dua Lipa", "Future Nostalgia", "Pop", 193, 2020, 91);
	agregarCancionDemo("C023", "Break My Heart", "Dua Lipa", "Future Nostalgia", "Pop", 222, 2020, 83);
	agregarCancionDemo("C024", "Love Again", "Dua Lipa", "Future Nostalgia", "Pop", 258, 2020, 74);
	agregarCancionDemo("C025", "Hallucinate", "Dua Lipa", "Future Nostalgia", "Pop", 208, 2020, 59);
	agregarCancionDemo("C026", "Cool", "Dua Lipa", "Future Nostalgia", "Pop", 209, 2020, 36);
	agregarCancionDemo("C027", "brutal", "Olivia Rodrigo", "SOUR", "Pop Rock", 143, 2021, 86);
	agregarCancionDemo("C028", "traitor", "Olivia Rodrigo", "SOUR", "Pop Rock", 229, 2021, 79);
	agregarCancionDemo("C029", "drivers license", "Olivia Rodrigo", "SOUR", "Pop Rock", 242, 2021, 146);
	agregarCancionDemo("C030", "deja vu", "Olivia Rodrigo", "SOUR", "Pop Rock", 215, 2021, 111);
	agregarCancionDemo("C031", "good 4 u", "Olivia Rodrigo", "SOUR", "Pop Rock", 178, 2021, 128, true);
	agregarCancionDemo("C032", "favorite crime", "Olivia Rodrigo", "SOUR", "Pop Rock", 152, 2021, 44);
	agregarCancionDemo("C033", "Castle On The Hill", "Ed Sheeran", "Divide", "Pop", 261, 2017, 94);
	agregarCancionDemo("C034", "Dive", "Ed Sheeran", "Divide", "Pop", 238, 2017, 52);
	agregarCancionDemo("C035", "Perfect", "Ed Sheeran", "Divide", "Pop", 263, 2017, 161, true);
	agregarCancionDemo("C036", "Galway Girl", "Ed Sheeran", "Divide", "Pop", 170, 2017, 84);
	agregarCancionDemo("C037", "Happier", "Ed Sheeran", "Divide", "Pop", 207, 2017, 58);
	agregarCancionDemo("C038", "New Man", "Ed Sheeran", "Divide", "Pop", 189, 2017, 35);
	agregarCancionDemo("C039", "Whatever It Takes", "Imagine Dragons", "Evolve", "Pop Rock", 201, 2017, 88);
	agregarCancionDemo("C040", "Believer", "Imagine Dragons", "Evolve", "Pop Rock", 204, 2017, 172, true);
	agregarCancionDemo("C041", "Walking The Wire", "Imagine Dragons", "Evolve", "Pop Rock", 232, 2017, 47);
	agregarCancionDemo("C042", "Thunder", "Imagine Dragons", "Evolve", "Pop Rock", 187, 2017, 139);
	agregarCancionDemo("C043", "Rise Up", "Imagine Dragons", "Evolve", "Pop Rock", 232, 2017, 31);
	agregarCancionDemo("C044", "Next To Me", "Imagine Dragons", "Evolve", "Pop Rock", 230, 2018, 41);
	agregarCancionDemo("C045", "Sin Sobresaltos", "Soda Stereo", "Signos", "Rock", 248, 1986, 26);
	agregarCancionDemo("C046", "El Rito", "Soda Stereo", "Signos", "Rock", 256, 1986, 33);
	agregarCancionDemo("C047", "Profugos", "Soda Stereo", "Signos", "Rock", 307, 1986, 118, true);
	agregarCancionDemo("C048", "No Existes", "Soda Stereo", "Signos", "Rock", 222, 1986, 24);
	agregarCancionDemo("C049", "Persiana Americana", "Soda Stereo", "Signos", "Rock", 293, 1986, 127);
	agregarCancionDemo("C050", "En Camino", "Soda Stereo", "Signos", "Rock", 235, 1986, 22);
	agregarCancionDemo("C051", "Mejor No Hablemos De Amor", "Enanitos Verdes", "Big Bang", "Rock", 214, 1994, 38);
	agregarCancionDemo("C052", "Lamento Boliviano", "Enanitos Verdes", "Big Bang", "Rock", 224, 1994, 143);
	agregarCancionDemo("C053", "Celdas", "Enanitos Verdes", "Big Bang", "Rock", 241, 1994, 16);
	agregarCancionDemo("C054", "Yo Pagaria", "Enanitos Verdes", "Big Bang", "Rock", 233, 1994, 18);
	agregarCancionDemo("C055", "Piel De Nopal", "Enanitos Verdes", "Big Bang", "Rock", 215, 1994, 12);
	agregarCancionDemo("C056", "Mi Primer Dia Sin Ti", "Enanitos Verdes", "Big Bang", "Rock", 212, 1994, 61);
	agregarCancionDemo("C057", "Libre", "Amen", "Libre", "Rock", 244, 2004, 34);
	agregarCancionDemo("C058", "Se Que Tu No Estas Solo", "Amen", "Libre", "Rock", 268, 2004, 57);
	agregarCancionDemo("C059", "Fumar El Amor", "Amen", "Libre", "Rock", 237, 2004, 19);
	agregarCancionDemo("C060", "Lento", "Amen", "Libre", "Rock", 255, 2004, 27);
	agregarCancionDemo("C061", "Echale La Culpa Al Rock And Roll", "Amen", "Libre", "Rock", 216, 2004, 11);
	agregarCancionDemo("C062", "Te Quiero", "Amen", "Libre", "Rock", 226, 2004, 29);
	agregarCancionDemo("C063", "Te Vi En Mis Pesadillas", "Alvaro Diaz", "Sayonara", "Urbano", 207, 2024, 63);
	agregarCancionDemo("C064", "Kawa", "Alvaro Diaz", "Sayonara", "Urbano", 199, 2024, 54);
	agregarCancionDemo("C065", "Gatitas Sandungueras Vol 1", "Alvaro Diaz", "Sayonara", "Urbano", 213, 2024, 49);
	agregarCancionDemo("C066", "PLN", "Alvaro Diaz", "Sayonara", "Urbano", 176, 2024, 28);
	agregarCancionDemo("C067", "Fatal Fantassy", "Alvaro Diaz", "Sayonara", "Urbano", 225, 2024, 34);
	agregarCancionDemo("C068", "SICHEF", "Alvaro Diaz", "Omakase", "Urbano", 194, 2023, 22);
	agregarCancionDemo("C069", "MDF", "Alvaro Diaz", "Omakase", "Urbano", 181, 2023, 14);
	agregarCancionDemo("C070", "SELEDA", "Alvaro Diaz", "Omakase", "Urbano", 203, 2023, 17);
	agregarCancionDemo("C071", "BIMEL", "Alvaro Diaz", "Omakase", "Urbano", 188, 2023, 12);
	agregarCancionDemo("C072", "Pienso En Ti", "Alvaro Diaz", "Omakase", "Urbano", 226, 2023, 25);
	agregarCancionDemo("C073", "Perdiste El Emmy", "Alvaro Diaz", "Omakase", "Urbano", 219, 2023, 18);
	agregarCancionDemo("C074", "Treinel", "Alvaro Diaz", "Omakase", "Urbano", 204, 2023, 9);
	agregarCancionDemo("C075", "Media Luna", "Mora", "Estrella", "Urbano", 201, 2023, 67);
	agregarCancionDemo("C076", "Pasajero", "Mora", "Estrella", "Urbano", 214, 2023, 39);
	agregarCancionDemo("C077", "Polvora", "Mora", "Estrella", "Urbano", 202, 2023, 42);
	agregarCancionDemo("C078", "Donde Se Aprende A Querer", "Mora", "Estrella", "Urbano", 233, 2023, 31);
	agregarCancionDemo("C079", "Reina", "Mora", "Estrella", "Urbano", 221, 2023, 26);
	agregarCancionDemo("C080", "Fantasias", "Mora", "Estrella", "Urbano", 206, 2023, 33);
	agregarCancionDemo("C081", "El Chacal", "Mora", "Estrella", "Urbano", 190, 2023, 15);
	agregarCancionDemo("C082", "Ahora Que", "Quevedo", "Donde Quiero Estar", "Urbano", 199, 2023, 48);
	agregarCancionDemo("C083", "Yankee", "Quevedo", "Donde Quiero Estar", "Urbano", 201, 2023, 57);
	agregarCancionDemo("C084", "Vista Al Mar", "Quevedo", "Donde Quiero Estar", "Urbano", 181, 2023, 44);
	agregarCancionDemo("C085", "Playa Del Ingles", "Quevedo", "Donde Quiero Estar", "Urbano", 230, 2023, 124, true);
	agregarCancionDemo("C086", "Sin Senal", "Quevedo", "Donde Quiero Estar", "Urbano", 214, 2023, 37);
	agregarCancionDemo("C087", "Dame", "Quevedo", "Donde Quiero Estar", "Urbano", 188, 2023, 23);
	agregarCancionDemo("C088", "Lisboa", "Quevedo", "Donde Quiero Estar", "Urbano", 207, 2023, 18);
	agregarCancionDemo("C089", "Otras Se Pierden", "Morat", "Balas Perdidas", "Pop Latino", 223, 2018, 64);
	agregarCancionDemo("C090", "Acuerdate De Mi", "Morat", "Balas Perdidas", "Pop Latino", 211, 2018, 28);
	agregarCancionDemo("C091", "Besos En Guerra", "Morat", "Balas Perdidas", "Pop Latino", 228, 2018, 118, true);
	agregarCancionDemo("C092", "Cuando El Amor Se Escapa", "Morat", "Balas Perdidas", "Pop Latino", 213, 2018, 26);
	agregarCancionDemo("C093", "No Se Va", "Morat", "Balas Perdidas", "Pop Latino", 227, 2018, 132);
	agregarCancionDemo("C094", "Mi Vida Entera", "Morat", "Balas Perdidas", "Pop Latino", 217, 2018, 41);
	agregarCancionDemo("C095", "Mi Nuevo Vicio", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 196, 2016, 89);
	agregarCancionDemo("C096", "En Un Solo Dia", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 212, 2016, 21);
	agregarCancionDemo("C097", "Aprender A Quererte", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 224, 2016, 96);
	agregarCancionDemo("C098", "Yo Mas Te Adoro", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 214, 2016, 17);
	agregarCancionDemo("C099", "Di Que No Te Vas", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 212, 2016, 52);
	agregarCancionDemo("C100", "Como Te Atreves", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 223, 2016, 145);
	agregarCancionDemo("C101", "Llamada Perdida", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 196, 2022, 58);
	agregarCancionDemo("C102", "Segundos Platos", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 214, 2022, 19);
	agregarCancionDemo("C103", "Salir Con Vida", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 219, 2022, 24);
	agregarCancionDemo("C104", "Debi Suponerlo", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 207, 2022, 16);
	agregarCancionDemo("C105", "506", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 204, 2022, 82);
	agregarCancionDemo("C106", "Santa Fe", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 221, 2022, 27);
	agregarCancionDemo("C107", "Best Song Ever", "One Direction", "Midnight Memories", "Pop", 200, 2013, 121);
	agregarCancionDemo("C108", "Story Of My Life", "One Direction", "Midnight Memories", "Pop", 245, 2013, 152);
	agregarCancionDemo("C109", "Diana", "One Direction", "Midnight Memories", "Pop", 184, 2013, 51);
	agregarCancionDemo("C110", "Midnight Memories", "One Direction", "Midnight Memories", "Pop", 176, 2013, 48);
	agregarCancionDemo("C111", "You And I", "One Direction", "Midnight Memories", "Pop", 238, 2013, 73);
	agregarCancionDemo("C112", "Strong", "One Direction", "Midnight Memories", "Pop", 188, 2013, 29);
	agregarCancionDemo("C113", "Kill My Mind", "Louis Tomlinson", "Walls", "Pop Rock", 200, 2020, 43);
	agregarCancionDemo("C114", "Dont Let It Break Your Heart", "Louis Tomlinson", "Walls", "Pop Rock", 214, 2020, 32);
	agregarCancionDemo("C115", "Two Of Us", "Louis Tomlinson", "Walls", "Pop Rock", 219, 2020, 61);
	agregarCancionDemo("C116", "We Made It", "Louis Tomlinson", "Walls", "Pop Rock", 201, 2020, 35);
	agregarCancionDemo("C117", "Too Young", "Louis Tomlinson", "Walls", "Pop Rock", 193, 2020, 14);
	agregarCancionDemo("C118", "Walls", "Louis Tomlinson", "Walls", "Pop Rock", 219, 2020, 54, true);

	actualizarFavoritosInternos();
	cargarPlaylistsIniciales();
	sincronizarPlaylistsConCanciones();
	reconstruirIndiceBusquedaRapida();
	cargarDatosDesdeArchivos();
	guardadoAutomaticoHabilitado = true;
}

void GestorMusical::cargarPlaylistsIniciales()
{
	playlists.limpiar();

	agregarPlaylistDemo("Para programar", "Mezcla enfocada para estudiar y programar.");
	agregarPlaylistDemo("Urbano favorito", "Temas urbanos para mantener energia alta.");
	agregarPlaylistDemo("Pop internacional", "Seleccion pop de distintos momentos.");
	agregarPlaylistDemo("Rock y clasicos", "Canciones esenciales para volver a escuchar.");
	agregarPlaylistDemo("Relajado", "Una seleccion suave para bajar el ritmo.");
	agregarPlaylistDemo("Morat mix", "Recorrido por varias etapas de Morat.");
	agregarPlaylistDemo("Descubrimiento", "Canciones con pocas reproducciones para explorar.");

	agregarCancionAPlaylist("PL001", "C003");
	agregarCancionAPlaylist("PL001", "C004");
	agregarCancionAPlaylist("PL001", "C013");
	agregarCancionAPlaylist("PL001", "C020");
	agregarCancionAPlaylist("PL001", "C037");
	agregarCancionAPlaylist("PL001", "C047");
	agregarCancionAPlaylist("PL001", "C075");
	agregarCancionAPlaylist("PL001", "C089");
	agregarCancionAPlaylist("PL001", "C115");
	agregarCancionAPlaylist("PL002", "C001");
	agregarCancionAPlaylist("PL002", "C002");
	agregarCancionAPlaylist("PL002", "C012");
	agregarCancionAPlaylist("PL002", "C063");
	agregarCancionAPlaylist("PL002", "C064");
	agregarCancionAPlaylist("PL002", "C068");
	agregarCancionAPlaylist("PL002", "C075");
	agregarCancionAPlaylist("PL002", "C082");
	agregarCancionAPlaylist("PL002", "C085");
	agregarCancionAPlaylist("PL003", "C003");
	agregarCancionAPlaylist("PL003", "C005");
	agregarCancionAPlaylist("PL003", "C009");
	agregarCancionAPlaylist("PL003", "C010");
	agregarCancionAPlaylist("PL003", "C015");
	agregarCancionAPlaylist("PL003", "C016");
	agregarCancionAPlaylist("PL003", "C018");
	agregarCancionAPlaylist("PL003", "C021");
	agregarCancionAPlaylist("PL003", "C022");
	agregarCancionAPlaylist("PL003", "C029");
	agregarCancionAPlaylist("PL003", "C031");
	agregarCancionAPlaylist("PL003", "C035");
	agregarCancionAPlaylist("PL003", "C107");
	agregarCancionAPlaylist("PL003", "C108");
	agregarCancionAPlaylist("PL003", "C118");
	agregarCancionAPlaylist("PL004", "C006");
	agregarCancionAPlaylist("PL004", "C007");
	agregarCancionAPlaylist("PL004", "C011");
	agregarCancionAPlaylist("PL004", "C014");
	agregarCancionAPlaylist("PL004", "C047");
	agregarCancionAPlaylist("PL004", "C049");
	agregarCancionAPlaylist("PL004", "C052");
	agregarCancionAPlaylist("PL004", "C056");
	agregarCancionAPlaylist("PL004", "C057");
	agregarCancionAPlaylist("PL004", "C058");
	agregarCancionAPlaylist("PL005", "C004");
	agregarCancionAPlaylist("PL005", "C008");
	agregarCancionAPlaylist("PL005", "C013");
	agregarCancionAPlaylist("PL005", "C019");
	agregarCancionAPlaylist("PL005", "C028");
	agregarCancionAPlaylist("PL005", "C032");
	agregarCancionAPlaylist("PL005", "C056");
	agregarCancionAPlaylist("PL005", "C072");
	agregarCancionAPlaylist("PL005", "C111");
	agregarCancionAPlaylist("PL006", "C089");
	agregarCancionAPlaylist("PL006", "C091");
	agregarCancionAPlaylist("PL006", "C093");
	agregarCancionAPlaylist("PL006", "C095");
	agregarCancionAPlaylist("PL006", "C097");
	agregarCancionAPlaylist("PL006", "C100");
	agregarCancionAPlaylist("PL006", "C101");
	agregarCancionAPlaylist("PL006", "C105");
	agregarCancionAPlaylist("PL007", "C026");
	agregarCancionAPlaylist("PL007", "C043");
	agregarCancionAPlaylist("PL007", "C055");
	agregarCancionAPlaylist("PL007", "C061");
	agregarCancionAPlaylist("PL007", "C069");
	agregarCancionAPlaylist("PL007", "C074");
	agregarCancionAPlaylist("PL007", "C081");
	agregarCancionAPlaylist("PL007", "C090");
	agregarCancionAPlaylist("PL007", "C098");
	agregarCancionAPlaylist("PL007", "C104");
	agregarCancionAPlaylist("PL007", "C117");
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

void GestorMusical::construirIndiceBusquedaRapida()
{
	reconstruirIndiceBusquedaRapida();
}

void GestorMusical::reconstruirIndiceBusquedaRapida()
{
	// HashTable generica propia con funcion hash polinomial y encadenamiento separado.
	// Se usa como indice rapido por titulo, artista, album, genero y palabras individuales.
	indiceBusquedaRapida.limpiar();

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			indexarCancionEnHash(*cancion);
		}
	}

	indiceHashListo = true;
}

ListaSimple<Cancion> GestorMusical::buscarCancionesHash(const string& texto)
{
	ListaSimple<Cancion> resultados;
	if (texto.empty())
	{
		return resultados;
	}

	if (!indiceHashListo)
	{
		reconstruirIndiceBusquedaRapida();
	}

	ListaSimple<string> codigosAgregados;
	ListaSimple<Cancion> coincidenciasDirectas = indiceBusquedaRapida.buscar(texto);

	for (int indice = 0; indice < coincidenciasDirectas.contar(); ++indice)
	{
		Cancion* cancion = coincidenciasDirectas.obtenerPorPosicion(indice);
		if (cancion != nullptr && !contieneCodigo(codigosAgregados, cancion->getCodigo()))
		{
			resultados.agregarFinal(*cancion);
			codigosAgregados.agregarFinal(cancion->getCodigo());
		}
	}

	istringstream entrada(texto);
	string palabra;
	while (entrada >> palabra)
	{
		ListaSimple<Cancion> coincidenciasPalabra = indiceBusquedaRapida.buscar(palabra);
		for (int indice = 0; indice < coincidenciasPalabra.contar(); ++indice)
		{
			Cancion* cancion = coincidenciasPalabra.obtenerPorPosicion(indice);
			if (cancion != nullptr && !contieneCodigo(codigosAgregados, cancion->getCodigo()))
			{
				resultados.agregarFinal(*cancion);
				codigosAgregados.agregarFinal(cancion->getCodigo());
			}
		}
	}

	if (!resultados.estaVacia())
	{
		return resultados;
	}

	return buscarCancionesPorTexto(texto);
}

void GestorMusical::construirIndicesArboles()
{
	reconstruirIndicesArboles();
}

void GestorMusical::reconstruirIndicesArboles()
{
	// ArbolBinario propio para reproducciones y AVL propios para indices alfabeticos de catalogo.
	arbolPorReproducciones.limpiar();
	avlPorTitulo.limpiar();
	avlPorArtista.limpiar();

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			arbolPorReproducciones.insertar(*cancion);
			avlPorTitulo.insertar(*cancion);
			avlPorArtista.insertar(*cancion);
		}
	}

	avlListos = true;
	arbolReproduccionesListo = true;
	arbolReproduccionesDesactualizado = false;
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorReproduccionesArbol()
{
	asegurarArbolesActualizados();
	return invertirListaCanciones(arbolPorReproducciones.recorridoInOrden());
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorTituloAVL()
{
	if (!avlListos && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	return avlPorTitulo.recorridoInOrden();
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorArtistaAVL()
{
	if (!avlListos && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	return avlPorArtista.recorridoInOrden();
}

ListaSimple<Cancion> GestorMusical::buscarCancionesPorTituloAVL(const string& titulo)
{
	if (!avlListos && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	ListaSimple<Cancion> resultados = avlPorTitulo.buscarPorClave(titulo);
	if (!resultados.estaVacia())
	{
		return resultados;
	}

	return buscarCancionesPorTexto(titulo);
}

ListaSimple<Cancion> GestorMusical::buscarCancionesPorArtistaAVL(const string& artista)
{
	if (!avlListos && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	ListaSimple<Cancion> resultados = avlPorArtista.buscarPorClave(artista);
	if (!resultados.estaVacia())
	{
		return resultados;
	}

	return buscarCancionesPorTexto(artista);
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesPlaylistOrdenadas(const string& codigoPlaylist, const string& criterio)
{
	ListaSimple<Cancion> resultado;
	ListaDoble<Cancion>* cancionesPlaylist = obtenerCancionesDePlaylist(codigoPlaylist);
	if (cancionesPlaylist == nullptr)
	{
		return resultado;
	}

	vector<Cancion> datos;
	datos.reserve(cancionesPlaylist->contar());

	for (int indice = 0; indice < cancionesPlaylist->contar(); ++indice)
	{
		Cancion* cancion = cancionesPlaylist->obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			datos.push_back(*cancion);
		}
	}

	const string criterioNormalizado = normalizarTexto(criterio);

	if (criterioNormalizado == "titulo")
	{
		// Comparador lambda para ordenar playlist por titulo.
		Ordenamientos<Cancion>::mergeSort(datos, [](const Cancion& izquierda, const Cancion& derecha)
			{
				if (izquierda.getTitulo() != derecha.getTitulo())
				{
					return izquierda.getTitulo() < derecha.getTitulo();
				}

				return izquierda.getCodigo() < derecha.getCodigo();
			});
	}
	else if (criterioNormalizado == "artista")
	{
		// Comparador lambda para ordenar playlist por artista.
		Ordenamientos<Cancion>::quickSort(datos, [](const Cancion& izquierda, const Cancion& derecha)
			{
				if (izquierda.getArtista() != derecha.getArtista())
				{
					return izquierda.getArtista() < derecha.getArtista();
				}

				if (izquierda.getTitulo() != derecha.getTitulo())
				{
					return izquierda.getTitulo() < derecha.getTitulo();
				}

				return izquierda.getCodigo() < derecha.getCodigo();
			});
	}
	else if (criterioNormalizado == "duracion")
	{
		// Comparador lambda para ordenar playlist por duracion.
		Ordenamientos<Cancion>::shellSort(datos, [](const Cancion& izquierda, const Cancion& derecha)
			{
				if (izquierda.getDuracionSegundos() != derecha.getDuracionSegundos())
				{
					return izquierda.getDuracionSegundos() < derecha.getDuracionSegundos();
				}

				return izquierda.getTitulo() < derecha.getTitulo();
			});
	}

	for (size_t indice = 0; indice < datos.size(); ++indice)
	{
		resultado.agregarFinal(datos[indice]);
	}

	return resultado;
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
	asegurarRankingActualizado();
	return rankingReproducciones.heapSort();
}

ListaSimple<Cancion> GestorMusical::obtenerTopCanciones(int cantidad)
{
	ListaSimple<Cancion> resultado;
	if (cantidad <= 0)
	{
		return resultado;
	}

	asegurarRankingActualizado();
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
	rankingListo = true;
	rankingDesactualizado = false;
}

void GestorMusical::construirGrafoRecomendaciones()
{
	// Grafo generico propio para recomendaciones musicales basado en similitud y contexto de playlists.
	grafoRecomendaciones.limpiar();

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			grafoRecomendaciones.agregarVertice(*cancion);
		}
	}

	for (int indiceA = 0; indiceA < canciones.contar(); ++indiceA)
	{
		Cancion* cancionA = canciones.obtenerPorPosicion(indiceA);
		if (cancionA == nullptr)
		{
			continue;
		}

		for (int indiceB = indiceA + 1; indiceB < canciones.contar(); ++indiceB)
		{
			Cancion* cancionB = canciones.obtenerPorPosicion(indiceB);
			if (cancionB == nullptr)
			{
				continue;
			}

			if (textosIguales(cancionA->getArtista(), cancionB->getArtista()))
			{
				agregarRelacionCanciones(cancionA->getCodigo(), cancionB->getCodigo(), "mismo artista");
			}

			if (textosIguales(cancionA->getGenero(), cancionB->getGenero()))
			{
				agregarRelacionCanciones(cancionA->getCodigo(), cancionB->getCodigo(), "mismo genero");
			}

			if (textosIguales(cancionA->getAlbum(), cancionB->getAlbum()))
			{
				agregarRelacionCanciones(cancionA->getCodigo(), cancionB->getCodigo(), "mismo album");
			}
		}
	}

	for (int indicePlaylist = 0; indicePlaylist < playlists.contar(); ++indicePlaylist)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indicePlaylist);
		if (playlist == nullptr)
		{
			continue;
		}

		ListaDoble<Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indiceA = 0; indiceA < cancionesPlaylist.contar(); ++indiceA)
		{
			Cancion* cancionA = cancionesPlaylist.obtenerPorPosicion(indiceA);
			if (cancionA == nullptr)
			{
				continue;
			}

			for (int indiceB = indiceA + 1; indiceB < cancionesPlaylist.contar(); ++indiceB)
			{
				Cancion* cancionB = cancionesPlaylist.obtenerPorPosicion(indiceB);
				if (cancionB != nullptr)
				{
					agregarRelacionCanciones(cancionA->getCodigo(), cancionB->getCodigo(), "misma playlist");
				}
			}
		}
	}

	grafoListo = true;
	recomendacionesDesactualizadas = false;
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesPorCancion(const string& codigoCancion)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (codigoCancion.empty())
	{
		return recomendaciones;
	}

	asegurarGrafoActualizado();

	ListaSimple<RelacionGrafo<Cancion>> relacionados = grafoRecomendaciones.bfs(codigoCancion, 2);
	for (int indice = 0; indice < relacionados.contar(); ++indice)
	{
		RelacionGrafo<Cancion>* relacionado = relacionados.obtenerPorPosicion(indice);
		if (relacionado != nullptr && !textosIguales(relacionado->dato.getCodigo(), codigoCancion))
		{
			agregarRecomendacionUnica(
				recomendaciones,
				relacionado->dato,
				relacionado->motivo,
				calcularPuntajeMotivo(relacionado->motivo, relacionado->dato));
		}
	}

	if (recomendaciones.contar() == 0)
	{
		ListaSimple<Cancion> top = obtenerTopCanciones(6);
		for (int indice = 0; indice < top.contar(); ++indice)
		{
			Cancion* cancion = top.obtenerPorPosicion(indice);
			if (cancion != nullptr && !textosIguales(cancion->getCodigo(), codigoCancion))
			{
				agregarRecomendacionUnica(recomendaciones, *cancion, "popular en UPlay", calcularPuntajeMotivo("popular en UPlay", *cancion));
			}
		}
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, 8, true);
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesParaTi(int limite)
{
	ListaSimple<RecomendacionCancion> acumuladas;
	if (limite <= 0)
	{
		return acumuladas;
	}

	asegurarGrafoActualizado();

	ListaSimple<string> excluidos;

	for (int indice = 0; indice < favoritos.contar(); ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita != nullptr)
		{
			agregarCodigoUnico(excluidos, favorita->getCodigo());
			acumularRelacionadasDesdeBase(acumuladas, excluidos, favorita->getCodigo(), "basado en tus favoritos", 3);
		}
	}

	ListaSimple<Reproduccion> ultimas = obtenerUltimasReproducciones(5);
	for (int indice = 0; indice < ultimas.contar(); ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion != nullptr)
		{
			agregarCodigoUnico(excluidos, reproduccion->getCodigoCancion());
			acumularRelacionadasDesdeBase(acumuladas, excluidos, reproduccion->getCodigoCancion(), "basado en tu historial", 2);
		}
	}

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
			Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indiceCancion);
			if (cancion != nullptr)
			{
				agregarCodigoUnico(excluidos, cancion->getCodigo());
				acumularRelacionadasDesdeBase(acumuladas, excluidos, cancion->getCodigo(), "basado en tus playlists", 2);
			}
		}
	}

	if (acumuladas.contar() == 0)
	{
		return obtenerRecomendacionesDescubrimiento(limite);
	}

	return ordenarYLimitarRecomendaciones(acumuladas, limite, true);
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesPorFavoritos(int limite)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (limite <= 0)
	{
		return recomendaciones;
	}

	asegurarGrafoActualizado();

	ListaSimple<string> excluidos;
	for (int indice = 0; indice < favoritos.contar(); ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita != nullptr)
		{
			agregarCodigoUnico(excluidos, favorita->getCodigo());
		}
	}

	for (int indice = 0; indice < favoritos.contar() && recomendaciones.contar() < limite; ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita == nullptr)
		{
			continue;
		}

		acumularRelacionadasDesdeBase(recomendaciones, excluidos, favorita->getCodigo(), "basado en tus favoritos", 3);
	}

	if (recomendaciones.contar() == 0)
	{
		return obtenerRecomendacionesDescubrimiento(limite);
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, limite, true);
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesPorHistorial(int limite)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (limite <= 0)
	{
		return recomendaciones;
	}

	asegurarGrafoActualizado();

	ListaSimple<Reproduccion> ultimas = obtenerUltimasReproducciones(5);
	ListaSimple<string> excluidos;
	for (int indice = 0; indice < ultimas.contar(); ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion != nullptr)
		{
			agregarCodigoUnico(excluidos, reproduccion->getCodigoCancion());
		}
	}

	for (int indice = 0; indice < ultimas.contar() && recomendaciones.contar() < limite; ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion == nullptr)
		{
			continue;
		}

		acumularRelacionadasDesdeBase(recomendaciones, excluidos, reproduccion->getCodigoCancion(), "basado en tu historial", 2);
	}

	if (recomendaciones.contar() == 0)
	{
		return obtenerRecomendacionesDescubrimiento(limite);
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, limite, true);
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesGenerales(int limite)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (limite <= 0)
	{
		return recomendaciones;
	}

	ListaSimple<Cancion> top = obtenerTopCanciones(limite);
	for (int indice = 0; indice < top.contar(); ++indice)
	{
		Cancion* cancion = top.obtenerPorPosicion(indice);
		if (cancion != nullptr)
		{
			agregarRecomendacionUnica(recomendaciones, *cancion, "popular en UPlay", calcularPuntajeMotivo("popular en UPlay", *cancion));
		}
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, limite, false);
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesDescubrimiento(int limite)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (limite <= 0)
	{
		return recomendaciones;
	}

	asegurarGrafoActualizado();

	ListaSimple<string> gustosBase;
	for (int indice = 0; indice < favoritos.contar(); ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita != nullptr)
		{
			agregarCodigoUnico(gustosBase, favorita->getCodigo());
		}
	}

	ListaSimple<Reproduccion> ultimas = obtenerUltimasReproducciones(5);
	for (int indice = 0; indice < ultimas.contar(); ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion != nullptr)
		{
			agregarCodigoUnico(gustosBase, reproduccion->getCodigoCancion());
		}
	}

	for (int indice = 0; indice < gustosBase.contar(); ++indice)
	{
		const string* codigoBase = gustosBase.obtenerPorPosicion(indice);
		if (codigoBase != nullptr)
		{
			acumularRelacionadasDesdeBase(recomendaciones, gustosBase, *codigoBase, "descubrimiento", 1);
		}
	}

	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion == nullptr || contieneCodigo(gustosBase, cancion->getCodigo()))
		{
			continue;
		}

		int bonoDescubrimiento = cancion->getReproducciones() <= 5 ? 4 : (cancion->getReproducciones() <= 12 ? 2 : 1);
		agregarRecomendacionUnica(recomendaciones, *cancion, "descubrimiento", bonoDescubrimiento);
	}

	if (recomendaciones.contar() == 0)
	{
		return obtenerRecomendacionesGenerales(limite);
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, limite, true);
}

bool GestorMusical::crearPlaylist(const string& nombre, const string& descripcion)
{
	if (nombre.empty() || buscarPlaylistPorNombreInterno(nombre) != nullptr)
	{
		return false;
	}

	agregarPlaylistDemo(nombre, descripcion);
	grafoListo = false;
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarPlaylists();
	}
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

	const bool agregada = playlist->agregarCancion(*cancion);
	if (agregada)
	{
		grafoListo = false;
		recomendacionesDesactualizadas = true;
		if (guardadoAutomaticoHabilitado)
		{
			guardarPlaylists();
		}
	}

	return agregada;
}

bool GestorMusical::quitarCancionDePlaylist(const string& codigoPlaylist, const string& codigoCancion)
{
	Playlist* playlist = buscarPlaylistPorCodigoInterno(codigoPlaylist);
	if (playlist == nullptr)
	{
		return false;
	}

	const bool eliminada = playlist->quitarCancionPorCodigo(codigoCancion);
	if (eliminada)
	{
		grafoListo = false;
		recomendacionesDesactualizadas = true;
		if (guardadoAutomaticoHabilitado)
		{
			guardarPlaylists();
		}
	}

	return eliminada;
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
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarHistorial();
	}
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

bool GestorMusical::esFavoritaPorCodigo(const string& codigo) const
{
	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		const Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && textosIguales(cancion->getCodigo(), codigo))
		{
			return cancion->getEsFavorita();
		}
	}

	return false;
}

bool GestorMusical::marcarFavoritoPorCodigo(const string& codigo, bool favorito)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigo);
	if (cancion == nullptr || cancion->getEsFavorita() == favorito)
	{
		return cancion != nullptr;
	}

	cancion->setEsFavorita(favorito);
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarEstadoCanciones();
	}
	return true;
}

Cancion GestorMusical::obtenerCancionPorCodigo(const string& codigo) const
{
	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		const Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion != nullptr && textosIguales(cancion->getCodigo(), codigo))
		{
			return *cancion;
		}
	}

	return Cancion();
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
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarEstadoCanciones();
	}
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
	recomendacionesDesactualizadas = true;
	if (guardadoAutomaticoHabilitado)
	{
		guardarEstadoCanciones();
	}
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
