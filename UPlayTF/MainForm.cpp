#include "MainForm.h"

#include <msclr/marshal_cppstd.h>
#include <vcclr.h>
#include <vector>
#include <Windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

namespace UPlayTF {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Globalization;
	using namespace System::IO;
	using namespace System::Text;
	using namespace System::Windows::Forms;

	namespace
	{
		String^ normalizarClavePortada(String^ texto)
		{
			if (String::IsNullOrWhiteSpace(texto))
			{
				return String::Empty;
			}

			String^ resultado = texto->Trim()->ToLowerInvariant();
			resultado = resultado->Replace(L"'", String::Empty);
			return resultado;
		}

		String^ normalizarClaveAudio(String^ texto)
		{
			if (String::IsNullOrWhiteSpace(texto))
			{
				return String::Empty;
			}

			String^ sinTildes = texto->Trim()->Normalize(NormalizationForm::FormD);
			System::Text::StringBuilder^ resultado = gcnew System::Text::StringBuilder();
			bool ultimoGuionBajo = false;

			for each (wchar_t caracter in sinTildes)
			{
				UnicodeCategory categoria = CharUnicodeInfo::GetUnicodeCategory(caracter);
				if (categoria == UnicodeCategory::NonSpacingMark)
				{
					continue;
				}

				wchar_t actual = Char::ToLowerInvariant(caracter);
				if (Char::IsLetterOrDigit(actual))
				{
					resultado->Append(actual);
					ultimoGuionBajo = false;
					continue;
				}

				if (Char::IsWhiteSpace(actual) || actual == L'-' || actual == L'_')
				{
					if (!ultimoGuionBajo && resultado->Length > 0)
					{
						resultado->Append(L'_');
						ultimoGuionBajo = true;
					}
				}
			}

			String^ valor = resultado->ToString()->Trim(L'_');
			return String::IsNullOrWhiteSpace(valor) ? String::Empty : valor;
		}

		String^ resolverRutaAssetVisual(String^ nombreArchivo)
		{
			try
			{
				cli::array<String^>^ directoriosBase = gcnew cli::array<String^>
				{
					Application::StartupPath,
					Environment::CurrentDirectory
				};
				cli::array<String^>^ rutasRelativas = gcnew cli::array<String^>
				{
					Path::Combine(L"Assets", nombreArchivo),
					Path::Combine(L"UPlayTF", L"Assets", nombreArchivo)
				};

				for each (String ^ directorioBase in directoriosBase)
				{
					String^ directorioActual = directorioBase;

					for (int nivel = 0; nivel < 7 && !String::IsNullOrWhiteSpace(directorioActual); ++nivel)
					{
						for each (String ^ rutaRelativa in rutasRelativas)
						{
							String^ candidata = Path::Combine(directorioActual, rutaRelativa);
							if (File::Exists(candidata))
							{
								return candidata;
							}
						}

						DirectoryInfo^ padre = Directory::GetParent(directorioActual);
						if (padre == nullptr)
						{
							break;
						}

						directorioActual = padre->FullName;
					}
				}
			}
			catch (Exception^)
			{
			}

			return nullptr;
		}

		Image^ cargarImagenAssetVisual(String^ nombreArchivo)
		{
			String^ ruta = resolverRutaAssetVisual(nombreArchivo);
			if (String::IsNullOrWhiteSpace(ruta))
			{
				return nullptr;
			}

			try
			{
				cli::array<Byte>^ contenido = File::ReadAllBytes(ruta);
				MemoryStream^ flujo = gcnew MemoryStream(contenido);
				Image^ temporal = Image::FromStream(flujo);
				Bitmap^ copia = gcnew Bitmap(temporal);
				delete temporal;
				delete flujo;
				return copia;
			}
			catch (Exception^)
			{
				return nullptr;
			}
		}
	}

	void MainForm::inicializarGestor()
	{
		if (this->gestor != nullptr)
		{
			delete this->gestor;
			this->gestor = nullptr;
		}

		this->gestor = new GestorMusical();
		this->gestor->cargarDatosIniciales();
		this->labelUsuario->Text = L"Edson Mendiolaza";
	}

	void MainForm::configurarEstiloBase()
	{
		this->DoubleBuffered = true;
		this->botonSidebarActivo = nullptr;
		configurarMarcaSidebar();

		cli::array<System::Windows::Forms::Button^>^ botones = gcnew cli::array<System::Windows::Forms::Button^>
		{
			this->buttonInicio,
				this->buttonBuscar,
				this->buttonCatalogo,
				this->buttonBiblioteca,
				this->buttonPlaylists,
				this->buttonFavoritos,
				this->buttonRanking,
				this->buttonRecomendaciones,
				this->buttonConfiguracion
		};

		for each (Button ^ boton in botones)
		{
			this->botonesSidebar->Add(boton);
		}
	}

	void MainForm::aplicarEstiloSidebar(Button^ boton, bool esActivo, bool esHover)
	{
		if (boton == nullptr)
		{
			return;
		}

		if (esActivo)
		{
			boton->BackColor = Color::FromArgb(18, 34, 34);
			boton->ForeColor = Color::White;
			boton->FlatAppearance->BorderSize = 0;
			boton->Padding = System::Windows::Forms::Padding(22, 0, 0, 0);
			return;
		}

		boton->BackColor = esHover ? Color::FromArgb(16, 22, 22) : Color::FromArgb(6, 10, 10);
		boton->ForeColor = Color::FromArgb(220, 227, 227);
		boton->FlatAppearance->BorderSize = 0;
		boton->Padding = System::Windows::Forms::Padding(20, 0, 0, 0);
	}

	void MainForm::configurarMarcaSidebar()
	{
		if (this->pictureBoxMarca == nullptr || this->labelMarca == nullptr)
		{
			return;
		}

		Image^ logo = cargarImagenAssetVisual(L"uplay_logo.png");
		if (logo != nullptr)
		{
			this->pictureBoxMarca->Image = logo;
			this->pictureBoxMarca->Visible = true;
			this->labelMarca->Visible = false;
		}
		else
		{
			this->pictureBoxMarca->Visible = false;
			this->labelMarca->Visible = true;
			this->labelMarca->Text = L"UPlay";
		}
	}

	String^ MainForm::obtenerRutaPortada(String^ album, String^ titulo, String^ artista)
	{
		String^ nombreArchivo = nullptr;
		String^ albumNormalizado = normalizarClavePortada(album);
		String^ tituloNormalizado = normalizarClavePortada(titulo);
		String^ artistaNormalizado = normalizarClavePortada(artista);

		if (albumNormalizado == L"1989")
		{
			nombreArchivo = L"1989.png";
		}
		else if (albumNormalizado == L"a night at the opera" || albumNormalizado == L"a night at the opera")
		{
			nombreArchivo = L"a_night_at_the_opera.png";
		}
		else if (albumNormalizado == L"after hours")
		{
			nombreArchivo = L"after_hours.png";
		}
		else if (albumNormalizado == L"balas perdidas")
		{
			nombreArchivo = L"balas_perdidas.png";
		}
		else if (albumNormalizado == L"big bang")
		{
			nombreArchivo = L"big_bang.png";
		}
		else if (albumNormalizado == L"cancion animal")
		{
			nombreArchivo = L"cancion_animal.png";
		}
		else if (albumNormalizado == L"divide")
		{
			nombreArchivo = L"divide.png";
		}
		else if (albumNormalizado == L"donde quiero estar")
		{
			nombreArchivo = L"donde_quiero_estar.png";
		}
		else if (albumNormalizado == L"estrella")
		{
			nombreArchivo = L"estrella.png";
		}
		else if (albumNormalizado == L"evolve")
		{
			nombreArchivo = L"evolve.png";
		}
		else if (albumNormalizado == L"future nostalgia")
		{
			nombreArchivo = L"future_nostalgia.png";
		}
		else if (albumNormalizado == L"harrys house")
		{
			nombreArchivo = L"harrys_house.png";
		}
		else if (albumNormalizado == L"hotel california")
		{
			nombreArchivo = L"hotel_california.png";
		}
		else if (albumNormalizado == L"libre")
		{
			nombreArchivo = L"libre.png";
		}
		else if (albumNormalizado == L"midnight memories")
		{
			nombreArchivo = L"midnight_memories.png";
		}
		else if (albumNormalizado == L"nadie sabe" || albumNormalizado->Contains(L"nadie sabe"))
		{
			nombreArchivo = L"nadie_sabe.png";
		}
		else if (albumNormalizado == L"omakase")
		{
			nombreArchivo = L"omakase.png";
		}
		else if (albumNormalizado == L"sayonara")
		{
			nombreArchivo = L"sayonara.png";
		}
		else if (albumNormalizado == L"signos")
		{
			nombreArchivo = L"signos.png";
		}
		else if (albumNormalizado == L"si ayer fuera hoy")
		{
			nombreArchivo = L"si_ayer_fuera_hoy.png";
		}
		else if (albumNormalizado == L"sobre el amor y sus efectos secundarios")
		{
			nombreArchivo = L"sobre_el_amor_y_sus_efectos_secundarios.png";
		}
		else if (albumNormalizado == L"sour")
		{
			nombreArchivo = L"sour.png";
		}
		else if (albumNormalizado == L"tragos amargos")
		{
			nombreArchivo = L"tragos_amargos.png";
		}
		else if (albumNormalizado == L"un verano sin ti")
		{
			nombreArchivo = L"un_verano_sin_ti.png";
		}
		else if (albumNormalizado == L"viva la vida")
		{
			nombreArchivo = L"viva_la_vida.png";
		}
		else if (albumNormalizado == L"walls")
		{
			nombreArchivo = L"walls.png";
		}

		if (String::IsNullOrWhiteSpace(nombreArchivo))
		{
			if (tituloNormalizado == L"tragos amargos")
			{
				nombreArchivo = L"tragos_amargos.png";
			}
			else if (tituloNormalizado == L"viva la vida")
			{
				nombreArchivo = L"viva_la_vida.png";
			}
			else if (tituloNormalizado == L"hotel california")
			{
				nombreArchivo = L"hotel_california.png";
			}
			else if (tituloNormalizado == L"as it was")
			{
				nombreArchivo = L"harrys_house.png";
			}
			else if (tituloNormalizado == L"monaco")
			{
				nombreArchivo = L"nadie_sabe.png";
			}
			else if (tituloNormalizado == L"ojitos lindos")
			{
				nombreArchivo = L"un_verano_sin_ti.png";
			}
		}

		if (String::IsNullOrWhiteSpace(nombreArchivo) && artistaNormalizado == L"eagles")
		{
			nombreArchivo = L"hotel_california.png";
		}

		if (!String::IsNullOrWhiteSpace(nombreArchivo))
		{
			String^ rutaCovers = resolverRutaAssetVisual(Path::Combine(L"Covers", nombreArchivo));
			if (!String::IsNullOrWhiteSpace(rutaCovers))
			{
				return rutaCovers;
			}
		}

		return resolverRutaAssetVisual(L"uplay_logo.png");
	}

	Image^ MainForm::cargarImagenSegura(String^ ruta)
	{
		String^ rutaFinal = ruta;
		if (String::IsNullOrWhiteSpace(rutaFinal) || !File::Exists(rutaFinal))
		{
			rutaFinal = resolverRutaAssetVisual(L"uplay_logo.png");
		}

		if (String::IsNullOrWhiteSpace(rutaFinal) || !File::Exists(rutaFinal))
		{
			return nullptr;
		}

		try
		{
			cli::array<Byte>^ contenido = File::ReadAllBytes(rutaFinal);
			MemoryStream^ flujo = gcnew MemoryStream(contenido);
			Image^ temporal = Image::FromStream(flujo);
			Bitmap^ copia = gcnew Bitmap(temporal);
			delete temporal;
			delete flujo;
			return copia;
		}
		catch (Exception^)
		{
			String^ rutaFallback = resolverRutaAssetVisual(L"uplay_logo.png");
			if (String::IsNullOrWhiteSpace(rutaFallback) || !File::Exists(rutaFallback) || rutaFallback == rutaFinal)
			{
				return nullptr;
			}

			try
			{
				cli::array<Byte>^ contenido = File::ReadAllBytes(rutaFallback);
				MemoryStream^ flujo = gcnew MemoryStream(contenido);
				Image^ temporal = Image::FromStream(flujo);
				Bitmap^ copia = gcnew Bitmap(temporal);
				delete temporal;
				delete flujo;
				return copia;
			}
			catch (Exception^)
			{
				return nullptr;
			}
		}
	}

	void MainForm::actualizarBotonActivo(Button^ botonActivo)
	{
		this->botonSidebarActivo = botonActivo;
		for each (Button ^ boton in this->botonesSidebar)
		{
			const bool esActivo = boton == botonActivo;
			aplicarEstiloSidebar(boton, esActivo, false);
		}
	}

	String^ MainForm::convertirSegundosATexto(int segundos)
	{
		if (segundos < 0)
		{
			segundos = 0;
		}

		const int minutos = segundos / 60;
		const int segundosRestantes = segundos % 60;
		return String::Format(L"{0:D2}:{1:D2}", minutos, segundosRestantes);
	}

	String^ MainForm::obtenerTextoPlayPausa(bool estaReproduciendo)
	{
		return estaReproduciendo ? L"\u23F8" : L"\u25B6";
	}

	String^ MainForm::obtenerTextoAnterior()
	{
		return L"\u23EE";
	}

	String^ MainForm::obtenerTextoSiguiente()
	{
		return L"\u23ED";
	}

	String^ MainForm::obtenerTextoFavorito(bool esFavorita)
	{
		return esFavorita ? L"\u2665" : L"\u2661";
	}

	String^ MainForm::obtenerRutaAudioCancion(const ::Cancion& cancion)
	{
		String^ rutaRegistrada = convertirAStringClr(cancion.getRutaAudio());
		if (!String::IsNullOrWhiteSpace(rutaRegistrada))
		{
			String^ rutaDirecta = rutaRegistrada;
			if (!Path::IsPathRooted(rutaDirecta))
			{
				rutaDirecta = resolverRutaAssetVisual(Path::Combine(L"Audio", rutaRegistrada));
			}

			if (!String::IsNullOrWhiteSpace(rutaDirecta) && File::Exists(rutaDirecta))
			{
				return rutaDirecta;
			}
		}

		String^ nombreArchivo = normalizarClaveAudio(convertirAStringClr(cancion.getArtista()))
			+ L"_"
			+ normalizarClaveAudio(convertirAStringClr(cancion.getTitulo()))
			+ L".mp3";

		if (String::IsNullOrWhiteSpace(nombreArchivo))
		{
			return String::Empty;
		}

		String^ ruta = resolverRutaAssetVisual(Path::Combine(L"Audio", nombreArchivo));
		return String::IsNullOrWhiteSpace(ruta) ? String::Empty : ruta;
	}

	int MainForm::obtenerDuracionMp3Segundos(String^ rutaAudio)
	{
		if (String::IsNullOrWhiteSpace(rutaAudio) || !File::Exists(rutaAudio))
		{
			return 0;
		}

		String^ rutaSegura = rutaAudio->Replace(L"\"", String::Empty);
		String^ aliasTemporal = L"uplay_audio_scan";
		ejecutarComandoMci(L"close " + aliasTemporal, nullptr);

		if (!ejecutarComandoMci(L"open \"" + rutaSegura + L"\" type mpegvideo alias " + aliasTemporal, nullptr))
		{
			ejecutarComandoMci(L"close " + aliasTemporal, nullptr);
			return 0;
		}

		ejecutarComandoMci(L"set " + aliasTemporal + L" time format milliseconds", nullptr);

		StringBuilder^ respuesta = gcnew StringBuilder(64);
		if (!ejecutarComandoMci(L"status " + aliasTemporal + L" length", respuesta))
		{
			ejecutarComandoMci(L"close " + aliasTemporal, nullptr);
			return 0;
		}

		ejecutarComandoMci(L"close " + aliasTemporal, nullptr);

		int milisegundos = 0;
		if (!Int32::TryParse(respuesta->ToString()->Trim(), milisegundos) || milisegundos <= 0)
		{
			return 0;
		}

		return Math::Max(1, (milisegundos + 999) / 1000);
	}

	void MainForm::aplicarVolumenAudioReal()
	{
		if (!this->reproduccionRealActiva)
		{
			return;
		}

		const int volumenSeguro = Math::Max(0, Math::Min(100, this->volumenActual));
		const int volumenMci = volumenSeguro * 10;
		System::String^ comando = L"setaudio uplay_audio_real volume to " + Convert::ToString(volumenMci);
		if (!ejecutarComandoMci(comando, nullptr))
		{
			System::Diagnostics::Debug::WriteLine(
				L"[Audio] No se pudo aplicar volumen MCI: " + Convert::ToString(volumenMci));
		}
	}

	void MainForm::sincronizarDuracionCancionEnColecciones(const ::Cancion& cancionActualizada)
	{
		if (this->gestor == nullptr || cancionActualizada.getCodigo().empty())
		{
			return;
		}

		ListaSimple<::Cancion>& favoritos = this->gestor->obtenerFavoritos();
		for (int indice = 0; indice < favoritos.contar(); ++indice)
		{
			::Cancion* favorita = favoritos.obtenerPorPosicion(indice);
			if (favorita != nullptr && favorita->getCodigo() == cancionActualizada.getCodigo())
			{
				favorita->setDuracionSegundos(cancionActualizada.getDuracionSegundos());
			}
		}

		ListaSimple<::Playlist>& playlists = this->gestor->obtenerPlaylists();
		for (int indicePlaylist = 0; indicePlaylist < playlists.contar(); ++indicePlaylist)
		{
			::Playlist* playlist = playlists.obtenerPorPosicion(indicePlaylist);
			if (playlist == nullptr)
			{
				continue;
			}

			playlist->actualizarCancion(cancionActualizada);
		}
	}

	void MainForm::sincronizarDuracionesConMP3()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			::Cancion* cancion = canciones.obtenerPorPosicion(indice);
			if (cancion == nullptr)
			{
				continue;
			}

			String^ rutaAudio = obtenerRutaAudioCancion(*cancion);
			const int duracionReal = obtenerDuracionMp3Segundos(rutaAudio);
			if (duracionReal <= 0)
			{
				continue;
			}

			cancion->setDuracionSegundos(duracionReal);
			sincronizarDuracionCancionEnColecciones(*cancion);
		}
	}

	bool MainForm::ejecutarComandoMci(String^ comando, StringBuilder^ respuesta)
	{
		try
		{
			pin_ptr<const wchar_t> comandoFijado = PtrToStringChars(comando);
			if (respuesta == nullptr)
			{
				return mciSendStringW(comandoFijado, nullptr, 0, nullptr) == 0;
			}

			const int longitud = Math::Max(32, respuesta->Capacity + 1);
			std::vector<wchar_t> buffer(static_cast<size_t>(longitud), L'\0');
			const bool exito = mciSendStringW(comandoFijado, buffer.data(), static_cast<UINT>(buffer.size()), nullptr) == 0;
			respuesta->Clear();
			if (exito)
			{
				respuesta->Append(gcnew String(buffer.data()));
			}
			return exito;
		}
		catch (Exception^)
		{
			return false;
		}
	}

	void MainForm::detenerAudioReal()
	{
		ejecutarComandoMci(L"stop uplay_audio_real", nullptr);
		ejecutarComandoMci(L"close uplay_audio_real", nullptr);
		this->reproduccionRealActiva = false;
		this->procesandoFinCancionReal = false;
	}

	int MainForm::obtenerDuracionAudioRealSegundos()
	{
		if (!this->reproduccionRealActiva)
		{
			return 0;
		}

		StringBuilder^ respuesta = gcnew StringBuilder(64);
		if (!ejecutarComandoMci(L"status uplay_audio_real length", respuesta))
		{
			return 0;
		}

		int milisegundos = 0;
		if (!Int32::TryParse(respuesta->ToString()->Trim(), milisegundos) || milisegundos <= 0)
		{
			return 0;
		}

		return Math::Max(1, (milisegundos + 999) / 1000);
	}

	int MainForm::obtenerPosicionAudioRealSegundos()
	{
		if (!this->reproduccionRealActiva)
		{
			return 0;
		}

		StringBuilder^ respuesta = gcnew StringBuilder(64);
		if (!ejecutarComandoMci(L"status uplay_audio_real position", respuesta))
		{
			return 0;
		}

		int milisegundos = 0;
		if (!Int32::TryParse(respuesta->ToString()->Trim(), milisegundos) || milisegundos < 0)
		{
			return 0;
		}

		return milisegundos / 1000;
	}

	String^ MainForm::consultarEstadoAudioReal()
	{
		if (!this->reproduccionRealActiva)
		{
			return String::Empty;
		}

		StringBuilder^ respuesta = gcnew StringBuilder(64);
		if (!ejecutarComandoMci(L"status uplay_audio_real mode", respuesta))
		{
			return String::Empty;
		}

		return respuesta->ToString()->Trim()->ToLowerInvariant();
	}

	void MainForm::actualizarProgresoAudioReal()
	{
		if (!this->reproduccionRealActiva)
		{
			return;
		}

		this->progresoActual = obtenerPosicionAudioRealSegundos();
		if (this->progresoActual < 0)
		{
			this->progresoActual = 0;
		}
		if (this->duracionActual > 0 && this->progresoActual > this->duracionActual)
		{
			this->progresoActual = this->duracionActual;
		}

		if (this->progressBarReproduccion != nullptr)
		{
			this->progressBarReproduccion->Minimum = 0;
			this->progressBarReproduccion->Maximum = Math::Max(1, this->duracionActual);
			this->progressBarReproduccion->Value = Math::Max(0, Math::Min(this->progresoActual, this->progressBarReproduccion->Maximum));
		}
	}

	bool MainForm::reproducirAudioReal(String^ rutaAudio, const ::Cancion& cancion)
	{
		if (String::IsNullOrWhiteSpace(rutaAudio) || !File::Exists(rutaAudio))
		{
			return false;
		}

		detenerAudioReal();

		String^ rutaSegura = rutaAudio->Replace(L"\"", String::Empty);
		if (!ejecutarComandoMci(L"open \"" + rutaSegura + L"\" type mpegvideo alias uplay_audio_real", nullptr))
		{
			detenerAudioReal();
			return false;
		}

		if (!ejecutarComandoMci(L"set uplay_audio_real time format milliseconds", nullptr))
		{
			detenerAudioReal();
			return false;
		}

		if (!ejecutarComandoMci(L"play uplay_audio_real", nullptr))
		{
			detenerAudioReal();
			return false;
		}

		this->reproduccionRealActiva = true;
		aplicarVolumenAudioReal();
		this->procesandoFinCancionReal = false;
		this->duracionActual = cancion.getDuracionSegundos();
		if (this->duracionActual <= 0)
		{
			this->duracionActual = obtenerDuracionAudioRealSegundos();
		}
		if (this->duracionActual <= 0)
		{
			this->duracionActual = 1;
		}

		this->progresoActual = 0;
		if (this->progressBarReproduccion != nullptr)
		{
			this->progressBarReproduccion->Minimum = 0;
			this->progressBarReproduccion->Maximum = Math::Max(1, this->duracionActual);
			this->progressBarReproduccion->Value = 0;
		}

		return true;
	}

	void MainForm::actualizarTiempoReproductor()
	{
		if (this->labelTiempoActualReproductor == nullptr || this->labelDuracionTotalReproductor == nullptr)
		{
			return;
		}

		if (this->gestor != nullptr && this->gestor->existeCancionActual())
		{
			int duracionVisible = this->duracionActual;
			if (duracionVisible <= 0)
			{
				const Cancion cancionActual = this->gestor->obtenerCancionActual();
				duracionVisible = cancionActual.getDuracionSegundos();
			}

			if (duracionVisible < 0)
			{
				duracionVisible = 0;
			}

			int progresoVisible = this->progresoActual;
			if (progresoVisible < 0)
			{
				progresoVisible = 0;
			}
			if (duracionVisible > 0 && progresoVisible > duracionVisible)
			{
				progresoVisible = duracionVisible;
			}

			this->labelTiempoActualReproductor->Text = convertirSegundosATexto(progresoVisible);
			this->labelDuracionTotalReproductor->Text = convertirSegundosATexto(duracionVisible);
			return;
		}

		this->labelTiempoActualReproductor->Text = L"00:00";
		this->labelDuracionTotalReproductor->Text = L"00:00";
	}

	void MainForm::actualizarEstadoReproductor()
	{
		if (this->gestor != nullptr && this->gestor->existeCancionActual())
		{
			const Cancion cancion = this->gestor->obtenerCancionActual();
			this->labelEstadoReproductor->Text = convertirAStringClr(cancion.getTitulo() + " - " + cancion.getArtista());
			String^ album = convertirAStringClr(cancion.getAlbum());
			String^ genero = convertirAStringClr(cancion.getGenero());
			if (String::IsNullOrWhiteSpace(album))
			{
				album = L"Album desconocido";
			}
			if (String::IsNullOrWhiteSpace(genero))
			{
				genero = L"Genero desconocido";
			}
			this->labelDetalleReproductor->Text = album + L" | " + genero;
			if (this->pictureBoxPortadaReproductor != nullptr)
			{
				Image^ anterior = this->pictureBoxPortadaReproductor->Image;
				this->pictureBoxPortadaReproductor->Image = cargarImagenSegura(
					obtenerRutaPortada(
						convertirAStringClr(cancion.getAlbum()),
						convertirAStringClr(cancion.getTitulo()),
						convertirAStringClr(cancion.getArtista())));
				if (anterior != nullptr)
				{
					delete anterior;
				}
			}
			this->buttonPlayPause->Enabled = true;
			this->buttonPlayPause->Text = obtenerTextoPlayPausa(this->reproduciendo);
			if (this->buttonFavoritoReproductor != nullptr)
			{
				const bool esFavorita = this->gestor->esFavoritaPorCodigo(cancion.getCodigo());
				this->buttonFavoritoReproductor->Enabled = true;
				this->buttonFavoritoReproductor->Text = obtenerTextoFavorito(esFavorita);
				this->buttonFavoritoReproductor->BackColor = esFavorita
					? Color::FromArgb(0, 245, 200)
					: Color::FromArgb(11, 15, 16);
				this->buttonFavoritoReproductor->ForeColor = esFavorita
					? Color::Black
					: Color::White;
			}
		}
		else
		{
			this->labelEstadoReproductor->Text = L"No hay cancion reproduciendose";
			this->labelDetalleReproductor->Text = L"Selecciona una cancion para comenzar";
			if (this->pictureBoxPortadaReproductor != nullptr)
			{
				Image^ anterior = this->pictureBoxPortadaReproductor->Image;
				this->pictureBoxPortadaReproductor->Image = cargarImagenSegura(resolverRutaAssetVisual(L"uplay_logo.png"));
				if (anterior != nullptr)
				{
					delete anterior;
				}
			}
			this->buttonPlayPause->Enabled = false;
			this->buttonPlayPause->Text = obtenerTextoPlayPausa(false);
			this->progressBarReproduccion->Minimum = 0;
			this->progressBarReproduccion->Maximum = 100;
			this->progressBarReproduccion->Value = 0;
			if (this->buttonFavoritoReproductor != nullptr)
			{
				this->buttonFavoritoReproductor->Enabled = false;
				this->buttonFavoritoReproductor->Text = obtenerTextoFavorito(false);
				this->buttonFavoritoReproductor->BackColor = Color::FromArgb(11, 15, 16);
				this->buttonFavoritoReproductor->ForeColor = Color::White;
			}
		}

		actualizarTiempoReproductor();

		if (this->labelColaReproductor != nullptr)
		{
			const int cantidadCola = this->gestor != nullptr ? this->gestor->contarCola() : 0;
			this->labelColaReproductor->Text = L"Cola: " + Convert::ToString(cantidadCola);
		}

		if (this->buttonSiguiente != nullptr)
		{
			const bool hayCancionesDisponibles = this->gestor != nullptr && this->gestor->obtenerCanciones().contar() > 0;
			this->buttonSiguiente->Enabled = hayCancionesDisponibles;
			this->buttonSiguiente->Text = obtenerTextoSiguiente();
		}

		if (this->buttonAnterior != nullptr)
		{
			const bool hayAnterior = this->gestor != nullptr
				&& this->gestor->existeCancionActual()
				&& this->historialNavegacionSesion != nullptr
				&& this->indiceHistorialNavegacionSesion > 0
				&& this->indiceHistorialNavegacionSesion < this->historialNavegacionSesion->Count;
			this->buttonAnterior->Enabled = hayAnterior;
			this->buttonAnterior->Text = obtenerTextoAnterior();
		}
	}

	bool MainForm::codigoFueReproducidoRecientemente(const std::string& codigo, int limite)
	{
		if (this->gestor == nullptr || codigo.empty() || limite <= 0)
		{
			return false;
		}

		ListaSimple<::Reproduccion> recientes = this->gestor->obtenerUltimasReproducciones(limite);
		for (int indice = 0; indice < recientes.contar(); ++indice)
		{
			::Reproduccion* reproduccion = recientes.obtenerPorPosicion(indice);
			if (reproduccion != nullptr && reproduccion->getCodigoCancion() == codigo)
			{
				return true;
			}
		}

		return false;
	}

	std::string MainForm::obtenerCodigoSiguienteSugerido()
	{
		if (this->gestor == nullptr)
		{
			return std::string();
		}

		ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
		if (canciones.contar() == 0)
		{
			return std::string();
		}

		const bool hayCancionActual = this->gestor->existeCancionActual();
		::Cancion cancionActual;
		if (hayCancionActual)
		{
			cancionActual = this->gestor->obtenerCancionActual();
		}

		ListaSimple<::Reproduccion> recientes = this->gestor->obtenerUltimasReproducciones(3);
		ListaSimple<::Cancion>& favoritos = this->gestor->obtenerFavoritos();
		List<String^>^ candidatosGeneroDistintoArtista = gcnew List<String^>();
		List<String^>^ candidatosRelacionados = gcnew List<String^>();
		List<String^>^ candidatosMismoArtista = gcnew List<String^>();
		List<String^>^ candidatosPopulares = gcnew List<String^>();
		List<String^>^ candidatosDescubrimiento = gcnew List<String^>();

		const bool bloquearUltimoArtista = this->rachaArtistaSugeridoInterno >= 2
			&& !String::IsNullOrWhiteSpace(this->ultimoArtistaSugeridoInterno);

		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			::Cancion* candidata = canciones.obtenerPorPosicion(indice);
			if (candidata == nullptr || candidata->getCodigo().empty())
			{
				continue;
			}

			if (hayCancionActual && candidata->getCodigo() == cancionActual.getCodigo())
			{
				continue;
			}

			if (codigoFueReproducidoRecientemente(candidata->getCodigo(), 3) || codigoFueSugeridoRecientemente(candidata->getCodigo()))
			{
				continue;
			}

			const bool mismoArtistaActual = hayCancionActual
				&& !candidata->getArtista().empty()
				&& candidata->getArtista() == cancionActual.getArtista();
			const bool mismoGeneroActual = hayCancionActual
				&& !candidata->getGenero().empty()
				&& candidata->getGenero() == cancionActual.getGenero();
			const bool mismoAlbumActual = hayCancionActual
				&& !candidata->getAlbum().empty()
				&& candidata->getAlbum() == cancionActual.getAlbum();

			String^ artistaCandidatoClr = convertirAStringClr(candidata->getArtista());
			const bool bloquearPorRachaArtista = bloquearUltimoArtista
				&& !String::IsNullOrWhiteSpace(artistaCandidatoClr)
				&& String::Equals(artistaCandidatoClr, this->ultimoArtistaSugeridoInterno, StringComparison::OrdinalIgnoreCase);

			bool relacionadaHistorialFavoritos = false;
			for (int indiceReciente = 0; indiceReciente < recientes.contar(); ++indiceReciente)
			{
				::Reproduccion* reproduccion = recientes.obtenerPorPosicion(indiceReciente);
				if (reproduccion == nullptr)
				{
					continue;
				}

				if (!candidata->getArtista().empty() && candidata->getArtista() == reproduccion->getArtista())
				{
					relacionadaHistorialFavoritos = true;
				}
				if (!candidata->getAlbum().empty() && candidata->getAlbum() == reproduccion->getAlbum())
				{
					relacionadaHistorialFavoritos = true;
				}
				if (!candidata->getGenero().empty() && candidata->getGenero() == reproduccion->getGenero())
				{
					relacionadaHistorialFavoritos = true;
				}
			}

			for (int indiceFavorito = 0; indiceFavorito < favoritos.contar(); ++indiceFavorito)
			{
				::Cancion* favorita = favoritos.obtenerPorPosicion(indiceFavorito);
				if (favorita == nullptr)
				{
					continue;
				}

				if (candidata->getCodigo() == favorita->getCodigo())
				{
					relacionadaHistorialFavoritos = true;
				}
				if (!candidata->getArtista().empty() && candidata->getArtista() == favorita->getArtista())
				{
					relacionadaHistorialFavoritos = true;
				}
				if (!candidata->getAlbum().empty() && candidata->getAlbum() == favorita->getAlbum())
				{
					relacionadaHistorialFavoritos = true;
				}
				if (!candidata->getGenero().empty() && candidata->getGenero() == favorita->getGenero())
				{
					relacionadaHistorialFavoritos = true;
				}
			}

			if (mismoGeneroActual && !mismoArtistaActual && !bloquearPorRachaArtista)
			{
				agregarCodigoCandidatoUnico(candidatosGeneroDistintoArtista, candidata->getCodigo());
			}

			if ((relacionadaHistorialFavoritos || mismoAlbumActual) && !bloquearPorRachaArtista)
			{
				agregarCodigoCandidatoUnico(candidatosRelacionados, candidata->getCodigo());
			}

			if (mismoArtistaActual && !bloquearPorRachaArtista)
			{
				agregarCodigoCandidatoUnico(candidatosMismoArtista, candidata->getCodigo());
			}

			if (candidata->getReproducciones() >= 60)
			{
				agregarCodigoCandidatoUnico(candidatosPopulares, candidata->getCodigo());
			}

			if (!bloquearPorRachaArtista)
			{
				agregarCodigoCandidatoUnico(candidatosDescubrimiento, candidata->getCodigo());
			}
		}

		if (bloquearUltimoArtista
			&& candidatosGeneroDistintoArtista->Count == 0
			&& candidatosRelacionados->Count == 0
			&& candidatosPopulares->Count == 0
			&& candidatosDescubrimiento->Count == 0)
		{
			for (int indice = 0; indice < canciones.contar(); ++indice)
			{
				::Cancion* candidata = canciones.obtenerPorPosicion(indice);
				if (candidata == nullptr || candidata->getCodigo().empty())
				{
					continue;
				}

				if (hayCancionActual && candidata->getCodigo() == cancionActual.getCodigo())
				{
					continue;
				}

				if (codigoFueReproducidoRecientemente(candidata->getCodigo(), 3) || codigoFueSugeridoRecientemente(candidata->getCodigo()))
				{
					continue;
				}

				agregarCodigoCandidatoUnico(candidatosDescubrimiento, candidata->getCodigo());
			}
		}

		int intento = this->randomSiguienteInterno != nullptr ? this->randomSiguienteInterno->Next(100) : 0;
		std::string elegido;

		if (intento < 40)
		{
			elegido = elegirCodigoAleatorio(candidatosGeneroDistintoArtista);
		}
		else if (intento < 70)
		{
			elegido = elegirCodigoAleatorio(candidatosRelacionados);
		}
		else if (intento < 80)
		{
			elegido = elegirCodigoAleatorio(candidatosMismoArtista);
		}
		else if (intento < 90)
		{
			elegido = elegirCodigoAleatorio(candidatosPopulares);
		}
		else
		{
			elegido = elegirCodigoAleatorio(candidatosDescubrimiento);
		}

		if (!elegido.empty())
		{
			return elegido;
		}

		elegido = elegirCodigoAleatorio(candidatosGeneroDistintoArtista);
		if (!elegido.empty())
		{
			return elegido;
		}

		elegido = elegirCodigoAleatorio(candidatosRelacionados);
		if (!elegido.empty())
		{
			return elegido;
		}

		elegido = elegirCodigoAleatorio(candidatosPopulares);
		if (!elegido.empty())
		{
			return elegido;
		}

		elegido = elegirCodigoAleatorio(candidatosMismoArtista);
		if (!elegido.empty())
		{
			return elegido;
		}

		elegido = elegirCodigoAleatorio(candidatosDescubrimiento);
		if (!elegido.empty())
		{
			return elegido;
		}

		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			::Cancion* candidata = canciones.obtenerPorPosicion(indice);
			if (candidata == nullptr || candidata->getCodigo().empty())
			{
				continue;
			}

			if (hayCancionActual && candidata->getCodigo() == cancionActual.getCodigo())
			{
				continue;
			}

			return candidata->getCodigo();
		}

		return std::string();
	}

	void MainForm::registrarCancionEnHistorialNavegacion(const std::string& codigo)
	{
		if (this->historialNavegacionSesion == nullptr || codigo.empty())
		{
			return;
		}

		while (this->historialNavegacionSesion->Count - 1 > this->indiceHistorialNavegacionSesion)
		{
			this->historialNavegacionSesion->RemoveAt(this->historialNavegacionSesion->Count - 1);
		}

		this->historialNavegacionSesion->Add(convertirAStringClr(codigo));
		this->indiceHistorialNavegacionSesion = this->historialNavegacionSesion->Count - 1;
	}

	bool MainForm::finalizarReproduccionActual(bool registrarEnHistorialNavegacion, bool reiniciarContextoSiguiente, bool registrarComoSugerida)
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return false;
		}

		const Cancion cancionActual = this->gestor->obtenerCancionActual();
		if (cancionActual.getCodigo().empty())
		{
			return false;
		}

		if (registrarEnHistorialNavegacion)
		{
			registrarCancionEnHistorialNavegacion(cancionActual.getCodigo());
		}

		if (registrarComoSugerida)
		{
			registrarCancionSugeridaInterna(cancionActual);
		}
		else if (reiniciarContextoSiguiente)
		{
			reiniciarContextoSiguienteInterno();
		}

		iniciarReproduccionActual();
		actualizarPantallasCanciones();
		return true;
	}

	bool MainForm::reproducirAnteriorDisponible(bool mostrarMensajeSiNoHay)
	{
		if (this->gestor == nullptr
			|| !this->gestor->existeCancionActual()
			|| this->historialNavegacionSesion == nullptr
			|| this->indiceHistorialNavegacionSesion <= 0
			|| this->indiceHistorialNavegacionSesion >= this->historialNavegacionSesion->Count)
		{
			if (mostrarMensajeSiNoHay)
			{
				mostrarToast(L"No hay cancion anterior.");
			}
			return false;
		}

		const int indiceAnterior = this->indiceHistorialNavegacionSesion - 1;
		String^ codigoAnteriorClr = this->historialNavegacionSesion[indiceAnterior];
		const std::string codigoAnterior = convertirAStdString(codigoAnteriorClr);
		if (codigoAnterior.empty())
		{
			if (mostrarMensajeSiNoHay)
			{
				mostrarToast(L"No hay cancion anterior.");
			}
			return false;
		}

		if (!this->gestor->reproducirCancionPorCodigo(codigoAnterior))
		{
			if (mostrarMensajeSiNoHay)
			{
				mostrarToast(L"No hay cancion anterior.");
			}
			return false;
		}

		this->indiceHistorialNavegacionSesion = indiceAnterior;
		return finalizarReproduccionActual(false, true, false);
	}

	bool MainForm::reproducirSiguienteDisponible(bool mostrarMensajeSiNoHay)
	{
		if (this->gestor == nullptr)
		{
			return false;
		}

		if (this->gestor->contarCola() > 0 && this->gestor->reproducirSiguienteEnCola())
		{
			return finalizarReproduccionActual(true, true, false);
		}

		if (this->historialNavegacionSesion != nullptr
			&& this->indiceHistorialNavegacionSesion >= 0
			&& this->indiceHistorialNavegacionSesion < this->historialNavegacionSesion->Count - 1)
		{
			const int indiceSiguiente = this->indiceHistorialNavegacionSesion + 1;
			String^ codigoSiguienteClr = this->historialNavegacionSesion[indiceSiguiente];
			const std::string codigoSiguiente = convertirAStdString(codigoSiguienteClr);
			if (!codigoSiguiente.empty() && this->gestor->reproducirCancionPorCodigo(codigoSiguiente))
			{
				this->indiceHistorialNavegacionSesion = indiceSiguiente;
				return finalizarReproduccionActual(false, true, false);
			}
		}

		const std::string codigoSugerido = obtenerCodigoSiguienteSugerido();
		if (!codigoSugerido.empty() && this->gestor->reproducirCancionPorCodigo(codigoSugerido))
		{
			return finalizarReproduccionActual(true, false, true);
		}

		if (mostrarMensajeSiNoHay)
		{
			mostrarToast(L"No hay mas canciones disponibles.");
		}

		return false;
	}

	void MainForm::actualizarPantallasCanciones()
	{
		if (this->dataGridViewCatalogo != nullptr)
		{
			cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
		}

		if (this->dataGridViewBuscar != nullptr)
		{
			cargarBusquedaEnTabla(obtenerTextoSeguro(this->textBoxBusquedaGeneral));
		}

		if (this->dataGridViewFavoritos != nullptr)
		{
			cargarFavoritosEnTabla();
		}

		if (this->dataGridViewRanking != nullptr)
		{
			cargarVistaRanking();
		}

		if (this->dataGridViewRecomendaciones != nullptr)
		{
			actualizarFiltroRecomendacionesVisual();
		}

		if (this->dataGridViewHistorialBiblioteca != nullptr)
		{
			cargarHistorialEnTabla();
		}

		if (this->dataGridViewColaBiblioteca != nullptr)
		{
			cargarColaEnTabla();
		}

		if (this->labelResumenBibliotecaCompacto != nullptr)
		{
			actualizarResumenBiblioteca();
		}

		if (this->dataGridViewPlaylists != nullptr)
		{
			cargarPlaylistsEnTabla();
		}

		if (this->flowLayoutPanelPlaylists != nullptr)
		{
			cargarCardsPlaylists();
		}

		if (this->dataGridViewCancionesDisponiblesPlaylist != nullptr)
		{
			cargarCancionesDisponiblesPlaylistEnTabla(obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist));
		}

		actualizarEstadoReproductor();
	}

	void MainForm::reiniciarContextoSiguienteInterno()
	{
		this->ultimoArtistaSugeridoInterno = String::Empty;
		this->rachaArtistaSugeridoInterno = 0;
	}

	void MainForm::registrarCancionSugeridaInterna(const ::Cancion& cancion)
	{
		String^ codigo = convertirAStringClr(cancion.getCodigo());
		if (!String::IsNullOrWhiteSpace(codigo))
		{
			for (int indice = this->codigosSugeridosRecientes->Count - 1; indice >= 0; --indice)
			{
				if (String::Equals(this->codigosSugeridosRecientes[indice], codigo, StringComparison::OrdinalIgnoreCase))
				{
					this->codigosSugeridosRecientes->RemoveAt(indice);
				}
			}

			this->codigosSugeridosRecientes->Add(codigo);
			while (this->codigosSugeridosRecientes->Count > 10)
			{
				this->codigosSugeridosRecientes->RemoveAt(0);
			}
		}

		String^ artista = convertirAStringClr(cancion.getArtista());
		if (!String::IsNullOrWhiteSpace(artista) && String::Equals(this->ultimoArtistaSugeridoInterno, artista, StringComparison::OrdinalIgnoreCase))
		{
			++this->rachaArtistaSugeridoInterno;
		}
		else
		{
			this->ultimoArtistaSugeridoInterno = artista;
			this->rachaArtistaSugeridoInterno = String::IsNullOrWhiteSpace(artista) ? 0 : 1;
		}
	}

	bool MainForm::codigoFueSugeridoRecientemente(const std::string& codigo)
	{
		if (codigo.empty() || this->codigosSugeridosRecientes == nullptr)
		{
			return false;
		}

		String^ codigoClr = convertirAStringClr(codigo);
		for each (String ^ codigoReciente in this->codigosSugeridosRecientes)
		{
			if (String::Equals(codigoReciente, codigoClr, StringComparison::OrdinalIgnoreCase))
			{
				return true;
			}
		}

		return false;
	}

	void MainForm::agregarCodigoCandidatoUnico(System::Collections::Generic::List<System::String^>^ lista, const std::string& codigo)
	{
		if (lista == nullptr || codigo.empty())
		{
			return;
		}

		String^ codigoClr = convertirAStringClr(codigo);
		if (!lista->Contains(codigoClr))
		{
			lista->Add(codigoClr);
		}
	}

	std::string MainForm::elegirCodigoAleatorio(System::Collections::Generic::List<System::String^>^ lista)
	{
		if (lista == nullptr || lista->Count == 0 || this->randomSiguienteInterno == nullptr)
		{
			return std::string();
		}

		const int indice = this->randomSiguienteInterno->Next(lista->Count);
		String^ codigo = lista[indice];
		return codigo == nullptr ? std::string() : convertirAStdString(codigo);
	}

	void MainForm::reiniciarControlesDinamicos()
	{
		this->textBoxBusquedaCatalogo = nullptr;
		this->buttonBuscarCatalogo = nullptr;
		this->buttonLimpiarCatalogo = nullptr;
		this->buttonReproducirCatalogo = nullptr;
		this->buttonAgregarColaCatalogo = nullptr;
		this->buttonFavoritoCatalogo = nullptr;
		this->labelOrdenCatalogo = nullptr;
		this->buttonOrdenTituloCatalogo = nullptr;
		this->buttonOrdenArtistaCatalogo = nullptr;
		this->buttonOrdenReproduccionesCatalogo = nullptr;
		this->buttonRestaurarCatalogo = nullptr;
		this->dataGridViewCatalogo = nullptr;
		this->textBoxBusquedaGeneral = nullptr;
		this->buttonBuscarGeneral = nullptr;
		this->buttonLimpiarGeneral = nullptr;
		this->buttonReproducirBusqueda = nullptr;
		this->buttonAgregarColaBusqueda = nullptr;
		this->labelEstadoBusqueda = nullptr;
		this->dataGridViewBuscar = nullptr;
		this->labelResumenBibliotecaCompacto = nullptr;
		this->buttonReproducirSiguienteBiblioteca = nullptr;
		this->buttonLimpiarColaBiblioteca = nullptr;
		this->buttonLimpiarHistorialBiblioteca = nullptr;
		this->labelEstadoHistorialBiblioteca = nullptr;
		this->labelEstadoColaBiblioteca = nullptr;
		this->dataGridViewHistorialBiblioteca = nullptr;
		this->dataGridViewColaBiblioteca = nullptr;
		this->panelCrearPlaylistFormulario = nullptr;
		this->panelCampoNombrePlaylist = nullptr;
		this->textBoxNombrePlaylist = nullptr;
		this->textBoxDescripcionPlaylist = nullptr;
		this->buttonCrearPlaylist = nullptr;
		this->flowLayoutPanelPlaylists = nullptr;
		this->panelTarjetasPlaylists = nullptr;
		this->dataGridViewPlaylists = nullptr;
		this->labelEstadoPlaylists = nullptr;
		this->buttonVolverDetallePlaylist = nullptr;
		this->labelPlaylistSeleccionada = nullptr;
		this->labelDetallePlaylistSeleccionada = nullptr;
		this->labelEstadoCancionesPlaylist = nullptr;
		this->buttonReproducirCancionPlaylist = nullptr;
		this->buttonQuitarCancionPlaylist = nullptr;
		this->buttonEliminarPlaylist = nullptr;
		this->buttonAgregarColaPlaylist = nullptr;
		this->buttonAbrirAgregarCancionesPlaylist = nullptr;
		this->comboBoxOrdenPlaylist = nullptr;
		this->dataGridViewCancionesPlaylist = nullptr;
		this->textBoxFiltroCancionesPlaylist = nullptr;
		this->buttonFiltrarCancionesPlaylist = nullptr;
		this->buttonLimpiarCancionesPlaylist = nullptr;
		this->buttonVolverPlaylists = nullptr;
		this->buttonAgregarCancionPlaylist = nullptr;
		this->labelEstadoAgregarCancionesPlaylist = nullptr;
		this->dataGridViewCancionesDisponiblesPlaylist = nullptr;
		this->buttonReproducirFavorito = nullptr;
		this->buttonAgregarColaFavorito = nullptr;
		this->dataGridViewFavoritos = nullptr;
		this->buttonActualizarRanking = nullptr;
		this->buttonReproducirRanking = nullptr;
		this->buttonAgregarColaRanking = nullptr;
		this->labelMetricasRanking = nullptr;
		this->labelEstadoRanking = nullptr;
		this->layoutPodioRanking = nullptr;
		this->dataGridViewRanking = nullptr;
		this->comboBoxCancionBaseRecomendaciones = nullptr;
		this->buttonBuscarSimilares = nullptr;
		this->buttonRecomendadasParaMi = nullptr;
		this->buttonBasadasHistorial = nullptr;
		this->buttonBasadasFavoritos = nullptr;
		this->buttonDescubrimientoRecomendacion = nullptr;
		this->buttonActualizarRecomendaciones = nullptr;
		this->buttonReproducirRecomendacion = nullptr;
		this->buttonAgregarColaRecomendacion = nullptr;
		this->buttonFavoritoRecomendacion = nullptr;
		this->labelEstadoRecomendaciones = nullptr;
		this->dataGridViewRecomendaciones = nullptr;
		if (this->codigosCancionBaseRecomendaciones != nullptr)
		{
			this->codigosCancionBaseRecomendaciones->Clear();
		}
	}

	void MainForm::iniciarReproduccionActual()
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		const Cancion cancionActual = this->gestor->obtenerCancionActual();
		this->timerReproduccion->Stop();
		this->procesandoFinCancionReal = false;
		String^ rutaAudio = obtenerRutaAudioCancion(cancionActual);
		const bool usandoAudioReal = reproducirAudioReal(rutaAudio, cancionActual);
		if (!usandoAudioReal)
		{
			detenerAudioReal();
			this->duracionActual = cancionActual.getDuracionSegundos();
			if (this->duracionActual <= 0)
			{
				this->duracionActual = 1;
			}

			this->progresoActual = 0;
			this->progressBarReproduccion->Minimum = 0;
			this->progressBarReproduccion->Maximum = this->duracionActual;
			this->progressBarReproduccion->Value = 0;
		}

		this->reproduciendo = true;
		this->buttonPlayPause->Text = obtenerTextoPlayPausa(true);
		this->timerReproduccion->Start();
		actualizarEstadoReproductor();
	}

	void MainForm::pausarReproduccion()
	{
		this->reproduciendo = false;
		this->timerReproduccion->Stop();
		if (this->reproduccionRealActiva)
		{
			ejecutarComandoMci(L"pause uplay_audio_real", nullptr);
		}
		this->buttonPlayPause->Text = obtenerTextoPlayPausa(false);
	}

	void MainForm::reanudarReproduccion()
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		const Cancion cancionActual = this->gestor->obtenerCancionActual();
		bool reinicioAudioReal = false;
		if (!this->reproduccionRealActiva)
		{
			String^ rutaAudio = obtenerRutaAudioCancion(cancionActual);
			if (!String::IsNullOrWhiteSpace(rutaAudio) && File::Exists(rutaAudio))
			{
				reinicioAudioReal = reproducirAudioReal(rutaAudio, cancionActual);
			}
		}

		if (this->progresoActual >= this->duracionActual && this->duracionActual > 0)
		{
			this->progresoActual = 0;
			this->progressBarReproduccion->Value = 0;
		}

		if (this->reproduccionRealActiva && !reinicioAudioReal)
		{
			ejecutarComandoMci(L"resume uplay_audio_real", nullptr);
		}

		this->reproduciendo = true;
		this->procesandoFinCancionReal = false;
		this->timerReproduccion->Start();
		this->buttonPlayPause->Text = obtenerTextoPlayPausa(true);
	}

	void MainForm::detenerReproduccion()
	{
		this->reproduciendo = false;
		this->timerReproduccion->Stop();
		if (this->reproduccionRealActiva)
		{
			detenerAudioReal();
		}
		this->buttonPlayPause->Text = obtenerTextoPlayPausa(false);
		if (this->duracionActual > 0)
		{
			this->progresoActual = this->duracionActual;
			this->progressBarReproduccion->Value = this->duracionActual;
		}
		actualizarTiempoReproductor();
	}

	void MainForm::mostrarToast(String^ mensaje)
	{
		if (this->panelToast == nullptr || this->labelToast == nullptr)
		{
			return;
		}

		this->labelToast->Text = String::IsNullOrWhiteSpace(mensaje) ? L"Notificacion" : mensaje;
		actualizarPosicionToast();
		this->panelToast->Visible = true;
		this->panelToast->BringToFront();

		if (this->timerToast != nullptr)
		{
			this->timerToast->Stop();
			this->timerToast->Start();
		}
	}

	void MainForm::ocultarToast()
	{
		if (this->timerToast != nullptr)
		{
			this->timerToast->Stop();
		}

		if (this->panelToast != nullptr)
		{
			this->panelToast->Visible = false;
		}
	}

	void MainForm::actualizarPosicionToast()
	{
		if (this->panelToast == nullptr)
		{
			return;
		}

		int referenciaX = this->ClientSize.Width;
		int referenciaY = this->ClientSize.Height;
		int margenDerecho = 28;
		int margenInferior = 18;

		if (this->panelContenido != nullptr)
		{
			referenciaX = this->panelContenido->Left + this->panelContenido->Width;
			referenciaY = this->panelContenido->Top + this->panelContenido->Height;
			margenDerecho = 26;
			margenInferior = 20;
		}

		int posicionX = Math::Max(12, referenciaX - this->panelToast->Width - margenDerecho);
		int posicionY = Math::Max(12, referenciaY - this->panelToast->Height - margenInferior);
		this->panelToast->Location = Point(posicionX, posicionY);
	}

	void MainForm::actualizarEstadoBusqueda(String^ mensaje)
	{
		if (this->labelEstadoBusqueda != nullptr)
		{
			this->labelEstadoBusqueda->Text = mensaje;
		}
	}

	void MainForm::actualizarEstadoAgregarCancionesPlaylist(String^ mensaje, bool esExito)
	{
		if (this->labelEstadoAgregarCancionesPlaylist == nullptr)
		{
			return;
		}

		this->labelEstadoAgregarCancionesPlaylist->ForeColor = esExito
			? Color::FromArgb(0, 245, 200)
			: Color::FromArgb(255, 196, 102);
		this->labelEstadoAgregarCancionesPlaylist->Text = mensaje;
	}

	String^ MainForm::convertirAStringClr(const std::string& texto)
	{
		return msclr::interop::marshal_as<String^>(texto);
	}

	std::string MainForm::convertirAStdString(String^ texto)
	{
		if (texto == nullptr)
		{
			return std::string();
		}

		return msclr::interop::marshal_as<std::string>(texto);
	}

	std::string MainForm::obtenerTextoSeguro(TextBox^ cuadroTexto)
	{
		if (cuadroTexto == nullptr)
		{
			return std::string();
		}

		return convertirAStdString(cuadroTexto->Text->Trim());
	}

	std::string MainForm::obtenerCodigoSeleccionado(DataGridView^ tabla)
	{
		if (tabla == nullptr || tabla->SelectedRows->Count == 0)
		{
			return std::string();
		}

		Object^ valor = tabla->SelectedRows[0]->Cells[L"colCodigo"]->Value;
		if (valor == nullptr)
		{
			return std::string();
		}

		return convertirAStdString(valor->ToString());
	}

	std::string MainForm::obtenerCodigoPlaylistSeleccionada()
	{
		if (this->dataGridViewPlaylists != nullptr && this->dataGridViewPlaylists->SelectedRows->Count > 0)
		{
			Object^ valor = this->dataGridViewPlaylists->SelectedRows[0]->Cells[L"colCodigoPlaylist"]->Value;
			if (valor != nullptr)
			{
				return convertirAStdString(valor->ToString());
			}
		}

		return convertirAStdString(this->codigoPlaylistActiva);
	}

	String^ MainForm::obtenerNombrePlaylistActiva()
	{
		if (this->gestor == nullptr)
		{
			return L"playlist seleccionada";
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		if (codigoPlaylist.empty())
		{
			return L"playlist seleccionada";
		}

		::Playlist* playlist = this->gestor->buscarPlaylistPorCodigo(codigoPlaylist);
		if (playlist == nullptr)
		{
			return L"playlist seleccionada";
		}

		return convertirAStringClr(playlist->getNombre());
	}

	void MainForm::actualizarLayoutCrearPlaylist()
	{
		if (this->panelCrearPlaylistFormulario == nullptr
			|| this->panelCampoNombrePlaylist == nullptr
			|| this->textBoxNombrePlaylist == nullptr
			|| this->buttonCrearPlaylist == nullptr)
		{
			return;
		}

		const int margenIzquierdo = 20;
		const int labelWidth = 130;
		const int espacioEntre = 10;
		const int botonWidth = 140;
		const int margenDerecho = 20;
		const int espacioBoton = 15;
		const int anchoPanel = this->panelCrearPlaylistFormulario->ClientSize.Width;

		int textboxX = margenIzquierdo + labelWidth + espacioEntre;
		int botonX = anchoPanel - margenDerecho - botonWidth;
		if (botonX < textboxX + 235)
		{
			botonX = textboxX + 235;
		}

		int textboxWidth = botonX - espacioBoton - textboxX;
		if (textboxWidth < 220)
		{
			textboxWidth = 220;
		}

		this->panelCampoNombrePlaylist->Location = System::Drawing::Point(textboxX, 40);
		this->panelCampoNombrePlaylist->Size = System::Drawing::Size(textboxWidth, 36);
		this->buttonCrearPlaylist->Location = System::Drawing::Point(botonX, 40);
		this->buttonCrearPlaylist->Size = System::Drawing::Size(botonWidth, 36);
		this->buttonCrearPlaylist->BringToFront();
	}

	MainForm::EstadoVistaTabla^ MainForm::capturarEstadoTabla(DataGridView^ tabla)
	{
		EstadoVistaTabla^ estado = gcnew EstadoVistaTabla();
		if (tabla == nullptr)
		{
			return estado;
		}

		try
		{
			estado->desplazamientoHorizontal = tabla->HorizontalScrollingOffset;
		}
		catch (...)
		{
			estado->desplazamientoHorizontal = 0;
		}

		if (tabla->Rows->Count == 0)
		{
			return estado;
		}

		try
		{
			estado->primeraFilaVisible = tabla->FirstDisplayedScrollingRowIndex;
		}
		catch (...)
		{
			estado->primeraFilaVisible = -1;
		}

		if (tabla->CurrentRow != nullptr)
		{
			estado->filaActual = tabla->CurrentRow->Index;
		}
		else if (tabla->SelectedRows->Count > 0)
		{
			estado->filaActual = tabla->SelectedRows[0]->Index;
		}

		if (estado->filaActual >= 0 && estado->filaActual < tabla->Rows->Count
			&& tabla->Columns->Contains(L"colCodigo"))
		{
			Object^ valorCodigo = tabla->Rows[estado->filaActual]->Cells[L"colCodigo"]->Value;
			if (valorCodigo != nullptr)
			{
				estado->codigoSeleccionado = System::Convert::ToString(valorCodigo);
			}
		}

		return estado;
	}

	void MainForm::restaurarEstadoTabla(DataGridView^ tabla, EstadoVistaTabla^ estado)
	{
		if (tabla == nullptr || estado == nullptr || tabla->Rows->Count == 0)
		{
			return;
		}

		int filaObjetivo = -1;
		if (!String::IsNullOrWhiteSpace(estado->codigoSeleccionado) && tabla->Columns->Contains(L"colCodigo"))
		{
			for (int indice = 0; indice < tabla->Rows->Count; ++indice)
			{
				Object^ valorCodigo = tabla->Rows[indice]->Cells[L"colCodigo"]->Value;
				if (valorCodigo != nullptr
					&& String::Equals(System::Convert::ToString(valorCodigo), estado->codigoSeleccionado, StringComparison::OrdinalIgnoreCase))
				{
					filaObjetivo = indice;
					break;
				}
			}
		}

		if (filaObjetivo < 0 && estado->filaActual >= 0)
		{
			filaObjetivo = Math::Min(estado->filaActual, tabla->Rows->Count - 1);
		}

		try
		{
			tabla->HorizontalScrollingOffset = Math::Max(0, estado->desplazamientoHorizontal);
		}
		catch (...)
		{
		}

		try
		{
			if (estado->primeraFilaVisible >= 0)
			{
				tabla->FirstDisplayedScrollingRowIndex = Math::Min(estado->primeraFilaVisible, tabla->Rows->Count - 1);
			}
		}
		catch (...)
		{
		}

		if (filaObjetivo >= 0 && filaObjetivo < tabla->Rows->Count)
		{
			try
			{
				tabla->ClearSelection();
				tabla->Rows[filaObjetivo]->Selected = true;
				int columnaActual = 0;
				if (tabla->Columns->Contains(L"colTitulo"))
				{
					columnaActual = tabla->Columns[L"colTitulo"]->Index;
				}
				tabla->CurrentCell = tabla->Rows[filaObjetivo]->Cells[columnaActual];
				tabla->FirstDisplayedScrollingRowIndex = Math::Min(
					estado->primeraFilaVisible >= 0 ? estado->primeraFilaVisible : filaObjetivo,
					tabla->Rows->Count - 1);
			}
			catch (...)
			{
			}
		}
	}

	void MainForm::configurarTablaCanciones(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		estilizarTabla(tabla);
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigo", L"Codigo");
		tabla->Columns[L"colCodigo"]->Visible = false;
		tabla->Columns->Add(L"colTitulo", L"Titulo");
		tabla->Columns->Add(L"colArtista", L"Artista");
		tabla->Columns->Add(L"colAlbum", L"Album");
		tabla->Columns->Add(L"colGenero", L"Genero");
		tabla->Columns->Add(L"colDuracion", L"Duracion");
		tabla->Columns->Add(L"colReproducciones", L"Reproducciones");
		tabla->Columns->Add(L"colFavorito", L"\u2665");
		tabla->Columns[L"colTitulo"]->FillWeight = 26;
		tabla->Columns[L"colArtista"]->FillWeight = 18;
		tabla->Columns[L"colAlbum"]->FillWeight = 20;
		tabla->Columns[L"colGenero"]->FillWeight = 11;
		tabla->Columns[L"colDuracion"]->FillWeight = 9;
		tabla->Columns[L"colReproducciones"]->FillWeight = 12;
		tabla->Columns[L"colFavorito"]->FillWeight = 4;
		tabla->Columns[L"colTitulo"]->MinimumWidth = 186;
		tabla->Columns[L"colArtista"]->MinimumWidth = 140;
		tabla->Columns[L"colAlbum"]->MinimumWidth = 164;
		tabla->Columns[L"colGenero"]->MinimumWidth = 102;
		tabla->Columns[L"colDuracion"]->MinimumWidth = 88;
		tabla->Columns[L"colReproducciones"]->MinimumWidth = 132;
		tabla->Columns[L"colFavorito"]->MinimumWidth = 52;
		tabla->Columns[L"colDuracion"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colReproducciones"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colFavorito"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colFavorito"]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colFavorito"]->SortMode = DataGridViewColumnSortMode::NotSortable;
		tabla->Columns[L"colFavorito"]->DefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI Symbol", 11.5f, FontStyle::Regular);
		tabla->Columns[L"colFavorito"]->DefaultCellStyle->Padding = Windows::Forms::Padding(0);
		tabla->CellClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellClick);
		tabla->CellFormatting += gcnew DataGridViewCellFormattingEventHandler(this, &MainForm::dataGridViewCanciones_CellFormatting);
	}

	void MainForm::configurarTablaPlaylists(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		estilizarTabla(tabla);
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigoPlaylist", L"Codigo");
		tabla->Columns[L"colCodigoPlaylist"]->Visible = false;
		tabla->Columns->Add(L"colNombrePlaylist", L"Nombre");
		tabla->Columns->Add(L"colDescripcionPlaylist", L"Descripcion");
		tabla->Columns->Add(L"colCantidadPlaylist", L"Canciones");
		tabla->Columns[L"colNombrePlaylist"]->FillWeight = 34;
		tabla->Columns[L"colDescripcionPlaylist"]->FillWeight = 46;
		tabla->Columns[L"colCantidadPlaylist"]->FillWeight = 20;
		tabla->Columns[L"colNombrePlaylist"]->MinimumWidth = 152;
		tabla->Columns[L"colDescripcionPlaylist"]->MinimumWidth = 220;
		tabla->Columns[L"colCantidadPlaylist"]->MinimumWidth = 108;
		tabla->Columns[L"colCantidadPlaylist"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
	}

	void MainForm::configurarTablaHistorial(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		estilizarTabla(tabla);
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colTituloHistorial", L"Titulo");
		tabla->Columns->Add(L"colArtistaHistorial", L"Artista");
		tabla->Columns->Add(L"colAlbumHistorial", L"Album");
		tabla->Columns->Add(L"colGeneroHistorial", L"Genero");
		tabla->Columns->Add(L"colDuracionHistorial", L"Duracion");
		tabla->Columns->Add(L"colFechaHistorial", L"Fecha/Hora");
		tabla->Columns[L"colTituloHistorial"]->FillWeight = 24;
		tabla->Columns[L"colArtistaHistorial"]->FillWeight = 18;
		tabla->Columns[L"colAlbumHistorial"]->FillWeight = 20;
		tabla->Columns[L"colGeneroHistorial"]->FillWeight = 11;
		tabla->Columns[L"colDuracionHistorial"]->FillWeight = 9;
		tabla->Columns[L"colFechaHistorial"]->FillWeight = 18;
		tabla->Columns[L"colTituloHistorial"]->MinimumWidth = 176;
		tabla->Columns[L"colArtistaHistorial"]->MinimumWidth = 138;
		tabla->Columns[L"colAlbumHistorial"]->MinimumWidth = 152;
		tabla->Columns[L"colGeneroHistorial"]->MinimumWidth = 104;
		tabla->Columns[L"colDuracionHistorial"]->MinimumWidth = 88;
		tabla->Columns[L"colFechaHistorial"]->MinimumWidth = 152;
		tabla->Columns[L"colDuracionHistorial"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colFechaHistorial"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
	}

	void MainForm::configurarTablaCola(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		estilizarTabla(tabla);
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigoCola", L"Codigo");
		tabla->Columns[L"colCodigoCola"]->Visible = false;
		tabla->Columns->Add(L"colTituloCola", L"Titulo");
		tabla->Columns->Add(L"colArtistaCola", L"Artista");
		tabla->Columns->Add(L"colAlbumCola", L"Album");
		tabla->Columns->Add(L"colGeneroCola", L"Genero");
		tabla->Columns->Add(L"colDuracionCola", L"Duracion");
		tabla->Columns[L"colTituloCola"]->FillWeight = 27;
		tabla->Columns[L"colArtistaCola"]->FillWeight = 20;
		tabla->Columns[L"colAlbumCola"]->FillWeight = 22;
		tabla->Columns[L"colGeneroCola"]->FillWeight = 13;
		tabla->Columns[L"colDuracionCola"]->FillWeight = 9;
		tabla->Columns[L"colTituloCola"]->MinimumWidth = 188;
		tabla->Columns[L"colArtistaCola"]->MinimumWidth = 144;
		tabla->Columns[L"colAlbumCola"]->MinimumWidth = 160;
		tabla->Columns[L"colGeneroCola"]->MinimumWidth = 106;
		tabla->Columns[L"colDuracionCola"]->MinimumWidth = 88;
		tabla->Columns[L"colDuracionCola"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
	}

	void MainForm::configurarTablaRanking(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		configurarTablaCanciones(tabla);
		tabla->Columns->Insert(1, gcnew DataGridViewTextBoxColumn());
		tabla->Columns[1]->Name = L"colPuestoRanking";
		tabla->Columns[1]->HeaderText = L"Puesto";
		tabla->Columns[1]->FillWeight = 9;
		tabla->Columns[1]->MinimumWidth = 74;
		tabla->Columns[1]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		tabla->Columns[L"colTitulo"]->FillWeight = 22;
		tabla->Columns[L"colArtista"]->FillWeight = 18;
		tabla->Columns[L"colAlbum"]->FillWeight = 18;
		tabla->Columns[L"colGenero"]->FillWeight = 11;
		tabla->Columns[L"colDuracion"]->FillWeight = 10;
		tabla->Columns[L"colReproducciones"]->FillWeight = 12;
		tabla->Columns[L"colFavorito"]->FillWeight = 10;
		tabla->Columns[L"colReproducciones"]->MinimumWidth = 122;
	}

	void MainForm::configurarTablaRecomendaciones(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		configurarTablaCanciones(tabla);
		tabla->Columns->Add(L"colMotivo", L"Motivo");
		tabla->Columns[L"colTitulo"]->FillWeight = 19;
		tabla->Columns[L"colArtista"]->FillWeight = 16;
		tabla->Columns[L"colAlbum"]->FillWeight = 15;
		tabla->Columns[L"colGenero"]->FillWeight = 10;
		tabla->Columns[L"colDuracion"]->FillWeight = 10;
		tabla->Columns[L"colReproducciones"]->FillWeight = 13;
		tabla->Columns[L"colFavorito"]->FillWeight = 9;
		tabla->Columns[L"colMotivo"]->FillWeight = 24;
		tabla->Columns[L"colDuracion"]->MinimumWidth = 88;
		tabla->Columns[L"colReproducciones"]->MinimumWidth = 124;
		tabla->Columns[L"colFavorito"]->MinimumWidth = 96;
		tabla->Columns[L"colMotivo"]->MinimumWidth = 190;
	}

	void MainForm::estilizarTabla(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->SuspendLayout();
		tabla->AllowUserToAddRows = false;
		tabla->AllowUserToDeleteRows = false;
		tabla->AllowUserToResizeRows = false;
		tabla->AllowUserToResizeColumns = true;
		tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tabla->BackgroundColor = Color::FromArgb(19, 25, 27);
		tabla->BorderStyle = BorderStyle::FixedSingle;
		tabla->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
		tabla->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tabla->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
		tabla->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(10, 14, 15);
		tabla->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.25f, FontStyle::Bold);
		tabla->ColumnHeadersDefaultCellStyle->Padding = Windows::Forms::Padding(8, 0, 8, 0);
		tabla->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(10, 14, 15);
		tabla->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->WrapMode = DataGridViewTriState::False;
		tabla->ColumnHeadersHeight = 38;
		tabla->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tabla->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
		tabla->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 34);
		tabla->DefaultCellStyle->ForeColor = Color::FromArgb(226, 232, 233);
		tabla->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Regular);
		tabla->DefaultCellStyle->Padding = Windows::Forms::Padding(8, 0, 8, 0);
		tabla->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 118, 103);
		tabla->DefaultCellStyle->SelectionForeColor = Color::White;
		tabla->DefaultCellStyle->WrapMode = DataGridViewTriState::False;
		tabla->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(28, 37, 39);
		tabla->AlternatingRowsDefaultCellStyle->ForeColor = Color::FromArgb(226, 232, 233);
		tabla->AlternatingRowsDefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 118, 103);
		tabla->AlternatingRowsDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->Dock = DockStyle::Fill;
		tabla->EnableHeadersVisualStyles = false;
		tabla->GridColor = Color::FromArgb(39, 52, 54);
		tabla->MultiSelect = false;
		tabla->ReadOnly = true;
		tabla->RowHeadersVisible = false;
		tabla->RowTemplate->Height = 36;
		tabla->RowTemplate->DividerHeight = 1;
		tabla->ScrollBars = ScrollBars::Both;
		tabla->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		tabla->ResumeLayout();
	}

	void MainForm::agregarCancionATabla(DataGridView^ tabla, const ::Cancion& cancion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		::Cancion cancionActual = cancion;
		if (this->gestor != nullptr && !cancion.getCodigo().empty())
		{
			cancionActual = this->gestor->obtenerCancionPorCodigo(cancion.getCodigo());
			if (cancionActual.getCodigo().empty())
			{
				cancionActual = cancion;
			}
		}

		const int indiceFila = tabla->Rows->Add();
		DataGridViewRow^ fila = tabla->Rows[indiceFila];
		fila->Cells[L"colCodigo"]->Value = convertirAStringClr(cancionActual.getCodigo());
		fila->Cells[L"colTitulo"]->Value = convertirAStringClr(cancionActual.getTitulo());
		fila->Cells[L"colArtista"]->Value = convertirAStringClr(cancionActual.getArtista());
		fila->Cells[L"colAlbum"]->Value = convertirAStringClr(cancionActual.getAlbum());
		fila->Cells[L"colGenero"]->Value = convertirAStringClr(cancionActual.getGenero());
		fila->Cells[L"colDuracion"]->Value = convertirAStringClr(cancionActual.convertirDuracionTexto());
		fila->Cells[L"colReproducciones"]->Value = System::Convert::ToString(cancionActual.getReproducciones());
		const bool esFavoritaActual = this->gestor != nullptr && !cancionActual.getCodigo().empty()
			? this->gestor->esFavoritaPorCodigo(cancionActual.getCodigo())
			: cancionActual.getEsFavorita();
		fila->Cells[L"colFavorito"]->Value = obtenerTextoFavorito(esFavoritaActual);
	}

	void MainForm::agregarReproduccionATabla(DataGridView^ tabla, const ::Reproduccion& reproduccion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		const int indiceFila = tabla->Rows->Add();
		DataGridViewRow^ fila = tabla->Rows[indiceFila];
		fila->Cells[L"colTituloHistorial"]->Value = convertirAStringClr(reproduccion.getTitulo());
		fila->Cells[L"colArtistaHistorial"]->Value = convertirAStringClr(reproduccion.getArtista());
		fila->Cells[L"colAlbumHistorial"]->Value = convertirAStringClr(reproduccion.getAlbum());
		fila->Cells[L"colGeneroHistorial"]->Value = convertirAStringClr(reproduccion.getGenero());
		fila->Cells[L"colDuracionHistorial"]->Value = convertirAStringClr(reproduccion.convertirDuracionTexto());
		fila->Cells[L"colFechaHistorial"]->Value = convertirAStringClr(reproduccion.getFechaHoraTexto());
	}

	void MainForm::agregarCancionColaATabla(DataGridView^ tabla, const ::Cancion& cancion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		const int indiceFila = tabla->Rows->Add();
		DataGridViewRow^ fila = tabla->Rows[indiceFila];
		fila->Cells[L"colCodigoCola"]->Value = convertirAStringClr(cancion.getCodigo());
		fila->Cells[L"colTituloCola"]->Value = convertirAStringClr(cancion.getTitulo());
		fila->Cells[L"colArtistaCola"]->Value = convertirAStringClr(cancion.getArtista());
		fila->Cells[L"colAlbumCola"]->Value = convertirAStringClr(cancion.getAlbum());
		fila->Cells[L"colGeneroCola"]->Value = convertirAStringClr(cancion.getGenero());
		fila->Cells[L"colDuracionCola"]->Value = convertirAStringClr(cancion.convertirDuracionTexto());
	}

	void MainForm::agregarCancionRankingATabla(DataGridView^ tabla, int puesto, const ::Cancion& cancion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		::Cancion cancionActual = cancion;
		if (this->gestor != nullptr && !cancion.getCodigo().empty())
		{
			cancionActual = this->gestor->obtenerCancionPorCodigo(cancion.getCodigo());
			if (cancionActual.getCodigo().empty())
			{
				cancionActual = cancion;
			}
		}

		const int indiceFila = tabla->Rows->Add();
		DataGridViewRow^ fila = tabla->Rows[indiceFila];
		fila->Cells[L"colCodigo"]->Value = convertirAStringClr(cancionActual.getCodigo());
		fila->Cells[L"colPuestoRanking"]->Value = Convert::ToString(puesto);
		fila->Cells[L"colTitulo"]->Value = convertirAStringClr(cancionActual.getTitulo());
		fila->Cells[L"colArtista"]->Value = convertirAStringClr(cancionActual.getArtista());
		fila->Cells[L"colAlbum"]->Value = convertirAStringClr(cancionActual.getAlbum());
		fila->Cells[L"colGenero"]->Value = convertirAStringClr(cancionActual.getGenero());
		fila->Cells[L"colDuracion"]->Value = convertirAStringClr(cancionActual.convertirDuracionTexto());
		fila->Cells[L"colReproducciones"]->Value = Convert::ToString(cancionActual.getReproducciones());
		const bool esFavoritaActual = this->gestor != nullptr && !cancionActual.getCodigo().empty()
			? this->gestor->esFavoritaPorCodigo(cancionActual.getCodigo())
			: cancionActual.getEsFavorita();
		fila->Cells[L"colFavorito"]->Value = obtenerTextoFavorito(esFavoritaActual);
		if (puesto <= 3)
		{
			fila->DefaultCellStyle->BackColor = puesto == 1 ? Color::FromArgb(28, 44, 42) : Color::FromArgb(30, 39, 41);
			fila->DefaultCellStyle->SelectionBackColor = puesto == 1 ? Color::FromArgb(0, 133, 112) : Color::FromArgb(0, 118, 103);
			fila->Cells[L"colPuestoRanking"]->Style->ForeColor = puesto == 1 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(222, 230, 230);
			fila->Cells[L"colPuestoRanking"]->Style->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f, FontStyle::Bold);
		}
	}

	void MainForm::agregarRecomendacionATabla(DataGridView^ tabla, const ::RecomendacionCancion& recomendacion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		agregarCancionATabla(tabla, recomendacion.cancion);
		const int indiceFila = tabla->Rows->Count - 1;
		if (indiceFila >= 0)
		{
			tabla->Rows[indiceFila]->Cells[L"colMotivo"]->Value = obtenerMotivoRecomendacionVisible(recomendacion);
		}
	}

	void MainForm::poblarTablaCanciones(DataGridView^ tabla, ListaSimple<::Cancion>& lista)
	{
		if (tabla == nullptr)
		{
			return;
		}

		EstadoVistaTabla^ estado = capturarEstadoTabla(tabla);
		tabla->SuspendLayout();
		tabla->Rows->Clear();

		for (int indice = 0; indice < lista.contar(); ++indice)
		{
			::Cancion* cancion = lista.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionATabla(tabla, *cancion);
			}
		}
		tabla->ResumeLayout();
		restaurarEstadoTabla(tabla, estado);
	}

	void MainForm::poblarTablaCanciones(DataGridView^ tabla, ListaDoble<::Cancion>& lista)
	{
		if (tabla == nullptr)
		{
			return;
		}

		EstadoVistaTabla^ estado = capturarEstadoTabla(tabla);
		tabla->SuspendLayout();
		tabla->Rows->Clear();

		for (int indice = 0; indice < lista.contar(); ++indice)
		{
			::Cancion* cancion = lista.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionATabla(tabla, *cancion);
			}
		}
		tabla->ResumeLayout();
		restaurarEstadoTabla(tabla, estado);
	}

	ListaSimple<::Cancion> MainForm::obtenerCancionesCatalogoSegunOrdenActual()
	{
		ListaSimple<::Cancion> cancionesOrdenadas;
		if (this->gestor == nullptr)
		{
			return cancionesOrdenadas;
		}

		switch (this->modoOrdenCatalogoActual)
		{
		case 1:
			return this->gestor->obtenerCancionesOrdenadasPorTituloAVL();
		case 2:
			return this->gestor->obtenerCancionesOrdenadasPorArtistaAVL();
		case 3:
			return this->gestor->obtenerCancionesOrdenadasPorReproduccionesArbol();
		default:
			return cancionesOrdenadas;
		}
	}

	void MainForm::cargarCatalogoEnTabla(const std::string& filtro)
	{
		if (this->gestor == nullptr || this->dataGridViewCatalogo == nullptr)
		{
			return;
		}

		if (this->modoOrdenCatalogoActual == 0)
		{
			if (filtro.empty())
			{
				ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
				poblarTablaCanciones(this->dataGridViewCatalogo, canciones);
				return;
			}

			ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesPorTexto(filtro);
			poblarTablaCanciones(this->dataGridViewCatalogo, resultados);
			return;
		}

		ListaSimple<::Cancion> cancionesOrdenadas = obtenerCancionesCatalogoSegunOrdenActual();
		if (filtro.empty())
		{
			poblarTablaCanciones(this->dataGridViewCatalogo, cancionesOrdenadas);
			return;
		}

		ListaSimple<::Cancion> resultados;
		for (int indice = 0; indice < cancionesOrdenadas.contar(); ++indice)
		{
			::Cancion* cancion = cancionesOrdenadas.obtenerPorPosicion(indice);
			if (cancion != nullptr && cancion->coincideConTexto(filtro))
			{
				resultados.agregarFinal(*cancion);
			}
		}
		poblarTablaCanciones(this->dataGridViewCatalogo, resultados);
	}

	void MainForm::cargarBusquedaEnTabla(const std::string& filtro)
	{
		if (this->gestor == nullptr || this->dataGridViewBuscar == nullptr)
		{
			return;
		}

		if (filtro.empty())
		{
			this->dataGridViewBuscar->Rows->Clear();
			actualizarEstadoBusqueda(L"Escribe algo para comenzar a buscar.");
			return;
		}

		ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesHash(filtro);
		poblarTablaCanciones(this->dataGridViewBuscar, resultados);

		if (resultados.contar() == 0)
		{
			actualizarEstadoBusqueda(L"No se encontraron resultados para: " + convertirAStringClr(filtro));
			return;
		}

		actualizarEstadoBusqueda(L"Resultados encontrados: " + System::Convert::ToString(resultados.contar()));
	}

	void MainForm::cargarRankingEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewRanking == nullptr)
		{
			return;
		}

		EstadoVistaTabla^ estado = capturarEstadoTabla(this->dataGridViewRanking);
		this->dataGridViewRanking->SuspendLayout();
		this->dataGridViewRanking->Rows->Clear();
		ListaSimple<::Cancion> ranking = this->gestor->obtenerTopCanciones(30);

		for (int indice = 0; indice < ranking.contar(); ++indice)
		{
			::Cancion* cancion = ranking.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionRankingATabla(this->dataGridViewRanking, indice + 1, *cancion);
			}
		}
		this->dataGridViewRanking->ResumeLayout();
		restaurarEstadoTabla(this->dataGridViewRanking, estado);
	}

	void MainForm::actualizarMetricasRanking(ListaSimple<::Cancion>& ranking, ListaSimple<::Cancion>& cancionesCatalogo)
	{
		if (this->labelMetricasRanking == nullptr)
		{
			return;
		}

		int totalCanciones = cancionesCatalogo.contar();
		int totalReproducciones = 0;
		for (int indice = 0; indice < cancionesCatalogo.contar(); ++indice)
		{
			::Cancion* cancion = cancionesCatalogo.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				totalReproducciones += cancion->getReproducciones();
			}
		}

		String^ lider = L"Sin datos";
		if (ranking.contar() > 0)
		{
			::Cancion* primera = ranking.obtenerPorPosicion(0);
			if (primera != nullptr)
			{
				lider = convertirAStringClr(primera->getTitulo());
			}
		}

		this->labelMetricasRanking->Text =
			Convert::ToString(totalCanciones) + L" canciones | "
			+ Convert::ToString(totalReproducciones) + L" reproducciones | "
			+ L"Lider: " + lider;
	}

	System::Windows::Forms::Panel^ MainForm::crearTarjetaPodioRanking(int puesto, ::Cancion* cancion)
	{
		Panel^ tarjeta = gcnew Panel();
		tarjeta->BackColor = puesto == 1 ? Color::FromArgb(27, 41, 41) : Color::FromArgb(24, 32, 32);
		tarjeta->BorderStyle = BorderStyle::FixedSingle;
		tarjeta->Dock = DockStyle::Fill;
		tarjeta->Margin = System::Windows::Forms::Padding(0, 0, puesto < 3 ? 12 : 0, 0);
		tarjeta->Padding = System::Windows::Forms::Padding(14);

		Label^ labelPuesto = gcnew Label();
		labelPuesto->Dock = DockStyle::Top;
		labelPuesto->Height = 28;
		labelPuesto->Font = gcnew Drawing::Font(L"Segoe UI Semibold", puesto == 1 ? 13.0f : 12.0f);
		labelPuesto->ForeColor = puesto == 1 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(200, 208, 208);
		labelPuesto->Text = L"#" + Convert::ToString(puesto);
		labelPuesto->TextAlign = ContentAlignment::MiddleLeft;

		PictureBox^ portada = gcnew PictureBox();
		portada->BackColor = Color::FromArgb(18, 24, 24);
		portada->BorderStyle = BorderStyle::FixedSingle;
		portada->Location = System::Drawing::Point(14, 50);
		portada->Size = System::Drawing::Size(78, 78);
		portada->SizeMode = PictureBoxSizeMode::Zoom;

		Label^ labelTitulo = gcnew Label();
		labelTitulo->AutoSize = false;
		labelTitulo->Location = System::Drawing::Point(106, 52);
		labelTitulo->Size = System::Drawing::Size(180, 22);
		labelTitulo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.5f);
		labelTitulo->ForeColor = Color::White;
		labelTitulo->TextAlign = ContentAlignment::MiddleLeft;

		Label^ labelArtista = gcnew Label();
		labelArtista->AutoSize = false;
		labelArtista->Location = System::Drawing::Point(106, 78);
		labelArtista->Size = System::Drawing::Size(180, 20);
		labelArtista->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		labelArtista->ForeColor = Color::FromArgb(194, 202, 202);
		labelArtista->TextAlign = ContentAlignment::MiddleLeft;

		Label^ labelReproducciones = gcnew Label();
		labelReproducciones->AutoSize = false;
		labelReproducciones->Location = System::Drawing::Point(106, 104);
		labelReproducciones->Size = System::Drawing::Size(180, 22);
		labelReproducciones->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		labelReproducciones->ForeColor = Color::FromArgb(0, 245, 200);
		labelReproducciones->TextAlign = ContentAlignment::MiddleLeft;

		Panel^ acento = gcnew Panel();
		acento->Dock = DockStyle::Bottom;
		acento->Height = 4;
		acento->BackColor = puesto == 1 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(0, 170, 145);

		if (cancion != nullptr)
		{
			String^ rutaPortada = obtenerRutaPortada(
				convertirAStringClr(cancion->getAlbum()),
				convertirAStringClr(cancion->getTitulo()),
				convertirAStringClr(cancion->getArtista()));
			Image^ imagen = cargarImagenSegura(rutaPortada);
			if (imagen == nullptr)
			{
				imagen = cargarImagenAssetVisual(L"uplay_logo.png");
			}

			portada->Image = imagen;
			labelTitulo->Text = convertirAStringClr(cancion->getTitulo());
			labelArtista->Text = convertirAStringClr(cancion->getArtista());
			labelReproducciones->Text = Convert::ToString(cancion->getReproducciones()) + L" reproducciones";
		}
		else
		{
			Image^ imagen = cargarImagenAssetVisual(L"uplay_logo.png");
			portada->Image = imagen;
			labelTitulo->Text = L"Sin datos";
			labelArtista->Text = L"Aun no disponible";
			labelReproducciones->Text = L"0 reproducciones";
		}

		tarjeta->Controls->Add(acento);
		tarjeta->Controls->Add(labelReproducciones);
		tarjeta->Controls->Add(labelArtista);
		tarjeta->Controls->Add(labelTitulo);
		tarjeta->Controls->Add(portada);
		tarjeta->Controls->Add(labelPuesto);
		return tarjeta;
	}

	void MainForm::cargarPodioRanking(ListaSimple<::Cancion>& ranking)
	{
		if (this->layoutPodioRanking == nullptr)
		{
			return;
		}

		this->layoutPodioRanking->SuspendLayout();
		this->layoutPodioRanking->Controls->Clear();
		for (int indice = 0; indice < 3; ++indice)
		{
			::Cancion* cancion = indice < ranking.contar() ? ranking.obtenerPorPosicion(indice) : nullptr;
			Panel^ tarjeta = crearTarjetaPodioRanking(indice + 1, cancion);
			this->layoutPodioRanking->Controls->Add(tarjeta, indice, 0);
		}
		this->layoutPodioRanking->ResumeLayout();
	}

	void MainForm::cargarVistaRanking()
	{
		if (this->gestor == nullptr || this->dataGridViewRanking == nullptr)
		{
			return;
		}

		ListaSimple<::Cancion>& cancionesCatalogo = this->gestor->obtenerCanciones();
		ListaSimple<::Cancion> ranking = this->gestor->obtenerTopCanciones(30);

		actualizarMetricasRanking(ranking, cancionesCatalogo);
		cargarPodioRanking(ranking);

		this->dataGridViewRanking->SuspendLayout();
		this->dataGridViewRanking->Rows->Clear();
		for (int indice = 0; indice < ranking.contar(); ++indice)
		{
			::Cancion* cancion = ranking.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionRankingATabla(this->dataGridViewRanking, indice + 1, *cancion);
			}
		}
		this->dataGridViewRanking->ResumeLayout();

		if (this->labelEstadoRanking != nullptr)
		{
			this->labelEstadoRanking->Text = ranking.contar() == 0
				? L"Aun no hay canciones reproducidas. Reproduce canciones para construir tu ranking."
				: L"";
		}
	}

	void MainForm::cargarCancionesBaseRecomendaciones()
	{
		if (this->gestor == nullptr || this->comboBoxCancionBaseRecomendaciones == nullptr || this->codigosCancionBaseRecomendaciones == nullptr)
		{
			return;
		}

		String^ codigoSeleccionado = this->codigoCancionBaseRecomendaciones;
		if (this->comboBoxCancionBaseRecomendaciones->SelectedIndex >= 0
			&& this->comboBoxCancionBaseRecomendaciones->SelectedIndex < this->codigosCancionBaseRecomendaciones->Count)
		{
			codigoSeleccionado = this->codigosCancionBaseRecomendaciones[this->comboBoxCancionBaseRecomendaciones->SelectedIndex];
		}

		this->comboBoxCancionBaseRecomendaciones->Items->Clear();
		this->codigosCancionBaseRecomendaciones->Clear();

		ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
		int indiceSeleccionado = -1;
		for (int indice = 0; indice < canciones.contar(); ++indice)
		{
			::Cancion* cancion = canciones.obtenerPorPosicion(indice);
			if (cancion == nullptr)
			{
				continue;
			}

			String^ codigo = convertirAStringClr(cancion->getCodigo());
			this->comboBoxCancionBaseRecomendaciones->Items->Add(
				convertirAStringClr(cancion->getTitulo() + " - " + cancion->getArtista()));
			this->codigosCancionBaseRecomendaciones->Add(codigo);

			if (!String::IsNullOrWhiteSpace(codigoSeleccionado) && codigo == codigoSeleccionado)
			{
				indiceSeleccionado = this->codigosCancionBaseRecomendaciones->Count - 1;
			}
		}

		if (indiceSeleccionado < 0 && this->comboBoxCancionBaseRecomendaciones->Items->Count > 0)
		{
			indiceSeleccionado = 0;
		}

		if (indiceSeleccionado >= 0)
		{
			this->comboBoxCancionBaseRecomendaciones->SelectedIndex = indiceSeleccionado;
			this->codigoCancionBaseRecomendaciones = this->codigosCancionBaseRecomendaciones[indiceSeleccionado];
		}
		else
		{
			this->codigoCancionBaseRecomendaciones = String::Empty;
		}
	}

	void MainForm::cargarRecomendacionesEnTabla(ListaSimple<::RecomendacionCancion> recomendaciones, String^ mensaje)
	{
		if (this->dataGridViewRecomendaciones == nullptr)
		{
			return;
		}

		EstadoVistaTabla^ estado = capturarEstadoTabla(this->dataGridViewRecomendaciones);
		this->dataGridViewRecomendaciones->SuspendLayout();
		this->dataGridViewRecomendaciones->Rows->Clear();
		for (int indice = 0; indice < recomendaciones.contar(); ++indice)
		{
			::RecomendacionCancion* recomendacion = recomendaciones.obtenerPorPosicion(indice);
			if (recomendacion != nullptr)
			{
				agregarRecomendacionATabla(this->dataGridViewRecomendaciones, *recomendacion);
			}
		}
		this->dataGridViewRecomendaciones->ResumeLayout();
		restaurarEstadoTabla(this->dataGridViewRecomendaciones, estado);

		if (this->labelEstadoRecomendaciones != nullptr)
		{
			if (recomendaciones.contar() == 0)
			{
				this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(255, 196, 102);
				this->labelEstadoRecomendaciones->Text = L"Aun no hay suficientes datos. Reproduce canciones o agrega favoritos para mejorar tus recomendaciones.";
			}
			else
			{
				this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(0, 245, 200);
				if (mensaje == L"Descubrimiento")
				{
					this->labelEstadoRecomendaciones->Text =
						L"Descubrimiento: canciones nuevas o poco escuchadas para variar tu musica. ("
						+ Convert::ToString(recomendaciones.contar()) + L" resultados)";
				}
				else
				{
					this->labelEstadoRecomendaciones->Text =
						L"Para ti: canciones sugeridas segun tu historial, favoritos y playlists. ("
						+ Convert::ToString(recomendaciones.contar()) + L" resultados)";
				}
			}
		}
	}

	void MainForm::guardarCacheRecomendaciones(List<RecomendacionCacheItem^>^ destino, ListaSimple<::RecomendacionCancion>& recomendaciones)
	{
		if (destino == nullptr)
		{
			return;
		}

		destino->Clear();
		for (int indice = 0; indice < recomendaciones.contar(); ++indice)
		{
			::RecomendacionCancion* recomendacion = recomendaciones.obtenerPorPosicion(indice);
			if (recomendacion == nullptr || recomendacion->cancion.getCodigo().empty())
			{
				continue;
			}

			destino->Add(gcnew RecomendacionCacheItem(
				convertirAStringClr(recomendacion->cancion.getCodigo()),
				convertirAStringClr(recomendacion->motivo)));
		}
	}

	void MainForm::mostrarRecomendacionesDesdeCache(List<RecomendacionCacheItem^>^ cache, String^ mensaje)
	{
		if (this->gestor == nullptr || this->dataGridViewRecomendaciones == nullptr || cache == nullptr)
		{
			return;
		}

		EstadoVistaTabla^ estado = capturarEstadoTabla(this->dataGridViewRecomendaciones);
		this->dataGridViewRecomendaciones->SuspendLayout();
		this->dataGridViewRecomendaciones->Rows->Clear();

		int cantidad = 0;
		for each (RecomendacionCacheItem ^ item in cache)
		{
			if (item == nullptr || String::IsNullOrWhiteSpace(item->codigo))
			{
				continue;
			}

			::Cancion cancion = this->gestor->obtenerCancionPorCodigo(convertirAStdString(item->codigo));
			if (cancion.getCodigo().empty())
			{
				continue;
			}

			::RecomendacionCancion recomendacion(cancion, convertirAStdString(item->motivo));
			agregarRecomendacionATabla(this->dataGridViewRecomendaciones, recomendacion);
			++cantidad;
		}

		this->dataGridViewRecomendaciones->ResumeLayout();
		restaurarEstadoTabla(this->dataGridViewRecomendaciones, estado);

		if (this->labelEstadoRecomendaciones != nullptr)
		{
			if (cantidad == 0)
			{
				this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(255, 196, 102);
				this->labelEstadoRecomendaciones->Text = L"Aun no hay suficientes datos. Reproduce canciones o agrega favoritos para mejorar tus recomendaciones.";
			}
			else if (mensaje == L"Descubrimiento")
			{
				this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(0, 245, 200);
				this->labelEstadoRecomendaciones->Text =
					L"Descubrimiento: canciones nuevas o poco escuchadas para variar tu musica. ("
					+ Convert::ToString(cantidad) + L" resultados)";
			}
			else
			{
				this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(0, 245, 200);
				this->labelEstadoRecomendaciones->Text =
					L"Para ti: canciones sugeridas segun tu historial, favoritos y playlists. ("
					+ Convert::ToString(cantidad) + L" resultados)";
			}
		}
	}

	void MainForm::invalidarCacheRecomendaciones()
	{
		this->cacheRecomendacionesParaTiValida = false;
		this->cacheRecomendacionesDescubrimientoValida = false;
	}

	String^ MainForm::obtenerMotivoRecomendacionVisible(const ::RecomendacionCancion& recomendacion)
	{
		const std::string motivo = recomendacion.motivo;

		switch (this->modoRecomendacionesActual)
		{
		case 0:
			if (motivo.find("mismo artista") != std::string::npos)
			{
				return L"Artista similar";
			}
			if (motivo.find("mismo genero") != std::string::npos)
			{
				return L"Por genero";
			}
			if (motivo.find("mismo album") != std::string::npos)
			{
				return L"Album similar";
			}
			if (motivo.find("playlist") != std::string::npos)
			{
				return L"Por playlist";
			}
			if (motivo.find("favoritos") != std::string::npos && motivo.find("historial") != std::string::npos)
			{
				return L"Para ti";
			}
			if (motivo.find("favoritos") != std::string::npos || motivo.find("historial") != std::string::npos)
			{
				return motivo.find("favoritos") != std::string::npos ? L"Por favoritos" : L"Por historial";
			}
			return L"Recomendada";
		case 3:
			if (recomendacion.cancion.getReproducciones() <= 5)
			{
				return L"Nueva para ti";
			}
			if (motivo.find("mismo artista") != std::string::npos || motivo.find("mismo genero") != std::string::npos)
			{
				return L"Descubrimiento";
			}
			return L"Descubrimiento";
		default:
			if (motivo.find("mismo artista") != std::string::npos)
			{
				return L"Artista similar";
			}
			if (motivo.find("mismo genero") != std::string::npos)
			{
				return L"Por genero";
			}
			if (motivo.find("mismo album") != std::string::npos)
			{
				return L"Album similar";
			}
			if (motivo.find("playlist") != std::string::npos)
			{
				return L"Por playlist";
			}
			return L"Recomendada";
		}
	}

	void MainForm::actualizarFiltroRecomendacionesVisual()
	{
		cli::array<Button^>^ botones = gcnew cli::array<Button^>
		{
			this->buttonRecomendadasParaMi,
			this->buttonDescubrimientoRecomendacion
		};

		for each (Button ^ boton in botones)
		{
			if (boton == nullptr)
			{
				continue;
			}

			estilizarBotonSecundario(boton);
			boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.75f);
		}

		if (this->buttonActualizarRecomendaciones != nullptr)
		{
			estilizarBotonSecundario(this->buttonActualizarRecomendaciones);
			this->buttonActualizarRecomendaciones->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.75f);
		}

		Button^ activo = nullptr;
		switch (this->modoRecomendacionesActual)
		{
		case 0:
		case 1:
		case 2:
			activo = this->buttonRecomendadasParaMi;
			break;
		case 3:
			activo = this->buttonDescubrimientoRecomendacion;
			break;
		default:
			break;
		}

		if (activo != nullptr)
		{
			estilizarBotonPrincipal(activo);
			activo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.0f);
		}
	}

	void MainForm::recargarRecomendacionesActuales()
	{
		if (this->gestor == nullptr || this->dataGridViewRecomendaciones == nullptr)
		{
			return;
		}

		const int limite = 8;
		ListaSimple<::RecomendacionCancion> recomendaciones;
		const bool recomendacionesDesactualizadas = this->gestor->recomendacionesNecesitanActualizacion();
		if (recomendacionesDesactualizadas)
		{
			invalidarCacheRecomendaciones();
		}
		actualizarFiltroRecomendacionesVisual();
		bool necesitaCalculo = false;
		String^ mensaje = L"Para ti";

		switch (this->modoRecomendacionesActual)
		{
		case 0:
		case 1:
		case 2:
			mensaje = L"Para ti";
			necesitaCalculo = !this->cacheRecomendacionesParaTiValida;
			if (!necesitaCalculo)
			{
				mostrarRecomendacionesDesdeCache(this->recomendacionesParaTiCache, mensaje);
				return;
			}
			break;
		case 3:
			mensaje = L"Descubrimiento";
			necesitaCalculo = !this->cacheRecomendacionesDescubrimientoValida;
			if (!necesitaCalculo)
			{
				mostrarRecomendacionesDesdeCache(this->recomendacionesDescubrimientoCache, mensaje);
				return;
			}
			break;
		default:
			mensaje = L"Para ti";
			necesitaCalculo = !this->cacheRecomendacionesParaTiValida;
			break;
		}

		System::Windows::Forms::Cursor^ cursorAnterior = this->Cursor;
		if (necesitaCalculo)
		{
			this->Cursor = Cursors::WaitCursor;
		}

		if (this->modoRecomendacionesActual == 3)
		{
			recomendaciones = this->gestor->obtenerRecomendacionesDescubrimiento(limite);
			guardarCacheRecomendaciones(this->recomendacionesDescubrimientoCache, recomendaciones);
			this->cacheRecomendacionesDescubrimientoValida = true;
		}
		else
		{
			recomendaciones = this->gestor->obtenerRecomendacionesParaTi(limite);
			guardarCacheRecomendaciones(this->recomendacionesParaTiCache, recomendaciones);
			this->cacheRecomendacionesParaTiValida = true;
		}

		cargarRecomendacionesEnTabla(recomendaciones, mensaje);
		if (recomendacionesDesactualizadas)
		{
			this->gestor->marcarRecomendacionesActualizadas();
		}
		this->Cursor = cursorAnterior;
	}

	void MainForm::cargarFavoritosEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewFavoritos == nullptr)
		{
			return;
		}

		ListaSimple<::Cancion>& listaFavoritos = this->gestor->obtenerFavoritos();
		poblarTablaCanciones(this->dataGridViewFavoritos, listaFavoritos);
	}

	void MainForm::cargarHistorialEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewHistorialBiblioteca == nullptr)
		{
			return;
		}

		this->dataGridViewHistorialBiblioteca->Rows->Clear();
		ListaSimple<::Reproduccion> ultimas = this->gestor->obtenerUltimasReproducciones(10);
		for (int indice = 0; indice < ultimas.contar(); ++indice)
		{
			::Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
			if (reproduccion != nullptr)
			{
				agregarReproduccionATabla(this->dataGridViewHistorialBiblioteca, *reproduccion);
			}
		}

		if (this->labelEstadoHistorialBiblioteca != nullptr)
		{
			this->labelEstadoHistorialBiblioteca->Text = ultimas.contar() == 0
				? L"Aun no hay reproducciones recientes."
				: L"";
		}
	}

	void MainForm::cargarColaEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewColaBiblioteca == nullptr)
		{
			return;
		}

		this->dataGridViewColaBiblioteca->Rows->Clear();
		Cola<::Cancion>& cola = this->gestor->obtenerColaReproduccion();
		for (int indice = 0; indice < cola.contar(); ++indice)
		{
			::Cancion* cancion = cola.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionColaATabla(this->dataGridViewColaBiblioteca, *cancion);
			}
		}

		if (this->labelEstadoColaBiblioteca != nullptr)
		{
			this->labelEstadoColaBiblioteca->Text = cola.contar() == 0
				? L"La cola de reproduccion esta vacia."
				: L"";
		}
	}

	void MainForm::actualizarResumenBiblioteca()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		if (this->labelResumenBibliotecaCompacto != nullptr)
		{
			this->labelResumenBibliotecaCompacto->Text =
				Convert::ToString(this->gestor->contarPlaylists()) + L" playlists creadas | "
				+ Convert::ToString(this->gestor->contarFavoritos()) + L" canciones favoritas | "
				+ Convert::ToString(this->gestor->contarCola()) + L" canciones en cola | "
				+ Convert::ToString(this->gestor->contarHistorial()) + L" reproducciones";
		}
	}

	void MainForm::actualizarOrdenCatalogoVisual()
	{
		if (this->buttonOrdenTituloCatalogo == nullptr
			|| this->buttonOrdenArtistaCatalogo == nullptr
			|| this->buttonOrdenReproduccionesCatalogo == nullptr)
		{
			return;
		}

		if (this->modoOrdenCatalogoActual == 1)
		{
			estilizarBotonPrincipal(this->buttonOrdenTituloCatalogo);
		}
		else
		{
			estilizarBotonSecundario(this->buttonOrdenTituloCatalogo);
		}

		if (this->modoOrdenCatalogoActual == 2)
		{
			estilizarBotonPrincipal(this->buttonOrdenArtistaCatalogo);
		}
		else
		{
			estilizarBotonSecundario(this->buttonOrdenArtistaCatalogo);
		}

		if (this->modoOrdenCatalogoActual == 3)
		{
			estilizarBotonPrincipal(this->buttonOrdenReproduccionesCatalogo);
		}
		else
		{
			estilizarBotonSecundario(this->buttonOrdenReproduccionesCatalogo);
		}

		if (this->buttonRestaurarCatalogo != nullptr && this->modoOrdenCatalogoActual == 0)
		{
			estilizarBotonPrincipal(this->buttonRestaurarCatalogo);
		}
		else if (this->buttonRestaurarCatalogo != nullptr)
		{
			estilizarBotonSecundario(this->buttonRestaurarCatalogo);
		}
	}

	System::String^ MainForm::construirResumenPlaylist(::Playlist* playlist)
	{
		if (playlist == nullptr)
		{
			return L"0 canciones";
		}

		const int cantidadCanciones = playlist->cantidadCanciones();
		String^ resumen = Convert::ToString(cantidadCanciones)
			+ (cantidadCanciones == 1 ? L" cancion" : L" canciones");

		int duracionTotalSegundos = 0;
		ListaDoble<::Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
		for (int indice = 0; indice < cancionesPlaylist.contar(); ++indice)
		{
			::Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				duracionTotalSegundos += cancion->getDuracionSegundos();
			}
		}

		if (duracionTotalSegundos > 0)
		{
			const int minutosAprox = Math::Max(1, static_cast<int>(Math::Round(duracionTotalSegundos / 60.0)));
			resumen += L" | " + Convert::ToString(minutosAprox) + L" min aprox.";
		}

		return resumen;
	}

	System::String^ MainForm::obtenerRutaPortadaPlaylist(::Playlist* playlist)
	{
		if (playlist != nullptr)
		{
			ListaDoble<::Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
			if (!cancionesPlaylist.estaVacia())
			{
				::Cancion* primeraCancion = cancionesPlaylist.obtenerPorPosicion(0);
				if (primeraCancion != nullptr)
				{
					return obtenerRutaPortada(
						convertirAStringClr(primeraCancion->getAlbum()),
						convertirAStringClr(primeraCancion->getTitulo()),
						convertirAStringClr(primeraCancion->getArtista()));
				}
			}
		}

		return resolverRutaAssetVisual(L"uplay_logo.png");
	}

	System::Windows::Forms::Panel^ MainForm::crearTarjetaPlaylist(::Playlist* playlist)
	{
		Panel^ tarjeta = gcnew Panel();
		tarjeta->BackColor = Color::FromArgb(24, 32, 32);
		tarjeta->BorderStyle = BorderStyle::FixedSingle;
		tarjeta->Margin = System::Windows::Forms::Padding(0, 0, 8, 12);
		tarjeta->Padding = System::Windows::Forms::Padding(12);
		tarjeta->Size = System::Drawing::Size(248, 116);
		tarjeta->Cursor = Cursors::Hand;

		String^ codigo = playlist == nullptr ? String::Empty : convertirAStringClr(playlist->getCodigo());
		tarjeta->Tag = codigo;
		tarjeta->Click += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		tarjeta->DoubleClick += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		tarjeta->MouseEnter += gcnew EventHandler(this, &MainForm::playlistCard_MouseEnter);
		tarjeta->MouseLeave += gcnew EventHandler(this, &MainForm::playlistCard_MouseLeave);

		PictureBox^ portada = gcnew PictureBox();
		portada->Name = L"cardPortada";
		portada->BackColor = Color::FromArgb(18, 24, 24);
		portada->BorderStyle = BorderStyle::FixedSingle;
		portada->Location = System::Drawing::Point(12, 16);
		portada->Size = System::Drawing::Size(60, 60);
		portada->SizeMode = PictureBoxSizeMode::Zoom;
		portada->Tag = codigo;
		portada->Click += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		portada->DoubleClick += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		portada->MouseEnter += gcnew EventHandler(this, &MainForm::playlistCard_MouseEnter);
		portada->MouseLeave += gcnew EventHandler(this, &MainForm::playlistCard_MouseLeave);

		Image^ imagenPortada = cargarImagenSegura(obtenerRutaPortadaPlaylist(playlist));
		if (imagenPortada == nullptr)
		{
			imagenPortada = cargarImagenAssetVisual(L"uplay_logo.png");
		}
		portada->Image = imagenPortada;

		Label^ labelNombre = gcnew Label();
		labelNombre->Name = L"cardNombre";
		labelNombre->AutoSize = false;
		labelNombre->Location = System::Drawing::Point(84, 16);
		labelNombre->Size = System::Drawing::Size(150, 34);
		labelNombre->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.0f);
		labelNombre->ForeColor = Color::White;
		labelNombre->Text = playlist == nullptr ? L"Sin nombre" : convertirAStringClr(playlist->getNombre());
		labelNombre->AutoEllipsis = true;
		labelNombre->Tag = codigo;
		labelNombre->Click += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		labelNombre->DoubleClick += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		labelNombre->MouseEnter += gcnew EventHandler(this, &MainForm::playlistCard_MouseEnter);
		labelNombre->MouseLeave += gcnew EventHandler(this, &MainForm::playlistCard_MouseLeave);

		Label^ labelDetalle = gcnew Label();
		labelDetalle->Name = L"cardDetalle";
		labelDetalle->AutoSize = false;
		labelDetalle->Location = System::Drawing::Point(84, 54);
		labelDetalle->Size = System::Drawing::Size(150, 32);
		labelDetalle->Font = gcnew Drawing::Font(L"Segoe UI", 8.35f);
		labelDetalle->ForeColor = Color::FromArgb(190, 198, 198);
		String^ resumen = construirResumenPlaylist(playlist);
		if (!String::IsNullOrWhiteSpace(resumen))
		{
			resumen = resumen->Replace(L" | ", Environment::NewLine);
		}
		labelDetalle->Text = resumen;
		labelDetalle->Tag = codigo;
		labelDetalle->Click += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		labelDetalle->DoubleClick += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		labelDetalle->MouseEnter += gcnew EventHandler(this, &MainForm::playlistCard_MouseEnter);
		labelDetalle->MouseLeave += gcnew EventHandler(this, &MainForm::playlistCard_MouseLeave);

		Panel^ acento = gcnew Panel();
		acento->Dock = DockStyle::Bottom;
		acento->Height = 4;
		acento->BackColor = Color::FromArgb(0, 214, 181);
		acento->Tag = codigo;
		acento->Click += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		acento->DoubleClick += gcnew EventHandler(this, &MainForm::playlistCard_Click);
		acento->MouseEnter += gcnew EventHandler(this, &MainForm::playlistCard_MouseEnter);
		acento->MouseLeave += gcnew EventHandler(this, &MainForm::playlistCard_MouseLeave);

		tarjeta->Controls->Add(acento);
		tarjeta->Controls->Add(labelDetalle);
		tarjeta->Controls->Add(labelNombre);
		tarjeta->Controls->Add(portada);
		return tarjeta;
	}

	void MainForm::cargarCardsPlaylists()
	{
		if (this->gestor == nullptr || this->flowLayoutPanelPlaylists == nullptr)
		{
			return;
		}

		this->flowLayoutPanelPlaylists->SuspendLayout();
		this->flowLayoutPanelPlaylists->Controls->Clear();

		ListaSimple<::Playlist>& playlists = this->gestor->obtenerPlaylists();
		for (int indice = 0; indice < playlists.contar(); ++indice)
		{
			::Playlist* playlist = playlists.obtenerPorPosicion(indice);
			if (playlist != nullptr)
			{
				this->flowLayoutPanelPlaylists->Controls->Add(crearTarjetaPlaylist(playlist));
			}
		}

		actualizarLayoutCardsPlaylists();
		this->flowLayoutPanelPlaylists->ResumeLayout();

		if (this->labelEstadoPlaylists != nullptr)
		{
			this->labelEstadoPlaylists->Text = this->flowLayoutPanelPlaylists->Controls->Count == 0
				? L"Aun no tienes playlists. Crea una playlist para organizar tu musica."
				: L"";
		}
	}

	void MainForm::actualizarLayoutCardsPlaylists()
	{
		if (this->flowLayoutPanelPlaylists == nullptr)
		{
			return;
		}

		const int columnas = 4;
		const int margenHorizontal = 6;
		const int margenInferior = 12;
		const int anchoMinimo = 240;
		const int anchoMaximo = 280;
		const int anchoCliente = Math::Max(0, this->flowLayoutPanelPlaylists->ClientSize.Width - this->flowLayoutPanelPlaylists->Padding.Left - this->flowLayoutPanelPlaylists->Padding.Right);
		int anchoCard = anchoMaximo;
		if (anchoCliente > 0)
		{
			anchoCard = (anchoCliente - (columnas * margenHorizontal * 2)) / columnas;
		}
		anchoCard = Math::Max(anchoMinimo, Math::Min(anchoCard, anchoMaximo));
		const int altoCard = 118;

		this->flowLayoutPanelPlaylists->SuspendLayout();
		for each (Control ^ control in this->flowLayoutPanelPlaylists->Controls)
		{
			Panel^ tarjeta = dynamic_cast<Panel^>(control);
			if (tarjeta == nullptr)
			{
				continue;
			}

			tarjeta->Size = System::Drawing::Size(anchoCard, altoCard);
			tarjeta->Margin = System::Windows::Forms::Padding(margenHorizontal, 0, margenHorizontal, margenInferior);

			Control^ portada = tarjeta->Controls[L"cardPortada"];
			Control^ nombre = tarjeta->Controls[L"cardNombre"];
			Control^ detalle = tarjeta->Controls[L"cardDetalle"];
			const int textoX = 84;
			const int textoAncho = Math::Max(120, anchoCard - textoX - 18);
			if (nombre != nullptr)
			{
				nombre->Location = System::Drawing::Point(textoX, 16);
				nombre->Size = System::Drawing::Size(textoAncho, 34);
			}
			if (detalle != nullptr)
			{
				detalle->Location = System::Drawing::Point(textoX, 54);
				detalle->Size = System::Drawing::Size(textoAncho, 32);
			}
			if (portada != nullptr)
			{
				portada->Location = System::Drawing::Point(12, 16);
				portada->Size = System::Drawing::Size(60, 60);
			}
		}
		this->flowLayoutPanelPlaylists->WrapContents = true;
		this->flowLayoutPanelPlaylists->AutoScroll = true;
		this->flowLayoutPanelPlaylists->HorizontalScroll->Enabled = false;
		this->flowLayoutPanelPlaylists->HorizontalScroll->Visible = false;
		this->flowLayoutPanelPlaylists->ResumeLayout();
	}

	System::Void MainForm::flowLayoutPanelPlaylists_Resize(System::Object^ sender, System::EventArgs^ e)
	{
		actualizarLayoutCardsPlaylists();
	}

	System::Void MainForm::playlistCard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		Control^ control = dynamic_cast<Control^>(sender);
		while (control != nullptr && (control->Tag == nullptr || String::IsNullOrWhiteSpace(dynamic_cast<String^>(control->Tag))))
		{
			control = control->Parent;
		}

		String^ codigoPlaylist = control == nullptr ? String::Empty : dynamic_cast<String^>(control->Tag);
		if (String::IsNullOrWhiteSpace(codigoPlaylist))
		{
			return;
		}

		this->codigoPlaylistActiva = codigoPlaylist;
		mostrarDetallePlaylist();
	}

	System::Void MainForm::playlistCard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		Control^ control = dynamic_cast<Control^>(sender);
		while (control != nullptr)
		{
			Panel^ posibleTarjeta = dynamic_cast<Panel^>(control);
			if (posibleTarjeta != nullptr && posibleTarjeta->Tag != nullptr)
			{
				posibleTarjeta->BackColor = Color::FromArgb(34, 44, 44);
				return;
			}

			control = control->Parent;
		}
	}

	System::Void MainForm::playlistCard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		Control^ control = dynamic_cast<Control^>(sender);
		while (control != nullptr)
		{
			Panel^ posibleTarjeta = dynamic_cast<Panel^>(control);
			if (posibleTarjeta != nullptr && posibleTarjeta->Tag != nullptr)
			{
				posibleTarjeta->BackColor = Color::FromArgb(24, 32, 32);
				return;
			}

			control = control->Parent;
		}
	}

	void MainForm::cargarPlaylistsEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewPlaylists == nullptr)
		{
			return;
		}

		ListaSimple<::Playlist>& playlists = this->gestor->obtenerPlaylists();
		this->actualizandoPlaylistUI = true;
		this->dataGridViewPlaylists->Rows->Clear();

		int indiceSeleccionado = -1;
		for (int indice = 0; indice < playlists.contar(); ++indice)
		{
			::Playlist* playlist = playlists.obtenerPorPosicion(indice);
			if (playlist == nullptr)
			{
				continue;
			}

			int filaIndice = this->dataGridViewPlaylists->Rows->Add();
			DataGridViewRow^ fila = this->dataGridViewPlaylists->Rows[filaIndice];
			fila->Cells[L"colCodigoPlaylist"]->Value = convertirAStringClr(playlist->getCodigo());
			fila->Cells[L"colNombrePlaylist"]->Value = convertirAStringClr(playlist->getNombre());
			fila->Cells[L"colDescripcionPlaylist"]->Value = convertirAStringClr(playlist->getDescripcion());
			const int cantidadCanciones = playlist->cantidadCanciones();
			fila->Cells[L"colCantidadPlaylist"]->Value =
				System::Convert::ToString(cantidadCanciones) + L" canciones";

			if (!String::IsNullOrWhiteSpace(this->codigoPlaylistActiva)
				&& convertirAStdString(this->codigoPlaylistActiva) == playlist->getCodigo())
			{
				indiceSeleccionado = filaIndice;
			}
		}

		if (this->dataGridViewPlaylists->Rows->Count > 0)
		{
			if (indiceSeleccionado < 0)
			{
				indiceSeleccionado = 0;
			}

			this->dataGridViewPlaylists->ClearSelection();
			this->dataGridViewPlaylists->Rows[indiceSeleccionado]->Selected = true;
			this->dataGridViewPlaylists->CurrentCell = this->dataGridViewPlaylists->Rows[indiceSeleccionado]->Cells[L"colNombrePlaylist"];
			this->codigoPlaylistActiva = safe_cast<String^>(this->dataGridViewPlaylists->Rows[indiceSeleccionado]->Cells[L"colCodigoPlaylist"]->Value);
		}
		else
		{
			this->codigoPlaylistActiva = String::Empty;
		}

		if (this->labelEstadoPlaylists != nullptr)
		{
			this->labelEstadoPlaylists->Text = this->dataGridViewPlaylists->Rows->Count == 0
				? L"Aun no tienes playlists. Crea una playlist para organizar tu musica."
				: L"";
		}

		this->actualizandoPlaylistUI = false;
		cargarCancionesPlaylistEnTabla(obtenerCodigoPlaylistSeleccionada());
	}

	void MainForm::cargarCancionesPlaylistEnTabla(const std::string& codigoPlaylist)
	{
		if (this->dataGridViewCancionesPlaylist == nullptr)
		{
			return;
		}

		this->dataGridViewCancionesPlaylist->Rows->Clear();

		if (this->labelPlaylistSeleccionada != nullptr)
		{
			this->labelPlaylistSeleccionada->Text = L"Selecciona una playlist";
		}

		if (this->labelDetallePlaylistSeleccionada != nullptr)
		{
			this->labelDetallePlaylistSeleccionada->Text = L"";
		}

		if (this->labelEstadoCancionesPlaylist != nullptr)
		{
			this->labelEstadoCancionesPlaylist->Text = L"";
		}

		if (this->gestor == nullptr || codigoPlaylist.empty())
		{
			if (this->labelEstadoCancionesPlaylist != nullptr)
			{
				this->labelEstadoCancionesPlaylist->Text = L"Aun no tienes playlists. Crea una playlist para organizar tu musica.";
			}
			return;
		}

		if (this->modoOrdenPlaylistActual == 0)
		{
			ListaDoble<::Cancion>* cancionesPlaylist = this->gestor->obtenerCancionesDePlaylist(codigoPlaylist);
			if (cancionesPlaylist == nullptr)
			{
				return;
			}

			poblarTablaCanciones(this->dataGridViewCancionesPlaylist, *cancionesPlaylist);
		}
		else
		{
			std::string criterio = "titulo";
			if (this->modoOrdenPlaylistActual == 2)
			{
				criterio = "artista";
			}
			else if (this->modoOrdenPlaylistActual == 3)
			{
				criterio = "duracion";
			}

			ListaSimple<::Cancion> cancionesOrdenadas = this->gestor->obtenerCancionesPlaylistOrdenadas(codigoPlaylist, criterio);
			poblarTablaCanciones(this->dataGridViewCancionesPlaylist, cancionesOrdenadas);
		}
		this->dataGridViewCancionesPlaylist->Columns[L"colFavorito"]->Visible = false;

		::Playlist* playlist = this->gestor->buscarPlaylistPorCodigo(codigoPlaylist);
		if (playlist != nullptr && this->labelPlaylistSeleccionada != nullptr)
		{
			this->labelPlaylistSeleccionada->Text = convertirAStringClr(playlist->getNombre());
		}

		if (playlist != nullptr && this->labelDetallePlaylistSeleccionada != nullptr)
		{
			const int cantidadCanciones = playlist->cantidadCanciones();
			int duracionTotalSegundos = 0;
			ListaDoble<::Cancion>& cancionesPlaylist = playlist->obtenerCanciones();
			for (int indice = 0; indice < cancionesPlaylist.contar(); ++indice)
			{
				::Cancion* cancion = cancionesPlaylist.obtenerPorPosicion(indice);
				if (cancion != nullptr)
				{
					duracionTotalSegundos += cancion->getDuracionSegundos();
				}
			}

			String^ resumen = System::Convert::ToString(cantidadCanciones)
				+ (cantidadCanciones == 1 ? L" cancion" : L" canciones");
			if (duracionTotalSegundos > 0)
			{
				const int minutosAprox = Math::Max(1, static_cast<int>(Math::Round(duracionTotalSegundos / 60.0)));
				resumen += L" | " + System::Convert::ToString(minutosAprox) + L" min aprox.";
			}

			this->labelDetallePlaylistSeleccionada->Text = resumen;
		}

		if (this->labelEstadoCancionesPlaylist != nullptr && this->dataGridViewCancionesPlaylist->Rows->Count == 0)
		{
			this->labelEstadoCancionesPlaylist->Text = L"Esta playlist aun no tiene canciones. Usa \"Agregar canciones\" para completarla.";
		}
	}

	void MainForm::cargarCancionesDisponiblesPlaylistEnTabla(const std::string& filtro)
	{
		if (this->gestor == nullptr || this->dataGridViewCancionesDisponiblesPlaylist == nullptr)
		{
			return;
		}

		if (filtro.empty())
		{
			this->dataGridViewCancionesDisponiblesPlaylist->Rows->Clear();
			actualizarEstadoAgregarCancionesPlaylist(L"Escribe al menos 3 caracteres para buscar.", false);
			return;
		}

		ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesHash(filtro);
		poblarTablaCanciones(this->dataGridViewCancionesDisponiblesPlaylist, resultados);

		if (resultados.contar() == 0)
		{
			actualizarEstadoAgregarCancionesPlaylist(L"No se encontraron resultados para: " + convertirAStringClr(filtro), false);
			return;
		}

		actualizarEstadoAgregarCancionesPlaylist(
			L"Resultados encontrados: " + System::Convert::ToString(resultados.contar()),
			true);
	}

	void MainForm::ejecutarBusquedaCancionesPlaylist(const std::string& filtro)
	{
		if (this->dataGridViewCancionesDisponiblesPlaylist == nullptr)
		{
			return;
		}

		if (filtro.empty())
		{
			cargarCancionesDisponiblesPlaylistEnTabla(std::string());
			return;
		}

		if (filtro.length() < 3)
		{
			this->dataGridViewCancionesDisponiblesPlaylist->Rows->Clear();
			actualizarEstadoAgregarCancionesPlaylist(L"Escribe al menos 3 caracteres para buscar.", false);
			return;
		}

		cargarCancionesDisponiblesPlaylistEnTabla(filtro);
	}

	void MainForm::reproducirCancionSeleccionada(DataGridView^ tabla)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigo = obtenerCodigoSeleccionado(tabla);
		if (codigo.empty())
		{
			MessageBox::Show(L"Selecciona una cancion primero.", L"UPlay");
			return;
		}

		if (this->gestor->reproducirCancionPorCodigo(codigo))
		{
			finalizarReproduccionActual(true, true, false);
		}
	}

	bool MainForm::actualizarFavoritoEnTablaPorCodigo(DataGridView^ tabla, const std::string& codigo, bool esFavorita, bool seleccionarFila)
	{
		if (tabla == nullptr || codigo.empty() || !tabla->Columns->Contains(L"colCodigo") || !tabla->Columns->Contains(L"colFavorito"))
		{
			return false;
		}

		String^ codigoClr = convertirAStringClr(codigo);
		for (int indice = 0; indice < tabla->Rows->Count; ++indice)
		{
			DataGridViewRow^ fila = tabla->Rows[indice];
			if (fila == nullptr || fila->IsNewRow)
			{
				continue;
			}

			Object^ valorCodigo = fila->Cells[L"colCodigo"]->Value;
			String^ codigoFila = valorCodigo == nullptr ? String::Empty : Convert::ToString(valorCodigo);
			if (!String::Equals(codigoFila, codigoClr, StringComparison::OrdinalIgnoreCase))
			{
				continue;
			}

			fila->Cells[L"colFavorito"]->Value = obtenerTextoFavorito(esFavorita);
			if (seleccionarFila && fila->Cells[L"colFavorito"]->Visible)
			{
				tabla->ClearSelection();
				fila->Selected = true;
				tabla->CurrentCell = fila->Cells[L"colFavorito"];
			}

			tabla->InvalidateRow(indice);
			return true;
		}

		return false;
	}

	void MainForm::sincronizarFavoritoVisualPorCodigo(const std::string& codigo)
	{
		if (this->gestor == nullptr || codigo.empty())
		{
			return;
		}

		const bool esFavorita = this->gestor->esFavoritaPorCodigo(codigo);

		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewCatalogo, codigo, esFavorita, false);
		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewBuscar, codigo, esFavorita, false);
		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewRanking, codigo, esFavorita, false);
		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewRecomendaciones, codigo, esFavorita, false);
		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewCancionesDisponiblesPlaylist, codigo, esFavorita, false);
		actualizarFavoritoEnTablaPorCodigo(this->dataGridViewCancionesPlaylist, codigo, esFavorita, false);

		if (this->dataGridViewFavoritos != nullptr)
		{
			cargarFavoritosEnTabla();
		}

		actualizarEstadoReproductor();
	}

	void MainForm::alternarFavoritoSeleccionado(DataGridView^ tabla)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigo = obtenerCodigoSeleccionado(tabla);
		if (codigo.empty())
		{
			MessageBox::Show(L"Selecciona una cancion primero.", L"UPlay");
			return;
		}

		if (this->gestor->alternarFavoritoPorCodigo(codigo))
		{
			sincronizarFavoritoVisualPorCodigo(codigo);
		}
	}

	bool MainForm::alternarFavoritoDesdeCelda(DataGridView^ tabla, int indiceFila, int indiceColumna)
	{
		if (this->gestor == nullptr || tabla == nullptr)
		{
			return false;
		}

		if (indiceFila < 0 || indiceColumna < 0
			|| indiceFila >= tabla->Rows->Count
			|| indiceColumna >= tabla->Columns->Count)
		{
			return false;
		}

		if (!String::Equals(tabla->Columns[indiceColumna]->Name, L"colFavorito", StringComparison::Ordinal)
			|| !tabla->Columns[indiceColumna]->Visible)
		{
			return false;
		}

		Object^ valorCodigo = tabla->Rows[indiceFila]->Cells[L"colCodigo"]->Value;
		String^ codigoClr = valorCodigo == nullptr ? String::Empty : System::Convert::ToString(valorCodigo);
		if (String::IsNullOrWhiteSpace(codigoClr))
		{
			return true;
		}

		tabla->ClearSelection();
		tabla->Rows[indiceFila]->Selected = true;
		tabla->CurrentCell = tabla->Rows[indiceFila]->Cells[indiceColumna];

		if (this->gestor->alternarFavoritoPorCodigo(convertirAStdString(codigoClr)))
		{
			const bool esFavorita = this->gestor->esFavoritaPorCodigo(convertirAStdString(codigoClr));
			actualizarFavoritoEnTablaPorCodigo(tabla, convertirAStdString(codigoClr), esFavorita, true);
			sincronizarFavoritoVisualPorCodigo(convertirAStdString(codigoClr));
		}

		return true;
	}

	void MainForm::reproducirCancionPlaylistSeleccionada()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		const std::string codigoCancion = obtenerCodigoSeleccionado(this->dataGridViewCancionesPlaylist);

		if (codigoPlaylist.empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			return;
		}

		if (codigoCancion.empty())
		{
			MessageBox::Show(L"Selecciona una cancion de la playlist.", L"UPlay");
			return;
		}

		if (this->gestor->reproducirCancionDePlaylist(codigoPlaylist, codigoCancion))
		{
			finalizarReproduccionActual(true, true, false);
		}
	}

	void MainForm::reproducirListaRecomendacionesActual()
	{
		if (this->gestor == nullptr || this->dataGridViewRecomendaciones == nullptr)
		{
			return;
		}

		if (this->dataGridViewRecomendaciones->Rows->Count == 0)
		{
			MessageBox::Show(L"No hay recomendaciones para reproducir.", L"UPlay");
			return;
		}

		int indiceInicio = 0;
		if (this->dataGridViewRecomendaciones->SelectedRows->Count > 0)
		{
			indiceInicio = this->dataGridViewRecomendaciones->SelectedRows[0]->Index;
		}

		if (indiceInicio < 0 || indiceInicio >= this->dataGridViewRecomendaciones->Rows->Count)
		{
			indiceInicio = 0;
		}

		Object^ valorCodigoInicial = this->dataGridViewRecomendaciones->Rows[indiceInicio]->Cells[L"colCodigo"]->Value;
		if (valorCodigoInicial == nullptr)
		{
			MessageBox::Show(L"No hay recomendaciones para reproducir.", L"UPlay");
			return;
		}

		const std::string codigoInicial = convertirAStdString(valorCodigoInicial->ToString());
		if (codigoInicial.empty())
		{
			MessageBox::Show(L"No hay recomendaciones para reproducir.", L"UPlay");
			return;
		}

		// La lista recomendada se transforma en una cola sugerida para aprovechar la reproduccion automatica existente.
		for (int desplazamiento = 1; desplazamiento < this->dataGridViewRecomendaciones->Rows->Count; ++desplazamiento)
		{
			const int indiceActual = (indiceInicio + desplazamiento) % this->dataGridViewRecomendaciones->Rows->Count;
			Object^ valorCodigo = this->dataGridViewRecomendaciones->Rows[indiceActual]->Cells[L"colCodigo"]->Value;
			if (valorCodigo != nullptr)
			{
				const std::string codigo = convertirAStdString(valorCodigo->ToString());
				if (!codigo.empty() && codigo != codigoInicial)
				{
					this->gestor->agregarAColaPorCodigo(codigo);
				}
			}
		}

		if (this->gestor->reproducirCancionPorCodigo(codigoInicial))
		{
			finalizarReproduccionActual(true, true, false);
		}
	}

	void MainForm::reproducirPlaylistSeleccionada()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		if (codigoPlaylist.empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			return;
		}

		if (this->dataGridViewCancionesPlaylist == nullptr || this->dataGridViewCancionesPlaylist->Rows->Count == 0)
		{
			MessageBox::Show(L"Esta playlist no tiene canciones para reproducir.", L"UPlay");
			return;
		}

		Object^ codigoInicialValor = this->dataGridViewCancionesPlaylist->Rows[0]->Cells[L"colCodigo"]->Value;
		if (codigoInicialValor == nullptr)
		{
			MessageBox::Show(L"Esta playlist no tiene canciones para reproducir.", L"UPlay");
			return;
		}

		const std::string codigoInicial = convertirAStdString(codigoInicialValor->ToString());

		this->gestor->limpiarColaReproduccion();

		for (int indice = 1; indice < this->dataGridViewCancionesPlaylist->Rows->Count; ++indice)
		{
			Object^ valorCodigo = this->dataGridViewCancionesPlaylist->Rows[indice]->Cells[L"colCodigo"]->Value;
			if (valorCodigo != nullptr)
			{
				this->gestor->agregarAColaPorCodigo(convertirAStdString(valorCodigo->ToString()));
			}
		}

		if (this->gestor->reproducirCancionDePlaylist(codigoPlaylist, codigoInicial))
		{
			finalizarReproduccionActual(true, true, false);
		}
	}

	void MainForm::agregarCancionAPlaylistSeleccionada()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		const std::string codigoCancion = obtenerCodigoSeleccionado(this->dataGridViewCancionesDisponiblesPlaylist);

		if (codigoPlaylist.empty())
		{
			actualizarEstadoAgregarCancionesPlaylist(L"Selecciona una playlist primero.", false);
			return;
		}

		if (codigoCancion.empty())
		{
			actualizarEstadoAgregarCancionesPlaylist(L"Selecciona una cancion para agregar.", false);
			return;
		}

		if (!this->gestor->agregarCancionAPlaylist(codigoPlaylist, codigoCancion))
		{
			actualizarEstadoAgregarCancionesPlaylist(L"Esta cancion ya existe en la playlist.", false);
			return;
		}

		if (this->dataGridViewPlaylists != nullptr)
		{
			cargarPlaylistsEnTabla();
		}
		if (this->flowLayoutPanelPlaylists != nullptr)
		{
			cargarCardsPlaylists();
		}
		cargarCancionesPlaylistEnTabla(codigoPlaylist);
		actualizarEstadoAgregarCancionesPlaylist(
			L"Cancion agregada correctamente a " + obtenerNombrePlaylistActiva() + L".",
			true);
	}

	void MainForm::quitarCancionDePlaylistSeleccionada()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		const std::string codigoCancion = obtenerCodigoSeleccionado(this->dataGridViewCancionesPlaylist);

		if (codigoPlaylist.empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			return;
		}

		if (codigoCancion.empty())
		{
			MessageBox::Show(L"Selecciona una cancion de la playlist para quitarla.", L"UPlay");
			return;
		}

		if (!this->gestor->quitarCancionDePlaylist(codigoPlaylist, codigoCancion))
		{
			MessageBox::Show(L"No se pudo quitar la cancion seleccionada.", L"UPlay");
			return;
		}

		if (this->dataGridViewPlaylists != nullptr)
		{
			cargarPlaylistsEnTabla();
		}
		if (this->flowLayoutPanelPlaylists != nullptr)
		{
			cargarCardsPlaylists();
		}
		cargarCancionesPlaylistEnTabla(codigoPlaylist);
	}

	void MainForm::agregarCancionSeleccionadaACola(DataGridView^ tabla)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigo = obtenerCodigoSeleccionado(tabla);
		if (codigo.empty())
		{
			MessageBox::Show(L"Selecciona una cancion primero.", L"UPlay");
			return;
		}

		if (this->gestor->agregarAColaPorCodigo(codigo))
		{
			if (this->dataGridViewColaBiblioteca != nullptr)
			{
				cargarColaEnTabla();
			}

			if (this->labelResumenBibliotecaCompacto != nullptr)
			{
				actualizarResumenBiblioteca();
			}

			actualizarEstadoReproductor();
			mostrarToast(L"Cancion agregada a la cola.");
		}
	}

	void MainForm::reproducirSiguienteDesdeCola()
	{
		reproducirSiguienteDisponible(true);
	}

	void MainForm::limpiarPanelContenido()
	{
		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Stop();
		}

		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Stop();
		}

		reiniciarControlesDinamicos();
		this->panelContenido->SuspendLayout();
		this->panelContenido->Controls->Clear();
		this->panelContenido->ResumeLayout();
	}

	void MainForm::mostrarPantallaSimple(String^ titulo, String^ descripcion, String^ textoPlaceholder)
	{
		limpiarPanelContenido();

		Panel^ encabezado = crearEncabezadoPantalla(titulo, descripcion);
		this->panelContenido->Controls->Add(encabezado);

		Panel^ placeholder = gcnew Panel();
		placeholder->BackColor = Color::FromArgb(24, 32, 32);
		placeholder->BorderStyle = BorderStyle::FixedSingle;
		placeholder->Dock = DockStyle::Top;
		placeholder->Height = 280;
		placeholder->Padding = System::Windows::Forms::Padding(28);

		Label^ labelContenido = gcnew Label();
		labelContenido->Dock = DockStyle::Fill;
		labelContenido->Font = gcnew Drawing::Font(L"Segoe UI", 12);
		labelContenido->ForeColor = Color::FromArgb(210, 218, 218);
		labelContenido->Text = textoPlaceholder;
		labelContenido->TextAlign = ContentAlignment::MiddleCenter;

		placeholder->Controls->Add(labelContenido);
		this->panelContenido->Controls->Add(placeholder);

		placeholder->BringToFront();
		encabezado->BringToFront();
	}

	Button^ MainForm::crearBotonSidebar(String^ texto, EventHandler^ controlador)
	{
		Button^ boton = gcnew Button();
		boton->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);
		boton->BackColor = Color::FromArgb(6, 10, 10);
		boton->Cursor = Cursors::Hand;
		boton->FlatAppearance->BorderSize = 0;
		boton->FlatStyle = FlatStyle::Flat;
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		boton->ForeColor = Color::FromArgb(220, 227, 227);
		boton->Location = System::Drawing::Point(16, 0);
		boton->Margin = System::Windows::Forms::Padding(0, 0, 0, 4);
		boton->Name = texto->Replace(L" ", String::Empty);
		boton->Padding = System::Windows::Forms::Padding(20, 0, 0, 0);
		boton->Size = System::Drawing::Size(208, 46);
		boton->TabStop = false;
		boton->Text = texto;
		boton->TextAlign = ContentAlignment::MiddleLeft;
		boton->UseVisualStyleBackColor = false;
		boton->Click += controlador;
		boton->MouseEnter += gcnew EventHandler(this, &MainForm::buttonSidebar_MouseEnter);
		boton->MouseLeave += gcnew EventHandler(this, &MainForm::buttonSidebar_MouseLeave);
		return boton;
	}

	void MainForm::aplicarHoverBoton(Button^ boton, Color colorNormal, Color colorHover)
	{
		if (boton == nullptr)
		{
			return;
		}

		boton->BackColor = colorNormal;
		boton->FlatAppearance->MouseOverBackColor = colorHover;
		boton->FlatAppearance->MouseDownBackColor = colorHover;
	}

	void MainForm::estilizarBotonPrincipal(Button^ boton)
	{
		if (boton == nullptr)
		{
			return;
		}

		aplicarHoverBoton(boton, Color::FromArgb(0, 214, 181), Color::FromArgb(18, 233, 201));
		boton->ForeColor = Color::FromArgb(7, 16, 16);
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.75f, FontStyle::Bold);
	}

	void MainForm::estilizarBotonSecundario(Button^ boton)
	{
		if (boton == nullptr)
		{
			return;
		}

		aplicarHoverBoton(boton, Color::FromArgb(29, 38, 40), Color::FromArgb(42, 54, 56));
		boton->ForeColor = Color::White;
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f, FontStyle::Regular);
	}

	void MainForm::estilizarBotonCuidado(Button^ boton)
	{
		if (boton == nullptr)
		{
			return;
		}

		aplicarHoverBoton(boton, Color::FromArgb(56, 34, 34), Color::FromArgb(78, 42, 42));
		boton->ForeColor = Color::FromArgb(244, 235, 235);
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f, FontStyle::Regular);
	}

	Button^ MainForm::crearBotonAccion(String^ texto, EventHandler^ controlador, bool usarAcento)
	{
		Button^ boton = gcnew Button();
		boton->Cursor = Cursors::Hand;
		boton->FlatAppearance->BorderSize = 0;
		boton->FlatStyle = FlatStyle::Flat;
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.75f);
		boton->ForeColor = Color::White;
		boton->Padding = System::Windows::Forms::Padding(12, 0, 12, 0);
		boton->Size = System::Drawing::Size(156, 38);
		boton->TextAlign = ContentAlignment::MiddleCenter;
		boton->Text = texto;
		boton->UseVisualStyleBackColor = false;
		boton->Click += controlador;
		if (usarAcento)
		{
			estilizarBotonPrincipal(boton);
		}
		else
		{
			estilizarBotonSecundario(boton);
		}
		return boton;
	}

	Panel^ MainForm::crearEncabezadoPantalla(String^ titulo, String^ descripcion)
	{
		Panel^ encabezado = gcnew Panel();
		encabezado->Dock = DockStyle::Top;
		encabezado->Height = 110;

		Label^ labelTitulo = gcnew Label();
		labelTitulo->AutoSize = true;
		labelTitulo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 22);
		labelTitulo->ForeColor = Color::White;
		labelTitulo->Location = System::Drawing::Point(0, 0);
		labelTitulo->Text = titulo;

		Label^ labelDescripcion = gcnew Label();
		labelDescripcion->AutoSize = true;
		labelDescripcion->Font = gcnew Drawing::Font(L"Segoe UI", 11);
		labelDescripcion->ForeColor = Color::FromArgb(182, 190, 190);
		labelDescripcion->Location = System::Drawing::Point(2, 52);
		labelDescripcion->Text = descripcion;

		encabezado->Controls->Add(labelDescripcion);
		encabezado->Controls->Add(labelTitulo);
		return encabezado;
	}

	Panel^ MainForm::crearTarjetaPlaceholder(String^ titulo, String^ descripcion)
	{
		Panel^ tarjeta = gcnew Panel();
		tarjeta->BackColor = Color::FromArgb(24, 32, 32);
		tarjeta->Margin = System::Windows::Forms::Padding(0, 0, 18, 18);
		tarjeta->Padding = System::Windows::Forms::Padding(20, 18, 20, 18);
		tarjeta->Size = System::Drawing::Size(420, 140);

		Label^ labelTitulo = gcnew Label();
		labelTitulo->AutoSize = true;
		labelTitulo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 14);
		labelTitulo->ForeColor = Color::White;
		labelTitulo->Location = System::Drawing::Point(0, 0);
		labelTitulo->Text = titulo;

		Label^ labelDescripcion = gcnew Label();
		labelDescripcion->AutoSize = false;
		labelDescripcion->Font = gcnew Drawing::Font(L"Segoe UI", 10);
		labelDescripcion->ForeColor = Color::FromArgb(182, 190, 190);
		labelDescripcion->Location = System::Drawing::Point(0, 44);
		labelDescripcion->Size = System::Drawing::Size(360, 58);
		labelDescripcion->Text = descripcion;

		Panel^ barra = gcnew Panel();
		barra->BackColor = Color::FromArgb(0, 245, 200);
		barra->Location = System::Drawing::Point(0, 108);
		barra->Size = System::Drawing::Size(96, 4);

		tarjeta->Controls->Add(barra);
		tarjeta->Controls->Add(labelDescripcion);
		tarjeta->Controls->Add(labelTitulo);
		return tarjeta;
	}

	Panel^ MainForm::crearTarjetaDashboard(
		String^ titulo,
		cli::array<String^>^ lineas,
		String^ mensajeVacio,
		String^ textoBoton,
		EventHandler^ controlador)
	{
		Panel^ tarjeta = gcnew Panel();
		tarjeta->BackColor = Color::FromArgb(24, 32, 32);
		tarjeta->BorderStyle = BorderStyle::FixedSingle;
		tarjeta->Dock = DockStyle::Fill;
		tarjeta->Margin = System::Windows::Forms::Padding(0, 0, 16, 16);
		tarjeta->Padding = System::Windows::Forms::Padding(20, 18, 20, 18);

		Panel^ barra = gcnew Panel();
		barra->BackColor = Color::FromArgb(0, 245, 200);
		barra->Dock = DockStyle::Top;
		barra->Height = 4;

		Label^ labelTitulo = gcnew Label();
		labelTitulo->AutoSize = false;
		labelTitulo->Dock = DockStyle::Top;
		labelTitulo->Height = 40;
		labelTitulo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 13.5f);
		labelTitulo->ForeColor = Color::White;
		labelTitulo->Text = titulo;
		labelTitulo->TextAlign = ContentAlignment::MiddleLeft;
		labelTitulo->Padding = System::Windows::Forms::Padding(0, 8, 0, 0);

		Panel^ panelAccion = gcnew Panel();
		panelAccion->Dock = DockStyle::Bottom;
		panelAccion->Height = 48;

		Button^ boton = crearBotonAccion(textoBoton, controlador, true);
		boton->Location = System::Drawing::Point(0, 8);
		boton->Size = System::Drawing::Size(184, 34);
		panelAccion->Controls->Add(boton);

		Panel^ panelContenido = gcnew Panel();
		panelContenido->Dock = DockStyle::Fill;
		panelContenido->Padding = System::Windows::Forms::Padding(0, 12, 0, 0);

		if (lineas != nullptr && lineas->Length > 0)
		{
			for (int indice = lineas->Length - 1; indice >= 0; --indice)
			{
				Label^ labelLinea = gcnew Label();
				labelLinea->Dock = DockStyle::Top;
				labelLinea->Height = 28;
				labelLinea->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
				labelLinea->ForeColor = Color::FromArgb(200, 208, 208);
				labelLinea->Text = lineas[indice];
				labelLinea->TextAlign = ContentAlignment::MiddleLeft;
				labelLinea->Padding = System::Windows::Forms::Padding(0, 0, 0, 6);
				panelContenido->Controls->Add(labelLinea);
			}
		}
		else
		{
			Label^ labelVacio = gcnew Label();
			labelVacio->Dock = DockStyle::Top;
			labelVacio->Height = 58;
			labelVacio->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
			labelVacio->ForeColor = Color::FromArgb(170, 178, 178);
			labelVacio->Text = mensajeVacio;
			labelVacio->TextAlign = ContentAlignment::MiddleLeft;
			panelContenido->Controls->Add(labelVacio);
		}

		tarjeta->Controls->Add(panelContenido);
		tarjeta->Controls->Add(panelAccion);
		tarjeta->Controls->Add(labelTitulo);
		tarjeta->Controls->Add(barra);
		return tarjeta;
	}

	Panel^ MainForm::crearTarjetaCategoriaBusqueda(String^ titulo, String^ descripcion, bool activa)
	{
		Panel^ tarjeta = gcnew Panel();
		tarjeta->BackColor = activa ? Color::FromArgb(18, 37, 34) : Color::FromArgb(24, 32, 32);
		tarjeta->Margin = System::Windows::Forms::Padding(0, 0, 14, 12);
		tarjeta->Padding = System::Windows::Forms::Padding(16, 12, 16, 12);
		tarjeta->Size = System::Drawing::Size(198, 88);

		Label^ labelTitulo = gcnew Label();
		labelTitulo->AutoSize = true;
		labelTitulo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 12);
		labelTitulo->ForeColor = activa ? Color::FromArgb(0, 245, 200) : Color::White;
		labelTitulo->Location = System::Drawing::Point(0, 0);
		labelTitulo->Text = titulo;

		Label^ labelDescripcion = gcnew Label();
		labelDescripcion->AutoSize = false;
		labelDescripcion->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f);
		labelDescripcion->ForeColor = Color::FromArgb(188, 196, 196);
		labelDescripcion->Location = System::Drawing::Point(0, 28);
		labelDescripcion->Size = System::Drawing::Size(162, 32);
		labelDescripcion->Text = descripcion;

		Panel^ barra = gcnew Panel();
		barra->BackColor = activa ? Color::FromArgb(0, 245, 200) : Color::FromArgb(62, 76, 76);
		barra->Location = System::Drawing::Point(0, 64);
		barra->Size = System::Drawing::Size(58, 4);

		tarjeta->Controls->Add(barra);
		tarjeta->Controls->Add(labelDescripcion);
		tarjeta->Controls->Add(labelTitulo);
		return tarjeta;
	}

	TextBox^ MainForm::crearCajaTextoBase()
	{
		TextBox^ cuadro = gcnew TextBox();
		cuadro->BackColor = Color::FromArgb(24, 32, 32);
		cuadro->BorderStyle = BorderStyle::FixedSingle;
		cuadro->ForeColor = Color::White;
		cuadro->Font = gcnew Drawing::Font(L"Segoe UI", 11);
		cuadro->Size = System::Drawing::Size(260, 32);
		return cuadro;
	}

	void MainForm::mostrarInicio()
	{
		actualizarBotonActivo(this->buttonInicio);
		limpiarPanelContenido();

		String^ nombre = L"Edson Mendiolaza";

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Bienvenido, " + nombre,
			L"Tu espacio musical esta listo para seguir escuchando."
		);
		encabezado->Height = 106;

		int totalPlaylists = 0;
		cli::array<String^>^ lineasRecomendadas = gcnew cli::array<String^>(0);
		cli::array<String^>^ lineasPlaylists = gcnew cli::array<String^>(0);
		cli::array<String^>^ lineasTop = gcnew cli::array<String^>(0);
		cli::array<String^>^ lineasHistorial = gcnew cli::array<String^>(0);

		if (this->gestor != nullptr)
		{
			totalPlaylists = this->gestor->contarPlaylists();

			lineasRecomendadas = gcnew cli::array<String^>(2);
			lineasRecomendadas[0] = L"Descubre canciones segun tus gustos";
			lineasRecomendadas[1] = L"historial y playlists.";

			ListaSimple<::Playlist>& playlists = this->gestor->obtenerPlaylists();
			const int cantidadPlaylists = playlists.contar() < 3 ? playlists.contar() : 3;
			const int totalLineasPlaylists = cantidadPlaylists > 0 ? cantidadPlaylists + 1 : 1;
			lineasPlaylists = gcnew cli::array<String^>(totalLineasPlaylists);
			lineasPlaylists[0] = System::Convert::ToString(totalPlaylists) + L" playlists disponibles";
			for (int indice = 0; indice < cantidadPlaylists; ++indice)
			{
				::Playlist* playlist = playlists.obtenerPorPosicion(indice);
				if (playlist != nullptr)
				{
					lineasPlaylists[indice + 1] = convertirAStringClr(
						playlist->getNombre() + " - " + std::to_string(playlist->cantidadCanciones()) + " canciones");
				}
			}

			lineasTop = gcnew cli::array<String^>(2);
			lineasTop[0] = L"Revisa tus canciones mas escuchadas";
			lineasTop[1] = L"desde el ranking principal.";

			ListaSimple<::Reproduccion> ultimas = this->gestor->obtenerUltimasReproducciones(3);
			lineasHistorial = gcnew cli::array<String^>(ultimas.contar());
			for (int indice = 0; indice < ultimas.contar(); ++indice)
			{
				::Reproduccion* reproduccion = ultimas.obtenerPorPosicion(indice);
				if (reproduccion != nullptr)
				{
					lineasHistorial[indice] = convertirAStringClr(
						reproduccion->getTitulo() + " - " + reproduccion->getArtista());
				}
			}
		}
		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		TableLayoutPanel^ layoutPantalla = gcnew TableLayoutPanel();
		layoutPantalla->Dock = DockStyle::Fill;
		layoutPantalla->ColumnCount = 1;
		layoutPantalla->RowCount = 2;
		layoutPantalla->BackColor = Color::Transparent;
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 148));
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		TableLayoutPanel^ layoutDashboard = gcnew TableLayoutPanel();
		layoutDashboard->Dock = DockStyle::Fill;
		layoutDashboard->ColumnCount = 2;
		layoutDashboard->RowCount = 2;
		layoutDashboard->BackColor = Color::Transparent;
		layoutDashboard->Padding = System::Windows::Forms::Padding(0, 8, 0, 0);
		layoutDashboard->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50.0f));
		layoutDashboard->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50.0f));
		layoutDashboard->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 50.0f));
		layoutDashboard->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 50.0f));

		layoutDashboard->Controls->Add(
			crearTarjetaDashboard(
				L"Recomendadas para ti",
				lineasRecomendadas,
				L"Aun no hay sugerencias listas. Reproduce mas canciones para personalizar esta seccion.",
				L"Ver recomendaciones",
				gcnew System::EventHandler(this, &MainForm::buttonRecomendaciones_Click)),
			0,
			0);
		layoutDashboard->Controls->Add(
			crearTarjetaDashboard(
				L"Tus playlists",
				lineasPlaylists,
				L"Aun no tienes playlists creadas.",
				L"Ver playlists",
				gcnew System::EventHandler(this, &MainForm::buttonPlaylists_Click)),
			1,
			0);
		layoutDashboard->Controls->Add(
			crearTarjetaDashboard(
				L"Top canciones",
				lineasTop,
				L"Aun no hay reproducciones suficientes para mostrar un top.",
				L"Ver ranking",
				gcnew System::EventHandler(this, &MainForm::buttonRanking_Click)),
			0,
			1);
		layoutDashboard->Controls->Add(
			crearTarjetaDashboard(
				L"Ultimas reproducidas",
				lineasHistorial,
				L"Aun no hay canciones reproducidas.",
				L"Ver biblioteca",
				gcnew System::EventHandler(this, &MainForm::buttonBiblioteca_Click)),
			1,
			1);

		layoutPantalla->Controls->Add(encabezado, 0, 0);
		layoutPantalla->Controls->Add(layoutDashboard, 0, 1);
		raiz->Controls->Add(layoutPantalla);
		this->panelContenido->Controls->Add(raiz);
	}

	void MainForm::mostrarBuscar()
	{
		actualizarBotonActivo(this->buttonBuscar);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Buscar",
			L"Encuentra canciones, artistas, albumes o playlists dentro de UPlay."
		);
		encabezado->Height = 86;

		Panel^ panelHero = gcnew Panel();
		panelHero->BackColor = Color::FromArgb(18, 27, 27);
		panelHero->BorderStyle = BorderStyle::FixedSingle;
		panelHero->Dock = DockStyle::Top;
		panelHero->Height = 102;
		panelHero->Padding = System::Windows::Forms::Padding(20, 14, 20, 16);

		Label^ labelHero = gcnew Label();
		labelHero->AutoSize = true;
		labelHero->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 13);
		labelHero->ForeColor = Color::White;
		labelHero->Location = System::Drawing::Point(22, 0);
		labelHero->Text = L"Encuentra algo para reproducir";

		Label^ labelAyuda = gcnew Label();
		labelAyuda->AutoSize = true;
		labelAyuda->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		labelAyuda->ForeColor = Color::FromArgb(190, 198, 198);
		labelAyuda->Location = System::Drawing::Point(22, 26);
		labelAyuda->Text = L"Escribe una idea general y revisa resultados en canciones.";

		Panel^ panelBuscador = gcnew Panel();
		panelBuscador->BackColor = Color::FromArgb(24, 32, 32);
		panelBuscador->BorderStyle = BorderStyle::FixedSingle;
		panelBuscador->Location = System::Drawing::Point(22, 50);
		panelBuscador->Size = System::Drawing::Size(420, 38);

		this->textBoxBusquedaGeneral = crearCajaTextoBase();
		this->textBoxBusquedaGeneral->BackColor = Color::FromArgb(24, 32, 32);
		this->textBoxBusquedaGeneral->BorderStyle = BorderStyle::None;
		this->textBoxBusquedaGeneral->Font = gcnew Drawing::Font(L"Segoe UI", 12.5f);
		this->textBoxBusquedaGeneral->ForeColor = Color::White;
		this->textBoxBusquedaGeneral->Location = System::Drawing::Point(12, 9);
		this->textBoxBusquedaGeneral->Size = System::Drawing::Size(370, 23);
		this->textBoxBusquedaGeneral->TextChanged += gcnew System::EventHandler(this, &MainForm::textBoxBusquedaGeneral_TextChanged);

		this->buttonLimpiarGeneral = gcnew Button();
		this->buttonLimpiarGeneral->BackColor = Color::FromArgb(24, 32, 32);
		this->buttonLimpiarGeneral->Cursor = Cursors::Hand;
		this->buttonLimpiarGeneral->FlatAppearance->BorderSize = 0;
		this->buttonLimpiarGeneral->FlatAppearance->MouseDownBackColor = Color::FromArgb(32, 42, 42);
		this->buttonLimpiarGeneral->FlatAppearance->MouseOverBackColor = Color::FromArgb(36, 48, 48);
		this->buttonLimpiarGeneral->FlatStyle = FlatStyle::Flat;
		this->buttonLimpiarGeneral->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.75f);
		this->buttonLimpiarGeneral->ForeColor = Color::FromArgb(198, 206, 206);
		this->buttonLimpiarGeneral->Location = System::Drawing::Point(387, 5);
		this->buttonLimpiarGeneral->Margin = System::Windows::Forms::Padding(0);
		this->buttonLimpiarGeneral->Size = System::Drawing::Size(24, 26);
		this->buttonLimpiarGeneral->TabStop = false;
		this->buttonLimpiarGeneral->Text = L"X";
		this->buttonLimpiarGeneral->TextAlign = ContentAlignment::MiddleCenter;
		this->buttonLimpiarGeneral->UseVisualStyleBackColor = false;
		this->buttonLimpiarGeneral->Visible = false;
		this->buttonLimpiarGeneral->Click += gcnew System::EventHandler(this, &MainForm::buttonLimpiarGeneral_Click);

		panelBuscador->Controls->Add(this->buttonLimpiarGeneral);
		panelBuscador->Controls->Add(this->textBoxBusquedaGeneral);

		this->buttonBuscarGeneral = crearBotonAccion(L"Buscar", gcnew System::EventHandler(this, &MainForm::buttonBuscarGeneral_Click), true);
		this->buttonBuscarGeneral->Location = System::Drawing::Point(460, 50);
		this->buttonBuscarGeneral->Size = System::Drawing::Size(124, 36);
		this->buttonReproducirBusqueda = nullptr;
		this->buttonAgregarColaBusqueda = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaBusqueda_Click), false);
		this->buttonAgregarColaBusqueda->Location = System::Drawing::Point(598, 50);
		this->buttonAgregarColaBusqueda->Size = System::Drawing::Size(150, 36);

		panelHero->Controls->Add(labelHero);
		panelHero->Controls->Add(labelAyuda);
		panelHero->Controls->Add(panelBuscador);
		panelHero->Controls->Add(this->buttonBuscarGeneral);
		panelHero->Controls->Add(this->buttonAgregarColaBusqueda);

		Panel^ panelResultados = gcnew Panel();
		panelResultados->Dock = DockStyle::Top;
		panelResultados->Height = 34;

		this->labelEstadoBusqueda = gcnew Label();
		this->labelEstadoBusqueda->AutoSize = true;
		this->labelEstadoBusqueda->Font = gcnew Drawing::Font(L"Segoe UI", 10);
		this->labelEstadoBusqueda->ForeColor = Color::FromArgb(190, 198, 198);
		this->labelEstadoBusqueda->Location = System::Drawing::Point(0, 6);
		this->labelEstadoBusqueda->Text = L"Escribe algo para comenzar a buscar.";

		panelResultados->Controls->Add(this->labelEstadoBusqueda);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewBuscar = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewBuscar);
		this->dataGridViewBuscar->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewBuscar);

		raiz->Controls->Add(panelTabla);
		raiz->Controls->Add(panelResultados);
		raiz->Controls->Add(panelHero);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarBusquedaEnTabla(std::string());
	}

	void MainForm::mostrarCatalogo()
	{
		actualizarBotonActivo(this->buttonCatalogo);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Catalogo",
			L"Biblioteca completa de canciones disponibles."
		);

		Panel^ panelOrden = gcnew Panel();
		panelOrden->Dock = DockStyle::Top;
		panelOrden->Height = 58;

		this->textBoxBusquedaCatalogo = nullptr;
		this->buttonBuscarCatalogo = nullptr;
		this->buttonLimpiarCatalogo = nullptr;
		this->labelOrdenCatalogo = gcnew Label();
		this->labelOrdenCatalogo->AutoSize = true;
		this->labelOrdenCatalogo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f);
		this->labelOrdenCatalogo->ForeColor = Color::FromArgb(190, 198, 198);
		this->labelOrdenCatalogo->Location = System::Drawing::Point(0, 18);
		this->labelOrdenCatalogo->Text = L"Ordenar por:";
		this->buttonOrdenTituloCatalogo = crearBotonAccion(L"Titulo", gcnew System::EventHandler(this, &MainForm::buttonOrdenTituloCatalogo_Click), false);
		this->buttonOrdenTituloCatalogo->Location = System::Drawing::Point(102, 10);
		this->buttonOrdenTituloCatalogo->Size = System::Drawing::Size(108, 34);
		this->buttonOrdenArtistaCatalogo = crearBotonAccion(L"Artista", gcnew System::EventHandler(this, &MainForm::buttonOrdenArtistaCatalogo_Click), false);
		this->buttonOrdenArtistaCatalogo->Location = System::Drawing::Point(226, 10);
		this->buttonOrdenArtistaCatalogo->Size = System::Drawing::Size(108, 34);
		this->buttonOrdenReproduccionesCatalogo = crearBotonAccion(L"Mas reproducidas", gcnew System::EventHandler(this, &MainForm::buttonOrdenReproduccionesCatalogo_Click), false);
		this->buttonOrdenReproduccionesCatalogo->Location = System::Drawing::Point(350, 10);
		this->buttonOrdenReproduccionesCatalogo->Size = System::Drawing::Size(164, 34);
		this->buttonRestaurarCatalogo = nullptr;

		panelOrden->Controls->Add(this->labelOrdenCatalogo);
		panelOrden->Controls->Add(this->buttonOrdenTituloCatalogo);
		panelOrden->Controls->Add(this->buttonOrdenArtistaCatalogo);
		panelOrden->Controls->Add(this->buttonOrdenReproduccionesCatalogo);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Bottom;
		panelAcciones->Height = 56;

		this->buttonReproducirCatalogo = nullptr;
		this->buttonAgregarColaCatalogo = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaCatalogo_Click), false);
		this->buttonAgregarColaCatalogo->Location = System::Drawing::Point(0, 10);
		this->buttonAgregarColaCatalogo->Size = System::Drawing::Size(166, 36);
		this->buttonFavoritoCatalogo = nullptr;

		panelAcciones->Controls->Add(this->buttonAgregarColaCatalogo);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewCatalogo = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewCatalogo);
		this->dataGridViewCatalogo->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewCatalogo);

		raiz->Controls->Add(panelTabla);
		raiz->Controls->Add(panelAcciones);
		raiz->Controls->Add(panelOrden);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		actualizarOrdenCatalogoVisual();
		cargarCatalogoEnTabla(std::string());
	}

	void MainForm::mostrarBiblioteca()
	{
		actualizarBotonActivo(this->buttonBiblioteca);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Tu Biblioteca",
			L""
		);
		encabezado->Height = 62;

		TableLayoutPanel^ layoutPrincipal = gcnew TableLayoutPanel();
		layoutPrincipal->Dock = DockStyle::Fill;
		layoutPrincipal->ColumnCount = 1;
		layoutPrincipal->RowCount = 2;
		layoutPrincipal->BackColor = Color::Transparent;
		layoutPrincipal->Padding = System::Windows::Forms::Padding(0);
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 55.0f));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 45.0f));

		Panel^ panelHistorial = gcnew Panel();
		panelHistorial->Dock = DockStyle::Fill;
		panelHistorial->BackColor = Color::FromArgb(24, 32, 32);
		panelHistorial->BorderStyle = BorderStyle::FixedSingle;
		panelHistorial->Padding = System::Windows::Forms::Padding(14);
		panelHistorial->Margin = System::Windows::Forms::Padding(0, 0, 0, 12);

		TableLayoutPanel^ layoutHistorial = gcnew TableLayoutPanel();
		layoutHistorial->Dock = DockStyle::Fill;
		layoutHistorial->ColumnCount = 1;
		layoutHistorial->RowCount = 4;
		layoutHistorial->BackColor = Color::Transparent;
		layoutHistorial->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 30));
		layoutHistorial->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		layoutHistorial->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 24));
		layoutHistorial->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 42));

		Label^ labelHistorial = gcnew Label();
		labelHistorial->Dock = DockStyle::Fill;
		labelHistorial->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelHistorial->ForeColor = Color::White;
		labelHistorial->Text = L"Ultimas reproducidas";
		labelHistorial->TextAlign = ContentAlignment::MiddleLeft;

		this->buttonLimpiarHistorialBiblioteca = crearBotonAccion(L"Limpiar historial", gcnew System::EventHandler(this, &MainForm::buttonLimpiarHistorialBiblioteca_Click), false);
		estilizarBotonCuidado(this->buttonLimpiarHistorialBiblioteca);
		this->buttonLimpiarHistorialBiblioteca->Size = System::Drawing::Size(160, 36);
		this->buttonLimpiarHistorialBiblioteca->Margin = System::Windows::Forms::Padding(0);

		this->dataGridViewHistorialBiblioteca = gcnew DataGridView();
		configurarTablaHistorial(this->dataGridViewHistorialBiblioteca);

		this->labelEstadoHistorialBiblioteca = gcnew Label();
		this->labelEstadoHistorialBiblioteca->Dock = DockStyle::Fill;
		this->labelEstadoHistorialBiblioteca->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		this->labelEstadoHistorialBiblioteca->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelEstadoHistorialBiblioteca->TextAlign = ContentAlignment::MiddleLeft;

		FlowLayoutPanel^ panelAccionesHistorial = gcnew FlowLayoutPanel();
		panelAccionesHistorial->Dock = DockStyle::Fill;
		panelAccionesHistorial->WrapContents = false;
		panelAccionesHistorial->AutoSize = false;
		panelAccionesHistorial->Padding = System::Windows::Forms::Padding(0, 4, 0, 0);
		panelAccionesHistorial->Controls->Add(this->buttonLimpiarHistorialBiblioteca);

		layoutHistorial->Controls->Add(labelHistorial, 0, 0);
		layoutHistorial->Controls->Add(this->dataGridViewHistorialBiblioteca, 0, 1);
		layoutHistorial->Controls->Add(this->labelEstadoHistorialBiblioteca, 0, 2);
		layoutHistorial->Controls->Add(panelAccionesHistorial, 0, 3);
		panelHistorial->Controls->Add(layoutHistorial);

		Panel^ panelCola = gcnew Panel();
		panelCola->Dock = DockStyle::Fill;
		panelCola->BackColor = Color::FromArgb(24, 32, 32);
		panelCola->BorderStyle = BorderStyle::FixedSingle;
		panelCola->Padding = System::Windows::Forms::Padding(14);
		panelCola->Margin = System::Windows::Forms::Padding(0);

		TableLayoutPanel^ layoutCola = gcnew TableLayoutPanel();
		layoutCola->Dock = DockStyle::Fill;
		layoutCola->ColumnCount = 1;
		layoutCola->RowCount = 4;
		layoutCola->BackColor = Color::Transparent;
		layoutCola->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 30));
		layoutCola->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		layoutCola->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 24));
		layoutCola->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 42));

		Label^ labelCola = gcnew Label();
		labelCola->Dock = DockStyle::Fill;
		labelCola->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelCola->ForeColor = Color::White;
		labelCola->Text = L"Cola de reproduccion";
		labelCola->TextAlign = ContentAlignment::MiddleLeft;

		this->buttonReproducirSiguienteBiblioteca = crearBotonAccion(L"Reproducir siguiente", gcnew System::EventHandler(this, &MainForm::buttonReproducirSiguienteBiblioteca_Click), true);
		this->buttonReproducirSiguienteBiblioteca->Size = System::Drawing::Size(186, 36);
		this->buttonReproducirSiguienteBiblioteca->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonLimpiarColaBiblioteca = crearBotonAccion(L"Limpiar cola", gcnew System::EventHandler(this, &MainForm::buttonLimpiarColaBiblioteca_Click), false);
		estilizarBotonCuidado(this->buttonLimpiarColaBiblioteca);
		this->buttonLimpiarColaBiblioteca->Size = System::Drawing::Size(140, 36);
		this->buttonLimpiarColaBiblioteca->Margin = System::Windows::Forms::Padding(0);

		this->labelEstadoColaBiblioteca = gcnew Label();
		this->labelEstadoColaBiblioteca->Dock = DockStyle::Fill;
		this->labelEstadoColaBiblioteca->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		this->labelEstadoColaBiblioteca->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelEstadoColaBiblioteca->TextAlign = ContentAlignment::MiddleLeft;

		FlowLayoutPanel^ panelAccionesCola = gcnew FlowLayoutPanel();
		panelAccionesCola->Dock = DockStyle::Fill;
		panelAccionesCola->WrapContents = false;
		panelAccionesCola->AutoSize = false;
		panelAccionesCola->Padding = System::Windows::Forms::Padding(0, 4, 0, 0);
		panelAccionesCola->Controls->Add(this->buttonReproducirSiguienteBiblioteca);
		panelAccionesCola->Controls->Add(this->buttonLimpiarColaBiblioteca);

		this->dataGridViewColaBiblioteca = gcnew DataGridView();
		configurarTablaCola(this->dataGridViewColaBiblioteca);
		layoutCola->Controls->Add(labelCola, 0, 0);
		layoutCola->Controls->Add(this->dataGridViewColaBiblioteca, 0, 1);
		layoutCola->Controls->Add(this->labelEstadoColaBiblioteca, 0, 2);
		layoutCola->Controls->Add(panelAccionesCola, 0, 3);
		panelCola->Controls->Add(layoutCola);

		layoutPrincipal->Controls->Add(panelHistorial, 0, 0);
		layoutPrincipal->Controls->Add(panelCola, 0, 1);

		raiz->Controls->Add(layoutPrincipal);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarHistorialEnTabla();
		cargarColaEnTabla();
	}

	void MainForm::mostrarPlaylists()
	{
		actualizarBotonActivo(this->buttonPlaylists);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Playlists",
			L""
		);
		encabezado->Height = 64;

		TableLayoutPanel^ layoutPantalla = gcnew TableLayoutPanel();
		layoutPantalla->Dock = DockStyle::Fill;
		layoutPantalla->ColumnCount = 1;
		layoutPantalla->RowCount = 2;
		layoutPantalla->BackColor = Color::Transparent;
		layoutPantalla->Padding = System::Windows::Forms::Padding(0);
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 114));
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelCrear = gcnew Panel();
		panelCrear->BackColor = Color::FromArgb(24, 32, 32);
		panelCrear->BorderStyle = BorderStyle::FixedSingle;
		panelCrear->Dock = DockStyle::Fill;
		panelCrear->Margin = System::Windows::Forms::Padding(0, 0, 0, 12);
		panelCrear->Padding = System::Windows::Forms::Padding(0);

		Label^ labelCrear = gcnew Label();
		labelCrear->AutoSize = false;
		labelCrear->Location = System::Drawing::Point(20, 14);
		labelCrear->Size = System::Drawing::Size(240, 24);
		labelCrear->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.5f);
		labelCrear->ForeColor = Color::White;
		labelCrear->Text = L"Crear playlist";
		labelCrear->TextAlign = ContentAlignment::MiddleLeft;

		this->panelCrearPlaylistFormulario = panelCrear;
		this->panelCrearPlaylistFormulario->Resize += gcnew System::EventHandler(this, &MainForm::panelCrearPlaylistFormulario_Resize);

		Label^ labelNombre = gcnew Label();
		labelNombre->Location = System::Drawing::Point(20, 48);
		labelNombre->Size = System::Drawing::Size(130, 20);
		labelNombre->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		labelNombre->ForeColor = Color::FromArgb(185, 193, 193);
		labelNombre->Text = L"Nombre de playlist:";
		labelNombre->TextAlign = ContentAlignment::MiddleLeft;

		this->panelCampoNombrePlaylist = gcnew Panel();
		this->panelCampoNombrePlaylist->BackColor = Color::FromArgb(18, 28, 28);
		this->panelCampoNombrePlaylist->BorderStyle = BorderStyle::FixedSingle;
		this->panelCampoNombrePlaylist->Padding = System::Windows::Forms::Padding(8, 4, 8, 4);
		this->panelCampoNombrePlaylist->MinimumSize = System::Drawing::Size(220, 36);

		this->textBoxNombrePlaylist = crearCajaTextoBase();
		this->textBoxNombrePlaylist->Dock = DockStyle::Fill;
		this->textBoxNombrePlaylist->Margin = System::Windows::Forms::Padding(0);
		this->textBoxNombrePlaylist->BackColor = Color::FromArgb(18, 28, 28);
		this->textBoxNombrePlaylist->BorderStyle = BorderStyle::None;
		this->textBoxNombrePlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 11.25f);
		this->textBoxNombrePlaylist->Multiline = true;
		this->textBoxNombrePlaylist->MinimumSize = System::Drawing::Size(0, 24);
		this->textBoxNombrePlaylist->Height = 24;

		this->panelCampoNombrePlaylist->Controls->Add(this->textBoxNombrePlaylist);

		this->textBoxDescripcionPlaylist = nullptr;

		this->buttonCrearPlaylist = crearBotonAccion(L"Crear", gcnew System::EventHandler(this, &MainForm::buttonCrearPlaylist_Click), true);
		this->buttonCrearPlaylist->Size = System::Drawing::Size(140, 36);
		this->buttonCrearPlaylist->Height = 36;
		this->buttonCrearPlaylist->Visible = true;
		this->buttonCrearPlaylist->Enabled = true;
		this->buttonCrearPlaylist->TextAlign = ContentAlignment::MiddleCenter;
		this->buttonCrearPlaylist->BringToFront();

		panelCrear->Controls->Add(labelCrear);
		panelCrear->Controls->Add(labelNombre);
		panelCrear->Controls->Add(this->panelCampoNombrePlaylist);
		panelCrear->Controls->Add(this->buttonCrearPlaylist);
		actualizarLayoutCrearPlaylist();

		Panel^ panelPlaylists = gcnew Panel();
		panelPlaylists->Dock = DockStyle::Fill;
		panelPlaylists->BackColor = Color::FromArgb(24, 32, 32);
		panelPlaylists->BorderStyle = BorderStyle::FixedSingle;
		panelPlaylists->Padding = System::Windows::Forms::Padding(18);
		panelPlaylists->Margin = System::Windows::Forms::Padding(0, 0, 0, 18);

		Label^ labelTusPlaylists = gcnew Label();
		labelTusPlaylists->AutoSize = false;
		labelTusPlaylists->Dock = DockStyle::Top;
		labelTusPlaylists->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelTusPlaylists->ForeColor = Color::White;
		labelTusPlaylists->Height = 30;
		labelTusPlaylists->Text = L"Tus playlists";

		this->flowLayoutPanelPlaylists = gcnew FlowLayoutPanel();
		this->flowLayoutPanelPlaylists->Dock = DockStyle::Fill;
		this->flowLayoutPanelPlaylists->AutoScroll = true;
		this->flowLayoutPanelPlaylists->WrapContents = true;
		this->flowLayoutPanelPlaylists->FlowDirection = FlowDirection::LeftToRight;
		this->flowLayoutPanelPlaylists->Padding = System::Windows::Forms::Padding(6, 6, 6, 0);
		this->flowLayoutPanelPlaylists->Resize += gcnew System::EventHandler(this, &MainForm::flowLayoutPanelPlaylists_Resize);

		this->labelEstadoPlaylists = gcnew Label();
		this->labelEstadoPlaylists->Dock = DockStyle::Top;
		this->labelEstadoPlaylists->Height = 28;
		this->labelEstadoPlaylists->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		this->labelEstadoPlaylists->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelEstadoPlaylists->TextAlign = ContentAlignment::MiddleLeft;

		panelPlaylists->Controls->Add(this->flowLayoutPanelPlaylists);
		panelPlaylists->Controls->Add(this->labelEstadoPlaylists);
		panelPlaylists->Controls->Add(labelTusPlaylists);
		layoutPantalla->Controls->Add(panelCrear, 0, 0);
		layoutPantalla->Controls->Add(panelPlaylists, 0, 1);

		raiz->Controls->Add(layoutPantalla);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarCardsPlaylists();
	}

	void MainForm::mostrarDetallePlaylist()
	{
		actualizarBotonActivo(this->buttonPlaylists);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Playlists",
			L"Crea, organiza y reproduce tus listas personales."
		);

		Panel^ contenedor = gcnew Panel();
		contenedor->Dock = DockStyle::Fill;
		contenedor->BackColor = Color::FromArgb(24, 32, 32);
		contenedor->BorderStyle = BorderStyle::FixedSingle;
		contenedor->Padding = System::Windows::Forms::Padding(18);

		Panel^ panelCabecera = gcnew Panel();
		panelCabecera->Dock = DockStyle::Top;
		panelCabecera->Height = 92;

		this->buttonVolverDetallePlaylist = crearBotonAccion(L"Volver", gcnew System::EventHandler(this, &MainForm::buttonVolverPlaylists_Click), false);
		this->buttonVolverDetallePlaylist->Location = System::Drawing::Point(0, 0);
		this->buttonVolverDetallePlaylist->Size = System::Drawing::Size(112, 34);

		this->labelPlaylistSeleccionada = gcnew Label();
		this->labelPlaylistSeleccionada->AutoSize = false;
		this->labelPlaylistSeleccionada->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 14);
		this->labelPlaylistSeleccionada->ForeColor = Color::White;
		this->labelPlaylistSeleccionada->Location = System::Drawing::Point(0, 42);
		this->labelPlaylistSeleccionada->Size = System::Drawing::Size(420, 28);
		this->labelPlaylistSeleccionada->Text = L"Playlist";

		this->labelDetallePlaylistSeleccionada = gcnew Label();
		this->labelDetallePlaylistSeleccionada->AutoSize = false;
		this->labelDetallePlaylistSeleccionada->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->labelDetallePlaylistSeleccionada->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelDetallePlaylistSeleccionada->Location = System::Drawing::Point(0, 68);
		this->labelDetallePlaylistSeleccionada->Size = System::Drawing::Size(420, 20);

		Label^ labelOrdenPlaylist = gcnew Label();
		labelOrdenPlaylist->AutoSize = true;
		labelOrdenPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		labelOrdenPlaylist->ForeColor = Color::FromArgb(185, 193, 193);
		labelOrdenPlaylist->Location = System::Drawing::Point(744, 10);
		labelOrdenPlaylist->Text = L"Ordenar por:";

		this->comboBoxOrdenPlaylist = gcnew ComboBox();
		this->comboBoxOrdenPlaylist->DropDownStyle = ComboBoxStyle::DropDownList;
		this->comboBoxOrdenPlaylist->BackColor = Color::FromArgb(24, 32, 32);
		this->comboBoxOrdenPlaylist->ForeColor = Color::White;
		this->comboBoxOrdenPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->comboBoxOrdenPlaylist->Location = System::Drawing::Point(826, 6);
		this->comboBoxOrdenPlaylist->Size = System::Drawing::Size(174, 28);
		this->comboBoxOrdenPlaylist->Items->AddRange(gcnew cli::array<Object^> { L"Original", L"Titulo", L"Artista", L"Duracion" });
		this->comboBoxOrdenPlaylist->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::comboBoxOrdenPlaylist_SelectedIndexChanged);
		this->comboBoxOrdenPlaylist->SelectedIndex = this->modoOrdenPlaylistActual;

		panelCabecera->Controls->Add(this->buttonVolverDetallePlaylist);
		panelCabecera->Controls->Add(this->labelPlaylistSeleccionada);
		panelCabecera->Controls->Add(this->labelDetallePlaylistSeleccionada);
		panelCabecera->Controls->Add(labelOrdenPlaylist);
		panelCabecera->Controls->Add(this->comboBoxOrdenPlaylist);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 52;

		FlowLayoutPanel^ flujoAccionesPlaylist = gcnew FlowLayoutPanel();
		flujoAccionesPlaylist->Dock = DockStyle::Left;
		flujoAccionesPlaylist->AutoSize = true;
		flujoAccionesPlaylist->WrapContents = false;
		flujoAccionesPlaylist->Margin = System::Windows::Forms::Padding(0);
		flujoAccionesPlaylist->Padding = System::Windows::Forms::Padding(0, 8, 0, 0);

		this->buttonReproducirCancionPlaylist = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirCancionPlaylist_Click), true);
		this->buttonReproducirCancionPlaylist->Size = System::Drawing::Size(152, 36);
		this->buttonReproducirCancionPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonAbrirAgregarCancionesPlaylist = crearBotonAccion(L"Agregar canciones", gcnew System::EventHandler(this, &MainForm::buttonAbrirAgregarCancionesPlaylist_Click), false);
		this->buttonAbrirAgregarCancionesPlaylist->Size = System::Drawing::Size(182, 36);
		this->buttonAbrirAgregarCancionesPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonQuitarCancionPlaylist = crearBotonAccion(L"Quitar", gcnew System::EventHandler(this, &MainForm::buttonQuitarCancionPlaylist_Click), false);
		estilizarBotonCuidado(this->buttonQuitarCancionPlaylist);
		this->buttonQuitarCancionPlaylist->Size = System::Drawing::Size(126, 36);
		this->buttonQuitarCancionPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonEliminarPlaylist = crearBotonAccion(L"Eliminar playlist", gcnew System::EventHandler(this, &MainForm::buttonEliminarPlaylist_Click), false);
		estilizarBotonCuidado(this->buttonEliminarPlaylist);
		this->buttonEliminarPlaylist->Size = System::Drawing::Size(170, 36);
		this->buttonEliminarPlaylist->Margin = System::Windows::Forms::Padding(0);

		flujoAccionesPlaylist->Controls->Add(this->buttonReproducirCancionPlaylist);
		flujoAccionesPlaylist->Controls->Add(this->buttonAbrirAgregarCancionesPlaylist);
		flujoAccionesPlaylist->Controls->Add(this->buttonQuitarCancionPlaylist);
		flujoAccionesPlaylist->Controls->Add(this->buttonEliminarPlaylist);
		panelAcciones->Controls->Add(flujoAccionesPlaylist);

		this->labelEstadoCancionesPlaylist = gcnew Label();
		this->labelEstadoCancionesPlaylist->Dock = DockStyle::Top;
		this->labelEstadoCancionesPlaylist->Height = 30;
		this->labelEstadoCancionesPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		this->labelEstadoCancionesPlaylist->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelEstadoCancionesPlaylist->TextAlign = ContentAlignment::MiddleLeft;

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(0, 10, 0, 0);

		this->dataGridViewCancionesPlaylist = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewCancionesPlaylist);
		this->dataGridViewCancionesPlaylist->Columns[L"colFavorito"]->Visible = false;
		this->dataGridViewCancionesPlaylist->Columns[L"colReproducciones"]->Visible = false;
		this->dataGridViewCancionesPlaylist->Columns[L"colTitulo"]->FillWeight = 26;
		this->dataGridViewCancionesPlaylist->Columns[L"colArtista"]->FillWeight = 18;
		this->dataGridViewCancionesPlaylist->Columns[L"colAlbum"]->FillWeight = 22;
		this->dataGridViewCancionesPlaylist->Columns[L"colGenero"]->FillWeight = 12;
		this->dataGridViewCancionesPlaylist->Columns[L"colDuracion"]->FillWeight = 10;
		this->dataGridViewCancionesPlaylist->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCancionesPlaylist_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewCancionesPlaylist);

		contenedor->Controls->Add(panelTabla);
		contenedor->Controls->Add(this->labelEstadoCancionesPlaylist);
		contenedor->Controls->Add(panelAcciones);
		contenedor->Controls->Add(panelCabecera);

		raiz->Controls->Add(contenedor);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarCancionesPlaylistEnTabla(obtenerCodigoPlaylistSeleccionada());
	}

	void MainForm::mostrarPlaylistsAgregarCanciones()
	{
		actualizarBotonActivo(this->buttonPlaylists);
		limpiarPanelContenido();

		if (this->gestor == nullptr || obtenerCodigoPlaylistSeleccionada().empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			mostrarPlaylists();
			return;
		}

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		String^ nombrePlaylist = obtenerNombrePlaylistActiva();
		Panel^ encabezado = crearEncabezadoPantalla(
			L"Agregar canciones a: " + nombrePlaylist,
			L"Busca canciones del catalogo y agregalas a esta playlist."
		);

		TableLayoutPanel^ layoutPantalla = gcnew TableLayoutPanel();
		layoutPantalla->Dock = DockStyle::Fill;
		layoutPantalla->ColumnCount = 1;
		layoutPantalla->RowCount = 2;
		layoutPantalla->BackColor = Color::Transparent;
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 74));
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelFiltro = gcnew Panel();
		panelFiltro->BackColor = Color::FromArgb(24, 32, 32);
		panelFiltro->BorderStyle = BorderStyle::FixedSingle;
		panelFiltro->Dock = DockStyle::Fill;
		panelFiltro->Margin = System::Windows::Forms::Padding(0, 0, 0, 18);
		panelFiltro->Padding = System::Windows::Forms::Padding(16, 12, 16, 12);

		TableLayoutPanel^ layoutFiltro = gcnew TableLayoutPanel();
		layoutFiltro->Dock = DockStyle::Fill;
		layoutFiltro->ColumnCount = 2;
		layoutFiltro->RowCount = 1;
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 184));
		layoutFiltro->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelBuscador = gcnew Panel();
		panelBuscador->BackColor = Color::FromArgb(24, 32, 32);
		panelBuscador->BorderStyle = BorderStyle::FixedSingle;
		panelBuscador->Dock = DockStyle::Fill;
		panelBuscador->Height = 38;
		panelBuscador->Margin = System::Windows::Forms::Padding(0, 0, 14, 0);

		TableLayoutPanel^ layoutBuscador = gcnew TableLayoutPanel();
		layoutBuscador->Dock = DockStyle::Fill;
		layoutBuscador->ColumnCount = 2;
		layoutBuscador->RowCount = 1;
		layoutBuscador->Padding = System::Windows::Forms::Padding(10, 4, 8, 4);
		layoutBuscador->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
		layoutBuscador->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 26));
		layoutBuscador->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		this->textBoxFiltroCancionesPlaylist = crearCajaTextoBase();
		this->textBoxFiltroCancionesPlaylist->BackColor = Color::FromArgb(24, 32, 32);
		this->textBoxFiltroCancionesPlaylist->BorderStyle = BorderStyle::None;
		this->textBoxFiltroCancionesPlaylist->Dock = DockStyle::Fill;
		this->textBoxFiltroCancionesPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f);
		this->textBoxFiltroCancionesPlaylist->Margin = System::Windows::Forms::Padding(0, 1, 4, 0);
		this->textBoxFiltroCancionesPlaylist->Multiline = false;
		this->textBoxFiltroCancionesPlaylist->TextChanged += gcnew System::EventHandler(this, &MainForm::textBoxFiltroCancionesPlaylist_TextChanged);

		this->buttonFiltrarCancionesPlaylist = nullptr;

		this->buttonLimpiarCancionesPlaylist = gcnew Button();
		this->buttonLimpiarCancionesPlaylist->BackColor = Color::FromArgb(24, 32, 32);
		this->buttonLimpiarCancionesPlaylist->Cursor = Cursors::Hand;
		this->buttonLimpiarCancionesPlaylist->FlatAppearance->BorderSize = 0;
		this->buttonLimpiarCancionesPlaylist->FlatAppearance->MouseDownBackColor = Color::FromArgb(32, 42, 42);
		this->buttonLimpiarCancionesPlaylist->FlatAppearance->MouseOverBackColor = Color::FromArgb(36, 48, 48);
		this->buttonLimpiarCancionesPlaylist->FlatStyle = FlatStyle::Flat;
		this->buttonLimpiarCancionesPlaylist->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.0f);
		this->buttonLimpiarCancionesPlaylist->ForeColor = Color::FromArgb(198, 206, 206);
		this->buttonLimpiarCancionesPlaylist->Dock = DockStyle::Fill;
		this->buttonLimpiarCancionesPlaylist->Margin = System::Windows::Forms::Padding(0);
		this->buttonLimpiarCancionesPlaylist->Padding = System::Windows::Forms::Padding(0);
		this->buttonLimpiarCancionesPlaylist->TabStop = false;
		this->buttonLimpiarCancionesPlaylist->Text = L"X";
		this->buttonLimpiarCancionesPlaylist->TextAlign = ContentAlignment::MiddleCenter;
		this->buttonLimpiarCancionesPlaylist->UseVisualStyleBackColor = false;
		this->buttonLimpiarCancionesPlaylist->Visible = false;
		this->buttonLimpiarCancionesPlaylist->Click += gcnew System::EventHandler(this, &MainForm::buttonLimpiarCancionesPlaylist_Click);

		this->buttonVolverPlaylists = crearBotonAccion(L"Volver a playlists", gcnew System::EventHandler(this, &MainForm::buttonVolverPlaylists_Click), false);
		this->buttonVolverPlaylists->Dock = DockStyle::Fill;
		this->buttonVolverPlaylists->Margin = System::Windows::Forms::Padding(0);

		layoutBuscador->Controls->Add(this->textBoxFiltroCancionesPlaylist, 0, 0);
		layoutBuscador->Controls->Add(this->buttonLimpiarCancionesPlaylist, 1, 0);
		panelBuscador->Controls->Add(layoutBuscador);

		layoutFiltro->Controls->Add(panelBuscador, 0, 0);
		layoutFiltro->Controls->Add(this->buttonVolverPlaylists, 1, 0);
		panelFiltro->Controls->Add(layoutFiltro);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(16);

		Panel^ panelAgregarAccion = gcnew Panel();
		panelAgregarAccion->Dock = DockStyle::Bottom;
		panelAgregarAccion->Height = 52;

		this->buttonAgregarCancionPlaylist = crearBotonAccion(L"Agregar a playlist", gcnew System::EventHandler(this, &MainForm::buttonAgregarCancionPlaylist_Click), true);
		this->buttonAgregarCancionPlaylist->Location = System::Drawing::Point(0, 8);
		this->buttonAgregarCancionPlaylist->Size = System::Drawing::Size(180, 36);
		panelAgregarAccion->Controls->Add(this->buttonAgregarCancionPlaylist);

		this->labelEstadoAgregarCancionesPlaylist = gcnew Label();
		this->labelEstadoAgregarCancionesPlaylist->AutoSize = false;
		this->labelEstadoAgregarCancionesPlaylist->Location = System::Drawing::Point(196, 10);
		this->labelEstadoAgregarCancionesPlaylist->Size = System::Drawing::Size(560, 28);
		this->labelEstadoAgregarCancionesPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->labelEstadoAgregarCancionesPlaylist->ForeColor = Color::FromArgb(180, 188, 188);
		this->labelEstadoAgregarCancionesPlaylist->Text = L"Escribe al menos 3 caracteres para buscar.";
		panelAgregarAccion->Controls->Add(this->labelEstadoAgregarCancionesPlaylist);

		this->dataGridViewCancionesDisponiblesPlaylist = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewCancionesDisponiblesPlaylist);
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colTitulo"]->FillWeight = 24;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colArtista"]->FillWeight = 17;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colAlbum"]->FillWeight = 19;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colGenero"]->FillWeight = 12;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colDuracion"]->FillWeight = 10;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colReproducciones"]->FillWeight = 10;
		this->dataGridViewCancionesDisponiblesPlaylist->Columns[L"colFavorito"]->FillWeight = 8;
		this->dataGridViewCancionesDisponiblesPlaylist->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCancionesDisponiblesPlaylist_CellDoubleClick);

		panelTabla->Controls->Add(this->dataGridViewCancionesDisponiblesPlaylist);
		panelTabla->Controls->Add(panelAgregarAccion);

		layoutPantalla->Controls->Add(panelFiltro, 0, 0);
		layoutPantalla->Controls->Add(panelTabla, 0, 1);

		raiz->Controls->Add(layoutPantalla);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarCancionesDisponiblesPlaylistEnTabla(std::string());
	}

	void MainForm::mostrarFavoritos()
	{
		actualizarBotonActivo(this->buttonFavoritos);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Favoritos",
			L"Lista actual de canciones marcadas como favoritas desde el catalogo."
		);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 56;

		this->buttonReproducirFavorito = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirFavorito_Click), true);
		this->buttonReproducirFavorito->Location = System::Drawing::Point(0, 10);
		this->buttonReproducirFavorito->Size = System::Drawing::Size(162, 36);
		this->buttonAgregarColaFavorito = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaFavorito_Click), false);
		this->buttonAgregarColaFavorito->Location = System::Drawing::Point(178, 10);
		this->buttonAgregarColaFavorito->Size = System::Drawing::Size(160, 36);
		panelAcciones->Controls->Add(this->buttonReproducirFavorito);
		panelAcciones->Controls->Add(this->buttonAgregarColaFavorito);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewFavoritos = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewFavoritos);
		this->dataGridViewFavoritos->Columns[L"colFavorito"]->Visible = false;
		this->dataGridViewFavoritos->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewFavoritos);

		raiz->Controls->Add(panelTabla);
		raiz->Controls->Add(panelAcciones);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarFavoritosEnTabla();
	}

	void MainForm::mostrarRanking()
	{
		actualizarBotonActivo(this->buttonRanking);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Ranking",
			L"Tus canciones mas reproducidas dentro de UPlay."
		);

		TableLayoutPanel^ layoutPrincipal = gcnew TableLayoutPanel();
		layoutPrincipal->Dock = DockStyle::Fill;
		layoutPrincipal->ColumnCount = 1;
		layoutPrincipal->RowCount = 5;
		layoutPrincipal->BackColor = Color::Transparent;
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 52));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 166));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 30));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 56));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelMetricas = gcnew Panel();
		panelMetricas->Dock = DockStyle::Fill;
		panelMetricas->BackColor = Color::FromArgb(24, 32, 32);
		panelMetricas->BorderStyle = BorderStyle::FixedSingle;
		panelMetricas->Margin = System::Windows::Forms::Padding(0, 0, 0, 14);
		panelMetricas->Padding = System::Windows::Forms::Padding(18, 10, 18, 10);

		this->labelMetricasRanking = gcnew Label();
		this->labelMetricasRanking->Dock = DockStyle::Fill;
		this->labelMetricasRanking->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10.25f);
		this->labelMetricasRanking->ForeColor = Color::FromArgb(0, 245, 200);
		this->labelMetricasRanking->Text = L"0 canciones | 0 reproducciones | Lider: Sin datos";
		this->labelMetricasRanking->TextAlign = ContentAlignment::MiddleLeft;
		panelMetricas->Controls->Add(this->labelMetricasRanking);

		Panel^ panelPodio = gcnew Panel();
		panelPodio->Dock = DockStyle::Fill;
		panelPodio->BackColor = Color::Transparent;
		panelPodio->Margin = System::Windows::Forms::Padding(0, 0, 0, 8);

		this->layoutPodioRanking = gcnew TableLayoutPanel();
		this->layoutPodioRanking->Dock = DockStyle::Fill;
		this->layoutPodioRanking->ColumnCount = 3;
		this->layoutPodioRanking->RowCount = 1;
		this->layoutPodioRanking->BackColor = Color::Transparent;
		this->layoutPodioRanking->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 33.33f));
		this->layoutPodioRanking->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 33.33f));
		this->layoutPodioRanking->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 33.34f));
		this->layoutPodioRanking->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		panelPodio->Controls->Add(this->layoutPodioRanking);

		Panel^ panelEstado = gcnew Panel();
		panelEstado->Dock = DockStyle::Fill;
		panelEstado->BackColor = Color::Transparent;

		this->labelEstadoRanking = gcnew Label();
		this->labelEstadoRanking->Dock = DockStyle::Fill;
		this->labelEstadoRanking->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->labelEstadoRanking->ForeColor = Color::FromArgb(185, 193, 193);
		this->labelEstadoRanking->TextAlign = ContentAlignment::MiddleLeft;
		panelEstado->Controls->Add(this->labelEstadoRanking);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Fill;

		this->buttonReproducirRanking = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirRanking_Click), true);
		this->buttonReproducirRanking->Location = System::Drawing::Point(0, 10);
		this->buttonReproducirRanking->Size = System::Drawing::Size(162, 36);

		this->buttonAgregarColaRanking = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaRanking_Click), false);
		this->buttonAgregarColaRanking->Location = System::Drawing::Point(178, 10);
		this->buttonAgregarColaRanking->Size = System::Drawing::Size(166, 36);

		panelAcciones->Controls->Add(this->buttonReproducirRanking);
		panelAcciones->Controls->Add(this->buttonAgregarColaRanking);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewRanking = gcnew DataGridView();
		configurarTablaRanking(this->dataGridViewRanking);
		this->dataGridViewRanking->Columns[L"colFavorito"]->Visible = false;
		this->dataGridViewRanking->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewRanking);

		layoutPrincipal->Controls->Add(panelMetricas, 0, 0);
		layoutPrincipal->Controls->Add(panelPodio, 0, 1);
		layoutPrincipal->Controls->Add(panelEstado, 0, 2);
		layoutPrincipal->Controls->Add(panelAcciones, 0, 3);
		layoutPrincipal->Controls->Add(panelTabla, 0, 4);

		raiz->Controls->Add(layoutPrincipal);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarVistaRanking();
	}

	void MainForm::mostrarRecomendaciones()
	{
		actualizarBotonActivo(this->buttonRecomendaciones);
		limpiarPanelContenido();

		Panel^ raiz = gcnew Panel();
		raiz->Dock = DockStyle::Fill;

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Recomendaciones",
			L"Descubre canciones segun tu historial, favoritos y playlists."
		);

		TableLayoutPanel^ layoutPrincipal = gcnew TableLayoutPanel();
		layoutPrincipal->Dock = DockStyle::Fill;
		layoutPrincipal->ColumnCount = 1;
		layoutPrincipal->RowCount = 4;
		layoutPrincipal->BackColor = Color::Transparent;
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 76));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 42));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 64));

		Panel^ panelFiltros = gcnew Panel();
		panelFiltros->BackColor = Color::FromArgb(24, 32, 32);
		panelFiltros->BorderStyle = BorderStyle::FixedSingle;
		panelFiltros->Dock = DockStyle::Fill;
		panelFiltros->Margin = System::Windows::Forms::Padding(0, 0, 0, 14);
		panelFiltros->Padding = System::Windows::Forms::Padding(0);

		Panel^ panelTabs = gcnew Panel();
		panelTabs->BackColor = Color::Transparent;
		panelTabs->Location = System::Drawing::Point(14, 10);
		panelTabs->Size = System::Drawing::Size(372, 44);
		panelTabs->Anchor = static_cast<AnchorStyles>(AnchorStyles::Left | AnchorStyles::Top);

		this->buttonRecomendadasParaMi = crearBotonAccion(L"Para ti", gcnew System::EventHandler(this, &MainForm::buttonRecomendadasParaMi_Click), true);
		this->buttonRecomendadasParaMi->AutoSize = false;
		this->buttonRecomendadasParaMi->Location = System::Drawing::Point(0, 1);
		this->buttonRecomendadasParaMi->Size = System::Drawing::Size(150, 42);
		this->buttonRecomendadasParaMi->Margin = System::Windows::Forms::Padding(0);
		this->buttonRecomendadasParaMi->Padding = System::Windows::Forms::Padding(0);
		this->buttonRecomendadasParaMi->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f);
		this->buttonRecomendadasParaMi->TextAlign = ContentAlignment::MiddleCenter;

		this->buttonDescubrimientoRecomendacion = crearBotonAccion(L"Descubrimiento", gcnew System::EventHandler(this, &MainForm::buttonDescubrimientoRecomendacion_Click), false);
		this->buttonDescubrimientoRecomendacion->AutoSize = false;
		this->buttonDescubrimientoRecomendacion->Location = System::Drawing::Point(160, 1);
		this->buttonDescubrimientoRecomendacion->Size = System::Drawing::Size(178, 42);
		this->buttonDescubrimientoRecomendacion->Margin = System::Windows::Forms::Padding(0);
		this->buttonDescubrimientoRecomendacion->Padding = System::Windows::Forms::Padding(0);
		this->buttonDescubrimientoRecomendacion->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f);
		this->buttonDescubrimientoRecomendacion->TextAlign = ContentAlignment::MiddleCenter;

		this->buttonActualizarRecomendaciones = nullptr;

		panelTabs->Controls->Add(this->buttonRecomendadasParaMi);
		panelTabs->Controls->Add(this->buttonDescubrimientoRecomendacion);
		panelFiltros->Controls->Add(panelTabs);

		Panel^ panelEstado = gcnew Panel();
		panelEstado->Dock = DockStyle::Fill;
		panelEstado->BackColor = Color::Transparent;

		this->labelEstadoRecomendaciones = gcnew Label();
		this->labelEstadoRecomendaciones->Dock = DockStyle::Fill;
		this->labelEstadoRecomendaciones->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->labelEstadoRecomendaciones->ForeColor = Color::FromArgb(180, 188, 188);
		this->labelEstadoRecomendaciones->TextAlign = ContentAlignment::MiddleLeft;
		this->labelEstadoRecomendaciones->Text = L"Aun no hay suficientes datos. Reproduce canciones o agrega favoritos para mejorar tus recomendaciones.";
		panelEstado->Controls->Add(this->labelEstadoRecomendaciones);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18, 18, 18, 12);
		panelTabla->Margin = System::Windows::Forms::Padding(0, 0, 0, 8);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Fill;
		panelAcciones->Padding = System::Windows::Forms::Padding(0);

		this->buttonReproducirRecomendacion = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirRecomendacion_Click), true);
		this->buttonReproducirRecomendacion->Location = System::Drawing::Point(0, 12);
		this->buttonReproducirRecomendacion->Size = System::Drawing::Size(176, 38);
		this->buttonReproducirRecomendacion->Margin = System::Windows::Forms::Padding(0);

		this->buttonAgregarColaRecomendacion = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaRecomendacion_Click), false);
		this->buttonAgregarColaRecomendacion->Location = System::Drawing::Point(192, 12);
		this->buttonAgregarColaRecomendacion->Size = System::Drawing::Size(194, 38);
		this->buttonAgregarColaRecomendacion->Margin = System::Windows::Forms::Padding(0);

		this->buttonFavoritoRecomendacion = nullptr;

		panelAcciones->Controls->Add(this->buttonReproducirRecomendacion);
		panelAcciones->Controls->Add(this->buttonAgregarColaRecomendacion);

		this->dataGridViewRecomendaciones = gcnew DataGridView();
		configurarTablaRecomendaciones(this->dataGridViewRecomendaciones);
		this->dataGridViewRecomendaciones->Columns[L"colTitulo"]->FillWeight = 18;
		this->dataGridViewRecomendaciones->Columns[L"colArtista"]->FillWeight = 16;
		this->dataGridViewRecomendaciones->Columns[L"colAlbum"]->FillWeight = 15;
		this->dataGridViewRecomendaciones->Columns[L"colGenero"]->FillWeight = 10;
		this->dataGridViewRecomendaciones->Columns[L"colDuracion"]->FillWeight = 8;
 		this->dataGridViewRecomendaciones->Columns[L"colReproducciones"]->FillWeight = 12;
		this->dataGridViewRecomendaciones->Columns[L"colFavorito"]->FillWeight = 7;
		this->dataGridViewRecomendaciones->Columns[L"colMotivo"]->FillWeight = 22;
		this->dataGridViewRecomendaciones->Columns[L"colDuracion"]->MinimumWidth = 88;
		this->dataGridViewRecomendaciones->Columns[L"colReproducciones"]->MinimumWidth = 124;
		this->dataGridViewRecomendaciones->Columns[L"colFavorito"]->MinimumWidth = 56;
		this->dataGridViewRecomendaciones->Columns[L"colMotivo"]->MinimumWidth = 160;
		this->dataGridViewRecomendaciones->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);

		panelTabla->Controls->Add(this->dataGridViewRecomendaciones);

		layoutPrincipal->Controls->Add(panelFiltros, 0, 0);
		layoutPrincipal->Controls->Add(panelEstado, 0, 1);
		layoutPrincipal->Controls->Add(panelTabla, 0, 2);
		layoutPrincipal->Controls->Add(panelAcciones, 0, 3);

		raiz->Controls->Add(layoutPrincipal);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		this->modoRecomendacionesActual = 0;
		recargarRecomendacionesActuales();
	}

	void MainForm::mostrarConfiguracion()
	{
		actualizarBotonActivo(this->buttonConfiguracion);
		mostrarPantallaSimple(
			L"Configuracion",
			L"Panel inicial para futuras preferencias visuales y de experiencia de uso.",
			L"Placeholder de configuracion.\n\nMas adelante podras ajustar opciones generales de la aplicacion."
		);
	}

	System::Void MainForm::buttonInicio_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarInicio();
	}

	System::Void MainForm::buttonBuscar_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarBuscar();
	}

	System::Void MainForm::buttonCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarCatalogo();
	}

	System::Void MainForm::buttonBiblioteca_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarBiblioteca();
	}

	System::Void MainForm::buttonPlaylists_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarPlaylists();
	}

	System::Void MainForm::buttonFavoritos_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarFavoritos();
	}

	System::Void MainForm::buttonRanking_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarRanking();
	}

	System::Void MainForm::buttonRecomendaciones_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarRecomendaciones();
	}

	System::Void MainForm::buttonConfiguracion_Click(System::Object^ sender, System::EventArgs^ e)
	{
		mostrarConfiguracion();
	}

	System::Void MainForm::buttonPlayPause_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		if (this->reproduciendo)
		{
			pausarReproduccion();
		}
		else
		{
			reanudarReproduccion();
		}
	}

	System::Void MainForm::buttonAnterior_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirAnteriorDisponible(true);
	}

	System::Void MainForm::buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirSiguienteDesdeCola();
	}

	System::Void MainForm::buttonFavoritoReproductor_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		const Cancion cancionActual = this->gestor->obtenerCancionActual();
		if (cancionActual.getCodigo().empty())
		{
			return;
		}

		if (this->gestor->alternarFavoritoPorCodigo(cancionActual.getCodigo()))
		{
			sincronizarFavoritoVisualPorCodigo(cancionActual.getCodigo());
		}
	}

	System::Void MainForm::trackBarVolumenReproductor_Scroll(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->trackBarVolumenReproductor == nullptr)
		{
			return;
		}

		this->volumenActual = Math::Max(0, Math::Min(100, this->trackBarVolumenReproductor->Value));
		if (this->reproduccionRealActiva)
		{
			aplicarVolumenAudioReal();
		}
	}

	System::Void MainForm::buttonBuscarCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
	}

	System::Void MainForm::buttonLimpiarCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->textBoxBusquedaCatalogo != nullptr)
		{
			this->textBoxBusquedaCatalogo->Text = String::Empty;
		}

		cargarCatalogoEnTabla(std::string());
	}

	System::Void MainForm::buttonOrdenTituloCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoOrdenCatalogoActual = 1;
		actualizarOrdenCatalogoVisual();
		cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
	}

	System::Void MainForm::buttonOrdenArtistaCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoOrdenCatalogoActual = 2;
		actualizarOrdenCatalogoVisual();
		cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
	}

	System::Void MainForm::buttonOrdenReproduccionesCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoOrdenCatalogoActual = 3;
		actualizarOrdenCatalogoVisual();
		cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
	}

	System::Void MainForm::buttonRestaurarCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoOrdenCatalogoActual = 0;
		actualizarOrdenCatalogoVisual();
		cargarCatalogoEnTabla(obtenerTextoSeguro(this->textBoxBusquedaCatalogo));
	}

	System::Void MainForm::buttonReproducirCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewCatalogo);
	}

	System::Void MainForm::buttonAgregarColaCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewCatalogo);
	}

	System::Void MainForm::buttonFavoritoCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		alternarFavoritoSeleccionado(this->dataGridViewCatalogo);
	}

	System::Void MainForm::buttonBuscarGeneral_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Stop();
		}

		const std::string filtro = obtenerTextoSeguro(this->textBoxBusquedaGeneral);
		if (filtro.empty())
		{
			cargarBusquedaEnTabla(std::string());
			return;
		}

		if (filtro.length() < 3)
		{
			if (this->dataGridViewBuscar != nullptr)
			{
				this->dataGridViewBuscar->Rows->Clear();
			}
			actualizarEstadoBusqueda(L"Escribe al menos 3 caracteres para buscar.");
			return;
		}

		cargarBusquedaEnTabla(filtro);
	}

	System::Void MainForm::buttonLimpiarGeneral_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Stop();
		}

		if (this->textBoxBusquedaGeneral != nullptr)
		{
			this->textBoxBusquedaGeneral->Text = String::Empty;
			this->textBoxBusquedaGeneral->Focus();
		}

		cargarBusquedaEnTabla(std::string());
	}

	System::Void MainForm::buttonReproducirBusqueda_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewBuscar);
	}

	System::Void MainForm::buttonAgregarColaBusqueda_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewBuscar);
	}

	System::Void MainForm::textBoxBusquedaGeneral_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->buttonLimpiarGeneral == nullptr || this->textBoxBusquedaGeneral == nullptr)
		{
			return;
		}

		this->buttonLimpiarGeneral->Visible = !String::IsNullOrWhiteSpace(this->textBoxBusquedaGeneral->Text);

		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Stop();
		}

		const std::string filtro = obtenerTextoSeguro(this->textBoxBusquedaGeneral);
		if (filtro.empty())
		{
			cargarBusquedaEnTabla(std::string());
			return;
		}

		if (filtro.length() < 3)
		{
			if (this->dataGridViewBuscar != nullptr)
			{
				this->dataGridViewBuscar->Rows->Clear();
			}
			actualizarEstadoBusqueda(L"Escribe al menos 3 caracteres para buscar.");
			return;
		}

		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Start();
		}
		else
		{
			cargarBusquedaEnTabla(filtro);
		}
	}

	System::Void MainForm::timerBusquedaAutomatica_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaAutomatica != nullptr)
		{
			this->timerBusquedaAutomatica->Stop();
		}

		const std::string filtro = obtenerTextoSeguro(this->textBoxBusquedaGeneral);
		if (filtro.empty())
		{
			cargarBusquedaEnTabla(std::string());
			return;
		}

		if (filtro.length() < 3)
		{
			if (this->dataGridViewBuscar != nullptr)
			{
				this->dataGridViewBuscar->Rows->Clear();
			}
			actualizarEstadoBusqueda(L"Escribe al menos 3 caracteres para buscar.");
			return;
		}

		cargarBusquedaEnTabla(filtro);
	}

	System::Void MainForm::buttonCrearPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string nombre = obtenerTextoSeguro(this->textBoxNombrePlaylist);
		const std::string descripcion = std::string();

		if (nombre.empty())
		{
			MessageBox::Show(L"Ingresa un nombre para la playlist.", L"UPlay");
			return;
		}

		if (!this->gestor->crearPlaylist(nombre, descripcion))
		{
			MessageBox::Show(L"Ya existe una playlist con ese nombre o no se pudo crear.", L"UPlay");
			return;
		}

		if (this->textBoxNombrePlaylist != nullptr)
		{
			this->textBoxNombrePlaylist->Text = String::Empty;
		}

		::Playlist* playlistCreada = this->gestor->buscarPlaylistPorNombre(nombre);
		if (playlistCreada != nullptr)
		{
			this->codigoPlaylistActiva = convertirAStringClr(playlistCreada->getCodigo());
		}

		if (this->dataGridViewPlaylists != nullptr)
		{
			cargarPlaylistsEnTabla();
		}
		if (this->flowLayoutPanelPlaylists != nullptr)
		{
			cargarCardsPlaylists();
		}

		mostrarToast(L"Playlist creada correctamente.");
	}

	System::Void MainForm::buttonFiltrarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Stop();
		}

		ejecutarBusquedaCancionesPlaylist(obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist));
	}

	System::Void MainForm::buttonLimpiarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Stop();
		}

		if (this->textBoxFiltroCancionesPlaylist != nullptr)
		{
			this->textBoxFiltroCancionesPlaylist->Text = String::Empty;
			this->textBoxFiltroCancionesPlaylist->Focus();
		}

		cargarCancionesDisponiblesPlaylistEnTabla(std::string());
	}

	System::Void MainForm::textBoxFiltroCancionesPlaylist_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->buttonLimpiarCancionesPlaylist == nullptr || this->textBoxFiltroCancionesPlaylist == nullptr)
		{
			return;
		}

		this->buttonLimpiarCancionesPlaylist->Visible = !String::IsNullOrWhiteSpace(this->textBoxFiltroCancionesPlaylist->Text);

		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Stop();
		}

		const std::string filtro = obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist);
		if (filtro.empty())
		{
			cargarCancionesDisponiblesPlaylistEnTabla(std::string());
			return;
		}

		if (filtro.length() < 3)
		{
			if (this->dataGridViewCancionesDisponiblesPlaylist != nullptr)
			{
				this->dataGridViewCancionesDisponiblesPlaylist->Rows->Clear();
			}

			actualizarEstadoAgregarCancionesPlaylist(L"Escribe al menos 3 caracteres para buscar.", false);
			return;
		}

		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Start();
		}
		else
		{
			cargarCancionesDisponiblesPlaylistEnTabla(filtro);
		}
	}

	System::Void MainForm::timerBusquedaPlaylistAutomatica_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->timerBusquedaPlaylistAutomatica != nullptr)
		{
			this->timerBusquedaPlaylistAutomatica->Stop();
		}

		ejecutarBusquedaCancionesPlaylist(obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist));
	}

	System::Void MainForm::buttonAbrirAgregarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (obtenerCodigoPlaylistSeleccionada().empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			return;
		}

		mostrarPlaylistsAgregarCanciones();
	}

	System::Void MainForm::comboBoxOrdenPlaylist_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->comboBoxOrdenPlaylist == nullptr)
		{
			return;
		}

		this->modoOrdenPlaylistActual = this->comboBoxOrdenPlaylist->SelectedIndex;
		cargarCancionesPlaylistEnTabla(obtenerCodigoPlaylistSeleccionada());
	}

	System::Void MainForm::buttonVolverPlaylists_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->dataGridViewCancionesDisponiblesPlaylist != nullptr && !obtenerCodigoPlaylistSeleccionada().empty())
		{
			mostrarDetallePlaylist();
			return;
		}

		mostrarPlaylists();
	}

	System::Void MainForm::buttonAgregarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionAPlaylistSeleccionada();
	}

	System::Void MainForm::buttonReproducirCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirPlaylistSeleccionada();
	}

	System::Void MainForm::buttonQuitarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		quitarCancionDePlaylistSeleccionada();
	}

	System::Void MainForm::buttonEliminarPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string codigoPlaylist = obtenerCodigoPlaylistSeleccionada();
		if (codigoPlaylist.empty())
		{
			MessageBox::Show(L"Selecciona una playlist primero.", L"UPlay");
			return;
		}

		String^ nombrePlaylist = obtenerNombrePlaylistActiva();
		Windows::Forms::DialogResult confirmacion = MessageBox::Show(
			L"Deseas eliminar la playlist \"" + nombrePlaylist + L"\"?",
			L"UPlay",
			MessageBoxButtons::YesNo,
			MessageBoxIcon::Question);

		if (confirmacion != Windows::Forms::DialogResult::Yes)
		{
			return;
		}

		if (!this->gestor->eliminarPlaylist(codigoPlaylist))
		{
			MessageBox::Show(L"No se pudo eliminar la playlist seleccionada.", L"UPlay");
			return;
		}

		this->codigoPlaylistActiva = String::Empty;
		mostrarPlaylists();
		mostrarToast(L"Playlist eliminada.");
	}

	System::Void MainForm::panelCrearPlaylistFormulario_Resize(System::Object^ sender, System::EventArgs^ e)
	{
		actualizarLayoutCrearPlaylist();
	}

	System::Void MainForm::buttonAgregarColaPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewCancionesPlaylist);
	}

	System::Void MainForm::buttonActualizarRanking_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		this->gestor->reconstruirRanking();
		cargarVistaRanking();
	}

	System::Void MainForm::buttonReproducirRanking_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewRanking);
	}

	System::Void MainForm::buttonAgregarColaRanking_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewRanking);
	}

	System::Void MainForm::buttonBuscarSimilares_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoRecomendacionesActual = 4;
		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonRecomendadasParaMi_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoRecomendacionesActual = 0;
		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonBasadasHistorial_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoRecomendacionesActual = 1;
		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonBasadasFavoritos_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoRecomendacionesActual = 2;
		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonDescubrimientoRecomendacion_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->modoRecomendacionesActual = 3;
		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonActualizarRecomendaciones_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->modoRecomendacionesActual == 3)
		{
			this->cacheRecomendacionesDescubrimientoValida = false;
			if (this->recomendacionesDescubrimientoCache != nullptr)
			{
				this->recomendacionesDescubrimientoCache->Clear();
			}
		}
		else
		{
			this->cacheRecomendacionesParaTiValida = false;
			if (this->recomendacionesParaTiCache != nullptr)
			{
				this->recomendacionesParaTiCache->Clear();
			}
		}

		recargarRecomendacionesActuales();
	}

	System::Void MainForm::buttonReproducirRecomendacion_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirListaRecomendacionesActual();
	}

	System::Void MainForm::buttonAgregarColaRecomendacion_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewRecomendaciones);
	}

	System::Void MainForm::buttonFavoritoRecomendacion_Click(System::Object^ sender, System::EventArgs^ e)
	{
		alternarFavoritoSeleccionado(this->dataGridViewRecomendaciones);
	}

	System::Void MainForm::buttonReproducirFavorito_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewFavoritos);
	}

	System::Void MainForm::buttonAgregarColaFavorito_Click(System::Object^ sender, System::EventArgs^ e)
	{
		agregarCancionSeleccionadaACola(this->dataGridViewFavoritos);
	}

	System::Void MainForm::buttonReproducirSiguienteBiblioteca_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirSiguienteDesdeCola();
	}

	System::Void MainForm::buttonLimpiarColaBiblioteca_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		this->gestor->limpiarColaReproduccion();
		actualizarPantallasCanciones();
	}

	System::Void MainForm::buttonLimpiarHistorialBiblioteca_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		this->gestor->limpiarHistorial();
		actualizarPantallasCanciones();
	}

	System::Void MainForm::timerReproduccion_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		if (!this->reproduciendo)
		{
			return;
		}

		if (this->reproduccionRealActiva)
		{
			actualizarProgresoAudioReal();
			actualizarTiempoReproductor();

			String^ estadoAudio = consultarEstadoAudioReal();
			const bool finalizado = (!String::IsNullOrWhiteSpace(estadoAudio) && estadoAudio == L"stopped")
				|| (this->duracionActual > 0 && this->progresoActual >= Math::Max(0, this->duracionActual - 1));
			if (finalizado && !this->procesandoFinCancionReal)
			{
				this->procesandoFinCancionReal = true;
				this->reproduciendo = false;
				this->timerReproduccion->Stop();

				if (reproducirSiguienteDisponible(false))
				{
					return;
				}

				detenerReproduccion();
			}
			return;
		}

		if (this->duracionActual <= 0)
		{
			return;
		}

		++this->progresoActual;

		if (this->progresoActual > this->duracionActual)
		{
			this->progresoActual = this->duracionActual;
		}

		this->progressBarReproduccion->Value = this->progresoActual;
		actualizarTiempoReproductor();

		if (this->progresoActual >= this->duracionActual)
		{
			this->timerReproduccion->Stop();
			this->reproduciendo = false;

			if (reproducirSiguienteDisponible(false))
			{
				return;
			}

			detenerReproduccion();
		}
	}

	System::Void MainForm::buttonCerrarToast_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ocultarToast();
	}

	System::Void MainForm::timerToast_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		ocultarToast();
	}

	System::Void MainForm::MainForm_Resize(System::Object^ sender, System::EventArgs^ e)
	{
		actualizarPosicionToast();
	}

	System::Void MainForm::MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
	{
		ocultarToast();
		detenerAudioReal();

		if (this->gestor != nullptr)
		{
			System::Diagnostics::Debug::WriteLine(L"[Playlists] Guardando playlists por cierre de ventana");
			this->gestor->guardarDatosEnArchivos();
		}
	}

	System::Void MainForm::dataGridViewPlaylists_SelectionChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->actualizandoPlaylistUI || this->dataGridViewPlaylists == nullptr || this->dataGridViewPlaylists->SelectedRows->Count == 0)
		{
			return;
		}

		Object^ valor = this->dataGridViewPlaylists->SelectedRows[0]->Cells[L"colCodigoPlaylist"]->Value;
		if (valor == nullptr)
		{
			return;
		}

		this->codigoPlaylistActiva = valor->ToString();
		cargarCancionesPlaylistEnTabla(convertirAStdString(this->codigoPlaylistActiva));
	}

	System::Void MainForm::dataGridViewCanciones_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		DataGridView^ tabla = dynamic_cast<DataGridView^>(sender);
		alternarFavoritoDesdeCelda(tabla, e == nullptr ? -1 : e->RowIndex, e == nullptr ? -1 : e->ColumnIndex);
	}

	System::Void MainForm::dataGridViewCanciones_CellFormatting(System::Object^ sender, System::Windows::Forms::DataGridViewCellFormattingEventArgs^ e)
	{
		DataGridView^ tabla = dynamic_cast<DataGridView^>(sender);
		if (tabla == nullptr || e == nullptr || e->RowIndex < 0 || e->ColumnIndex < 0 || e->ColumnIndex >= tabla->Columns->Count)
		{
			return;
		}

		if (!String::Equals(tabla->Columns[e->ColumnIndex]->Name, L"colFavorito", StringComparison::Ordinal))
		{
			return;
		}

		String^ valor = e->Value == nullptr ? String::Empty : System::Convert::ToString(e->Value);
		const bool esFavorita = String::Equals(valor, obtenerTextoFavorito(true), StringComparison::Ordinal);
		e->CellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
		e->CellStyle->Font = gcnew Drawing::Font(L"Segoe UI Symbol", 11.5f, FontStyle::Regular);
		e->CellStyle->ForeColor = esFavorita
			? Color::FromArgb(0, 245, 200)
			: Color::FromArgb(198, 205, 205);
		e->CellStyle->SelectionForeColor = Color::White;
		e->CellStyle->Padding = Windows::Forms::Padding(0);
	}

	System::Void MainForm::dataGridViewCanciones_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		if (e == nullptr || e->RowIndex < 0)
		{
			return;
		}

		DataGridView^ tabla = dynamic_cast<DataGridView^>(sender);
		if (tabla == nullptr)
		{
			return;
		}

		reproducirCancionSeleccionada(tabla);
	}

	System::Void MainForm::dataGridViewCancionesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		if (e == nullptr || e->RowIndex < 0)
		{
			return;
		}

		reproducirCancionPlaylistSeleccionada();
	}

	System::Void MainForm::dataGridViewCancionesDisponiblesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		if (e == nullptr || e->RowIndex < 0)
		{
			return;
		}

		agregarCancionAPlaylistSeleccionada();
	}

	System::Void MainForm::buttonSidebar_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		Button^ boton = dynamic_cast<Button^>(sender);
		if (boton == nullptr || boton == this->botonSidebarActivo)
		{
			return;
		}

		aplicarEstiloSidebar(boton, false, true);
	}

	System::Void MainForm::buttonSidebar_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		Button^ boton = dynamic_cast<Button^>(sender);
		if (boton == nullptr)
		{
			return;
		}

		aplicarEstiloSidebar(boton, boton == this->botonSidebarActivo, false);
	}
}

