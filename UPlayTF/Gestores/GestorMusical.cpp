#include "GestorMusical.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>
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
	indiceBusquedaRapida.limpiar();
	arbolPorReproducciones.limpiar();
	avlPorTitulo.limpiar();
	avlPorArtista.limpiar();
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
	reconstruirIndiceBusquedaRapida();
	reconstruirIndicesArboles();
	reconstruirRanking();
	construirGrafoRecomendaciones();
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
}

ListaSimple<Cancion> GestorMusical::buscarCancionesHash(const string& texto)
{
	ListaSimple<Cancion> resultados;
	if (texto.empty())
	{
		return resultados;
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
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorReproduccionesArbol()
{
	reconstruirIndicesArboles();
	return invertirListaCanciones(arbolPorReproducciones.recorridoInOrden());
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorTituloAVL()
{
	if (avlPorTitulo.estaVacio() && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	return avlPorTitulo.recorridoInOrden();
}

ListaSimple<Cancion> GestorMusical::obtenerCancionesOrdenadasPorArtistaAVL()
{
	if (avlPorArtista.estaVacio() && !canciones.estaVacia())
	{
		reconstruirIndicesArboles();
	}

	return avlPorArtista.recorridoInOrden();
}

ListaSimple<Cancion> GestorMusical::buscarCancionesPorTituloAVL(const string& titulo)
{
	if (avlPorTitulo.estaVacio() && !canciones.estaVacia())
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
	if (avlPorArtista.estaVacio() && !canciones.estaVacia())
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
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesPorCancion(const string& codigoCancion)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (codigoCancion.empty())
	{
		return recomendaciones;
	}

	if (grafoRecomendaciones.contarVertices() == 0)
	{
		construirGrafoRecomendaciones();
	}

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

	if (grafoRecomendaciones.contarVertices() == 0)
	{
		construirGrafoRecomendaciones();
	}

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
	construirGrafoRecomendaciones();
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
		construirGrafoRecomendaciones();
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
		construirGrafoRecomendaciones();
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
