#pragma once
#include "pch.h"
#include "CazaFantasmas.h"
#include "RayoProtones.h"
#include "Entidades.h"

class JuegoGestor {
public:
	JuegoGestor(int WidthScreen, int HeightScreen) : widthScreen(WidthScreen), heightScreen(HeightScreen), cazafantasmas(nullptr) {};
	~JuegoGestor() {
		delete cazafantasmas;
		for (int i = 0; i < (int)rayos.size() - 1; i++) delete rayos[i];
		for (int i = 0; i < cantidadEntidades - 1; i++) delete entidades[i];

	};

	void createCazaFantasmas(int x, int y, int Speed, int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale);
	void moveCazaFantasmas(Directions keyPressed);
	void drawCazaFantasmas(Graphics^ g, Bitmap^ cazaFanta);

	void createShoot(int WidthSpriteSheet, int HeightSpriteSheet);
	void moveAllShoots();
	void drawAllShoots(Graphics^ g, Bitmap^ image);

	void createEntidades(int WidthSpriteSheet, int HeightSpriteSheet);
	void moveAllEntidades();
	void drawAllEntidades(Graphics^ g, Bitmap^ fantasma, Bitmap^ murcielago);

private:
	int widthScreen, heightScreen;

	CazaFantasmas* cazafantasmas;
	std::vector<RayoProtones*> rayos;
	std::vector<Entidades*> entidades;

	int cantidadEntidades;
};
