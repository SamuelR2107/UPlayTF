#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "Cancion.h"
#include "Artista.h"
#include "Album.h"
#include "ListaSimple.h"

using namespace std;

class CatalogoMusical
{
private:
    ListaSimple<Cancion> listaCanciones;
    ListaSimple<Artista> listaArtistas;
    ListaSimple<Album> listaAlbumes;

public:
    CatalogoMusical();
    ~CatalogoMusical();

    void registrarCancion(Cancion cancion);
    void registrarArtista(Artista artista);
    void registrarAlbum(Album album);

    void mostrarCanciones();
    void mostrarArtistas();
    void mostrarAlbumes();

    Cancion* buscarCancionPorCodigo(string codigo);
    Artista* buscarArtistaPorCodigo(string codigo);
    Album* buscarAlbumPorCodigo(string codigo);

    bool agregarCancionAAlbum(string codigoAlbum, string codigoCancion);
    bool quitarCancionDeAlbum(string codigoAlbum, string codigoCancion);
    void mostrarCancionesDeAlbum(string codigoAlbum);

    void buscarCancionesPorTitulo(string titulo);
    void buscarCancionesPorArtista(string artista);
    void buscarCancionesPorGenero(string genero);


    void guardarCanciones(string nombreArchivo);
    void cargarCanciones(string nombreArchivo);

    void guardarArtistas(string nombreArchivo);
    void cargarArtistas(string nombreArchivo);

    void guardarAlbumes(string nombreArchivo);
    void cargarAlbumes(string nombreArchivo);


    int contarCanciones();
    int contarArtistas();
    int contarAlbumes();


    ListaSimple<Cancion>* getListaCanciones();
    ListaSimple<Artista>* getListaArtistas();
    ListaSimple<Album>* getListaAlbumes();

};

CatalogoMusical::CatalogoMusical()
{
}

CatalogoMusical::~CatalogoMusical()
{
}

void CatalogoMusical::registrarCancion(Cancion cancion)
{
    if (listaCanciones.existeCodigo(cancion.getCodigo()))
    {
        cout << "Ya existe una cancion con ese codigo." << endl;
        return;
    }

    listaCanciones.agregarFinal(cancion);
    cout << "Cancion registrada correctamente." << endl;
}

void CatalogoMusical::registrarArtista(Artista artista)
{
    if (listaArtistas.existeCodigo(artista.getCodigo()))
    {
        cout << "Ya existe un artista con ese codigo." << endl;
        return;
    }

    listaArtistas.agregarFinal(artista);
    cout << "Artista registrado correctamente." << endl;
}

void CatalogoMusical::registrarAlbum(Album album)
{
    if (listaAlbumes.existeCodigo(album.getCodigo()))
    {
        cout << "Ya existe un album con ese codigo." << endl;
        return;
    }

    listaAlbumes.agregarFinal(album);
    cout << "Album registrado correctamente." << endl;
}

void CatalogoMusical::mostrarCanciones()
{
    cout << "\n=== CATALOGO DE CANCIONES ===" << endl;
    listaCanciones.mostrarConNumeros();
}

void CatalogoMusical::mostrarArtistas()
{
    cout << "\n=== CATALOGO DE ARTISTAS ===" << endl;
    listaArtistas.mostrarConNumeros();
}

void CatalogoMusical::mostrarAlbumes()
{
    cout << "\n=== CATALOGO DE ALBUMES ===" << endl;
    listaAlbumes.mostrarConNumeros();
}

Cancion* CatalogoMusical::buscarCancionPorCodigo(string codigo)
{
    return listaCanciones.buscarPorCodigo(codigo);
}

Artista* CatalogoMusical::buscarArtistaPorCodigo(string codigo)
{
    return listaArtistas.buscarPorCodigo(codigo);
}

Album* CatalogoMusical::buscarAlbumPorCodigo(string codigo)
{
    return listaAlbumes.buscarPorCodigo(codigo);
}

bool CatalogoMusical::agregarCancionAAlbum(string codigoAlbum, string codigoCancion)
{
    Album* album = buscarAlbumPorCodigo(codigoAlbum);
    Cancion* cancion = buscarCancionPorCodigo(codigoCancion);

    if (album == nullptr)
    {
        cout << "No se encontro el album." << endl;
        return false;
    }

    if (cancion == nullptr)
    {
        cout << "No se encontro la cancion." << endl;
        return false;
    }

    bool agregado = album->agregarCancion(*cancion);

    if (agregado)
    {
        cout << "Cancion agregada al album correctamente." << endl;
    }
    else
    {
        cout << "La cancion ya existe dentro del album." << endl;
    }

    return agregado;
}

bool CatalogoMusical::quitarCancionDeAlbum(string codigoAlbum, string codigoCancion)
{
    Album* album = buscarAlbumPorCodigo(codigoAlbum);

    if (album == nullptr)
    {
        cout << "No se encontro el album." << endl;
        return false;
    }

    bool eliminado = album->quitarCancion(codigoCancion);

    if (eliminado)
    {
        cout << "Cancion eliminada del album correctamente." << endl;
    }
    else
    {
        cout << "No se encontro la cancion dentro del album." << endl;
    }

    return eliminado;
}

void CatalogoMusical::mostrarCancionesDeAlbum(string codigoAlbum)
{
    Album* album = buscarAlbumPorCodigo(codigoAlbum);

    if (album == nullptr)
    {
        cout << "No se encontro el album." << endl;
        return;
    }

    album->mostrarCanciones();
}

int CatalogoMusical::contarCanciones()
{
    return listaCanciones.contar();
}

int CatalogoMusical::contarArtistas()
{
    return listaArtistas.contar();
}

int CatalogoMusical::contarAlbumes()
{
    return listaAlbumes.contar();
}

ListaSimple<Cancion>* CatalogoMusical::getListaCanciones()
{
    return &listaCanciones;
}

    ListaSimple<Artista>* CatalogoMusical::getListaArtistas()
    {
        return &listaArtistas;
    }

    ListaSimple<Album>* CatalogoMusical::getListaAlbumes()
    {
        return &listaAlbumes;
    }

void CatalogoMusical::buscarCancionesPorTitulo(string titulo)
{
    cout << "\n=== BUSQUEDA POR TITULO ===" << endl;

    listaCanciones.mostrarSi([titulo](Cancion cancion)
        {
            return cancion.coincideConTitulo(titulo);
        });
}

void CatalogoMusical::buscarCancionesPorArtista(string artista)
{
    cout << "\n=== BUSQUEDA POR ARTISTA ===" << endl;

    listaCanciones.mostrarSi([artista](Cancion cancion)
        {
            return cancion.coincideConArtista(artista);
        });
}

void CatalogoMusical::buscarCancionesPorGenero(string genero)
{
    cout << "\n=== BUSQUEDA POR GENERO ===" << endl;

    listaCanciones.mostrarSi([genero](Cancion cancion)
        {
            return cancion.coincideConGenero(genero);
        });
}

void CatalogoMusical::guardarCanciones(string nombreArchivo)
{
    listaCanciones.guardarEnArchivo(nombreArchivo);
}

void CatalogoMusical::cargarCanciones(string nombreArchivo)
{
    listaCanciones.cargarDesdeArchivo(nombreArchivo);
}

void CatalogoMusical::guardarArtistas(string nombreArchivo)
{
    listaArtistas.guardarEnArchivo(nombreArchivo);
}

void CatalogoMusical::cargarArtistas(string nombreArchivo)
{
    listaArtistas.cargarDesdeArchivo(nombreArchivo);
}

void CatalogoMusical::guardarAlbumes(string nombreArchivo)
{
    listaAlbumes.guardarEnArchivo(nombreArchivo);
}

void CatalogoMusical::cargarAlbumes(string nombreArchivo)
{
    listaAlbumes.cargarDesdeArchivo(nombreArchivo);
}