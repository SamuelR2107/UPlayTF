#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include "ListaDoble.h"
#include "Playlist.h"

using namespace std;


class Usuario
{
private:
    string idUsuario;
    string username;
    string nombre;
    string correo;


public:
    Usuario()
    {
        idUsuario = "U-000";
        username = "Invitado";
        nombre = " ";
        correo = " ";
    }

    Usuario(string id, string user, string nom, string cor)
    {
        idUsuario = id;
        username = user;
        nombre = nom;
        correo = cor;
    }

   ~Usuario()
    {
    }

    string getidUsuario();
    string getUsername();
    string getCorreo();
    string getNombre();

    void setNombre(string nombre);
    void setCorreo(string correo);
    void setUsername(string username);

    void mostrarResumen();
    void mostrarPerfil();

    bool esIgualPorCodigo(string codigo);
    bool coincideConUsuario(string nombreUsuario);

    string convertirARegistro();
    void cargarDesdeRegistro(string registro);



};

string Usuario::getidUsuario()
{
    return idUsuario;
}

string Usuario::getNombre()
{
    return nombre;
}

string Usuario::getCorreo()
{
    return correo;
}

string Usuario::getUsername()
{
    return username;
}

void Usuario::setNombre(string nombre)
{
    this->nombre = nombre;
}

void Usuario::setCorreo(string correo)
{
    this->correo = correo;
}

void Usuario::setUsername(string username)
{
    this->username = username;
}

void Usuario::mostrarPerfil()
{
    cout << "Codigo: " << idUsuario << endl;
    cout << "Nombre: " << nombre << endl;
    cout << "Correo: " << correo << endl;
    cout << "Nombre de usuario: " << username << endl;
}

void Usuario::mostrarResumen()
{
    cout << idUsuario << " | "
        << nombre << " | "
        << correo << " | "
        << username
        << endl;
}

bool Usuario::esIgualPorCodigo(string idUsuario)
{
    return this->idUsuario == idUsuario;
}

bool Usuario::coincideConUsuario(string username)
{
    return this->username == username;
}

string Usuario::convertirARegistro()
{
    return idUsuario + "|" +
        nombre + "|" +
        correo + "|" +
        username;
}

void Usuario::cargarDesdeRegistro(string registro)
{
    stringstream ss(registro);

    getline(ss, idUsuario, '|');
    getline(ss, nombre, '|');
    getline(ss, correo, '|');
    getline(ss, username, '|');
}