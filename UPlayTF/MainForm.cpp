#include "MainForm.h"

#include <msclr/marshal_cppstd.h>

namespace UPlayTF {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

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

		array<Button^>^ botones = {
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
			this->buttonPlayPause->Text = this->reproduccionActiva ? L"Pausa" : L"Play";
		}
		else
		{
			this->labelEstadoReproductor->Text = L"No hay cancion reproduciendose";
			this->buttonPlayPause->Text = L"Play";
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

		actualizarEstadoReproductor();
	}

	void MainForm::reiniciarControlesDinamicos()
	{
		this->textBoxBusquedaCatalogo = nullptr;
		this->buttonBuscarCatalogo = nullptr;
		this->buttonLimpiarCatalogo = nullptr;
		this->buttonReproducirCatalogo = nullptr;
		this->buttonFavoritoCatalogo = nullptr;
		this->dataGridViewCatalogo = nullptr;
		this->textBoxBusquedaGeneral = nullptr;
		this->buttonBuscarGeneral = nullptr;
		this->buttonReproducirBusqueda = nullptr;
		this->dataGridViewBuscar = nullptr;
		this->buttonReproducirFavorito = nullptr;
		this->dataGridViewFavoritos = nullptr;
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
	}

	void MainForm::agregarCancionATabla(DataGridView^ tabla, const ::Cancion& cancion)
	{
		if (tabla == nullptr)
		{
			return;
		}

		const int indiceFila = tabla->Rows->Add();
		DataGridViewRow^ fila = tabla->Rows[indiceFila];
		fila->Cells[L"colCodigo"]->Value = convertirAStringClr(cancion.getCodigo());
		fila->Cells[L"colTitulo"]->Value = convertirAStringClr(cancion.getTitulo());
		fila->Cells[L"colArtista"]->Value = convertirAStringClr(cancion.getArtista());
		fila->Cells[L"colAlbum"]->Value = convertirAStringClr(cancion.getAlbum());
		fila->Cells[L"colGenero"]->Value = convertirAStringClr(cancion.getGenero());
		fila->Cells[L"colDuracion"]->Value = convertirAStringClr(cancion.convertirDuracionTexto());
		fila->Cells[L"colReproducciones"]->Value = System::Convert::ToString(cancion.getReproducciones());
		fila->Cells[L"colFavorito"]->Value = cancion.getEsFavorita() ? L"Si" : L"No";
	}

	void MainForm::poblarTablaCanciones(DataGridView^ tabla, ListaSimple<::Cancion>& lista)
	{
		if (tabla == nullptr)
		{
			return;
		}

		tabla->Rows->Clear();

		for (int indice = 0; indice < lista.contar(); ++indice)
		{
			::Cancion* cancion = lista.obtenerPorPosicion(indice);
			if (cancion != nullptr)
			{
				agregarCancionATabla(tabla, *cancion);
			}
		}
	}

	void MainForm::cargarCatalogoEnTabla(const std::string& filtro)
	{
		if (this->gestor == nullptr || this->dataGridViewCatalogo == nullptr)
		{
			return;
		}

		if (filtro.empty())
		{
			ListaSimple<::Cancion>& canciones = this->gestor->obtenerCanciones();
			poblarTablaCanciones(this->dataGridViewCatalogo, canciones);
			return;
		}

		ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesPorTexto(filtro);
		poblarTablaCanciones(this->dataGridViewCatalogo, resultados);
	}

	void MainForm::cargarBusquedaEnTabla(const std::string& filtro)
	{
		if (this->gestor == nullptr || this->dataGridViewBuscar == nullptr)
		{
			return;
		}

		ListaSimple<::Cancion> resultados = this->gestor->buscarCancionesPorTexto(filtro);
		poblarTablaCanciones(this->dataGridViewBuscar, resultados);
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
			this->reproduccionActiva = true;
			this->buttonPlayPause->Text = L"Pausa";
			this->progressBarReproduccion->Value = 12;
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

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Buscar",
			L"Busca por titulo, artista, album o genero usando el gestor musical actual."
		);
		this->panelContenido->Controls->Add(encabezado);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 64;

		this->textBoxBusquedaGeneral = crearCajaTextoBase();
		this->textBoxBusquedaGeneral->Location = System::Drawing::Point(0, 12);
		this->buttonBuscarGeneral = crearBotonAccion(L"Buscar", gcnew System::EventHandler(this, &MainForm::buttonBuscarGeneral_Click), true);
		this->buttonBuscarGeneral->Location = System::Drawing::Point(280, 10);
		this->buttonReproducirBusqueda = crearBotonAccion(L"Reproducir", gcnew System::EventHandler(this, &MainForm::buttonReproducirBusqueda_Click), false);
		this->buttonReproducirBusqueda->Location = System::Drawing::Point(440, 10);

		panelAcciones->Controls->Add(this->textBoxBusquedaGeneral);
		panelAcciones->Controls->Add(this->buttonBuscarGeneral);
		panelAcciones->Controls->Add(this->buttonReproducirBusqueda);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Top;
		panelTabla->Height = 420;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewBuscar = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewBuscar);
		panelTabla->Controls->Add(this->dataGridViewBuscar);

		this->panelContenido->Controls->Add(panelTabla);
		this->panelContenido->Controls->Add(panelAcciones);

		cargarBusquedaEnTabla(std::string());

		panelTabla->BringToFront();
		panelAcciones->BringToFront();
		encabezado->BringToFront();
	}

	void MainForm::mostrarCatalogo()
	{
		actualizarBotonActivo(this->buttonCatalogo);
		limpiarPanelContenido();

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Catalogo",
			L"Canciones reales de prueba cargadas desde el gestor musical interno."
		);
		this->panelContenido->Controls->Add(encabezado);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 96;

		this->textBoxBusquedaCatalogo = crearCajaTextoBase();
		this->textBoxBusquedaCatalogo->Location = System::Drawing::Point(0, 12);
		this->buttonBuscarCatalogo = crearBotonAccion(L"Buscar", gcnew System::EventHandler(this, &MainForm::buttonBuscarCatalogo_Click), true);
		this->buttonBuscarCatalogo->Location = System::Drawing::Point(280, 10);
		this->buttonLimpiarCatalogo = crearBotonAccion(L"Limpiar", gcnew System::EventHandler(this, &MainForm::buttonLimpiarCatalogo_Click), false);
		this->buttonLimpiarCatalogo->Location = System::Drawing::Point(440, 10);
		this->buttonReproducirCatalogo = crearBotonAccion(L"Reproducir seleccionada", gcnew System::EventHandler(this, &MainForm::buttonReproducirCatalogo_Click), false);
		this->buttonReproducirCatalogo->Location = System::Drawing::Point(0, 50);
		this->buttonReproducirCatalogo->Size = System::Drawing::Size(220, 34);
		this->buttonFavoritoCatalogo = crearBotonAccion(L"Agregar/Quitar favorito", gcnew System::EventHandler(this, &MainForm::buttonFavoritoCatalogo_Click), false);
		this->buttonFavoritoCatalogo->Location = System::Drawing::Point(236, 50);
		this->buttonFavoritoCatalogo->Size = System::Drawing::Size(220, 34);

		panelAcciones->Controls->Add(this->textBoxBusquedaCatalogo);
		panelAcciones->Controls->Add(this->buttonBuscarCatalogo);
		panelAcciones->Controls->Add(this->buttonLimpiarCatalogo);
		panelAcciones->Controls->Add(this->buttonReproducirCatalogo);
		panelAcciones->Controls->Add(this->buttonFavoritoCatalogo);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Top;
		panelTabla->Height = 440;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewCatalogo = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewCatalogo);
		panelTabla->Controls->Add(this->dataGridViewCatalogo);

		this->panelContenido->Controls->Add(panelTabla);
		this->panelContenido->Controls->Add(panelAcciones);

		cargarCatalogoEnTabla(std::string());

		panelTabla->BringToFront();
		panelAcciones->BringToFront();
		encabezado->BringToFront();
	}

	void MainForm::mostrarBiblioteca()
	{
		actualizarBotonActivo(this->buttonBiblioteca);
		mostrarPantallaSimple(
			L"Tu Biblioteca",
			L"Espacio central para reunir canciones guardadas, albumes y artistas favoritos.",
			L"Placeholder de biblioteca.\n\nAqui se mostraran tus elementos guardados y accesos por categoria."
		);
	}

	void MainForm::mostrarPlaylists()
	{
		actualizarBotonActivo(this->buttonPlaylists);
		mostrarPantallaSimple(
			L"Playlists",
			L"Base preparada para listar, crear y organizar playlists del unico usuario activo.",
			L"Placeholder de playlists.\n\nMas adelante veras aqui las listas personales de Samuel Rodriguez."
		);
	}

	void MainForm::mostrarFavoritos()
	{
		actualizarBotonActivo(this->buttonFavoritos);
		limpiarPanelContenido();

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Favoritos",
			L"Lista actual de canciones marcadas como favoritas desde el catalogo."
		);
		this->panelContenido->Controls->Add(encabezado);

		Panel^ panelAcciones = gcnew Panel();
		panelAcciones->Dock = DockStyle::Top;
		panelAcciones->Height = 56;

		this->buttonReproducirFavorito = crearBotonAccion(L"Reproducir favorita seleccionada", gcnew System::EventHandler(this, &MainForm::buttonReproducirFavorito_Click), false);
		this->buttonReproducirFavorito->Location = System::Drawing::Point(0, 10);
		this->buttonReproducirFavorito->Size = System::Drawing::Size(260, 34);
		panelAcciones->Controls->Add(this->buttonReproducirFavorito);

		Panel^ panelTabla = gcnew Panel();
		panelTabla->BackColor = Color::FromArgb(24, 32, 32);
		panelTabla->BorderStyle = BorderStyle::FixedSingle;
		panelTabla->Dock = DockStyle::Top;
		panelTabla->Height = 420;
		panelTabla->Padding = System::Windows::Forms::Padding(18);

		this->dataGridViewFavoritos = gcnew DataGridView();
		configurarTablaCanciones(this->dataGridViewFavoritos);
		panelTabla->Controls->Add(this->dataGridViewFavoritos);

		this->panelContenido->Controls->Add(panelTabla);
		this->panelContenido->Controls->Add(panelAcciones);

		cargarFavoritosEnTabla();

		panelTabla->BringToFront();
		panelAcciones->BringToFront();
		encabezado->BringToFront();
	}

	void MainForm::mostrarRanking()
	{
		actualizarBotonActivo(this->buttonRanking);
		mostrarPantallaSimple(
			L"Ranking",
			L"Vista inicial para mostrar tops personales y clasificaciones simuladas.",
			L"Placeholder de ranking.\n\nAqui apareceran las canciones y playlists con mayor reproduccion."
		);
	}

	void MainForm::mostrarRecomendaciones()
	{
		actualizarBotonActivo(this->buttonRecomendaciones);
		mostrarPantallaSimple(
			L"Recomendaciones",
			L"Zona para sugerencias inteligentes dentro del dataset interno, sin APIs externas.",
			L"Placeholder de recomendaciones.\n\nAqui se mostraran sugerencias para explorar nuevo contenido."
		);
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

		this->reproduccionActiva = !this->reproduccionActiva;
		this->buttonPlayPause->Text = this->reproduccionActiva ? L"Pausa" : L"Play";

		if (this->reproduccionActiva && this->progressBarReproduccion->Value <= 90)
		{
			this->progressBarReproduccion->Value += 10;
		}
	}

	System::Void MainForm::buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->gestor == nullptr || !this->gestor->existeCancionActual())
		{
			return;
		}

		int nuevoValor = this->progressBarReproduccion->Value + 18;
		this->progressBarReproduccion->Value = nuevoValor > 100 ? 0 : nuevoValor;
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

	System::Void MainForm::buttonReproducirCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewCatalogo);
	}

	System::Void MainForm::buttonFavoritoCatalogo_Click(System::Object^ sender, System::EventArgs^ e)
	{
		alternarFavoritoSeleccionado(this->dataGridViewCatalogo);
	}

	System::Void MainForm::buttonBuscarGeneral_Click(System::Object^ sender, System::EventArgs^ e)
	{
		cargarBusquedaEnTabla(obtenerTextoSeguro(this->textBoxBusquedaGeneral));
	}

	System::Void MainForm::buttonReproducirBusqueda_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewBuscar);
	}

	System::Void MainForm::buttonReproducirFavorito_Click(System::Object^ sender, System::EventArgs^ e)
	{
		reproducirCancionSeleccionada(this->dataGridViewFavoritos);
	}
}
