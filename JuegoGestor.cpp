#pragma once
#include "pch.h"
#include "JuegoGestor.h"

void JuegoGestor::createCazaFantasmas(int x, int y, int Speed, int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale) {
	cazafantasmas = new CazaFantasmas(x, y, Speed, WidthSpriteSheet, HeightSpriteSheet, Rows, Columns, Scale);
};

void JuegoGestor::moveCazaFantasmas(Directions keyPressed) {
	cazafantasmas->move(keyPressed, widthScreen, heightScreen);
};

void JuegoGestor::drawCazaFantasmas(Graphics^ g, Bitmap^ cazaFanta) {
	cazafantasmas->draw(g, cazaFanta);
};

void JuegoGestor::createShoot(int WidthSpriteSheet, int HeightSpriteSheet) {
	rayos.push_back(new RayoProtones(
		cazafantasmas->getCenterX(),
		cazafantasmas->getCenterY(),
		cazafantasmas->getSpeed(),
		WidthSpriteSheet, HeightSpriteSheet, 1, 1, 
		cazafantasmas->getScale(),
		cazafantasmas->getIndexY()
	));
};

void JuegoGestor::moveAllShoots() {
	if (rayos.empty()) return;

	for (int i = (int)rayos.size() - 1; i >= 0; i--) { 
		rayos[i]->move();
		
		if (rayos[i]->IsBallOutsideScreen(widthScreen, heightScreen)) {
			delete rayos[i];
			rayos.erase(rayos.begin() + i);
		} 
	}
};

void JuegoGestor::drawAllShoots(Graphics^ g, Bitmap^ image) {
	if (rayos.empty()) return;
	
	for (int i = 0; i < (int)rayos.size() - 1; i++) rayos[i]->draw(g, image);
};


void JuegoGestor::createEntidades(int WidthSpriteSheet, int HeightSpriteSheet) {
	for (int i = 0; i < (int)cantidadEntidades; i++) {
		int px = rand() % (widthScreen - entidades[i]->getModifiedWidthFrame());
		int py = rand() % (heightScreen - entidades[i]->getModifiedHeightFrame());

		entidades.push_back(new Entidades(
			py, px,
			cazafantasmas->getSpeed() * 2,
			WidthSpriteSheet, HeightSpriteSheet, 4, 3,
			cazafantasmas->getScale()
		));
	}
}; 

void JuegoGestor::moveAllEntidades() {
	if (entidades.empty()) return;

	for (int i = (int)entidades.size() - 1; i >= 0; i--) {
		entidades[i]->move(widthScreen, heightScreen);
	}
};

void JuegoGestor::drawAllEntidades(Graphics^ g, Bitmap^ fantasma, Bitmap^ murcielago) {
	if (entidades.empty()) return;

	for (int i = 0; i < (int)entidades.size() - 1; i++) {
		if (entidades[i]->getAlineacion() == ALINEACION::horizontal) entidades[i]->draw(g, fantasma);
		if (entidades[i]->getAlineacion() == ALINEACION::vertical) entidades[i]->draw(g, murcielago);
	}
};