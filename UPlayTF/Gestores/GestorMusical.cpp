#include "GestorMusical.h"

#include <algorithm>
#include <cctype>

namespace
{
	std::string normalizarTexto(const std::string& texto)
	{
		std::string resultado = texto;
		std::transform(resultado.begin(), resultado.end(), resultado.begin(),
			[](unsigned char caracter) { return static_cast<char>(std::tolower(caracter)); });
		return resultado;
	}
}

GestorMusical::GestorMusical()
	: hayCancionActual(false)
{
}

void GestorMusical::agregarCancionDemo(
	const std::string& codigo,
	const std::string& titulo,
	const std::string& artista,
	const std::string& album,
	const std::string& genero,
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

Cancion* GestorMusical::buscarCancionPorCodigoInterno(const std::string& codigo)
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

Cancion* GestorMusical::buscarCancionPorTituloInterno(const std::string& titulo)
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

void GestorMusical::establecerCancionActual(Cancion* cancion)
{
	if (cancion == nullptr)
	{
		return;
	}

	cancion->aumentarReproduccion();
	cancionActual = *cancion;
	hayCancionActual = true;
	actualizarFavoritosInternos();
}

bool GestorMusical::textosIguales(const std::string& textoA, const std::string& textoB)
{
	return normalizarTexto(textoA) == normalizarTexto(textoB);
}

void GestorMusical::cargarDatosIniciales()
{
	canciones.limpiar();
	favoritos.limpiar();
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
}

PerfilUsuario& GestorMusical::obtenerUsuarioActivo()
{
	return usuarioActivo;
}

ListaSimple<Cancion>& GestorMusical::obtenerCanciones()
{
	return canciones;
}

ListaSimple<Cancion> GestorMusical::buscarCancionesPorTexto(const std::string& texto)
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

bool GestorMusical::reproducirCancionPorTitulo(const std::string& titulo)
{
	Cancion* cancion = buscarCancionPorTituloInterno(titulo);
	if (cancion == nullptr)
	{
		return false;
	}

	establecerCancionActual(cancion);
	return true;
}

bool GestorMusical::reproducirCancionPorCodigo(const std::string& codigo)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigo);
	if (cancion == nullptr)
	{
		return false;
	}

	establecerCancionActual(cancion);
	return true;
}

bool GestorMusical::alternarFavoritoPorTitulo(const std::string& titulo)
{
	Cancion* cancion = buscarCancionPorTituloInterno(titulo);
	if (cancion == nullptr)
	{
		return false;
	}

	cancion->alternarFavorito();
	actualizarFavoritosInternos();
	return true;
}

bool GestorMusical::alternarFavoritoPorCodigo(const std::string& codigo)
{
	Cancion* cancion = buscarCancionPorCodigoInterno(codigo);
	if (cancion == nullptr)
	{
		return false;
	}

	cancion->alternarFavorito();
	actualizarFavoritosInternos();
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
