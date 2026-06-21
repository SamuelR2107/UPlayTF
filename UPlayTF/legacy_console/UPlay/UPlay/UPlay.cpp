#include "pch.h"
#include <iostream>

#include "GestorMusical.h"

using namespace std;

int main()
{
    GestorMusical gestor;

    cout << "=== CARGANDO DATOS INICIALES ===" << endl;
    gestor.cargarDatosIniciales();

    cout << "\n=== CATALOGO ===" << endl;
    gestor.mostrarCatalogoCanciones();

    cout << "\n=== USUARIOS ===" << endl;
    gestor.mostrarUsuarios();

    cout << "\n=== PLAYLISTS ===" << endl;
    gestor.mostrarPlaylists();

    cout << "\n=== AGREGAR CANCIONES A PLAYLIST ===" << endl;
    gestor.agregarCancionAPlaylist("PL001", "C001");
    gestor.agregarCancionAPlaylist("PL001", "C002");
    gestor.agregarCancionAPlaylist("PL001", "C003");

    cout << "\n=== MOSTRAR PLAYLIST NORMAL ===" << endl;
    gestor.mostrarCancionesDePlaylist("PL001");

    cout << "\n=== MOSTRAR PLAYLIST INVERSA ===" << endl;
    gestor.mostrarCancionesDePlaylistInverso("PL001");

    cout << "\n=== ORDENAR PLAYLIST POR TITULO - INSERCION ===" << endl;
    gestor.ordenarPlaylistPorTitulo("PL001");
    gestor.mostrarCancionesDePlaylist("PL001");

    cout << "\n=== AGREGAR CANCIONES A COLA ===" << endl;
    gestor.agregarCancionACola("C001");
    gestor.agregarCancionACola("C002");
    gestor.agregarCancionACola("C003");

    cout << "\n=== MOSTRAR COLA ===" << endl;
    gestor.mostrarColaReproduccion();

    cout << "\n=== REPRODUCIR SIGUIENTE ===" << endl;
    gestor.reproducirSiguienteCancion();

    cout << "\n=== HISTORIAL ===" << endl;
    gestor.mostrarHistorial();

    cout << "\n=== RANKING POR REPRODUCCIONES - BUBBLE SORT ===" << endl;
    gestor.mostrarRankingPorReproducciones();

    cout << "\n=== ORDENAR CATALOGO POR DURACION - SELECCION ===" << endl;
    gestor.ordenarCatalogoPorDuracion();

    cout << "\n=== GUARDAR TODO ===" << endl;
    gestor.guardarTodo();

    system("pause>0");
    return 0;
}