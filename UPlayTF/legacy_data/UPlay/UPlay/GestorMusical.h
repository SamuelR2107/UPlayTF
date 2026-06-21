#pragma once
#include <iostream>
#include <string>

#include "CatalogoMusical.h"
#include "GestorPlaylists.h"
#include "Cancion.h"
#include "Reproduccion.h"
#include "Cola.h"
#include "Pila.h"
#include "ReproductoraMusica.h"
#include "Ordenador.h"

using namespace std;

class GestorMusical
{
private:
    CatalogoMusical catalogo;
    GestorPlaylists gestorPlaylists;

    Cola<Cancion> colaReproduccion;
    Pila<Reproduccion> historial;

    ReproductoraMusica reproductor;
    Ordenador ordenador;

public:
    GestorMusical();
    ~GestorMusical();

    CatalogoMusical* getCatalogo();
    GestorPlaylists* getGestorPlaylists();

    void cargarDatosIniciales();

    void mostrarCatalogoCanciones();
    void mostrarUsuarios();
    void mostrarPlaylists();

    bool agregarCancionACola(string codigoCancion);
    void mostrarColaReproduccion();
    void reproducirSiguienteCancion();
    void mostrarHistorial();

    bool agregarCancionAPlaylist(string codigoPlaylist, string codigoCancion);
    bool eliminarCancionDePlaylist(string codigoPlaylist, string codigoCancion);
    void mostrarCancionesDePlaylist(string codigoPlaylist);
    void mostrarCancionesDePlaylistInverso(string codigoPlaylist);
    void ordenarPlaylistPorTitulo(string codigoPlaylist);

    void ordenarCatalogoPorDuracion();
    void mostrarRankingPorReproducciones();

    void guardarTodo();
    void cargarTodo();
};

GestorMusical::GestorMusical()
{
}

GestorMusical::~GestorMusical()
{
}

CatalogoMusical* GestorMusical::getCatalogo()
{
    return &catalogo;
}

GestorPlaylists* GestorMusical::getGestorPlaylists()
{
    return &gestorPlaylists;
}

void GestorMusical::cargarDatosIniciales()
{
    Cancion c1("C001", "Yellow", "Parachutes", "Rock", "Coldplay", 9, 266, "Canciones/yellow.mp3");
    Cancion c2("C002", "Blinding Lights", "After Hours", "Pop", "The Weeknd", 15, 200, "Canciones/blinding.mp3");
    Cancion c3("C003", "Save Your Tears", "After Hours", "Pop", "The Weeknd", 4, 215, "Canciones/save.mp3");
    Cancion c4("C004", "Adventure of a Lifetime", "A Head Full of Dreams", "Pop Rock", "Coldplay", 11, 263, "Canciones/adventure.mp3");

    Artista a1("A001", "The Weeknd", "Canada", 50000000, "Pop");
    Artista a2("A002", "Coldplay", "Reino Unido", 45000000, "Rock");

    Album al1("AL001", "After Hours", "A001", "The Weeknd", 2020, "Pop");
    Album al2("AL002", "Parachutes", "A002", "Coldplay", 2000, "Rock");

    catalogo.registrarCancion(c1);
    catalogo.registrarCancion(c2);
    catalogo.registrarCancion(c3);
    catalogo.registrarCancion(c4);

    catalogo.registrarArtista(a1);
    catalogo.registrarArtista(a2);

    catalogo.registrarAlbum(al1);
    catalogo.registrarAlbum(al2);

    catalogo.agregarCancionAAlbum("AL001", "C002");
    catalogo.agregarCancionAAlbum("AL001", "C003");
    catalogo.agregarCancionAAlbum("AL002", "C001");

    Usuario u1("U001", "samuel_dev", "Samuel Rodriguez", "samuel@gmail.com");
    Usuario u2("U002", "miguel_music", "Miguel Torres", "miguel@gmail.com");

    gestorPlaylists.registrarUsuario(u1);
    gestorPlaylists.registrarUsuario(u2);

    Playlist p1("PL001", "Para programar", "Canciones para concentrarse", "U001");
    Playlist p2("PL002", "Favoritas", "Canciones favoritas del usuario", "U002");

    gestorPlaylists.crearPlaylist(p1);
    gestorPlaylists.crearPlaylist(p2);
}

void GestorMusical::mostrarCatalogoCanciones()
{
    catalogo.mostrarCanciones();
}

void GestorMusical::mostrarUsuarios()
{
    gestorPlaylists.mostrarUsuarios();
}

void GestorMusical::mostrarPlaylists()
{
    gestorPlaylists.mostrarPlaylists();
}

bool GestorMusical::agregarCancionACola(string codigoCancion)
{
    Cancion* cancion = catalogo.buscarCancionPorCodigo(codigoCancion);

    if (cancion == nullptr)
    {
        cout << "No se encontro la cancion en el catalogo." << endl;
        return false;
    }

    colaReproduccion.encolar(*cancion);

    cout << "Cancion agregada a la cola de reproduccion." << endl;
    return true;
}

void GestorMusical::mostrarColaReproduccion()
{
    cout << "\n=== COLA DE REPRODUCCION ===" << endl;
    colaReproduccion.mostrar();
}

void GestorMusical::reproducirSiguienteCancion()
{
    if (colaReproduccion.estaVacia())
    {
        cout << "No hay canciones en la cola de reproduccion." << endl;
        return;
    }

    Cancion siguiente = colaReproduccion.desencolar();

    /*
        Buscamos la canción real en el catálogo para aumentar sus reproducciones
        en el objeto original, no solo en una copia.
    */
    Cancion* cancionOriginal = catalogo.buscarCancionPorCodigo(siguiente.getCodigo());

    if (cancionOriginal != nullptr)
    {
        reproductor.reproducirCancion(*cancionOriginal, historial);
    }
    else
    {
        reproductor.reproducirCancion(siguiente, historial);
    }
}

void GestorMusical::mostrarHistorial()
{
    cout << "\n=== HISTORIAL DE REPRODUCCION ===" << endl;
    historial.mostrar();
}

bool GestorMusical::agregarCancionAPlaylist(string codigoPlaylist, string codigoCancion)
{
    Cancion* cancion = catalogo.buscarCancionPorCodigo(codigoCancion);

    if (cancion == nullptr)
    {
        cout << "No se encontro la cancion en el catalogo." << endl;
        return false;
    }

    return gestorPlaylists.agregarCancionAPlaylist(codigoPlaylist, *cancion);
}

bool GestorMusical::eliminarCancionDePlaylist(string codigoPlaylist, string codigoCancion)
{
    return gestorPlaylists.eliminarCancionDePlaylist(codigoPlaylist, codigoCancion);
}

void GestorMusical::mostrarCancionesDePlaylist(string codigoPlaylist)
{
    gestorPlaylists.mostrarCancionesDePlaylist(codigoPlaylist);
}

void GestorMusical::mostrarCancionesDePlaylistInverso(string codigoPlaylist)
{
    gestorPlaylists.mostrarCancionesDePlaylistInverso(codigoPlaylist);
}

void GestorMusical::ordenarPlaylistPorTitulo(string codigoPlaylist)
{
    gestorPlaylists.ordenarPlaylistPorTitulo(codigoPlaylist);
}

void GestorMusical::ordenarCatalogoPorDuracion()
{
    ListaSimple<Cancion>* lista = catalogo.getListaCanciones();

    if (lista == nullptr)
    {
        cout << "No se pudo acceder a la lista de canciones." << endl;
        return;
    }

    ordenador.ordenarPorDuracionSeleccion(*lista);

    cout << "\n=== CATALOGO ORDENADO POR DURACION - SELECCION ===" << endl;
    lista->mostrarConNumeros();
}

void GestorMusical::mostrarRankingPorReproducciones()
{
    ListaSimple<Cancion>* lista = catalogo.getListaCanciones();

    if (lista == nullptr)
    {
        cout << "No se pudo acceder a la lista de canciones." << endl;
        return;
    }

    ordenador.mostrarRankingReproducciones(*lista);
}

void GestorMusical::guardarTodo()
{
    catalogo.guardarCanciones("canciones.txt");
    catalogo.guardarArtistas("artistas.txt");
    catalogo.guardarAlbumes("albumes.txt");

    gestorPlaylists.guardarUsuarios("usuarios.txt");
    gestorPlaylists.guardarPlaylists("playlists.txt");

    historial.guardarEnArchivo("historial.txt");

    cout << "Datos guardados correctamente." << endl;
}

void GestorMusical::cargarTodo()
{
    catalogo.cargarCanciones("canciones.txt");
    catalogo.cargarArtistas("artistas.txt");
    catalogo.cargarAlbumes("albumes.txt");

    gestorPlaylists.cargarUsuarios("usuarios.txt");
    gestorPlaylists.cargarPlaylists("playlists.txt");

    historial.cargarDesdeArchivo("historial.txt");

    cout << "Datos cargados correctamente." << endl;
}