#pragma once
#include <iostream>
#include <string>

#include "Usuario.h"
#include "Playlist.h"
#include "Artista.h"
#include "ListaSimple.h"
#include "Cancion.h"

using namespace std;


class GestorPlaylists
{

private:

	ListaSimple <Playlist> listaPlaylists;
	ListaSimple <Usuario> listaUsuarios;


public:
	GestorPlaylists();
	~GestorPlaylists();

    void registrarUsuario(Usuario usuario);
    void crearPlaylist(Playlist playlist);

    void mostrarUsuarios();
    void mostrarPlaylists();

    Usuario* buscarUsuarioPorCodigo(string codigoUsuario);
    Playlist* buscarPlaylistPorCodigo(string codigoPlaylist);

    bool agregarCancionAPlaylist(string codigoPlaylist, Cancion cancion);
    bool eliminarCancionDePlaylist(string codigoPlaylist, string codigoCancion);

    void mostrarCancionesDePlaylist(string codigoPlaylist);
    void mostrarCancionesDePlaylistInverso(string codigoPlaylist);

    void ordenarPlaylistPorTitulo(string codigoPlaylist);

    int contarUsuarios();
    int contarPlaylists();

    void guardarUsuarios(string nombreArchivo);
    void cargarUsuarios(string nombreArchivo);

    void guardarPlaylists(string nombreArchivo);
    void cargarPlaylists(string nombreArchivo);


};

GestorPlaylists::GestorPlaylists()
{
}

GestorPlaylists::~GestorPlaylists()
{
}

 void GestorPlaylists::registrarUsuario(Usuario usuario)
{
     if (listaUsuarios.existeCodigo(usuario.getidUsuario())) {

         cout << "Ya existe un usuario con ese codigo." << endl;
         return;

     }

     listaUsuarios.agregarFinal(usuario);
     cout << "Usuario registrado correctamente." << endl;


}

  void GestorPlaylists::crearPlaylist(Playlist playlist)
 {
      if (listaPlaylists.existeCodigo(playlist.getCodigo())) {

          cout << "Ya existe una playlist con ese codigo." << endl;
          return;
      }


      Usuario* usuario = buscarUsuarioPorCodigo(playlist.getCodigoUsuario());

      if (usuario == nullptr) {


          cout << "No se puede crear la playlist porque el usuario no existe." << endl;
          return;

      }

      listaPlaylists.agregarFinal(playlist);
      cout << "Playlist creada correctamente." << endl;


 }

   void GestorPlaylists::mostrarUsuarios()
  {

       cout << "\n=== USUARIOS REGISTRADOS ===" << endl;
       listaUsuarios.mostrarConNumeros();



  }

   void GestorPlaylists::mostrarPlaylists()
   {
       cout << "\n=== PLAYLISTS REGISTRADAS ===" << endl;
       listaPlaylists.mostrarConNumeros();
   }

   Usuario* GestorPlaylists::buscarUsuarioPorCodigo(string codigoUsuario)
   {
       return listaUsuarios.buscarPorCodigo(codigoUsuario);
   }

   Playlist* GestorPlaylists::buscarPlaylistPorCodigo(string codigoPlaylist)
   {
       return listaPlaylists.buscarPorCodigo(codigoPlaylist);
   }

    bool GestorPlaylists::agregarCancionAPlaylist(string codigoPlaylist, Cancion cancion)
   {
        Playlist* playlist = buscarPlaylistPorCodigo(codigoPlaylist);


        if (playlist ==nullptr) {

            cout << "No se encontro la playlist." << endl;
            return false;
        }


        bool agregado = playlist->agregarCancion(cancion);


        if (agregado) {
        
            cout << "Cancion agregada a la playlist correctamente." << endl;
        }
        else
        {
            cout << "La cancion ya existe dentro de la playlist." << endl;
        }

        return agregado;
   }

     bool GestorPlaylists::eliminarCancionDePlaylist(string codigoPlaylist, string codigoCancion)
    {


         Playlist* playlist = buscarPlaylistPorCodigo(codigoPlaylist);


         if (playlist == nullptr) {

             cout << "No se encontro la playlist." << endl;
             return false;
         }

         bool eliminado = playlist->eliminarCancion(codigoCancion);

         if (eliminado) {
             cout << "Cancion eliminada de la playlist correctamente." << endl;
         }
         else
         {
             cout << "No se encontro la cancion dentro de la playlist." << endl;
		 }

         return eliminado;


    }

     void GestorPlaylists::mostrarCancionesDePlaylist(string codigoPlaylist)
     {
         Playlist* playlist = buscarPlaylistPorCodigo(codigoPlaylist);

         if (playlist == nullptr)
         {
             cout << "No se encontro la playlist." << endl;
             return;
         }

         playlist->mostrarCanciones();
     }

     void GestorPlaylists::mostrarCancionesDePlaylistInverso(string codigoPlaylist)
     {
         Playlist* playlist = buscarPlaylistPorCodigo(codigoPlaylist);

         if (playlist == nullptr)
         {
             cout << "No se encontro la playlist." << endl;
             return;
         }

         playlist->mostrarCancionesInverso();
     }




     void GestorPlaylists::ordenarPlaylistPorTitulo(string codigoPlaylist) {
     

         Playlist* playlist = buscarPlaylistPorCodigo(codigoPlaylist);

         if (playlist == nullptr)
         {
             cout << "No se encontro la playlist." << endl;
             return;
         }

         playlist->ordenarPorTituloInsercion();

         cout << "Playlist ordenada por titulo usando insercion." << endl;

     
     
     }


     int GestorPlaylists::contarUsuarios()
     {
         return listaUsuarios.contar();
     }

     int GestorPlaylists::contarPlaylists()
     {
         return listaPlaylists.contar();
     }

     void GestorPlaylists::guardarUsuarios(string nombreArchivo)
     {
         listaUsuarios.guardarEnArchivo(nombreArchivo);
     }

     void GestorPlaylists::cargarUsuarios(string nombreArchivo)
     {
         listaUsuarios.cargarDesdeArchivo(nombreArchivo);
     }

     void GestorPlaylists::guardarPlaylists(string nombreArchivo)
     {
         listaPlaylists.guardarEnArchivo(nombreArchivo);
     }

     void GestorPlaylists::cargarPlaylists(string nombreArchivo)
     {
         listaPlaylists.cargarDesdeArchivo(nombreArchivo);
     }