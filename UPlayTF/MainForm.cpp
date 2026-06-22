#include "MainForm.h"

#include <msclr/marshal_cppstd.h>

namespace UPlayTF {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Windows::Forms;

	namespace
	{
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
		this->labelUsuario->Text = convertirAStringClr(this->gestor->obtenerUsuarioActivo().getNombreVisible());
	}

	void MainForm::configurarEstiloBase()
	{
		this->DoubleBuffered = true;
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

	void MainForm::configurarMarcaSidebar()
	{
		if (this->pictureBoxMarca == nullptr || this->labelMarca == nullptr)
		{
			return;
		}

		Image^ logo = cargarImagenAssetVisual(L"logo_uplay.png");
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

	void MainForm::actualizarBotonActivo(Button^ botonActivo)
	{
		for each (Button ^ boton in this->botonesSidebar)
		{
			const bool esActivo = boton == botonActivo;
			boton->BackColor = esActivo ? Color::FromArgb(24, 32, 32) : Color::FromArgb(6, 10, 10);
			boton->ForeColor = esActivo ? Color::FromArgb(0, 245, 200) : Color::FromArgb(220, 227, 227);
		}
	}

	void MainForm::actualizarEstadoReproductor()
	{
		if (this->gestor != nullptr && this->gestor->existeCancionActual())
		{
			const Cancion cancion = this->gestor->obtenerCancionActual();
			this->labelEstadoReproductor->Text = convertirAStringClr(cancion.getTitulo() + " - " + cancion.getArtista());
			this->buttonPlayPause->Text = this->reproduciendo ? L"Pausa" : L"Play";
		}
		else
		{
			this->labelEstadoReproductor->Text = L"No hay cancion reproduciendose";
			this->buttonPlayPause->Text = L"Play";
			this->progressBarReproduccion->Minimum = 0;
			this->progressBarReproduccion->Maximum = 100;
			this->progressBarReproduccion->Value = 0;
		}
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
			cargarRankingEnTabla();
		}

		if (this->dataGridViewRecomendaciones != nullptr)
		{
			cargarCancionesBaseRecomendaciones();
			recargarRecomendacionesActuales();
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

		if (this->dataGridViewCancionesDisponiblesPlaylist != nullptr)
		{
			cargarCancionesDisponiblesPlaylistEnTabla(obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist));
		}

		actualizarEstadoReproductor();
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
		this->textBoxNombrePlaylist = nullptr;
		this->textBoxDescripcionPlaylist = nullptr;
		this->buttonCrearPlaylist = nullptr;
		this->dataGridViewPlaylists = nullptr;
		this->labelPlaylistSeleccionada = nullptr;
		this->buttonReproducirCancionPlaylist = nullptr;
		this->buttonQuitarCancionPlaylist = nullptr;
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
		this->duracionActual = cancionActual.getDuracionSegundos();
		if (this->duracionActual <= 0)
		{
			this->duracionActual = 1;
		}

		this->progresoActual = 0;
		this->progressBarReproduccion->Minimum = 0;
		this->progressBarReproduccion->Maximum = this->duracionActual;
		this->progressBarReproduccion->Value = 0;
		this->reproduciendo = true;
		this->buttonPlayPause->Text = L"Pausa";
		this->timerReproduccion->Start();
		actualizarEstadoReproductor();
	}

	void MainForm::pausarReproduccion()
	{
		this->reproduciendo = false;
		this->timerReproduccion->Stop();
		this->buttonPlayPause->Text = L"Play";
	}

	void MainForm::reanudarReproduccion()
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		if (this->progresoActual >= this->duracionActual && this->duracionActual > 0)
		{
			this->progresoActual = 0;
			this->progressBarReproduccion->Value = 0;
		}

		this->reproduciendo = true;
		this->timerReproduccion->Start();
		this->buttonPlayPause->Text = L"Pausa";
	}

	void MainForm::detenerReproduccion()
	{
		this->reproduciendo = false;
		this->timerReproduccion->Stop();
		this->buttonPlayPause->Text = L"Play";
		if (this->duracionActual > 0)
		{
			this->progresoActual = this->duracionActual;
			this->progressBarReproduccion->Value = this->duracionActual;
		}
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

	void MainForm::configurarTablaCanciones(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->AllowUserToAddRows = false;
		tabla->AllowUserToDeleteRows = false;
		tabla->AllowUserToResizeRows = false;
		tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tabla->BackgroundColor = Color::FromArgb(24, 32, 32);
		tabla->BorderStyle = BorderStyle::None;
		tabla->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tabla->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->ColumnHeadersHeight = 42;
		tabla->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tabla->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 32);
		tabla->DefaultCellStyle->ForeColor = Color::FromArgb(220, 227, 227);
		tabla->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 120, 102);
		tabla->DefaultCellStyle->SelectionForeColor = Color::White;
		tabla->Dock = DockStyle::Fill;
		tabla->EnableHeadersVisualStyles = false;
		tabla->GridColor = Color::FromArgb(44, 60, 60);
		tabla->MultiSelect = false;
		tabla->ReadOnly = true;
		tabla->RowHeadersVisible = false;
		tabla->RowTemplate->Height = 34;
		tabla->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigo", L"Codigo");
		tabla->Columns[L"colCodigo"]->Visible = false;
		tabla->Columns->Add(L"colTitulo", L"Titulo");
		tabla->Columns->Add(L"colArtista", L"Artista");
		tabla->Columns->Add(L"colAlbum", L"Album");
		tabla->Columns->Add(L"colGenero", L"Genero");
		tabla->Columns->Add(L"colDuracion", L"Duracion");
		tabla->Columns->Add(L"colReproducciones", L"Reproducciones");
		tabla->Columns->Add(L"colFavorito", L"Favorito");
		tabla->Columns[L"colTitulo"]->FillWeight = 24;
		tabla->Columns[L"colArtista"]->FillWeight = 18;
		tabla->Columns[L"colAlbum"]->FillWeight = 20;
		tabla->Columns[L"colGenero"]->FillWeight = 11;
		tabla->Columns[L"colDuracion"]->FillWeight = 9;
		tabla->Columns[L"colReproducciones"]->FillWeight = 12;
		tabla->Columns[L"colFavorito"]->FillWeight = 10;
		tabla->Columns[L"colTitulo"]->MinimumWidth = 160;
		tabla->Columns[L"colArtista"]->MinimumWidth = 132;
		tabla->Columns[L"colAlbum"]->MinimumWidth = 144;
		tabla->Columns[L"colGenero"]->MinimumWidth = 92;
		tabla->Columns[L"colDuracion"]->MinimumWidth = 88;
		tabla->Columns[L"colReproducciones"]->MinimumWidth = 122;
		tabla->Columns[L"colFavorito"]->MinimumWidth = 92;
	}

	void MainForm::configurarTablaPlaylists(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->AllowUserToAddRows = false;
		tabla->AllowUserToDeleteRows = false;
		tabla->AllowUserToResizeRows = false;
		tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tabla->BackgroundColor = Color::FromArgb(24, 32, 32);
		tabla->BorderStyle = BorderStyle::None;
		tabla->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tabla->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->ColumnHeadersHeight = 40;
		tabla->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tabla->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 32);
		tabla->DefaultCellStyle->ForeColor = Color::FromArgb(220, 227, 227);
		tabla->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 120, 102);
		tabla->DefaultCellStyle->SelectionForeColor = Color::White;
		tabla->Dock = DockStyle::Fill;
		tabla->EnableHeadersVisualStyles = false;
		tabla->GridColor = Color::FromArgb(44, 60, 60);
		tabla->MultiSelect = false;
		tabla->ReadOnly = true;
		tabla->RowHeadersVisible = false;
		tabla->RowTemplate->Height = 34;
		tabla->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigoPlaylist", L"Codigo");
		tabla->Columns[L"colCodigoPlaylist"]->Visible = false;
		tabla->Columns->Add(L"colNombrePlaylist", L"Nombre");
		tabla->Columns->Add(L"colDescripcionPlaylist", L"Descripcion");
		tabla->Columns->Add(L"colCantidadPlaylist", L"Canciones");
		tabla->Columns[L"colNombrePlaylist"]->MinimumWidth = 132;
		tabla->Columns[L"colDescripcionPlaylist"]->MinimumWidth = 190;
		tabla->Columns[L"colCantidadPlaylist"]->MinimumWidth = 104;
	}

	void MainForm::configurarTablaHistorial(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->AllowUserToAddRows = false;
		tabla->AllowUserToDeleteRows = false;
		tabla->AllowUserToResizeRows = false;
		tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tabla->BackgroundColor = Color::FromArgb(24, 32, 32);
		tabla->BorderStyle = BorderStyle::None;
		tabla->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tabla->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->ColumnHeadersHeight = 40;
		tabla->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tabla->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 32);
		tabla->DefaultCellStyle->ForeColor = Color::FromArgb(220, 227, 227);
		tabla->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 120, 102);
		tabla->DefaultCellStyle->SelectionForeColor = Color::White;
		tabla->Dock = DockStyle::Fill;
		tabla->EnableHeadersVisualStyles = false;
		tabla->GridColor = Color::FromArgb(44, 60, 60);
		tabla->MultiSelect = false;
		tabla->ReadOnly = true;
		tabla->RowHeadersVisible = false;
		tabla->RowTemplate->Height = 34;
		tabla->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colTituloHistorial", L"Titulo");
		tabla->Columns->Add(L"colArtistaHistorial", L"Artista");
		tabla->Columns->Add(L"colAlbumHistorial", L"Album");
		tabla->Columns->Add(L"colGeneroHistorial", L"Genero");
		tabla->Columns->Add(L"colDuracionHistorial", L"Duracion");
		tabla->Columns->Add(L"colFechaHistorial", L"Fecha/Hora");
		tabla->Columns[L"colTituloHistorial"]->FillWeight = 23;
		tabla->Columns[L"colArtistaHistorial"]->FillWeight = 18;
		tabla->Columns[L"colAlbumHistorial"]->FillWeight = 20;
		tabla->Columns[L"colGeneroHistorial"]->FillWeight = 11;
		tabla->Columns[L"colDuracionHistorial"]->FillWeight = 10;
		tabla->Columns[L"colFechaHistorial"]->FillWeight = 18;
		tabla->Columns[L"colDuracionHistorial"]->MinimumWidth = 88;
		tabla->Columns[L"colFechaHistorial"]->MinimumWidth = 132;
	}

	void MainForm::configurarTablaCola(DataGridView^ tabla)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->AllowUserToAddRows = false;
		tabla->AllowUserToDeleteRows = false;
		tabla->AllowUserToResizeRows = false;
		tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tabla->BackgroundColor = Color::FromArgb(24, 32, 32);
		tabla->BorderStyle = BorderStyle::None;
		tabla->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tabla->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tabla->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(11, 15, 16);
		tabla->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tabla->ColumnHeadersHeight = 40;
		tabla->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tabla->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 32);
		tabla->DefaultCellStyle->ForeColor = Color::FromArgb(220, 227, 227);
		tabla->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 120, 102);
		tabla->DefaultCellStyle->SelectionForeColor = Color::White;
		tabla->Dock = DockStyle::Fill;
		tabla->EnableHeadersVisualStyles = false;
		tabla->GridColor = Color::FromArgb(44, 60, 60);
		tabla->MultiSelect = false;
		tabla->ReadOnly = true;
		tabla->RowHeadersVisible = false;
		tabla->RowTemplate->Height = 34;
		tabla->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		tabla->Columns->Clear();

		tabla->Columns->Add(L"colCodigoCola", L"Codigo");
		tabla->Columns[L"colCodigoCola"]->Visible = false;
		tabla->Columns->Add(L"colTituloCola", L"Titulo");
		tabla->Columns->Add(L"colArtistaCola", L"Artista");
		tabla->Columns->Add(L"colAlbumCola", L"Album");
		tabla->Columns->Add(L"colGeneroCola", L"Genero");
		tabla->Columns->Add(L"colDuracionCola", L"Duracion");
		tabla->Columns[L"colTituloCola"]->FillWeight = 26;
		tabla->Columns[L"colArtistaCola"]->FillWeight = 20;
		tabla->Columns[L"colAlbumCola"]->FillWeight = 22;
		tabla->Columns[L"colGeneroCola"]->FillWeight = 14;
		tabla->Columns[L"colDuracionCola"]->FillWeight = 10;
		tabla->Columns[L"colDuracionCola"]->MinimumWidth = 88;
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
		fila->Cells[L"colFavorito"]->Value = cancionActual.getEsFavorita() ? L"Si" : L"No";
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
		fila->Cells[L"colFavorito"]->Value = cancionActual.getEsFavorita() ? L"Si" : L"No";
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
	}

	void MainForm::poblarTablaCanciones(DataGridView^ tabla, ListaDoble<::Cancion>& lista)
	{
		if (tabla == nullptr)
		{
			return;
		}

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

		String^ textoBuscado = convertirAStringClr(filtro);
		String^ cantidadTexto = resultados.contar() == 1 ? L"1 cancion" : System::Convert::ToString(resultados.contar()) + L" canciones";
		actualizarEstadoBusqueda(L"Indice hash activo. Resultados para: \"" + textoBuscado + L"\" (" + cantidadTexto + L")");
	}

	void MainForm::cargarRankingEnTabla()
	{
		if (this->gestor == nullptr || this->dataGridViewRanking == nullptr)
		{
			return;
		}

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
				this->labelEstadoRecomendaciones->Text = mensaje + L" (" + Convert::ToString(recomendaciones.contar()) + L" resultados)";
			}
		}
	}

	String^ MainForm::obtenerMotivoRecomendacionVisible(const ::RecomendacionCancion& recomendacion)
	{
		const std::string motivo = recomendacion.motivo;

		switch (this->modoRecomendacionesActual)
		{
		case 0:
			if (motivo.find("mismo artista") != std::string::npos)
			{
				return L"mismo artista";
			}
			if (motivo.find("mismo genero") != std::string::npos)
			{
				return L"mismo genero";
			}
			if (motivo.find("mismo album") != std::string::npos)
			{
				return L"mismo album";
			}
			if (motivo.find("playlist") != std::string::npos)
			{
				return L"playlist";
			}
			if (motivo.find("favoritos") != std::string::npos && motivo.find("historial") != std::string::npos)
			{
				return L"para ti";
			}
			if (motivo.find("favoritos") != std::string::npos || motivo.find("historial") != std::string::npos)
			{
				return motivo.find("favoritos") != std::string::npos ? L"favoritos" : L"historial";
			}
			return L"para ti";
		case 3:
			if (recomendacion.cancion.getReproducciones() <= 5)
			{
				return L"poco reproducida";
			}
			if (motivo.find("mismo artista") != std::string::npos || motivo.find("mismo genero") != std::string::npos)
			{
				return L"nueva para ti";
			}
			return L"descubrimiento";
		default:
			if (motivo.find("mismo artista") != std::string::npos)
			{
				return L"mismo artista";
			}
			if (motivo.find("mismo genero") != std::string::npos)
			{
				return L"mismo genero";
			}
			if (motivo.find("mismo album") != std::string::npos)
			{
				return L"mismo album";
			}
			if (motivo.find("playlist") != std::string::npos)
			{
				return L"misma playlist";
			}
			return convertirAStringClr(motivo);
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

			boton->BackColor = Color::FromArgb(24, 32, 32);
			boton->ForeColor = Color::White;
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
			activo->BackColor = Color::FromArgb(0, 245, 200);
			activo->ForeColor = Color::Black;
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
		actualizarFiltroRecomendacionesVisual();

		switch (this->modoRecomendacionesActual)
		{
		case 0:
		case 1:
		case 2:
			recomendaciones = this->gestor->obtenerRecomendacionesParaTi(limite);
			cargarRecomendacionesEnTabla(recomendaciones, L"Para ti");
			break;
		case 3:
			recomendaciones = this->gestor->obtenerRecomendacionesDescubrimiento(limite);
			cargarRecomendacionesEnTabla(recomendaciones, L"Descubrimiento");
			break;
		default:
			recomendaciones = this->gestor->obtenerRecomendacionesParaTi(limite);
			cargarRecomendacionesEnTabla(recomendaciones, L"Para ti");
			break;
		}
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
			|| this->buttonOrdenReproduccionesCatalogo == nullptr
			|| this->buttonRestaurarCatalogo == nullptr)
		{
			return;
		}

		this->buttonOrdenTituloCatalogo->BackColor = this->modoOrdenCatalogoActual == 1 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(24, 32, 32);
		this->buttonOrdenTituloCatalogo->ForeColor = this->modoOrdenCatalogoActual == 1 ? Color::Black : Color::White;

		this->buttonOrdenArtistaCatalogo->BackColor = this->modoOrdenCatalogoActual == 2 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(24, 32, 32);
		this->buttonOrdenArtistaCatalogo->ForeColor = this->modoOrdenCatalogoActual == 2 ? Color::Black : Color::White;

		this->buttonOrdenReproduccionesCatalogo->BackColor = this->modoOrdenCatalogoActual == 3 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(24, 32, 32);
		this->buttonOrdenReproduccionesCatalogo->ForeColor = this->modoOrdenCatalogoActual == 3 ? Color::Black : Color::White;

		this->buttonRestaurarCatalogo->BackColor = this->modoOrdenCatalogoActual == 0 ? Color::FromArgb(0, 245, 200) : Color::FromArgb(36, 46, 46);
		this->buttonRestaurarCatalogo->ForeColor = this->modoOrdenCatalogoActual == 0 ? Color::Black : Color::White;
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
			fila->Cells[L"colCantidadPlaylist"]->Value = System::Convert::ToString(playlist->cantidadCanciones());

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
			this->labelPlaylistSeleccionada->Text = L"Canciones de la playlist";
		}

		if (this->gestor == nullptr || codigoPlaylist.empty())
		{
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
			this->labelPlaylistSeleccionada->Text = L"Canciones de: " + convertirAStringClr(playlist->getNombre());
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
			ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
			poblarTablaCanciones(this->dataGridViewCancionesDisponiblesPlaylist, canciones);
		}
		else
		{
			ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesPorTexto(filtro);
			poblarTablaCanciones(this->dataGridViewCancionesDisponiblesPlaylist, resultados);
		}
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
			iniciarReproduccionActual();
			actualizarPantallasCanciones();
		}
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
			actualizarPantallasCanciones();
		}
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
			iniciarReproduccionActual();
			actualizarPantallasCanciones();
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
			iniciarReproduccionActual();
			actualizarPantallasCanciones();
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
			iniciarReproduccionActual();
			actualizarPantallasCanciones();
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

		cargarPlaylistsEnTabla();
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

		cargarPlaylistsEnTabla();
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

			MessageBox::Show(L"Cancion agregada a la cola.", L"UPlay");
		}
	}

	void MainForm::reproducirSiguienteDesdeCola()
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		if (!this->gestor->reproducirSiguienteEnCola())
		{
			MessageBox::Show(L"No hay canciones en la cola.", L"UPlay");
			return;
		}

		iniciarReproduccionActual();
		actualizarPantallasCanciones();
	}

	void MainForm::limpiarPanelContenido()
	{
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
		boton->FlatAppearance->BorderSize = 0;
		boton->FlatStyle = FlatStyle::Flat;
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		boton->ForeColor = Color::FromArgb(220, 227, 227);
		boton->Location = System::Drawing::Point(16, 0);
		boton->Margin = System::Windows::Forms::Padding(0);
		boton->Name = texto->Replace(L" ", String::Empty);
		boton->Padding = System::Windows::Forms::Padding(18, 0, 0, 0);
		boton->Size = System::Drawing::Size(208, 44);
		boton->TabStop = false;
		boton->Text = texto;
		boton->TextAlign = ContentAlignment::MiddleLeft;
		boton->UseVisualStyleBackColor = false;
		boton->Click += controlador;
		return boton;
	}

	Button^ MainForm::crearBotonAccion(String^ texto, EventHandler^ controlador, bool usarAcento)
	{
		Button^ boton = gcnew Button();
		boton->BackColor = usarAcento ? Color::FromArgb(0, 245, 200) : Color::FromArgb(24, 32, 32);
		boton->FlatAppearance->BorderSize = 0;
		boton->FlatStyle = FlatStyle::Flat;
		boton->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 10);
		boton->ForeColor = usarAcento ? Color::Black : Color::White;
		boton->Size = System::Drawing::Size(150, 34);
		boton->Text = texto;
		boton->UseVisualStyleBackColor = false;
		boton->Click += controlador;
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

		String^ nombre = L"Samuel Rodriguez";
		if (this->gestor != nullptr)
		{
			nombre = convertirAStringClr(this->gestor->obtenerUsuarioActivo().getNombreVisible());
		}

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Bienvenido, " + nombre,
			L"Tu espacio musical visual ya esta listo para empezar a crecer."
		);
		this->panelContenido->Controls->Add(encabezado);

		FlowLayoutPanel^ panelTarjetas = gcnew FlowLayoutPanel();
		panelTarjetas->Dock = DockStyle::Top;
		panelTarjetas->AutoSize = true;
		panelTarjetas->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
		panelTarjetas->WrapContents = true;
		panelTarjetas->BackColor = Color::Transparent;
		panelTarjetas->Padding = System::Windows::Forms::Padding(0, 4, 0, 0);

		panelTarjetas->Controls->Add(crearTarjetaPlaceholder(
			L"Recomendadas para ti",
			L"Aqui apareceran sugerencias basadas en tus gustos y reproducciones simuladas."
		));
		panelTarjetas->Controls->Add(crearTarjetaPlaceholder(
			L"Tus playlists",
			L"Esta seccion mostrara tus listas creadas y accesos rapidos a tus mezclas favoritas."
		));
		panelTarjetas->Controls->Add(crearTarjetaPlaceholder(
			L"Top canciones",
			L"Veras aqui las canciones mas reproducidas dentro de tu biblioteca personal."
		));
		panelTarjetas->Controls->Add(crearTarjetaPlaceholder(
			L"Ultimas reproducidas",
			L"Tu historial reciente aparecera aqui para retomar lo que escuchaste antes."
		));

		this->panelContenido->Controls->Add(panelTarjetas);

		panelTarjetas->BringToFront();
		encabezado->BringToFront();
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
		labelHero->Location = System::Drawing::Point(0, 0);
		labelHero->Text = L"Encuentra algo para reproducir";

		Label^ labelAyuda = gcnew Label();
		labelAyuda->AutoSize = true;
		labelAyuda->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		labelAyuda->ForeColor = Color::FromArgb(190, 198, 198);
		labelAyuda->Location = System::Drawing::Point(0, 26);
		labelAyuda->Text = L"Escribe una idea general y revisa resultados en canciones.";

		this->textBoxBusquedaGeneral = crearCajaTextoBase();
		this->textBoxBusquedaGeneral->Font = gcnew Drawing::Font(L"Segoe UI", 13);
		this->textBoxBusquedaGeneral->Location = System::Drawing::Point(0, 50);
		this->textBoxBusquedaGeneral->Size = System::Drawing::Size(360, 36);
		this->buttonBuscarGeneral = crearBotonAccion(L"Buscar", gcnew System::EventHandler(this, &MainForm::buttonBuscarGeneral_Click), true);
		this->buttonBuscarGeneral->Location = System::Drawing::Point(380, 50);
		this->buttonBuscarGeneral->Size = System::Drawing::Size(124, 36);
		this->buttonLimpiarGeneral = crearBotonAccion(L"Limpiar", gcnew System::EventHandler(this, &MainForm::buttonLimpiarGeneral_Click), false);
		this->buttonLimpiarGeneral->Location = System::Drawing::Point(516, 50);
		this->buttonLimpiarGeneral->Size = System::Drawing::Size(124, 36);
		this->buttonReproducirBusqueda = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirBusqueda_Click), false);
		this->buttonReproducirBusqueda->Location = System::Drawing::Point(652, 50);
		this->buttonReproducirBusqueda->Size = System::Drawing::Size(136, 36);
		this->buttonAgregarColaBusqueda = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaBusqueda_Click), false);
		this->buttonAgregarColaBusqueda->Location = System::Drawing::Point(800, 50);
		this->buttonAgregarColaBusqueda->Size = System::Drawing::Size(150, 36);

		panelHero->Controls->Add(labelHero);
		panelHero->Controls->Add(labelAyuda);
		panelHero->Controls->Add(this->textBoxBusquedaGeneral);
		panelHero->Controls->Add(this->buttonBuscarGeneral);
		panelHero->Controls->Add(this->buttonLimpiarGeneral);
		panelHero->Controls->Add(this->buttonReproducirBusqueda);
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
			L"Biblioteca completa de canciones disponibles para filtrar, reproducir y marcar como favoritas."
		);

		Panel^ panelFiltro = gcnew Panel();
		panelFiltro->Dock = DockStyle::Top;
		panelFiltro->Height = 108;

		this->textBoxBusquedaCatalogo = crearCajaTextoBase();
		this->textBoxBusquedaCatalogo->Location = System::Drawing::Point(0, 12);
		this->buttonBuscarCatalogo = crearBotonAccion(L"Filtrar", gcnew System::EventHandler(this, &MainForm::buttonBuscarCatalogo_Click), true);
		this->buttonBuscarCatalogo->Location = System::Drawing::Point(280, 10);
		this->buttonLimpiarCatalogo = crearBotonAccion(L"Limpiar", gcnew System::EventHandler(this, &MainForm::buttonLimpiarCatalogo_Click), false);
		this->buttonLimpiarCatalogo->Location = System::Drawing::Point(440, 10);
		this->labelOrdenCatalogo = gcnew Label();
		this->labelOrdenCatalogo->AutoSize = true;
		this->labelOrdenCatalogo->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 9.5f);
		this->labelOrdenCatalogo->ForeColor = Color::FromArgb(190, 198, 198);
		this->labelOrdenCatalogo->Location = System::Drawing::Point(0, 68);
		this->labelOrdenCatalogo->Text = L"Ordenar por:";
		this->buttonOrdenTituloCatalogo = crearBotonAccion(L"Titulo", gcnew System::EventHandler(this, &MainForm::buttonOrdenTituloCatalogo_Click), false);
		this->buttonOrdenTituloCatalogo->Location = System::Drawing::Point(102, 60);
		this->buttonOrdenTituloCatalogo->Size = System::Drawing::Size(108, 34);
		this->buttonOrdenArtistaCatalogo = crearBotonAccion(L"Artista", gcnew System::EventHandler(this, &MainForm::buttonOrdenArtistaCatalogo_Click), false);
		this->buttonOrdenArtistaCatalogo->Location = System::Drawing::Point(234, 60);
		this->buttonOrdenArtistaCatalogo->Size = System::Drawing::Size(108, 34);
		this->buttonOrdenReproduccionesCatalogo = crearBotonAccion(L"Mas reproducidas", gcnew System::EventHandler(this, &MainForm::buttonOrdenReproduccionesCatalogo_Click), false);
		this->buttonOrdenReproduccionesCatalogo->Location = System::Drawing::Point(370, 60);
		this->buttonOrdenReproduccionesCatalogo->Size = System::Drawing::Size(164, 34);
		this->buttonRestaurarCatalogo = crearBotonAccion(L"Restaurar", gcnew System::EventHandler(this, &MainForm::buttonRestaurarCatalogo_Click), false);
		this->buttonRestaurarCatalogo->Location = System::Drawing::Point(548, 60);
		this->buttonRestaurarCatalogo->Size = System::Drawing::Size(118, 34);

		panelFiltro->Controls->Add(this->textBoxBusquedaCatalogo);
		panelFiltro->Controls->Add(this->buttonBuscarCatalogo);
		panelFiltro->Controls->Add(this->buttonLimpiarCatalogo);
		panelFiltro->Controls->Add(this->labelOrdenCatalogo);
		panelFiltro->Controls->Add(this->buttonOrdenTituloCatalogo);
		panelFiltro->Controls->Add(this->buttonOrdenArtistaCatalogo);
		panelFiltro->Controls->Add(this->buttonOrdenReproduccionesCatalogo);
		panelFiltro->Controls->Add(this->buttonRestaurarCatalogo);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Bottom;
		panelAcciones->Height = 56;

		this->buttonReproducirCatalogo = crearBotonAccion(L"Reproducir seleccionada", gcnew System::EventHandler(this, &MainForm::buttonReproducirCatalogo_Click), false);
		this->buttonReproducirCatalogo->Location = System::Drawing::Point(0, 10);
		this->buttonReproducirCatalogo->Size = System::Drawing::Size(220, 34);
		this->buttonAgregarColaCatalogo = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaCatalogo_Click), false);
		this->buttonAgregarColaCatalogo->Location = System::Drawing::Point(236, 10);
		this->buttonAgregarColaCatalogo->Size = System::Drawing::Size(180, 34);
		this->buttonFavoritoCatalogo = crearBotonAccion(L"Agregar/Quitar favorito", gcnew System::EventHandler(this, &MainForm::buttonFavoritoCatalogo_Click), false);
		this->buttonFavoritoCatalogo->Location = System::Drawing::Point(432, 10);
		this->buttonFavoritoCatalogo->Size = System::Drawing::Size(220, 34);

		panelAcciones->Controls->Add(this->buttonReproducirCatalogo);
		panelAcciones->Controls->Add(this->buttonAgregarColaCatalogo);
		panelAcciones->Controls->Add(this->buttonFavoritoCatalogo);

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
		raiz->Controls->Add(panelFiltro);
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
		this->buttonLimpiarHistorialBiblioteca->Size = System::Drawing::Size(160, 34);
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

		this->buttonReproducirSiguienteBiblioteca = crearBotonAccion(L"Reproducir siguiente en cola", gcnew System::EventHandler(this, &MainForm::buttonReproducirSiguienteBiblioteca_Click), true);
		this->buttonReproducirSiguienteBiblioteca->Size = System::Drawing::Size(220, 34);
		this->buttonReproducirSiguienteBiblioteca->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonLimpiarColaBiblioteca = crearBotonAccion(L"Limpiar cola", gcnew System::EventHandler(this, &MainForm::buttonLimpiarColaBiblioteca_Click), false);
		this->buttonLimpiarColaBiblioteca->Size = System::Drawing::Size(140, 34);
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
			L"Crea, organiza y reproduce tus listas personales."
		);

		TableLayoutPanel^ layoutPantalla = gcnew TableLayoutPanel();
		layoutPantalla->Dock = DockStyle::Fill;
		layoutPantalla->ColumnCount = 1;
		layoutPantalla->RowCount = 2;
		layoutPantalla->BackColor = Color::Transparent;
		layoutPantalla->Padding = System::Windows::Forms::Padding(0);
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 192));
		layoutPantalla->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelCrear = gcnew Panel();
		panelCrear->BackColor = Color::FromArgb(24, 32, 32);
		panelCrear->BorderStyle = BorderStyle::FixedSingle;
		panelCrear->Dock = DockStyle::Fill;
		panelCrear->Margin = System::Windows::Forms::Padding(0, 0, 0, 18);
		panelCrear->Padding = System::Windows::Forms::Padding(18, 16, 18, 16);

		Label^ labelCrear = gcnew Label();
		labelCrear->AutoSize = false;
		labelCrear->Dock = DockStyle::Top;
		labelCrear->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelCrear->ForeColor = Color::White;
		labelCrear->Height = 30;
		labelCrear->Text = L"Crear playlist";

		TableLayoutPanel^ layoutCrear = gcnew TableLayoutPanel();
		layoutCrear->Dock = DockStyle::Fill;
		layoutCrear->ColumnCount = 3;
		layoutCrear->RowCount = 1;
		layoutCrear->BackColor = Color::Transparent;
		layoutCrear->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 33.0f));
		layoutCrear->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 45.0f));
		layoutCrear->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 22.0f));
		layoutCrear->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		layoutCrear->Padding = System::Windows::Forms::Padding(0, 12, 0, 0);

		TableLayoutPanel^ panelCampoNombre = gcnew TableLayoutPanel();
		panelCampoNombre->Dock = DockStyle::Fill;
		panelCampoNombre->Margin = System::Windows::Forms::Padding(0, 0, 14, 0);
		panelCampoNombre->ColumnCount = 1;
		panelCampoNombre->RowCount = 2;
		panelCampoNombre->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 26));
		panelCampoNombre->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 38));

		Label^ labelNombre = gcnew Label();
		labelNombre->Dock = DockStyle::Fill;
		labelNombre->Font = gcnew Drawing::Font(L"Segoe UI", 9.75f);
		labelNombre->ForeColor = Color::FromArgb(185, 193, 193);
		labelNombre->Text = L"Nombre";
		labelNombre->TextAlign = ContentAlignment::MiddleLeft;

		this->textBoxNombrePlaylist = crearCajaTextoBase();
		this->textBoxNombrePlaylist->Dock = DockStyle::Fill;
		this->textBoxNombrePlaylist->Margin = System::Windows::Forms::Padding(0);

		panelCampoNombre->Controls->Add(labelNombre, 0, 0);
		panelCampoNombre->Controls->Add(this->textBoxNombrePlaylist, 0, 1);

		TableLayoutPanel^ panelCampoDescripcion = gcnew TableLayoutPanel();
		panelCampoDescripcion->Dock = DockStyle::Fill;
		panelCampoDescripcion->Margin = System::Windows::Forms::Padding(0, 0, 14, 0);
		panelCampoDescripcion->ColumnCount = 1;
		panelCampoDescripcion->RowCount = 2;
		panelCampoDescripcion->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 26));
		panelCampoDescripcion->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 38));

		Label^ labelDescripcion = gcnew Label();
		labelDescripcion->Dock = DockStyle::Fill;
		labelDescripcion->Font = gcnew Drawing::Font(L"Segoe UI", 9.75f);
		labelDescripcion->ForeColor = Color::FromArgb(185, 193, 193);
		labelDescripcion->Text = L"Descripcion";
		labelDescripcion->TextAlign = ContentAlignment::MiddleLeft;

		this->textBoxDescripcionPlaylist = crearCajaTextoBase();
		this->textBoxDescripcionPlaylist->Dock = DockStyle::Fill;
		this->textBoxDescripcionPlaylist->Margin = System::Windows::Forms::Padding(0);

		panelCampoDescripcion->Controls->Add(labelDescripcion, 0, 0);
		panelCampoDescripcion->Controls->Add(this->textBoxDescripcionPlaylist, 0, 1);

		Panel^ panelBotonCrear = gcnew Panel();
		panelBotonCrear->Dock = DockStyle::Fill;
		panelBotonCrear->Margin = System::Windows::Forms::Padding(0);
		panelBotonCrear->Padding = System::Windows::Forms::Padding(0, 26, 0, 0);

		this->buttonCrearPlaylist = crearBotonAccion(L"Crear playlist", gcnew System::EventHandler(this, &MainForm::buttonCrearPlaylist_Click), true);
		this->buttonCrearPlaylist->Dock = DockStyle::Top;
		this->buttonCrearPlaylist->Height = 38;
		this->buttonCrearPlaylist->Margin = System::Windows::Forms::Padding(0);
		panelBotonCrear->Controls->Add(this->buttonCrearPlaylist);

		Label^ labelAyudaCrear = gcnew Label();
		labelAyudaCrear->AutoSize = false;
		labelAyudaCrear->Dock = DockStyle::Bottom;
		labelAyudaCrear->Font = gcnew Drawing::Font(L"Segoe UI", 9);
		labelAyudaCrear->ForeColor = Color::FromArgb(180, 188, 188);
		labelAyudaCrear->Height = 20;
		labelAyudaCrear->Text = L"Escribe nombre y descripcion breve para agregar una nueva lista.";

		layoutCrear->Controls->Add(panelCampoNombre, 0, 0);
		layoutCrear->Controls->Add(panelCampoDescripcion, 1, 0);
		layoutCrear->Controls->Add(panelBotonCrear, 2, 0);

		panelCrear->Controls->Add(layoutCrear);
		panelCrear->Controls->Add(labelAyudaCrear);
		panelCrear->Controls->Add(labelCrear);

		TableLayoutPanel^ layoutPrincipal = gcnew TableLayoutPanel();
		layoutPrincipal->Dock = DockStyle::Fill;
		layoutPrincipal->ColumnCount = 2;
		layoutPrincipal->RowCount = 1;
		layoutPrincipal->BackColor = Color::Transparent;
		layoutPrincipal->Margin = System::Windows::Forms::Padding(0, 0, 0, 18);
		layoutPrincipal->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 34.0f));
		layoutPrincipal->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 66.0f));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		Panel^ panelPlaylists = gcnew Panel();
		panelPlaylists->Dock = DockStyle::Fill;
		panelPlaylists->BackColor = Color::FromArgb(24, 32, 32);
		panelPlaylists->BorderStyle = BorderStyle::FixedSingle;
		panelPlaylists->Padding = System::Windows::Forms::Padding(16);
		panelPlaylists->Margin = System::Windows::Forms::Padding(0, 0, 10, 0);

		Label^ labelTusPlaylists = gcnew Label();
		labelTusPlaylists->AutoSize = false;
		labelTusPlaylists->Dock = DockStyle::Top;
		labelTusPlaylists->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelTusPlaylists->ForeColor = Color::White;
		labelTusPlaylists->Height = 30;
		labelTusPlaylists->Text = L"Tus playlists";

		this->dataGridViewPlaylists = gcnew DataGridView();
		configurarTablaPlaylists(this->dataGridViewPlaylists);
		this->dataGridViewPlaylists->SelectionChanged += gcnew System::EventHandler(this, &MainForm::dataGridViewPlaylists_SelectionChanged);
		this->dataGridViewPlaylists->Columns[L"colNombrePlaylist"]->HeaderText = L"Nombre";
		this->dataGridViewPlaylists->Columns[L"colDescripcionPlaylist"]->HeaderText = L"Descripcion";
		this->dataGridViewPlaylists->Columns[L"colCantidadPlaylist"]->HeaderText = L"Canciones";
		this->dataGridViewPlaylists->Columns[L"colNombrePlaylist"]->FillWeight = 34;
		this->dataGridViewPlaylists->Columns[L"colDescripcionPlaylist"]->FillWeight = 46;
		this->dataGridViewPlaylists->Columns[L"colCantidadPlaylist"]->FillWeight = 20;
		this->dataGridViewPlaylists->Columns[L"colCantidadPlaylist"]->MinimumWidth = 96;

		panelPlaylists->Controls->Add(this->dataGridViewPlaylists);
		panelPlaylists->Controls->Add(labelTusPlaylists);
		layoutPrincipal->Controls->Add(panelPlaylists, 0, 0);

		Panel^ panelCancionesPlaylist = gcnew Panel();
		panelCancionesPlaylist->Dock = DockStyle::Fill;
		panelCancionesPlaylist->BackColor = Color::FromArgb(24, 32, 32);
		panelCancionesPlaylist->BorderStyle = BorderStyle::FixedSingle;
		panelCancionesPlaylist->Padding = System::Windows::Forms::Padding(16);
		panelCancionesPlaylist->Margin = System::Windows::Forms::Padding(10, 0, 0, 0);

		this->labelPlaylistSeleccionada = gcnew Label();
		this->labelPlaylistSeleccionada->AutoSize = false;
		this->labelPlaylistSeleccionada->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		this->labelPlaylistSeleccionada->ForeColor = Color::White;
		this->labelPlaylistSeleccionada->Location = System::Drawing::Point(0, 6);
		this->labelPlaylistSeleccionada->Size = System::Drawing::Size(390, 28);
		this->labelPlaylistSeleccionada->Text = L"Canciones de la playlist";

		Panel^ panelCabeceraPlaylist = gcnew Panel();
		panelCabeceraPlaylist->Dock = DockStyle::Top;
		panelCabeceraPlaylist->Height = 46;

		panelCabeceraPlaylist->Controls->Add(this->labelPlaylistSeleccionada);

		Label^ labelOrdenPlaylist = gcnew Label();
		labelOrdenPlaylist->AutoSize = true;
		labelOrdenPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.25f);
		labelOrdenPlaylist->ForeColor = Color::FromArgb(185, 193, 193);
		labelOrdenPlaylist->Location = System::Drawing::Point(402, 12);
		labelOrdenPlaylist->Text = L"Ordenar playlist:";
		panelCabeceraPlaylist->Controls->Add(labelOrdenPlaylist);

		this->comboBoxOrdenPlaylist = gcnew ComboBox();
		this->comboBoxOrdenPlaylist->DropDownStyle = ComboBoxStyle::DropDownList;
		this->comboBoxOrdenPlaylist->BackColor = Color::FromArgb(24, 32, 32);
		this->comboBoxOrdenPlaylist->ForeColor = Color::White;
		this->comboBoxOrdenPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->comboBoxOrdenPlaylist->Location = System::Drawing::Point(518, 8);
		this->comboBoxOrdenPlaylist->Size = System::Drawing::Size(172, 28);
		this->comboBoxOrdenPlaylist->Items->AddRange(gcnew cli::array<Object^> { L"Original", L"Titulo", L"Artista", L"Duracion" });
		this->comboBoxOrdenPlaylist->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::comboBoxOrdenPlaylist_SelectedIndexChanged);
		this->comboBoxOrdenPlaylist->SelectedIndex = this->modoOrdenPlaylistActual;
		panelCabeceraPlaylist->Controls->Add(this->comboBoxOrdenPlaylist);

		Panel^ panelAccionesPlaylist = gcnew Panel();
		panelAccionesPlaylist->Dock = DockStyle::Bottom;
		panelAccionesPlaylist->Height = 52;

		FlowLayoutPanel^ flujoAccionesPlaylist = gcnew FlowLayoutPanel();
		flujoAccionesPlaylist->Dock = DockStyle::Left;
		flujoAccionesPlaylist->AutoSize = true;
		flujoAccionesPlaylist->WrapContents = false;
		flujoAccionesPlaylist->Margin = System::Windows::Forms::Padding(0);
		flujoAccionesPlaylist->Padding = System::Windows::Forms::Padding(0, 8, 0, 0);

		this->buttonReproducirCancionPlaylist = crearBotonAccion(L"Reproducir playlist", gcnew System::EventHandler(this, &MainForm::buttonReproducirCancionPlaylist_Click), false);
		this->buttonReproducirCancionPlaylist->Size = System::Drawing::Size(186, 36);
		this->buttonReproducirCancionPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonQuitarCancionPlaylist = crearBotonAccion(L"Quitar de playlist", gcnew System::EventHandler(this, &MainForm::buttonQuitarCancionPlaylist_Click), false);
		this->buttonQuitarCancionPlaylist->Size = System::Drawing::Size(170, 36);
		this->buttonQuitarCancionPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonAbrirAgregarCancionesPlaylist = crearBotonAccion(L"Agregar canciones", gcnew System::EventHandler(this, &MainForm::buttonAbrirAgregarCancionesPlaylist_Click), true);
		this->buttonAbrirAgregarCancionesPlaylist->Size = System::Drawing::Size(182, 36);
		this->buttonAbrirAgregarCancionesPlaylist->Margin = System::Windows::Forms::Padding(0);

		flujoAccionesPlaylist->Controls->Add(this->buttonReproducirCancionPlaylist);
		flujoAccionesPlaylist->Controls->Add(this->buttonQuitarCancionPlaylist);
		flujoAccionesPlaylist->Controls->Add(this->buttonAbrirAgregarCancionesPlaylist);
		panelAccionesPlaylist->Controls->Add(flujoAccionesPlaylist);

		this->dataGridViewCancionesPlaylist = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewCancionesPlaylist);
		this->dataGridViewCancionesPlaylist->Columns[L"colFavorito"]->Visible = false;
		this->dataGridViewCancionesPlaylist->Columns[L"colTitulo"]->FillWeight = 24;
		this->dataGridViewCancionesPlaylist->Columns[L"colArtista"]->FillWeight = 18;
		this->dataGridViewCancionesPlaylist->Columns[L"colAlbum"]->FillWeight = 20;
		this->dataGridViewCancionesPlaylist->Columns[L"colGenero"]->FillWeight = 12;
		this->dataGridViewCancionesPlaylist->Columns[L"colDuracion"]->FillWeight = 10;
		this->dataGridViewCancionesPlaylist->Columns[L"colReproducciones"]->FillWeight = 16;
		this->dataGridViewCancionesPlaylist->Columns[L"colReproducciones"]->MinimumWidth = 126;
		this->dataGridViewCancionesPlaylist->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCancionesPlaylist_CellDoubleClick);

		panelCancionesPlaylist->Controls->Add(this->dataGridViewCancionesPlaylist);
		panelCancionesPlaylist->Controls->Add(panelAccionesPlaylist);
		panelCancionesPlaylist->Controls->Add(panelCabeceraPlaylist);
		layoutPrincipal->Controls->Add(panelCancionesPlaylist, 1, 0);

		layoutPantalla->Controls->Add(panelCrear, 0, 0);
		layoutPantalla->Controls->Add(layoutPrincipal, 0, 1);

		raiz->Controls->Add(layoutPantalla);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarPlaylistsEnTabla();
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
		layoutFiltro->ColumnCount = 4;
		layoutFiltro->RowCount = 1;
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 118));
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 118));
		layoutFiltro->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 168));
		layoutFiltro->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));

		this->textBoxFiltroCancionesPlaylist = crearCajaTextoBase();
		this->textBoxFiltroCancionesPlaylist->Dock = DockStyle::Fill;
		this->textBoxFiltroCancionesPlaylist->Margin = System::Windows::Forms::Padding(0, 2, 14, 0);

		this->buttonFiltrarCancionesPlaylist = crearBotonAccion(L"Filtrar", gcnew System::EventHandler(this, &MainForm::buttonFiltrarCancionesPlaylist_Click), true);
		this->buttonFiltrarCancionesPlaylist->Dock = DockStyle::Fill;
		this->buttonFiltrarCancionesPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 10, 0);

		this->buttonLimpiarCancionesPlaylist = crearBotonAccion(L"Limpiar", gcnew System::EventHandler(this, &MainForm::buttonLimpiarCancionesPlaylist_Click), false);
		this->buttonLimpiarCancionesPlaylist->Dock = DockStyle::Fill;
		this->buttonLimpiarCancionesPlaylist->Margin = System::Windows::Forms::Padding(0, 0, 10, 0);

		this->buttonVolverPlaylists = crearBotonAccion(L"Volver a playlists", gcnew System::EventHandler(this, &MainForm::buttonVolverPlaylists_Click), false);
		this->buttonVolverPlaylists->Dock = DockStyle::Fill;
		this->buttonVolverPlaylists->Margin = System::Windows::Forms::Padding(0);

		layoutFiltro->Controls->Add(this->textBoxFiltroCancionesPlaylist, 0, 0);
		layoutFiltro->Controls->Add(this->buttonFiltrarCancionesPlaylist, 1, 0);
		layoutFiltro->Controls->Add(this->buttonLimpiarCancionesPlaylist, 2, 0);
		layoutFiltro->Controls->Add(this->buttonVolverPlaylists, 3, 0);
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
		this->buttonAgregarCancionPlaylist->Size = System::Drawing::Size(180, 34);
		panelAgregarAccion->Controls->Add(this->buttonAgregarCancionPlaylist);

		this->labelEstadoAgregarCancionesPlaylist = gcnew Label();
		this->labelEstadoAgregarCancionesPlaylist->AutoSize = false;
		this->labelEstadoAgregarCancionesPlaylist->Location = System::Drawing::Point(196, 10);
		this->labelEstadoAgregarCancionesPlaylist->Size = System::Drawing::Size(560, 28);
		this->labelEstadoAgregarCancionesPlaylist->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);
		this->labelEstadoAgregarCancionesPlaylist->ForeColor = Color::FromArgb(180, 188, 188);
		this->labelEstadoAgregarCancionesPlaylist->Text = L"Selecciona una cancion para agregar.";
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

		this->buttonReproducirFavorito = crearBotonAccion(L"Reproducir favorita seleccionada", gcnew System::EventHandler(this, &MainForm::buttonReproducirFavorito_Click), false);
		this->buttonReproducirFavorito->Location = System::Drawing::Point(0, 10);
		this->buttonReproducirFavorito->Size = System::Drawing::Size(260, 34);
		this->buttonAgregarColaFavorito = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaFavorito_Click), false);
		this->buttonAgregarColaFavorito->Location = System::Drawing::Point(276, 10);
		this->buttonAgregarColaFavorito->Size = System::Drawing::Size(150, 34);
		panelAcciones->Controls->Add(this->buttonReproducirFavorito);
		panelAcciones->Controls->Add(this->buttonAgregarColaFavorito);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewFavoritos = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewFavoritos);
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

		Panel^ panelResumen = gcnew Panel();
		panelResumen->Dock = DockStyle::Top;
		panelResumen->Height = 54;
		panelResumen->BackColor = Color::FromArgb(24, 32, 32);
		panelResumen->BorderStyle = BorderStyle::FixedSingle;
		panelResumen->Padding = System::Windows::Forms::Padding(18, 12, 18, 12);

		Label^ labelResumen = gcnew Label();
		labelResumen->Dock = DockStyle::Fill;
		labelResumen->Font = gcnew Drawing::Font(L"Segoe UI Semibold", 11);
		labelResumen->ForeColor = Color::FromArgb(0, 245, 200);
		labelResumen->Text = L"Top canciones mas reproducidas";
		labelResumen->TextAlign = ContentAlignment::MiddleLeft;
		panelResumen->Controls->Add(labelResumen);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 56;

		this->buttonActualizarRanking = crearBotonAccion(L"Actualizar ranking", gcnew System::EventHandler(this, &MainForm::buttonActualizarRanking_Click), true);
		this->buttonActualizarRanking->Location = System::Drawing::Point(0, 10);
		this->buttonActualizarRanking->Size = System::Drawing::Size(180, 34);

		this->buttonReproducirRanking = crearBotonAccion(L"Reproducir seleccionada", gcnew System::EventHandler(this, &MainForm::buttonReproducirRanking_Click), false);
		this->buttonReproducirRanking->Location = System::Drawing::Point(196, 10);
		this->buttonReproducirRanking->Size = System::Drawing::Size(220, 34);

		this->buttonAgregarColaRanking = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaRanking_Click), false);
		this->buttonAgregarColaRanking->Location = System::Drawing::Point(432, 10);
		this->buttonAgregarColaRanking->Size = System::Drawing::Size(170, 34);

		panelAcciones->Controls->Add(this->buttonActualizarRanking);
		panelAcciones->Controls->Add(this->buttonReproducirRanking);
		panelAcciones->Controls->Add(this->buttonAgregarColaRanking);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Fill;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewRanking = gcnew DataGridView();
		configurarTablaRanking(this->dataGridViewRanking);
		this->dataGridViewRanking->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::dataGridViewCanciones_CellDoubleClick);
		panelTabla->Controls->Add(this->dataGridViewRanking);

		raiz->Controls->Add(panelTabla);
		raiz->Controls->Add(panelAcciones);
		raiz->Controls->Add(panelResumen);
		raiz->Controls->Add(encabezado);
		this->panelContenido->Controls->Add(raiz);

		cargarRankingEnTabla();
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
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 60));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 40));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
		layoutPrincipal->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 60));

		Panel^ panelFiltros = gcnew Panel();
		panelFiltros->BackColor = Color::FromArgb(24, 32, 32);
		panelFiltros->BorderStyle = BorderStyle::FixedSingle;
		panelFiltros->Dock = DockStyle::Fill;
		panelFiltros->Margin = System::Windows::Forms::Padding(0, 0, 0, 14);
		panelFiltros->Padding = System::Windows::Forms::Padding(14, 10, 14, 10);

		TableLayoutPanel^ layoutFiltros = gcnew TableLayoutPanel();
		layoutFiltros->Dock = DockStyle::Fill;
		layoutFiltros->ColumnCount = 2;
		layoutFiltros->RowCount = 1;
		layoutFiltros->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
		layoutFiltros->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 150));

		FlowLayoutPanel^ flujoFiltros = gcnew FlowLayoutPanel();
		flujoFiltros->Dock = DockStyle::Left;
		flujoFiltros->WrapContents = false;
		flujoFiltros->AutoSize = true;
		flujoFiltros->Margin = System::Windows::Forms::Padding(0);
		flujoFiltros->Padding = System::Windows::Forms::Padding(0);

		this->buttonRecomendadasParaMi = crearBotonAccion(L"Para ti", gcnew System::EventHandler(this, &MainForm::buttonRecomendadasParaMi_Click), true);
		this->buttonRecomendadasParaMi->Size = System::Drawing::Size(138, 36);
		this->buttonRecomendadasParaMi->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonDescubrimientoRecomendacion = crearBotonAccion(L"Descubrimiento", gcnew System::EventHandler(this, &MainForm::buttonDescubrimientoRecomendacion_Click), false);
		this->buttonDescubrimientoRecomendacion->Size = System::Drawing::Size(174, 36);
		this->buttonDescubrimientoRecomendacion->Margin = System::Windows::Forms::Padding(0);

		this->buttonActualizarRecomendaciones = crearBotonAccion(L"Actualizar", gcnew System::EventHandler(this, &MainForm::buttonActualizarRecomendaciones_Click), false);
		this->buttonActualizarRecomendaciones->Dock = DockStyle::Fill;
		this->buttonActualizarRecomendaciones->Margin = System::Windows::Forms::Padding(0, 0, 0, 2);

		flujoFiltros->Controls->Add(this->buttonRecomendadasParaMi);
		flujoFiltros->Controls->Add(this->buttonDescubrimientoRecomendacion);
		layoutFiltros->Controls->Add(flujoFiltros, 0, 0);
		layoutFiltros->Controls->Add(this->buttonActualizarRecomendaciones, 1, 0);
		panelFiltros->Controls->Add(layoutFiltros);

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
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Fill;

		TableLayoutPanel^ layoutAcciones = gcnew TableLayoutPanel();
		layoutAcciones->Dock = DockStyle::Fill;
		layoutAcciones->ColumnCount = 3;
		layoutAcciones->RowCount = 1;
		layoutAcciones->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 188));
		layoutAcciones->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 184));
		layoutAcciones->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 148));
		layoutAcciones->Padding = System::Windows::Forms::Padding(0, 12, 0, 0);

		this->buttonReproducirRecomendacion = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirRecomendacion_Click), true);
		this->buttonReproducirRecomendacion->Dock = DockStyle::Fill;
		this->buttonReproducirRecomendacion->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonAgregarColaRecomendacion = crearBotonAccion(L"Agregar a cola", gcnew System::EventHandler(this, &MainForm::buttonAgregarColaRecomendacion_Click), false);
		this->buttonAgregarColaRecomendacion->Dock = DockStyle::Fill;
		this->buttonAgregarColaRecomendacion->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

		this->buttonFavoritoRecomendacion = crearBotonAccion(L"Favorito", gcnew System::EventHandler(this, &MainForm::buttonFavoritoRecomendacion_Click), false);
		this->buttonFavoritoRecomendacion->Dock = DockStyle::Fill;
		this->buttonFavoritoRecomendacion->Margin = System::Windows::Forms::Padding(0);

		layoutAcciones->Controls->Add(this->buttonReproducirRecomendacion, 0, 0);
		layoutAcciones->Controls->Add(this->buttonAgregarColaRecomendacion, 1, 0);
		layoutAcciones->Controls->Add(this->buttonFavoritoRecomendacion, 2, 0);
		panelAcciones->Controls->Add(layoutAcciones);

		this->dataGridViewRecomendaciones = gcnew DataGridView();
		configurarTablaRecomendaciones(this->dataGridViewRecomendaciones);
		this->dataGridViewRecomendaciones->Columns[L"colTitulo"]->FillWeight = 18;
		this->dataGridViewRecomendaciones->Columns[L"colArtista"]->FillWeight = 16;
		this->dataGridViewRecomendaciones->Columns[L"colAlbum"]->FillWeight = 15;
		this->dataGridViewRecomendaciones->Columns[L"colGenero"]->FillWeight = 10;
		this->dataGridViewRecomendaciones->Columns[L"colDuracion"]->FillWeight = 8;
		this->dataGridViewRecomendaciones->Columns[L"colReproducciones"]->FillWeight = 12;
		this->dataGridViewRecomendaciones->Columns[L"colFavorito"]->FillWeight = 9;
		this->dataGridViewRecomendaciones->Columns[L"colMotivo"]->FillWeight = 24;
		this->dataGridViewRecomendaciones->Columns[L"colDuracion"]->MinimumWidth = 88;
		this->dataGridViewRecomendaciones->Columns[L"colReproducciones"]->MinimumWidth = 124;
		this->dataGridViewRecomendaciones->Columns[L"colFavorito"]->MinimumWidth = 96;
		this->dataGridViewRecomendaciones->Columns[L"colMotivo"]->MinimumWidth = 190;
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

	System::Void MainForm::buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirSiguienteDesdeCola();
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
		cargarBusquedaEnTabla(obtenerTextoSeguro(this->textBoxBusquedaGeneral));
	}

	System::Void MainForm::buttonLimpiarGeneral_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->textBoxBusquedaGeneral != nullptr)
		{
			this->textBoxBusquedaGeneral->Text = String::Empty;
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

	System::Void MainForm::buttonCrearPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr)
		{
			return;
		}

		const std::string nombre = obtenerTextoSeguro(this->textBoxNombrePlaylist);
		const std::string descripcion = obtenerTextoSeguro(this->textBoxDescripcionPlaylist);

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

		if (this->textBoxDescripcionPlaylist != nullptr)
		{
			this->textBoxDescripcionPlaylist->Text = String::Empty;
		}

		::Playlist* playlistCreada = this->gestor->buscarPlaylistPorNombre(nombre);
		if (playlistCreada != nullptr)
		{
			this->codigoPlaylistActiva = convertirAStringClr(playlistCreada->getCodigo());
		}

		cargarPlaylistsEnTabla();
	}

	System::Void MainForm::buttonFiltrarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		cargarCancionesDisponiblesPlaylistEnTabla(obtenerTextoSeguro(this->textBoxFiltroCancionesPlaylist));
	}

	System::Void MainForm::buttonLimpiarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->textBoxFiltroCancionesPlaylist != nullptr)
		{
			this->textBoxFiltroCancionesPlaylist->Text = String::Empty;
		}

		cargarCancionesDisponiblesPlaylistEnTabla(std::string());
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
		cargarRankingEnTabla();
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
		if (this->gestor != nullptr)
		{
			this->gestor->construirGrafoRecomendaciones();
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
		if (!this->reproduciendo || this->duracionActual <= 0)
		{
			return;
		}

		++this->progresoActual;

		if (this->progresoActual > this->duracionActual)
		{
			this->progresoActual = this->duracionActual;
		}

		this->progressBarReproduccion->Value = this->progresoActual;

		if (this->progresoActual >= this->duracionActual)
		{
			this->timerReproduccion->Stop();
			this->reproduciendo = false;

			if (this->gestor != nullptr && this->gestor->obtenerColaReproduccion().contar() > 0)
			{
				reproducirSiguienteDesdeCola();
				return;
			}

			detenerReproduccion();
		}
	}

	System::Void MainForm::MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
	{
		if (this->gestor != nullptr)
		{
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
}
