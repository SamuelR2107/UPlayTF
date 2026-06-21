#include "MainForm.h"

namespace UPlayTF {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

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

	void MainForm::actualizarBotonActivo(Button^ botonActivo)
	{
		for each (Button ^ boton in this->botonesSidebar)
		{
			bool esActivo = boton == botonActivo;
			boton->BackColor = esActivo ? Color::FromArgb(24, 32, 32) : Color::FromArgb(6, 10, 10);
			boton->ForeColor = esActivo ? Color::FromArgb(0, 245, 200) : Color::FromArgb(220, 227, 227);
		}
	}

	void MainForm::limpiarPanelContenido()
	{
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

	void MainForm::mostrarInicio()
	{
		actualizarBotonActivo(this->buttonInicio);
		limpiarPanelContenido();

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Bienvenido, Samuel Rodriguez",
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
		mostrarPantallaSimple(
			L"Buscar",
			L"Prepara el espacio donde luego viviran la busqueda, filtros y resultados.",
			L"Placeholder de busqueda.\n\nAqui se mostraran el cuadro de busqueda, sugerencias y resultados del catalogo."
		);
	}

	void MainForm::mostrarCatalogo()
	{
		actualizarBotonActivo(this->buttonCatalogo);
		limpiarPanelContenido();

		Panel^ encabezado = crearEncabezadoPantalla(
			L"Catalogo",
			L"Vista base para las canciones que luego se cargaran automaticamente desde el dataset interno."
		);
		this->panelContenido->Controls->Add(encabezado);

		Panel^ contenedorTabla = gcnew Panel();
		contenedorTabla->BackColor = Color::FromArgb(24, 32, 32);
		contenedorTabla->BorderStyle = BorderStyle::FixedSingle;
		contenedorTabla->Dock = DockStyle::Top;
		contenedorTabla->Height = 380;
		contenedorTabla->Padding = System::Windows::Forms::Padding(18);

		DataGridView^ tablaCatalogo = gcnew DataGridView();
		tablaCatalogo->AllowUserToAddRows = false;
		tablaCatalogo->AllowUserToDeleteRows = false;
		tablaCatalogo->AllowUserToResizeRows = false;
		tablaCatalogo->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		tablaCatalogo->BackgroundColor = Color::FromArgb(24, 32, 32);
		tablaCatalogo->BorderStyle = BorderStyle::None;
		tablaCatalogo->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::Single;
		tablaCatalogo->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(11, 15, 16);
		tablaCatalogo->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
		tablaCatalogo->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::FromArgb(11, 15, 16);
		tablaCatalogo->ColumnHeadersDefaultCellStyle->SelectionForeColor = Color::White;
		tablaCatalogo->ColumnHeadersHeight = 42;
		tablaCatalogo->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
		tablaCatalogo->DefaultCellStyle->BackColor = Color::FromArgb(24, 32, 32);
		tablaCatalogo->DefaultCellStyle->ForeColor = Color::FromArgb(220, 227, 227);
		tablaCatalogo->DefaultCellStyle->SelectionBackColor = Color::FromArgb(0, 120, 102);
		tablaCatalogo->DefaultCellStyle->SelectionForeColor = Color::White;
		tablaCatalogo->Dock = DockStyle::Fill;
		tablaCatalogo->EnableHeadersVisualStyles = false;
		tablaCatalogo->GridColor = Color::FromArgb(44, 60, 60);
		tablaCatalogo->MultiSelect = false;
		tablaCatalogo->ReadOnly = true;
		tablaCatalogo->RowHeadersVisible = false;
		tablaCatalogo->RowTemplate->Height = 34;
		tablaCatalogo->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

		tablaCatalogo->Columns->Add(L"colTitulo", L"Titulo");
		tablaCatalogo->Columns->Add(L"colArtista", L"Artista");
		tablaCatalogo->Columns->Add(L"colAlbum", L"Album");
		tablaCatalogo->Columns->Add(L"colDuracion", L"Duracion");
		tablaCatalogo->Columns->Add(L"colEstado", L"Estado");

		tablaCatalogo->Rows->Add(L"Placeholder 01", L"Artista demo", L"Album demo", L"03:25", L"Lista");
		tablaCatalogo->Rows->Add(L"Placeholder 02", L"Artista demo", L"Album demo", L"02:58", L"Listo para usar");
		tablaCatalogo->Rows->Add(L"Placeholder 03", L"Artista demo", L"Album demo", L"04:10", L"Vista preliminar");

		contenedorTabla->Controls->Add(tablaCatalogo);
		this->panelContenido->Controls->Add(contenedorTabla);

		contenedorTabla->BringToFront();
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
		mostrarPantallaSimple(
			L"Favoritos",
			L"Seccion reservada para canciones, albumes o playlists marcados como favoritos.",
			L"Placeholder de favoritos.\n\nEste panel reunira el contenido que marques como preferido."
		);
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
		this->reproduccionActiva = !this->reproduccionActiva;
		this->buttonPlayPause->Text = this->reproduccionActiva ? L"Pausa" : L"Play";

		if (this->reproduccionActiva && this->progressBarReproduccion->Value <= 90)
		{
			this->progressBarReproduccion->Value += 10;
		}
	}

	System::Void MainForm::buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e)
	{
		int nuevoValor = this->progressBarReproduccion->Value + 20;
		this->progressBarReproduccion->Value = nuevoValor > 100 ? 0 : nuevoValor;
	}
}
