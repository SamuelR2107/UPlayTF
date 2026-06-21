#pragma once
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#include "Cancion.h"
#include "Reproduccion.h"
#include "Cola.h"
#include "Pila.h"


using namespace std;

class ReproductoraMusica
{
public:
	ReproductoraMusica();
	~ReproductoraMusica();	

    void seleccionarCancion(Cancion cancion);
    void reproducirCancion(Cancion& cancion, Pila<Reproduccion>& historial);
    void reproducirSiguiente(Cola<Cancion>& colaReproduccion, Pila<Reproduccion>& historial);

    void pausar();
    void reanudar();
    void detener();

    void mostrarTemporizador(int duracion);
    bool estaReproduciendo();

    string obtenerFechaSimulada();

private:
	
	Cancion cancionActual;
	string estado;
	int tiempoActual;


};

ReproductoraMusica::ReproductoraMusica()
{
    estado = "Detenido";
    tiempoActual = 0;
   

}


ReproductoraMusica::~ReproductoraMusica()
{
}

 void ReproductoraMusica::seleccionarCancion(Cancion cancion)
{

     this->cancionActual = cancion;
     this->tiempoActual = 0;
     this->estado = "Seleccionado";

}

void ReproductoraMusica::reproducirCancion(Cancion& cancion, Pila<Reproduccion>& historial)
{
     seleccionarCancion(cancion);

     estado = "Reproduciendo ";

     cout << "\n=== REPRODUCIENDO CANCION ===" << endl;
     cout << "Titulo: " << cancion.getTitulo() << endl;
     cout << "Artista: " << cancion.getArtista() << endl;
     cout << "Duracion: " << cancion.obtenerDuracionS() << endl;

     mostrarTemporizador(cancion.getDuracion());

     cancion.aumentarReproduccion();


     Reproduccion reproduccion(
         cancion.getCodigo(),
         cancion.getTitulo(),
         cancion.getArtista(),
         cancion.getDuracion(),
         obtenerFechaSimulada()
     );

     historial.apilar(reproduccion);

     estado = "Detenido";

     cout << "\nCancion finalizada y agregada al historial." << endl;


}

 void ReproductoraMusica::reproducirSiguiente(Cola<Cancion>& colaReproduccion, Pila<Reproduccion>& historial)
{

     if (colaReproduccion.estaVacia())
     {
         cout << "No hay canciones en la cola de reproduccion." << endl;
         return;
     }

     Cancion siguiente = colaReproduccion.desencolar();
     reproducirCancion(siguiente, historial);


}

  void ReproductoraMusica::pausar()

 {

      if (estado == "Reproduciendo")
      {
          estado = "Pausado";
          cout << "Reproduccion pausada." << endl;
      }
      else
      {
          cout << "No hay una cancion reproduciendose." << endl;
      }
  }

   void ReproductoraMusica::reanudar()
  {
  
       if (estado == "Pausado") {

           estado = "Reproduciendo";

		   cout << "Reproduccion reanudada." << endl;

       }

       else {
           cout << "No hay una cancion pausada." << endl;
	   }

 }

    void ReproductoraMusica::detener()
   {


		if (estado == "Reproduciendo" || estado == "Pausado") {
            estado = "Detenido";
            tiempoActual = 0;
            cout << "Reproduccion detenida." << endl;
        }
        else {
            cout << "No hay una cancion reproduciendose o pausada." << endl;
        }


   }


    void ReproductoraMusica::mostrarTemporizador(int duracion)
    {
        /*
            Para no demorar mucho en la prueba, no vamos a esperar toda la duracion real.
            Solo simulamos algunos segundos.
        */

        int limiteSimulacion = 5;

        if (duracion < limiteSimulacion)
        {
            limiteSimulacion = duracion;
        }

        for (int i = 1; i <= limiteSimulacion; i++)
        {
            tiempoActual = i;

            int minutos = i / 60;
            int segundos = i % 60;

            cout << "Tiempo: ";

            if (minutos < 10)
                cout << "0";

            cout << minutos << ":";

            if (segundos < 10)
                cout << "0";

            cout << segundos << " / " << cancionActual.obtenerDuracionS() << endl;

            this_thread::sleep_for(chrono::milliseconds(500));
        }
    }

    bool ReproductoraMusica::estaReproduciendo()
    {
        return estado == "Reproduciendo";
    }

    string ReproductoraMusica::obtenerFechaSimulada()
    {
        return "2026-05-08";
    }
