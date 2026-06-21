#pragma once
#include "MainForm.h"
namespace UPlayTF {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for SplashForm
	/// </summary>
	public ref class SplashForm : public System::Windows::Forms::Form
	{
	public:
		SplashForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~SplashForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ button1;
	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(32, 92);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(240, 40);
			this->button1->TabIndex = 0;
			this->button1->Text = L"Continuar como Samuel Rodriguez";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &SplashForm::button1_Click);
			// 
			// SplashForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(304, 226);
			this->Controls->Add(this->button1);
			this->Name = L"SplashForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UPlay";
			this->ResumeLayout(false);

		}
#pragma endregion
	


	private: System::Void cerrarAplicacion(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e)
	{
		this->Close();
	}

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {

		MainForm^ main = gcnew MainForm();
		main->FormClosed += gcnew FormClosedEventHandler(this, &SplashForm::cerrarAplicacion);
		main->Show();
		this->Hide();
	}

	};
}
