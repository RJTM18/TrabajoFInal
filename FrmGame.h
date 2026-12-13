#pragma once
#include "JuegoGestor.h"

namespace TrabajoFInalRafael {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	public ref class FrmGame : public System::Windows::Forms::Form {
	public:
		FrmGame(void) {
			InitializeComponent();
			KeyPressed = Directions::None;
			gestor = nullptr;
		};

	protected:
		~FrmGame() {
			if (components) { delete components; }
			if (gestor != nullptr) delete gestor;
		};

	private:
		Bitmap^ cazaFantasmas;
		Bitmap^ fondoNivel1;
		Bitmap^ shoot;
		Bitmap^ murcielago;
		Bitmap^ fantasma;

		Directions KeyPressed;

		JuegoGestor* gestor;

	private: System::Windows::Forms::Panel^ pnlSprite;
	private: System::Windows::Forms::Timer^ timer1;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->pnlSprite = (gcnew System::Windows::Forms::Panel());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			// 
			// pnlSprite
			// 
			this->pnlSprite->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlSprite->Location = System::Drawing::Point(0, 0);
			this->pnlSprite->Name = L"pnlSprite";
			this->pnlSprite->Size = System::Drawing::Size(1522, 534);
			this->pnlSprite->TabIndex = 0;
			// 
			// timer1
			// 
			this->timer1->Tick += gcnew System::EventHandler(this, &FrmGame::timer1_tick);
			// 
			// FrmGame
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1522, 534);
			this->Controls->Add(this->pnlSprite);
			this->Name = L"FrmGame";
			this->Text = L"FrmGame";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Load += gcnew System::EventHandler(this, &FrmGame::FrmGame_Load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_KeyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_KeyUp);
			this->ResumeLayout(false);

		}
#pragma endregion
		private: Bitmap^ cargarImagen(String^ route);

		private: System::Void FrmGame_Load(System::Object^ sender, System::EventArgs^ e) {
			if (pnlSprite->Width < 0 || pnlSprite->Height < 0) return;
			gestor = new JuegoGestor(pnlSprite->Width, pnlSprite->Height);

			cazaFantasmas = cargarImagen("Sprite\\cazafantasmas.png");
			murcielago = cargarImagen("Sprite\\murcielago_02.png");
			fantasma = cargarImagen("Sprite\\fantasma_01.png");
			shoot = cargarImagen("Sprite\\rayo.png");
			fondoNivel1 = cargarImagen("Sprite\\fondo.png");

			gestor->createCazaFantasmas(
				pnlSprite->Width / 2 - 50, 0, /* speed */ 50,
				cazaFantasmas->Width, cazaFantasmas->Height, 4, 4, /* scale */ 2
			);

			gestor->createEntidades(murcielago->Width, murcielago->Height);

			timer1->Enabled = true;
		};

		private: System::Void timer1_tick(System::Object^ sender, System::EventArgs^ e) {
			if (gestor == nullptr) return;

			gestor->moveCazaFantasmas(KeyPressed);
			gestor->moveAllShoots();
			gestor->moveAllEntidades();

			Graphics^ canvas = pnlSprite->CreateGraphics();
			BufferedGraphics^ buffer = BufferedGraphicsManager::Current->Allocate(canvas, pnlSprite->ClientRectangle);
			buffer->Graphics->DrawImage(fondoNivel1, 0, 0, pnlSprite->Width, pnlSprite->Height);

			gestor->drawCazaFantasmas(buffer->Graphics, cazaFantasmas);
			gestor->drawAllShoots(buffer->Graphics, shoot);
			gestor->drawAllEntidades(buffer->Graphics, fantasma, murcielago);
			buffer->Render(canvas);

			delete buffer;
			delete canvas;
		};

		private: System::Void FrmGame_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	KeyPressed = Directions::Left;
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D)	KeyPressed = Directions::Right;
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	KeyPressed = Directions::Up;
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	KeyPressed = Directions::Down;

			if (e->KeyCode == Keys::Space) gestor->createShoot(shoot->Width, shoot->Height);
		};

		private: System::Void FrmGame_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	if (KeyPressed = Directions::Left)	{ KeyPressed = Directions::None; }
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D)	if (KeyPressed = Directions::Right) { KeyPressed = Directions::None; }
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	if (KeyPressed = Directions::Up)	{ KeyPressed = Directions::None; }
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	if (KeyPressed = Directions::Down)	{ KeyPressed = Directions::None; }
		};
	};
}
