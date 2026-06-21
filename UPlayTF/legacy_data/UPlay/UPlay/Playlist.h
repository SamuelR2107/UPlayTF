#pragma once
#include "Cancion.h"
#include "ListaDoble.h"

class Playlist
{
private:
    string codigo;
    string nombre;
    string descripcion;
    string codigoUsuario;
    int cantidadCanciones;
    ListaDoble<Cancion> listaCanciones;

public:



    Playlist();
    Playlist(string codigo, string nombre, string descripcion, string codigoUsuario);

    ~Playlist();

   

    string getCodigo(); 
    string getNombre();
    string getDescripcion();
    string getCodigoUsuario();
    int getCantidadCanciones();



    void setNombre(string nom);
    void setDescripcion(string desc);
    void setCodigoUsuario(string codU);
  



    bool agregarCancion(Cancion cancion);
    bool eliminarCancion(string codigoCancion);
    Cancion* buscarCancion (string codigoCancion);
    bool contieneCancion(string codigoCancion);


    void mostrarDatos();
    void mostrarResumen();
    void mostrarCanciones();
    void mostrarCancionesInverso();


    void ordenarPorTituloInsercion();

    void actualizarCantidadCanciones();
    int calcularDuracionTotal();

    bool perteneceAUsuario(string codigoUsuario);
    bool esIgualPorCodigo(string codigo);

    string convertirARegistro();
    void cargarDesdeRegistro(string registro);
};


Playlist::Playlist()
{
    codigo = "";
    nombre = "";
    descripcion = "";
    codigoUsuario = "";
    cantidadCanciones = 0;
}

Playlist::Playlist(string codigo, string nombre, string descripcion, string codigoUsuario)
{
    this->codigo = codigo;
    this->nombre = nombre;
    this->descripcion = descripcion;
    this->codigoUsuario = codigoUsuario;
    this->cantidadCanciones = 0;
}

Playlist::~Playlist()
{
}


string Playlist::getCodigo()
{
    return codigo;
}

string Playlist::getNombre()
{
    return nombre;
}

string Playlist::getDescripcion()
{
    return descripcion;
}

string Playlist::getCodigoUsuario()
{
    return codigoUsuario;
}

int Playlist::getCantidadCanciones()
{
    return cantidadCanciones;
}

void Playlist::setNombre(string nom)
{
    nombre = nom;
}

void Playlist::setDescripcion(string desc)
{
   descripcion = desc;
}

void Playlist::setCodigoUsuario(string codU)
{
   codigoUsuario = codU;
}
    
 bool Playlist::agregarCancion(Cancion cancion)
{

     if (listaCanciones.existeCodigo(cancion.getCodigo())) {

         return false;


     }

     listaCanciones.agregarFinal(cancion);
     actualizarCantidadCanciones();

     return true;

}

  bool Playlist::eliminarCancion(string codigoCancion)
 {
      bool eliminado = listaCanciones.eliminarPorCodigo(codigoCancion);


      if (eliminado) {
      
          actualizarCantidadCanciones();

      }

      return eliminado;


 }

  Cancion* Playlist::buscarCancion(string codigoCancion)
  {
      return listaCanciones.buscarPorCodigo(codigoCancion);
  

  }

   bool Playlist::contieneCancion(string codigoCancion)
  {
       return listaCanciones.existeCodigo(codigoCancion);

  }


   void Playlist::mostrarDatos()
   {
       cout << "Codigo: " << codigo << endl;
       cout << "Nombre: " << nombre << endl;
       cout << "Descripcion: " << descripcion << endl;
       cout << "Codigo de usuario: " << codigoUsuario << endl;
       cout << "Cantidad de canciones: " << cantidadCanciones << endl;
       cout << "Duracion total: " << calcularDuracionTotal() << " segundos" << endl;
   }

   void Playlist::mostrarResumen()
   {
       cout << codigo << " | "
           << nombre << " | "
           << descripcion << " | "
           << cantidadCanciones << " canciones"
           << endl;
   }

   void Playlist::mostrarCanciones()
   {
       cout << "\n=== PLAYLIST: " << nombre << " ===" << endl;

       if (listaCanciones.estaVacia())
       {
           cout << "La playlist no tiene canciones." << endl;
           return;
       }

       listaCanciones.mostrarConNumeros();
   }

   void Playlist::mostrarCancionesInverso()
   {
       cout << "\n=== PLAYLIST EN ORDEN INVERSO: " << nombre << " ===" << endl;

       if (listaCanciones.estaVacia())
       {
           cout << "La playlist no tiene canciones." << endl;
           return;
       }

       listaCanciones.mostrarFinInicio();
   }

   void Playlist::ordenarPorTituloInsercion()
   {
       listaCanciones.ordenarPorTituloInsercion();
   }

   void Playlist::actualizarCantidadCanciones()
   {
       cantidadCanciones = listaCanciones.contar();
   }

   int Playlist::calcularDuracionTotal()
   {
       return listaCanciones.calcularDuracionTotal();
   }

   bool Playlist::perteneceAUsuario(string codigoUsuario)
   {
       return this->codigoUsuario == codigoUsuario;
   }

   bool Playlist::esIgualPorCodigo(string codigo)
   {
       return this->codigo == codigo;
   }

   string Playlist::convertirARegistro()
   {
       return codigo + "|" +
           nombre + "|" +
           descripcion + "|" +
           codigoUsuario + "|" +
           to_string(cantidadCanciones);
   }

   void Playlist::cargarDesdeRegistro(string registro)
   {
       stringstream ss(registro);
       string cantidadTexto;

       getline(ss, codigo, '|');
       getline(ss, nombre, '|');
       getline(ss, descripcion, '|');
       getline(ss, codigoUsuario, '|');
       getline(ss, cantidadTexto, '|');

       cantidadCanciones = stoi(cantidadTexto);
   }