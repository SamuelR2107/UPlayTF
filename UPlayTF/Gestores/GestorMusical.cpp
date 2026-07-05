#include "GestorMusical.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <direct.h>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>
#include <unordered_map>
#include <vector>
#include <windows.h>

using namespace std;

namespace
{
	const string FORMATO_PLAYLISTS_USUARIO = "UPLAY_PLAYLISTS_V1";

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

	string obtenerDirectorioEjecutable()
	{
		char rutaBuffer[MAX_PATH] = {};
		DWORD longitud = GetModuleFileNameA(nullptr, rutaBuffer, MAX_PATH);
		if (longitud == 0)
		{
			return ".";
		}

		string ruta(rutaBuffer, longitud);
		size_t posicionSeparador = ruta.find_last_of("\\/");
		if (posicionSeparador == string::npos)
		{
			return ".";
		}

		return ruta.substr(0, posicionSeparador);
	}

	string combinarRuta(const string& base, const string& segmento)
	{
		if (base.empty())
		{
			return segmento;
		}

		char ultimo = base[base.length() - 1];
		if (ultimo == '\\' || ultimo == '/')
		{
			return base + segmento;
		}

		return base + "\\" + segmento;
	}

	string obtenerDirectorioPadre(const string& ruta)
	{
		size_t posicionSeparador = ruta.find_last_of("\\/");
		if (posicionSeparador == string::npos)
		{
			return ruta;
		}

		return ruta.substr(0, posicionSeparador);
	}

	long long obtenerMarcaArchivo(const string& ruta)
	{
		struct _stat informacion {};
		if (_stat(ruta.c_str(), &informacion) != 0)
		{
			return -1;
		}

		return static_cast<long long>(informacion.st_mtime);
	}

	string resolverCarpetaDataBase()
	{
		string cursor = obtenerDirectorioEjecutable();
		for (int nivel = 0; nivel < 6 && !cursor.empty(); ++nivel)
		{
			const string proyectoDirecto = combinarRuta(cursor, "UPlayTF.vcxproj");
			const string carpetaProyecto = combinarRuta(cursor, "UPlayTF");
			const string proyectoAnidado = combinarRuta(carpetaProyecto, "UPlayTF.vcxproj");

			if (archivoExiste(proyectoDirecto))
			{
				return combinarRuta(cursor, "data");
			}

			if (archivoExiste(proyectoAnidado))
			{
				return combinarRuta(carpetaProyecto, "data");
			}

			const string padre = obtenerDirectorioPadre(cursor);
			if (padre == cursor)
			{
				break;
			}

			cursor = padre;
		}

		return combinarRuta(obtenerDirectorioEjecutable(), "data");
	}

	string obtenerRutaDataLegacyEjecutable(const string& nombreArchivo)
	{
		return combinarRuta(combinarRuta(obtenerDirectorioEjecutable(), "data"), nombreArchivo);
	}

	string obtenerRutaDataLegacyRelativa(const string& nombreArchivo)
	{
		return combinarRuta("data", nombreArchivo);
	}

	string resolverRutaDatosExistente(const string& rutaPrincipal, const string& nombreArchivo)
	{
		if (archivoExiste(rutaPrincipal))
		{
			return rutaPrincipal;
		}

		vector<string> candidatas;
		const string rutaLegacyEjecutable = obtenerRutaDataLegacyEjecutable(nombreArchivo);
		if (find(candidatas.begin(), candidatas.end(), rutaLegacyEjecutable) == candidatas.end())
		{
			candidatas.push_back(rutaLegacyEjecutable);
		}

		const string rutaLegacyRelativa = obtenerRutaDataLegacyRelativa(nombreArchivo);
		if (find(candidatas.begin(), candidatas.end(), rutaLegacyRelativa) == candidatas.end())
		{
			candidatas.push_back(rutaLegacyRelativa);
		}

		string mejorRuta = rutaPrincipal;
		long long mejorMarca = -1;

		for (size_t indice = 0; indice < candidatas.size(); ++indice)
		{
			const long long marca = obtenerMarcaArchivo(candidatas[indice]);
			if (marca > mejorMarca)
			{
				mejorMarca = marca;
				mejorRuta = candidatas[indice];
			}
		}

		return mejorRuta;
	}

	void trazaDebug(const string& mensaje)
	{
		System::Diagnostics::Debug::WriteLine(gcnew System::String(mensaje.c_str()));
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

	int convertirDuracionTextoASegundos(const string& texto)
	{
		if (texto.empty())
		{
			return 0;
		}

		const vector<string> partes = dividirTexto(texto, ':');
		try
		{
			if (partes.size() == 2)
			{
				return stoi(partes[0]) * 60 + stoi(partes[1]);
			}

			return stoi(texto);
		}
		catch (...)
		{
			return 0;
		}
	}

	bool existeCancionDuplicadaEnLista(
		const ListaSimple<Cancion>& canciones,
		const string& codigo,
		const string& titulo,
		const string& artista,
		const string& album)
	{
		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			const Cancion* existente = canciones.obtenerPorPosicion(indice);
			if (existente == nullptr)
			{
				continue;
			}

			if (!codigo.empty() && normalizarTexto(existente->getCodigo()) == normalizarTexto(codigo))
			{
				return true;
			}

			if (normalizarTexto(existente->getTitulo()) == normalizarTexto(titulo)
				&& normalizarTexto(existente->getArtista()) == normalizarTexto(artista)
				&& normalizarTexto(existente->getAlbum()) == normalizarTexto(album))
			{
				return true;
			}
		}

		return false;
	}

	struct SemillaRecomendacion
	{
		string codigo;
		string motivo;
		int bono;
	};

	void sumarPesoPreferencia(unordered_map<string, int>& mapa, const string& clave, int peso)
	{
		if (clave.empty() || peso <= 0)
		{
			return;
		}

		mapa[normalizarTexto(clave)] += peso;
	}

	int obtenerPesoPreferencia(const unordered_map<string, int>& mapa, const string& clave)
	{
		if (clave.empty())
		{
			return 0;
		}

		const auto encontrado = mapa.find(normalizarTexto(clave));
		return encontrado == mapa.end() ? 0 : encontrado->second;
	}

	void enriquecerPerfilCancion(
		const Cancion& cancion,
		int peso,
		unordered_map<string, int>& pesosGenero,
		unordered_map<string, int>& pesosArtista,
		unordered_map<string, int>& pesosAlbum)
	{
		sumarPesoPreferencia(pesosGenero, cancion.getGenero(), peso);
		sumarPesoPreferencia(pesosArtista, cancion.getArtista(), peso);
		sumarPesoPreferencia(pesosAlbum, cancion.getAlbum(), max(1, peso - 1));
	}

	void agregarSemillaUnica(
		vector<SemillaRecomendacion>& semillas,
		unordered_map<string, int>& codigosRegistrados,
		const string& codigo,
		const string& motivo,
		int bono)
	{
		if (codigo.empty())
		{
			return;
		}

		const string codigoNormalizado = normalizarTexto(codigo);
		if (codigosRegistrados.find(codigoNormalizado) != codigosRegistrados.end())
		{
			return;
		}

		codigosRegistrados[codigoNormalizado] = bono;
		semillas.push_back({ codigo, motivo, bono });
	}

	int obtenerVariacionSesion(const string& codigo)
	{
		static const int semillaSesion = []()
			{
				time_t ahora = time(nullptr);
				tm tiempoLocal{};
#ifdef _WIN32
				localtime_s(&tiempoLocal, &ahora);
#else
				tiempoLocal = *localtime(&ahora);
#endif
				return (tiempoLocal.tm_yday + 1) * 97 + (tiempoLocal.tm_hour * 31) + tiempoLocal.tm_min;
			}();

		unsigned int acumulado = static_cast<unsigned int>(semillaSesion);
		for (char caracter : codigo)
		{
			acumulado = (acumulado * 131u) + static_cast<unsigned char>(caracter);
		}

		return static_cast<int>(acumulado % 3u);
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

	ListaSimple<RelacionGrafo<Cancion>> relacionadas = grafoRecomendaciones.obtenerRelacionados(codigoBase);
	int agregadas = 0;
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
		++agregadas;
		if (agregadas >= 12)
		{
			break;
		}
	}
}

ListaSimple<RecomendacionCancion> GestorMusical::ordenarYLimitarRecomendaciones(
	const ListaSimple<RecomendacionCancion>& recomendaciones,
	int limite,
	bool priorizarPocoReproducidas,
	const ListaSimple<string>* codigosRecientes,
	bool evitarFavoritas)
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

			const int variacionIzquierda = obtenerVariacionSesion(izquierda.cancion.getCodigo());
			const int variacionDerecha = obtenerVariacionSesion(derecha.cancion.getCodigo());
			if (variacionIzquierda != variacionDerecha)
			{
				return variacionIzquierda > variacionDerecha;
			}

			if (izquierda.cancion.getReproducciones() != derecha.cancion.getReproducciones())
			{
				return priorizarPocoReproducidas
					? izquierda.cancion.getReproducciones() < derecha.cancion.getReproducciones()
					: izquierda.cancion.getReproducciones() > derecha.cancion.getReproducciones();
			}

			return izquierda.cancion.getTitulo() < derecha.cancion.getTitulo();
		});

	unordered_map<string, int> artistasSeleccionados;
	unordered_map<string, int> albumesSeleccionados;
	auto esReciente = [codigosRecientes, this](const string& codigo)
		{
			return codigosRecientes != nullptr && contieneCodigo(*codigosRecientes, codigo);
		};
	auto yaExiste = [&ordenadas](const string& codigo)
		{
			for (int indiceActual = 0; indiceActual < ordenadas.contar(); ++indiceActual)
			{
				RecomendacionCancion* actual = ordenadas.obtenerPorPosicion(indiceActual);
				if (actual != nullptr && GestorMusical::textosIguales(actual->cancion.getCodigo(), codigo))
				{
					return true;
				}
			}

			return false;
		};

	for (int fase = 0; fase < 3 && ordenadas.contar() < limite; ++fase)
	{
		for (size_t indice = 0; indice < datos.size() && ordenadas.contar() < limite; ++indice)
		{
			const RecomendacionCancion& candidata = datos[indice];
			if (yaExiste(candidata.cancion.getCodigo()))
			{
				continue;
			}

			if (fase == 0)
			{
				if (evitarFavoritas && candidata.cancion.getEsFavorita())
				{
					continue;
				}

				if (esReciente(candidata.cancion.getCodigo()))
				{
					continue;
				}
			}
			else if (fase == 1 && esReciente(candidata.cancion.getCodigo()))
			{
				continue;
			}

			const string artistaNormalizado = normalizarTexto(candidata.cancion.getArtista());
			const string albumNormalizado = normalizarTexto(candidata.cancion.getAlbum());
			const bool respetarDiversidad = fase < 2;
			if (respetarDiversidad)
			{
				if (!artistaNormalizado.empty() && artistasSeleccionados[artistaNormalizado] >= 2)
				{
					continue;
				}

				if (!albumNormalizado.empty() && albumesSeleccionados[albumNormalizado] >= 2)
				{
					continue;
				}
			}

			ordenadas.agregarFinal(candidata);
			if (!artistaNormalizado.empty())
			{
				++artistasSeleccionados[artistaNormalizado];
			}
			if (!albumNormalizado.empty())
			{
				++albumesSeleccionados[albumNormalizado];
			}
		}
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
	if (!grafoListo)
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
	const string rutaData = obtenerRutaData("");
	struct _stat informacion {};
	if (_stat(rutaData.c_str(), &informacion) != 0)
	{
		_mkdir(rutaData.c_str());
	}
}

string GestorMusical::obtenerRutaData(const string& nombreArchivo) const
{
	string rutaBase = obtenerDirectorioEjecutable() + "\\data";
	if (nombreArchivo.empty())
	{
		return rutaBase;
	}

	return rutaBase + "\\" + nombreArchivo;
}

string GestorMusical::obtenerRutaCancionesBase() const
{
	return obtenerRutaData("canciones.txt");
}

string GestorMusical::obtenerRutaPlaylistsUsuario() const
{
	return obtenerRutaData("playlists_usuario.txt");
}

bool GestorMusical::cargarCancionesDesdeArchivo()
{
	const string rutaPrincipal = obtenerRutaCancionesBase();
	const string rutaArchivo = resolverRutaDatosExistente(rutaPrincipal, "canciones.txt");
	trazaDebug("[Catalogo] Cargando canciones desde: " + rutaArchivo);
	trazaDebug("[Catalogo] Ruta principal de canciones: " + rutaPrincipal);
	trazaDebug("[Catalogo] Archivo encontrado al cargar: " + string(archivoExiste(rutaArchivo) ? "si" : "no"));

	ifstream archivo(rutaArchivo);
	if (!archivo.is_open())
	{
		trazaDebug("[Catalogo] No existe canciones.txt. Se usara dataset interno de respaldo.");
		return false;
	}

	canciones.limpiar();
	int cantidadCargadas = 0;
	int cantidadDuplicados = 0;
	int cantidadInvalidas = 0;
	string linea;

	while (getline(archivo, linea))
	{
		if (linea.empty())
		{
			continue;
		}

		const vector<string> campos = dividirTexto(linea, '|');
		if (campos.size() < 6)
		{
			++cantidadInvalidas;
			trazaDebug("[Catalogo] Linea invalida ignorada: " + linea);
			continue;
		}

		const string codigo = campos[0];
		const string titulo = campos[1];
		const string artista = campos[2];
		const string album = campos[3];
		const string genero = campos[4];
		const int duracionSegundos = convertirDuracionTextoASegundos(campos[5]);
		int anio = 0;

		if (campos.size() >= 7)
		{
			try
			{
				anio = stoi(campos[6]);
			}
			catch (...)
			{
				anio = 0;
			}
		}

		if (codigo.empty() || titulo.empty() || artista.empty() || album.empty() || genero.empty() || duracionSegundos <= 0)
		{
			++cantidadInvalidas;
			trazaDebug("[Catalogo] Linea mal formada ignorada: " + linea);
			continue;
		}

		if (existeCancionDuplicadaEnLista(canciones, codigo, titulo, artista, album))
		{
			++cantidadDuplicados;
			continue;
		}

		canciones.agregarFinal(Cancion(
			codigo,
			titulo,
			artista,
			album,
			genero,
			duracionSegundos,
			anio,
			0,
			"Assets/logo_uplay.png",
			"",
			false));
		++cantidadCargadas;
	}

	trazaDebug("[Catalogo] Canciones cargadas desde TXT: " + to_string(cantidadCargadas));
	trazaDebug("[Catalogo] Duplicados ignorados: " + to_string(cantidadDuplicados));
	trazaDebug("[Catalogo] Lineas invalidas ignoradas: " + to_string(cantidadInvalidas));

	if (cantidadCargadas <= 0)
	{
		canciones.limpiar();
		trazaDebug("[Catalogo] canciones.txt no tiene contenido valido. Se usara dataset interno de respaldo.");
		return false;
	}

	if (!textosIguales(rutaArchivo, rutaPrincipal))
	{
		trazaDebug("[Catalogo] Migrando canciones al archivo principal: " + rutaPrincipal);
		guardarCancionesBaseEnArchivo();
	}

	return true;
}

void GestorMusical::guardarCancionesBaseEnArchivo()
{
	asegurarCarpetaData();
	const string rutaArchivo = obtenerRutaCancionesBase();
	ofstream archivo(rutaArchivo);
	if (!archivo.is_open())
	{
		trazaDebug("[Catalogo] No se pudo crear canciones.txt en: " + rutaArchivo);
		return;
	}

	int cantidadGuardadas = 0;
	for (int indice = 0; indice < canciones.contar(); ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion == nullptr)
		{
			continue;
		}

		archivo
			<< cancion->getCodigo() << "|"
			<< cancion->getTitulo() << "|"
			<< cancion->getArtista() << "|"
			<< cancion->getAlbum() << "|"
			<< cancion->getGenero() << "|"
			<< cancion->convertirDuracionTexto() << "|"
			<< cancion->getAnio()
			<< '\n';
		++cantidadGuardadas;
	}

	archivo.flush();
	trazaDebug("[Catalogo] canciones.txt guardado en: " + rutaArchivo);
	trazaDebug("[Catalogo] Total canciones exportadas: " + to_string(cantidadGuardadas));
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
	const string rutaArchivo = obtenerRutaPlaylistsUsuario();
	trazaDebug("[Playlists] Guardando playlists en: " + rutaArchivo);

	ofstream archivo(rutaArchivo);
	if (!archivo.is_open())
	{
		trazaDebug("[Playlists] No se pudo abrir el archivo para guardar playlists.");
		return;
	}

	archivo << FORMATO_PLAYLISTS_USUARIO << '\n';
	int cantidadPlaylistsGuardadas = 0;
	int cantidadCancionesGuardadas = 0;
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
		++cantidadPlaylistsGuardadas;
		trazaDebug("[Playlists] Guardando playlist: " + playlist->getNombre());

		ListaDoble<Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indiceCancion = 0; indiceCancion < cancionesPlaylist.contar(); ++indiceCancion)
		{
			Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indiceCancion);
			if (cancion != nullptr)
			{
				archivo << "CANCION|" << playlist->getCodigo() << "|" << cancion->getCodigo() << '\n';
				++cantidadCancionesGuardadas;
			}
		}

		archivo << "ENDPLAYLIST" << '\n';
	}

	archivo.flush();
	trazaDebug("[Playlists] Archivo guardado. Existe: " + string(archivoExiste(rutaArchivo) ? "si" : "no"));
	trazaDebug("[Playlists] Playlists guardadas: " + to_string(cantidadPlaylistsGuardadas)
		+ " | Canciones guardadas: " + to_string(cantidadCancionesGuardadas));
}

bool GestorMusical::cargarPlaylists()
{
	const string rutaPrincipal = obtenerRutaPlaylistsUsuario();
	const string rutaArchivo = resolverRutaDatosExistente(rutaPrincipal, "playlists_usuario.txt");
	trazaDebug("[Playlists] Cargando playlists desde: " + rutaArchivo);
	trazaDebug("[Playlists] Ruta principal de playlists: " + rutaPrincipal);
	trazaDebug("[Playlists] Archivo encontrado al cargar: " + string(archivoExiste(rutaArchivo) ? "si" : "no"));
	trazaDebug("[Playlists] Total playlists en memoria antes de cargar: " + to_string(playlists.contar()));

	ifstream archivo(rutaArchivo);
	if (!archivo.is_open())
	{
		trazaDebug("[Playlists] No existe archivo de playlists. Se conservan playlists actuales.");
		return false;
	}

	ListaSimple<Playlist> playlistsCargadas;
	int cantidadPlaylistsCargadas = 0;
	int cantidadCancionesCargadas = 0;
	bool formatoValido = false;
	bool contieneContenidoValido = false;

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

		if (campos[0] == FORMATO_PLAYLISTS_USUARIO)
		{
			formatoValido = true;
			continue;
		}

		if (campos[0] == "PLAYLIST" && campos.size() >= 3)
		{
			contieneContenidoValido = true;
			const string codigoPlaylist = campos[1];
			const string nombrePlaylist = campos[2];
			const string descripcionPlaylist = campos.size() >= 4 ? campos[3] : "";
			playlistActual = nullptr;
			for (int indicePlaylist = 0; indicePlaylist < playlistsCargadas.contar(); ++indicePlaylist)
			{
				Playlist* existente = playlistsCargadas.obtenerPorPosicion(indicePlaylist);
				if (existente != nullptr
					&& (textosIguales(existente->getCodigo(), codigoPlaylist) || textosIguales(existente->getNombre(), nombrePlaylist)))
				{
					playlistActual = existente;
					break;
				}
			}

			if (playlistActual == nullptr)
			{
				playlistsCargadas.agregarFinal(Playlist(codigoPlaylist, nombrePlaylist, descripcionPlaylist));
				playlistActual = playlistsCargadas.obtenerPorPosicion(playlistsCargadas.contar() - 1);
				++cantidadPlaylistsCargadas;
				trazaDebug("[Playlists] Playlist cargada: " + nombrePlaylist);
			}
			continue;
		}

		if (campos[0] == "CANCION" && campos.size() >= 3)
		{
			contieneContenidoValido = true;
			Playlist* playlistDestino = playlistActual;
			if (playlistDestino == nullptr || !textosIguales(playlistDestino->getCodigo(), campos[1]))
			{
				for (int indicePlaylist = 0; indicePlaylist < playlistsCargadas.contar(); ++indicePlaylist)
				{
					Playlist* existente = playlistsCargadas.obtenerPorPosicion(indicePlaylist);
					if (existente != nullptr && textosIguales(existente->getCodigo(), campos[1]))
					{
						playlistDestino = existente;
						break;
					}
				}
			}

			Cancion* cancion = buscarCancionPorCodigoInterno(campos[2]);
			if (playlistDestino != nullptr && cancion != nullptr)
			{
				if (playlistDestino->agregarCancion(*cancion))
				{
					++cantidadCancionesCargadas;
				}
			}
			continue;
		}

		if (campos[0] == "ENDPLAYLIST")
		{
			playlistActual = nullptr;
		}
	}

	if (formatoValido)
	{
		playlists = playlistsCargadas;
		sincronizarPlaylistsConCanciones();
		trazaDebug("[Playlists] Playlists cargadas: " + to_string(cantidadPlaylistsCargadas)
			+ " | Canciones cargadas: " + to_string(cantidadCancionesCargadas));

		if (!textosIguales(rutaArchivo, rutaPrincipal))
		{
			trazaDebug("[Playlists] Migrando playlists al archivo principal: " + rutaPrincipal);
			guardarPlaylists();
		}
		return true;
	}

	if (contieneContenidoValido && cantidadPlaylistsCargadas > 0)
	{
		playlists = playlistsCargadas;
		sincronizarPlaylistsConCanciones();
		trazaDebug("[Playlists] Archivo legado cargado sin encabezado. Se migra al nuevo formato.");
		guardarPlaylists();
		return true;
	}

	trazaDebug("[Playlists] Archivo sin playlists validas. Se conservan playlists actuales.");
	return false;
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
	asegurarCarpetaData();

	const bool cancionesCargadasDesdeArchivo = cargarCancionesDesdeArchivo();
	if (!cancionesCargadasDesdeArchivo)
	{
		trazaDebug("[Catalogo] Se cargara el dataset interno de respaldo y se exportara a canciones.txt.");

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
	agregarCancionDemo("C064", "Kawa", "Alvaro Diaz", "Sayonara", "Urbano", 146, 2024, 54);
	agregarCancionDemo("C065", "Gatitas Sandungueras Vol 1", "Alvaro Diaz", "Sayonara", "Urbano", 213, 2024, 49);
	agregarCancionDemo("C066", "PLN", "Alvaro Diaz", "Sayonara", "Urbano", 176, 2024, 28);
	agregarCancionDemo("C067", "Fatal Fantassy", "Alvaro Diaz", "Sayonara", "Urbano", 225, 2024, 34);
	agregarCancionDemo("C068", "SICHEF", "Alvaro Diaz", "Omakase", "Urbano", 194, 2023, 22);
	agregarCancionDemo("C069", "MDF", "Alvaro Diaz", "Omakase", "Urbano", 181, 2023, 14);
	agregarCancionDemo("C070", "SELEDA", "Alvaro Diaz", "Omakase", "Urbano", 203, 2023, 17);
	agregarCancionDemo("C071", "BIMEL", "Alvaro Diaz", "Omakase", "Urbano", 188, 2023, 12);
	agregarCancionDemo("C072", "Pienso En Ti", "Alvaro Diaz", "Omakase", "Urbano", 226, 2023, 25);
	agregarCancionDemo("C073", "Perdiste El Emmy", "Alvaro Diaz", "Omakase", "Urbano", 242, 2023, 18);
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
	agregarCancionDemo("C119", "Welcome To New York", "Taylor Swift", "1989", "Pop", 212, 2014, 18);
	agregarCancionDemo("C120", "All You Had To Do Was Stay", "Taylor Swift", "1989", "Pop", 193, 2014, 11);
	agregarCancionDemo("C121", "I Wish You Would", "Taylor Swift", "1989", "Pop", 207, 2014, 14);
	agregarCancionDemo("C122", "Bad Blood", "Taylor Swift", "1989", "Pop", 211, 2014, 20);
	agregarCancionDemo("C123", "How You Get The Girl", "Taylor Swift", "1989", "Pop", 247, 2014, 8);
	agregarCancionDemo("C124", "This Love", "Taylor Swift", "1989", "Pop", 250, 2014, 13);
	agregarCancionDemo("C125", "I Know Places", "Taylor Swift", "1989", "Pop", 195, 2014, 9);
	agregarCancionDemo("C126", "Future Nostalgia", "Dua Lipa", "Future Nostalgia", "Pop", 184, 2020, 17);
	agregarCancionDemo("C127", "Pretty Please", "Dua Lipa", "Future Nostalgia", "Pop", 194, 2020, 10);
	agregarCancionDemo("C128", "Good in Bed", "Dua Lipa", "Future Nostalgia", "Pop", 219, 2020, 9);
	agregarCancionDemo("C129", "Boys Will Be Boys", "Dua Lipa", "Future Nostalgia", "Pop", 166, 2020, 6);
	agregarCancionDemo("C130", "Were Good", "Dua Lipa", "Future Nostalgia", "Pop", 165, 2021, 15);
	agregarCancionDemo("C131", "Fever", "Dua Lipa", "Future Nostalgia", "Pop", 156, 2020, 12);
	agregarCancionDemo("C132", "1 step forward, 3 steps back", "Olivia Rodrigo", "SOUR", "Pop Rock", 163, 2021, 12);
	agregarCancionDemo("C133", "enough for you", "Olivia Rodrigo", "SOUR", "Pop Rock", 202, 2021, 10);
	agregarCancionDemo("C134", "happier", "Olivia Rodrigo", "SOUR", "Pop Rock", 176, 2021, 15);
	agregarCancionDemo("C135", "jealousy, jealousy", "Olivia Rodrigo", "SOUR", "Pop Rock", 173, 2021, 11);
	agregarCancionDemo("C136", "hope ur ok", "Olivia Rodrigo", "SOUR", "Pop Rock", 210, 2021, 7);
	agregarCancionDemo("C137", "Eraser", "Ed Sheeran", "Divide", "Pop", 227, 2017, 13);
	agregarCancionDemo("C138", "Hearts Dont Break Around Here", "Ed Sheeran", "Divide", "Pop", 248, 2017, 10);
	agregarCancionDemo("C139", "What Do I Know?", "Ed Sheeran", "Divide", "Pop", 237, 2017, 12);
	agregarCancionDemo("C140", "How Would You Feel", "Ed Sheeran", "Divide", "Pop", 281, 2017, 9);
	agregarCancionDemo("C141", "Supermarket Flowers", "Ed Sheeran", "Divide", "Pop", 221, 2017, 16);
	agregarCancionDemo("C142", "Save Myself", "Ed Sheeran", "Divide", "Pop", 247, 2017, 8);
	agregarCancionDemo("C143", "I Dont Know Why", "Imagine Dragons", "Evolve", "Pop Rock", 190, 2017, 11);
	agregarCancionDemo("C144", "Ill Make It Up To You", "Imagine Dragons", "Evolve", "Pop Rock", 262, 2017, 7);
	agregarCancionDemo("C145", "Yesterday", "Imagine Dragons", "Evolve", "Pop Rock", 205, 2017, 8);
	agregarCancionDemo("C146", "Mouth Of The River", "Imagine Dragons", "Evolve", "Pop Rock", 221, 2017, 6);
	agregarCancionDemo("C147", "Start Over", "Imagine Dragons", "Evolve", "Pop Rock", 186, 2017, 5);
	agregarCancionDemo("C148", "Dancing In The Dark", "Imagine Dragons", "Evolve", "Pop Rock", 233, 2017, 4);
	agregarCancionDemo("C149", "Alone Again", "The Weeknd", "After Hours", "Pop", 250, 2020, 14);
	agregarCancionDemo("C150", "Too Late", "The Weeknd", "After Hours", "Pop", 239, 2020, 12);
	agregarCancionDemo("C151", "Hardest To Love", "The Weeknd", "After Hours", "Pop", 211, 2020, 9);
	agregarCancionDemo("C152", "Scared To Live", "The Weeknd", "After Hours", "Pop", 191, 2020, 11);
	agregarCancionDemo("C153", "Snowchild", "The Weeknd", "After Hours", "Pop", 247, 2020, 8);
	agregarCancionDemo("C154", "Escape From LA", "The Weeknd", "After Hours", "Pop", 356, 2020, 7);
	agregarCancionDemo("C155", "Heartless", "The Weeknd", "After Hours", "Pop", 198, 2020, 17);
	agregarCancionDemo("C156", "Faith", "The Weeknd", "After Hours", "Pop", 283, 2020, 6);
	agregarCancionDemo("C157", "In Your Eyes", "The Weeknd", "After Hours", "Pop", 238, 2020, 10);
	agregarCancionDemo("C158", "After Hours", "The Weeknd", "After Hours", "Pop", 361, 2020, 13);
	agregarCancionDemo("C159", "Music For A Sushi Restaurant", "Harry Styles", "Harry's House", "Pop", 194, 2022, 12);
	agregarCancionDemo("C160", "Late Night Talking", "Harry Styles", "Harry's House", "Pop", 178, 2022, 17);
	agregarCancionDemo("C161", "Grapejuice", "Harry Styles", "Harry's House", "Pop", 191, 2022, 9);
	agregarCancionDemo("C162", "Daylight", "Harry Styles", "Harry's House", "Pop", 165, 2022, 8);
	agregarCancionDemo("C163", "Little Freak", "Harry Styles", "Harry's House", "Pop", 202, 2022, 11);
	agregarCancionDemo("C164", "Matilda", "Harry Styles", "Harry's House", "Pop", 245, 2022, 10);
	agregarCancionDemo("C165", "Cinema", "Harry Styles", "Harry's House", "Pop", 244, 2022, 7);
	agregarCancionDemo("C166", "Daydreaming", "Harry Styles", "Harry's House", "Pop", 187, 2022, 6);
	agregarCancionDemo("C167", "Keep Driving", "Harry Styles", "Harry's House", "Pop", 140, 2022, 5);
	agregarCancionDemo("C168", "Satellite", "Harry Styles", "Harry's House", "Pop", 219, 2022, 8);
	agregarCancionDemo("C169", "Death On Two Legs", "Queen", "A Night at the Opera", "Rock", 223, 1975, 10);
	agregarCancionDemo("C170", "Lazing On A Sunday Afternoon", "Queen", "A Night at the Opera", "Rock", 68, 1975, 4);
	agregarCancionDemo("C171", "Im In Love With My Car", "Queen", "A Night at the Opera", "Rock", 185, 1975, 7);
	agregarCancionDemo("C172", "Youre My Best Friend", "Queen", "A Night at the Opera", "Rock", 171, 1975, 14);
	agregarCancionDemo("C173", "39", "Queen", "A Night at the Opera", "Rock", 210, 1975, 6);
	agregarCancionDemo("C174", "Sweet Lady", "Queen", "A Night at the Opera", "Rock", 241, 1975, 5);
	agregarCancionDemo("C175", "Seaside Rendezvous", "Queen", "A Night at the Opera", "Rock", 134, 1975, 4);
	agregarCancionDemo("C176", "The Prophets Song", "Queen", "A Night at the Opera", "Rock", 494, 1975, 5);
	agregarCancionDemo("C177", "Love Of My Life", "Queen", "A Night at the Opera", "Rock", 219, 1975, 16);
	agregarCancionDemo("C178", "Good Company", "Queen", "A Night at the Opera", "Rock", 204, 1975, 4);
	agregarCancionDemo("C179", "En El Septimo Dia", "Soda Stereo", "Cancion Animal", "Rock", 173, 1990, 7);
	agregarCancionDemo("C180", "Un Millon De Anos Luz", "Soda Stereo", "Cancion Animal", "Rock", 181, 1990, 8);
	agregarCancionDemo("C181", "Cancion Animal", "Soda Stereo", "Cancion Animal", "Rock", 250, 1990, 6);
	agregarCancionDemo("C182", "1990", "Soda Stereo", "Cancion Animal", "Rock", 212, 1990, 5);
	agregarCancionDemo("C183", "Sueles Dejarme Solo", "Soda Stereo", "Cancion Animal", "Rock", 219, 1990, 4);
	agregarCancionDemo("C184", "Hombre Al Agua", "Soda Stereo", "Cancion Animal", "Rock", 241, 1990, 7);
	agregarCancionDemo("C185", "Entre Canibales", "Soda Stereo", "Cancion Animal", "Rock", 276, 1990, 9);
	agregarCancionDemo("C186", "Te Para Tres", "Soda Stereo", "Cancion Animal", "Rock", 392, 1990, 15);
	agregarCancionDemo("C187", "Cae El Sol", "Soda Stereo", "Cancion Animal", "Rock", 232, 1990, 6);
	agregarCancionDemo("C188", "Final Caja Negra", "Soda Stereo", "Signos", "Rock", 317, 1986, 8);
	agregarCancionDemo("C189", "Moscow Mule", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 246, 2022, 18);
	agregarCancionDemo("C190", "Despues De La Playa", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 230, 2022, 11);
	agregarCancionDemo("C191", "Me Porto Bonito", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 178, 2022, 19);
	agregarCancionDemo("C192", "Titi Me Pregunto", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 243, 2022, 17);
	agregarCancionDemo("C193", "Un Ratito", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 176, 2022, 8);
	agregarCancionDemo("C194", "Yo No Soy Celoso", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 211, 2022, 7);
	agregarCancionDemo("C195", "Tarot", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 237, 2022, 13);
	agregarCancionDemo("C196", "Neverita", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 174, 2022, 10);
	agregarCancionDemo("C197", "La Corriente", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 198, 2022, 9);
	agregarCancionDemo("C198", "Efecto", "Bad Bunny", "Un Verano Sin Ti", "Urbano", 213, 2022, 14);
	agregarCancionDemo("C199", "Nadie Sabe", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 228, 2023, 12);
	agregarCancionDemo("C200", "Fina", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 217, 2023, 9);
	agregarCancionDemo("C201", "Hibiki", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 205, 2023, 10);
	agregarCancionDemo("C202", "Mr. October", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 231, 2023, 7);
	agregarCancionDemo("C203", "Mercedes Carota", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 190, 2023, 6);
	agregarCancionDemo("C204", "Cybertruck", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 201, 2023, 6);
	agregarCancionDemo("C205", "Vou 787", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 214, 2023, 8);
	agregarCancionDemo("C206", "Seda", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 220, 2023, 8);
	agregarCancionDemo("C207", "Gracias Por Nada", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 201, 2023, 5);
	agregarCancionDemo("C208", "Baby Nueva", "Bad Bunny", "Nadie Sabe Lo Que Va A Pasar Manana", "Urbano", 223, 2023, 11);
	agregarCancionDemo("C209", "New Kid In Town", "Eagles", "Hotel California", "Rock", 305, 1976, 10);
	agregarCancionDemo("C210", "Life In The Fast Lane", "Eagles", "Hotel California", "Rock", 286, 1976, 13);
	agregarCancionDemo("C211", "Wasted Time", "Eagles", "Hotel California", "Rock", 295, 1976, 7);
	agregarCancionDemo("C212", "Victim Of Love", "Eagles", "Hotel California", "Rock", 249, 1976, 5);
	agregarCancionDemo("C213", "Pretty Maids All In A Row", "Eagles", "Hotel California", "Rock", 240, 1976, 4);
	agregarCancionDemo("C214", "Try And Love Again", "Eagles", "Hotel California", "Rock", 321, 1976, 6);
	agregarCancionDemo("C215", "The Last Resort", "Eagles", "Hotel California", "Rock", 448, 1976, 4);
	agregarCancionDemo("C216", "Dont Forget Where You Belong", "One Direction", "Midnight Memories", "Pop", 241, 2013, 10);
	agregarCancionDemo("C217", "Happily", "One Direction", "Midnight Memories", "Pop", 176, 2013, 11);
	agregarCancionDemo("C218", "Right Now", "One Direction", "Midnight Memories", "Pop", 201, 2013, 8);
	agregarCancionDemo("C219", "Little Black Dress", "One Direction", "Midnight Memories", "Pop", 187, 2013, 7);
	agregarCancionDemo("C220", "Through The Dark", "One Direction", "Midnight Memories", "Pop", 235, 2013, 9);
	agregarCancionDemo("C221", "Habit", "Louis Tomlinson", "Walls", "Pop Rock", 231, 2020, 6);
	agregarCancionDemo("C222", "Always You", "Louis Tomlinson", "Walls", "Pop Rock", 190, 2020, 9);
	agregarCancionDemo("C223", "Fearless", "Louis Tomlinson", "Walls", "Pop Rock", 222, 2020, 5);
	agregarCancionDemo("C224", "Defenceless", "Louis Tomlinson", "Walls", "Pop Rock", 223, 2020, 7);
	agregarCancionDemo("C225", "Only The Brave", "Louis Tomlinson", "Walls", "Pop Rock", 104, 2020, 4);
	agregarCancionDemo("C226", "Cuando Nadie Ve", "Morat", "Balas Perdidas", "Pop Latino", 204, 2018, 10);
	agregarCancionDemo("C227", "Punto Y Aparte", "Morat", "Balas Perdidas", "Pop Latino", 208, 2018, 8);
	agregarCancionDemo("C228", "Mi Suerte", "Morat", "Balas Perdidas", "Pop Latino", 198, 2018, 11);
	agregarCancionDemo("C229", "El Embrujo", "Morat", "Balas Perdidas", "Pop Latino", 219, 2018, 6);
	agregarCancionDemo("C230", "Primeras Veces", "Morat", "Balas Perdidas", "Pop Latino", 207, 2018, 7);
	agregarCancionDemo("C231", "Yo No Merezco Volver", "Morat", "Balas Perdidas", "Pop Latino", 214, 2018, 5);
	agregarCancionDemo("C232", "Maldita Costumbre", "Morat", "Balas Perdidas", "Pop Latino", 211, 2018, 6);
	agregarCancionDemo("C233", "Algunas Horas", "Morat", "Balas Perdidas", "Pop Latino", 197, 2018, 4);
	agregarCancionDemo("C234", "Amor Con Hielo", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 211, 2016, 8);
	agregarCancionDemo("C235", "Cuanto Me Duele", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 205, 2016, 7);
	agregarCancionDemo("C236", "Una Vez Mas", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 214, 2016, 6);
	agregarCancionDemo("C237", "Mil Tormentas", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 223, 2016, 5);
	agregarCancionDemo("C238", "La Ultima Vez", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 216, 2016, 6);
	agregarCancionDemo("C239", "Ladrona", "Morat", "Sobre El Amor Y Sus Efectos Secundarios", "Pop Latino", 210, 2016, 7);
	agregarCancionDemo("C240", "Si Ayer Fuera Hoy", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 192, 2022, 9);
	agregarCancionDemo("C241", "Paris", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 211, 2022, 10);
	agregarCancionDemo("C242", "Valen Mas", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 203, 2022, 7);
	agregarCancionDemo("C243", "Las Cometas Siempre Vuelan En Agosto", "Morat", "Si Ayer Fuera Hoy", "Pop Latino", 251, 2022, 5);
	agregarCancionDemo("C244", "Wanda", "Quevedo", "Donde Quiero Estar", "Urbano", 201, 2023, 9);
	agregarCancionDemo("C245", "Luces Azules", "Quevedo", "Donde Quiero Estar", "Urbano", 196, 2023, 8);
	agregarCancionDemo("C246", "Punto G", "Quevedo", "Donde Quiero Estar", "Urbano", 204, 2023, 7);
	agregarCancionDemo("C247", "Yatekomo", "Quevedo", "Donde Quiero Estar", "Urbano", 189, 2023, 6);
	agregarCancionDemo("C248", "Pide", "Mora", "Estrella", "Urbano", 207, 2023, 9);
	agregarCancionDemo("C249", "Un Deseo", "Mora", "Estrella", "Urbano", 219, 2023, 8);
	agregarCancionDemo("C250", "Como Has Estau?", "Mora", "Estrella", "Urbano", 213, 2023, 7);
	agregarCancionDemo("C251", "Modelito", "Mora", "Estrella", "Urbano", 196, 2023, 6);
	agregarCancionDemo("C252", "Cositas", "Mora", "Estrella", "Urbano", 204, 2023, 5);
	agregarCancionDemo("C253", "Faltas Tu", "Mora", "Estrella", "Urbano", 221, 2023, 6);
		guardarCancionesBaseEnArchivo();
		trazaDebug("[Catalogo] canciones.txt creado por primera vez desde el dataset interno.");
	}

	actualizarFavoritosInternos();
	reconstruirIndiceBusquedaRapida();
	cargarEstadoCanciones();

	const bool playlistsCargadasDesdeArchivo = cargarPlaylists();
	if (!playlistsCargadasDesdeArchivo)
	{
		trazaDebug("[Playlists] No hay archivo valido. Se crean playlists iniciales por defecto.");
		cargarPlaylistsIniciales();
		sincronizarPlaylistsConCanciones();
		guardarPlaylists();
	}

	cargarHistorial();
	actualizarFavoritosInternos();
	sincronizarPlaylistsConCanciones();
	rankingListo = false;
	rankingDesactualizado = true;
	arbolReproduccionesListo = false;
	arbolReproduccionesDesactualizado = true;
	grafoListo = false;
	recomendacionesDesactualizadas = true;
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

	vector<Cancion> catalogo;
	catalogo.reserve(canciones.contar());
	unordered_map<string, vector<int>> porArtista;
	unordered_map<string, vector<int>> porGenero;
	unordered_map<string, vector<int>> porAlbum;

	canciones.paraCada([&](Cancion& cancion)
		{
			const int indice = static_cast<int>(catalogo.size());
			catalogo.push_back(cancion);
			grafoRecomendaciones.agregarVertice(cancion);

			const string artistaClave = normalizarTexto(cancion.getArtista());
			const string generoClave = normalizarTexto(cancion.getGenero());
			const string albumClave = normalizarTexto(cancion.getAlbum());

			if (!artistaClave.empty())
			{
				porArtista[artistaClave].push_back(indice);
			}
			if (!generoClave.empty())
			{
				porGenero[generoClave].push_back(indice);
			}
			if (!albumClave.empty())
			{
				porAlbum[albumClave].push_back(indice);
			}
		});

	auto conectarGrupo = [&](const vector<int>& indices, const string& motivo)
		{
			for (size_t indiceA = 0; indiceA < indices.size(); ++indiceA)
			{
				for (size_t indiceB = indiceA + 1; indiceB < indices.size(); ++indiceB)
				{
					const Cancion& cancionA = catalogo[indices[indiceA]];
					const Cancion& cancionB = catalogo[indices[indiceB]];
					agregarRelacionCanciones(cancionA.getCodigo(), cancionB.getCodigo(), motivo);
				}
			}
		};

	for (const auto& grupo : porArtista)
	{
		if (grupo.second.size() > 1)
		{
			conectarGrupo(grupo.second, "mismo artista");
		}
	}

	for (const auto& grupo : porGenero)
	{
		if (grupo.second.size() > 1)
		{
			conectarGrupo(grupo.second, "mismo genero");
		}
	}

	for (const auto& grupo : porAlbum)
	{
		if (grupo.second.size() > 1)
		{
			conectarGrupo(grupo.second, "mismo album");
		}
	}

	playlists.paraCada([&](Playlist& playlist)
		{
			vector<string> codigosPlaylist;
			codigosPlaylist.reserve(playlist.obtenerCanciones().contar());

			playlist.obtenerCanciones().paraCada([&](Cancion& cancion)
				{
					if (!cancion.getCodigo().empty())
					{
						bool yaExiste = false;
						for (const string& codigoActual : codigosPlaylist)
						{
							if (textosIguales(codigoActual, cancion.getCodigo()))
							{
								yaExiste = true;
								break;
							}
						}

						if (!yaExiste)
						{
							codigosPlaylist.push_back(cancion.getCodigo());
						}
					}
				});

			for (size_t indiceA = 0; indiceA < codigosPlaylist.size(); ++indiceA)
			{
				for (size_t indiceB = indiceA + 1; indiceB < codigosPlaylist.size(); ++indiceB)
				{
					agregarRelacionCanciones(codigosPlaylist[indiceA], codigosPlaylist[indiceB], "misma playlist");
				}
			}
		});

	grafoListo = true;
}

ListaSimple<RecomendacionCancion> GestorMusical::obtenerRecomendacionesPorCancion(const string& codigoCancion)
{
	ListaSimple<RecomendacionCancion> recomendaciones;
	if (codigoCancion.empty())
	{
		return recomendaciones;
	}

	asegurarGrafoActualizado();

	ListaSimple<RelacionGrafo<Cancion>> relacionados = grafoRecomendaciones.obtenerRelacionados(codigoCancion);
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

	unordered_map<string, int> pesosGenero;
	unordered_map<string, int> pesosArtista;
	unordered_map<string, int> pesosAlbum;
	unordered_map<string, int> semillasRegistradas;
	vector<SemillaRecomendacion> semillas;
	ListaSimple<string> recientesExcluir;
	ListaSimple<string> excluidos;
	const int maxSemillas = 10;
	const int limiteAcumulado = max(limite * 3, 18);

	if (hayCancionActual)
	{
		enriquecerPerfilCancion(cancionActual, 7, pesosGenero, pesosArtista, pesosAlbum);
		agregarSemillaUnica(semillas, semillasRegistradas, cancionActual.getCodigo(), "por tu reproduccion actual", 5);
		recientesExcluir.agregarFinal(cancionActual.getCodigo());
		agregarCodigoUnico(excluidos, cancionActual.getCodigo());
	}

	for (int indice = 0; indice < favoritos.contar() && indice < 6; ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita != nullptr)
		{
			enriquecerPerfilCancion(*favorita, 6, pesosGenero, pesosArtista, pesosAlbum);
			if (static_cast<int>(semillas.size()) < maxSemillas)
			{
				agregarSemillaUnica(semillas, semillasRegistradas, favorita->getCodigo(), "por tus favoritos", 6);
			}
			agregarCodigoUnico(excluidos, favorita->getCodigo());
		}
	}

	ListaSimple<Reproduccion> ultimas = obtenerUltimasReproducciones(20);
	for (int indice = 0; indice < ultimas.contar(); ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion == nullptr)
		{
			continue;
		}

		Cancion* cancionBase = buscarCancionPorCodigoInterno(reproduccion->getCodigoCancion());
		if (cancionBase == nullptr)
		{
			continue;
		}

		const int pesoHistorial = indice < 5 ? 5 : 3;
		enriquecerPerfilCancion(*cancionBase, pesoHistorial, pesosGenero, pesosArtista, pesosAlbum);
		if (indice < 5)
		{
			recientesExcluir.agregarFinal(cancionBase->getCodigo());
			agregarCodigoUnico(excluidos, cancionBase->getCodigo());
		}
		if (static_cast<int>(semillas.size()) < maxSemillas)
		{
			agregarSemillaUnica(
				semillas,
				semillasRegistradas,
				cancionBase->getCodigo(),
				indice < 5 ? "por tu historial reciente" : "por tu historial",
				indice < 5 ? 5 : 4);
		}
	}

	int cancionesPlaylistsConsideradas = 0;
	for (int indicePlaylist = 0; indicePlaylist < playlists.contar() && cancionesPlaylistsConsideradas < 12; ++indicePlaylist)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indicePlaylist);
		if (playlist == nullptr)
		{
			continue;
		}

		ListaDoble<Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indiceCancion = 0; indiceCancion < cancionesPlaylist.contar() && cancionesPlaylistsConsideradas < 12; ++indiceCancion)
		{
			Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indiceCancion);
			if (cancion != nullptr)
			{
				enriquecerPerfilCancion(*cancion, 2, pesosGenero, pesosArtista, pesosAlbum);
				if (static_cast<int>(semillas.size()) < maxSemillas)
				{
					agregarSemillaUnica(semillas, semillasRegistradas, cancion->getCodigo(), "por tus playlists", 3);
				}
				agregarCodigoUnico(excluidos, cancion->getCodigo());
				++cancionesPlaylistsConsideradas;
			}
		}
	}

	for (const SemillaRecomendacion& semilla : semillas)
	{
		if (acumuladas.contar() >= limiteAcumulado)
		{
			break;
		}

		acumularRelacionadasDesdeBase(acumuladas, excluidos, semilla.codigo, semilla.motivo, semilla.bono);
	}

	for (int indice = 0; indice < acumuladas.contar(); ++indice)
	{
		RecomendacionCancion* recomendacion = acumuladas.obtenerPorPosicion(indice);
		if (recomendacion == nullptr)
		{
			continue;
		}

		recomendacion->cancion.setEsFavorita(esFavoritaPorCodigo(recomendacion->cancion.getCodigo()));
		const int pesoGenero = min(3, obtenerPesoPreferencia(pesosGenero, recomendacion->cancion.getGenero()) / 4);
		const int pesoArtista = min(3, obtenerPesoPreferencia(pesosArtista, recomendacion->cancion.getArtista()) / 4);
		const int pesoAlbum = min(2, obtenerPesoPreferencia(pesosAlbum, recomendacion->cancion.getAlbum()) / 4);
		recomendacion->puntaje += pesoGenero + pesoArtista + pesoAlbum;

		if (contieneCodigo(recientesExcluir, recomendacion->cancion.getCodigo()))
		{
			recomendacion->puntaje -= 6;
		}
	}

	for (int indice = 0; indice < canciones.contar() && acumuladas.contar() < limiteAcumulado; ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion == nullptr || contieneCodigo(excluidos, cancion->getCodigo()))
		{
			continue;
		}

		const int pesoGenero = min(3, obtenerPesoPreferencia(pesosGenero, cancion->getGenero()) / 4);
		const int pesoArtista = min(3, obtenerPesoPreferencia(pesosArtista, cancion->getArtista()) / 4);
		const int pesoAlbum = min(2, obtenerPesoPreferencia(pesosAlbum, cancion->getAlbum()) / 4);
		const int puntajeBase = pesoGenero + pesoArtista + pesoAlbum;
		if (puntajeBase <= 0)
		{
			continue;
		}

		int puntajeFinal = puntajeBase + (cancion->getReproducciones() <= 6 ? 2 : 0) - (cancion->getReproducciones() > 25 ? 2 : 0);
		if (contieneCodigo(recientesExcluir, cancion->getCodigo()))
		{
			puntajeFinal -= 6;
		}

		string motivo = pesoGenero >= pesoArtista && pesoGenero >= pesoAlbum
			? "por genero"
			: (pesoArtista >= pesoAlbum ? "por artista" : "por album");
		agregarRecomendacionUnica(acumuladas, *cancion, motivo, puntajeFinal);
	}

	if (acumuladas.contar() == 0)
	{
		return obtenerRecomendacionesDescubrimiento(limite);
	}

	return ordenarYLimitarRecomendaciones(acumuladas, limite, true, &recientesExcluir, false);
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

	for (int indice = 0; indice < favoritos.contar() && recomendaciones.contar() < limite * 3 && indice < 4; ++indice)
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

	for (int indice = 0; indice < ultimas.contar() && recomendaciones.contar() < limite * 3 && indice < 4; ++indice)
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

	unordered_map<string, int> pesosGenero;
	unordered_map<string, int> pesosArtista;
	unordered_map<string, int> pesosAlbum;
	unordered_map<string, int> semillasRegistradas;
	vector<SemillaRecomendacion> semillas;
	ListaSimple<string> recientesExcluir;
	ListaSimple<string> gustosBase;
	if (hayCancionActual)
	{
		enriquecerPerfilCancion(cancionActual, 5, pesosGenero, pesosArtista, pesosAlbum);
		agregarSemillaUnica(semillas, semillasRegistradas, cancionActual.getCodigo(), "relacion del grafo", 3);
		agregarCodigoUnico(gustosBase, cancionActual.getCodigo());
		recientesExcluir.agregarFinal(cancionActual.getCodigo());
	}

	for (int indice = 0; indice < favoritos.contar() && indice < 6; ++indice)
	{
		Cancion* favorita = favoritos.obtenerPorPosicion(indice);
		if (favorita != nullptr)
		{
			enriquecerPerfilCancion(*favorita, 4, pesosGenero, pesosArtista, pesosAlbum);
			if (static_cast<int>(semillas.size()) < 8)
			{
				agregarSemillaUnica(semillas, semillasRegistradas, favorita->getCodigo(), "por tus favoritos", 2);
			}
			agregarCodigoUnico(gustosBase, favorita->getCodigo());
		}
	}

	ListaSimple<Reproduccion> ultimas = obtenerUltimasReproducciones(20);
	for (int indice = 0; indice < ultimas.contar(); ++indice)
	{
		Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
		if (reproduccion == nullptr)
		{
			continue;
		}

		Cancion* cancionBase = buscarCancionPorCodigoInterno(reproduccion->getCodigoCancion());
		if (cancionBase == nullptr)
		{
			continue;
		}

		enriquecerPerfilCancion(*cancionBase, indice < 5 ? 5 : 3, pesosGenero, pesosArtista, pesosAlbum);
		if (indice < 10)
		{
			recientesExcluir.agregarFinal(cancionBase->getCodigo());
		}
		if (static_cast<int>(semillas.size()) < 8)
		{
			agregarSemillaUnica(
				semillas,
				semillasRegistradas,
				cancionBase->getCodigo(),
				indice < 5 ? "por historial reciente" : "por historial",
				indice < 5 ? 3 : 2);
		}
		agregarCodigoUnico(gustosBase, cancionBase->getCodigo());
	}

	for (const SemillaRecomendacion& semilla : semillas)
	{
		if (recomendaciones.contar() >= limite * 3)
		{
			break;
		}

		acumularRelacionadasDesdeBase(recomendaciones, gustosBase, semilla.codigo, semilla.motivo, semilla.bono);
	}

	for (int indice = 0; indice < canciones.contar() && recomendaciones.contar() < limite * 3; ++indice)
	{
		Cancion* cancion = canciones.obtenerPorPosicion(indice);
		if (cancion == nullptr || contieneCodigo(gustosBase, cancion->getCodigo()))
		{
			continue;
		}

		const int pesoGenero = min(3, obtenerPesoPreferencia(pesosGenero, cancion->getGenero()) / 4);
		const int pesoArtista = min(2, obtenerPesoPreferencia(pesosArtista, cancion->getArtista()) / 5);
		const int pesoAlbum = min(1, obtenerPesoPreferencia(pesosAlbum, cancion->getAlbum()) / 5);
		int bonoDescubrimiento = cancion->getReproducciones() <= 2 ? 5 : (cancion->getReproducciones() <= 8 ? 3 : 1);
		bonoDescubrimiento += pesoGenero + pesoArtista + pesoAlbum;
		if (cancion->getEsFavorita())
		{
			bonoDescubrimiento -= 4;
		}
		if (contieneCodigo(recientesExcluir, cancion->getCodigo()))
		{
			bonoDescubrimiento -= 6;
		}

		string motivo = bonoDescubrimiento >= 5 ? "poco escuchada" : "descubrimiento";
		agregarRecomendacionUnica(recomendaciones, *cancion, motivo, bonoDescubrimiento);
	}

	for (int indice = 0; indice < recomendaciones.contar(); ++indice)
	{
		RecomendacionCancion* recomendacion = recomendaciones.obtenerPorPosicion(indice);
		if (recomendacion == nullptr)
		{
			continue;
		}

		recomendacion->cancion.setEsFavorita(esFavoritaPorCodigo(recomendacion->cancion.getCodigo()));
		const int pesoGenero = min(3, obtenerPesoPreferencia(pesosGenero, recomendacion->cancion.getGenero()) / 4);
		const int pesoArtista = min(2, obtenerPesoPreferencia(pesosArtista, recomendacion->cancion.getArtista()) / 5);
		const int pesoAlbum = min(1, obtenerPesoPreferencia(pesosAlbum, recomendacion->cancion.getAlbum()) / 5);
		recomendacion->puntaje += pesoGenero + pesoArtista + pesoAlbum;
		if (recomendacion->cancion.getEsFavorita())
		{
			recomendacion->puntaje -= 4;
		}
		if (contieneCodigo(recientesExcluir, recomendacion->cancion.getCodigo()))
		{
			recomendacion->puntaje -= 6;
		}
	}

	if (recomendaciones.contar() == 0)
	{
		return obtenerRecomendacionesGenerales(limite);
	}

	return ordenarYLimitarRecomendaciones(recomendaciones, limite, true, &recientesExcluir, true);
}

bool GestorMusical::recomendacionesNecesitanActualizacion() const
{
	return recomendacionesDesactualizadas;
}

void GestorMusical::marcarRecomendacionesActualizadas()
{
	recomendacionesDesactualizadas = false;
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
	trazaDebug("[Playlists] Playlist creada: " + nombre);
	trazaDebug("[Playlists] Total playlists en memoria despues de crear: " + to_string(playlists.contar()));
	if (guardadoAutomaticoHabilitado)
	{
		trazaDebug("[Playlists] Guardando playlists despues de crear...");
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

bool GestorMusical::eliminarPlaylist(const string& codigoPlaylist)
{
	if (codigoPlaylist.empty())
	{
		return false;
	}

	bool eliminada = false;
	ListaSimple<Playlist> playlistsRestantes;

	for (int indice = 0; indice < playlists.contar(); ++indice)
	{
		Playlist* playlist = playlists.obtenerPorPosicion(indice);
		if (playlist == nullptr)
		{
			continue;
		}

		if (textosIguales(playlist->getCodigo(), codigoPlaylist))
		{
			eliminada = true;
			continue;
		}

		playlistsRestantes.agregarFinal(*playlist);
	}

	if (!eliminada)
	{
		return false;
	}

	playlists = playlistsRestantes;
	grafoListo = false;
	recomendacionesDesactualizadas = true;
	trazaDebug("[Playlists] Playlist eliminada: " + codigoPlaylist);
	trazaDebug("[Playlists] Total playlists en memoria despues de eliminar: " + to_string(playlists.contar()));
	if (guardadoAutomaticoHabilitado)
	{
		trazaDebug("[Playlists] Guardando playlists despues de eliminar...");
		guardarPlaylists();
	}
	return true;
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
		trazaDebug("[Playlists] Cancion agregada a playlist real: " + codigoPlaylist + " <- " + codigoCancion);
		if (guardadoAutomaticoHabilitado)
		{
			trazaDebug("[Playlists] Guardando playlists despues de agregar cancion...");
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
		trazaDebug("[Playlists] Cancion quitada de playlist real: " + codigoPlaylist + " -> " + codigoCancion);
		if (guardadoAutomaticoHabilitado)
		{
			trazaDebug("[Playlists] Guardando playlists despues de quitar cancion...");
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
