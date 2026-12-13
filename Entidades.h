#pragma once
#include "Sprite.h"
#include <cstdlib>

enum ALINEACION { horizontal, vertical };

class Entidades : public Sprite {
public:
	Entidades(int x, int y, int Speed, int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale) :
		Sprite(x, y, Speed, WidthSpriteSheet, HeightSpriteSheet, Rows, Columns, Scale) {
		if (rand() % 1 == 0) { alineacion = ALINEACION::horizontal; dx = 1; }
		else { alineacion = ALINEACION::vertical; dy = 1; }
	};
	~Entidades() {};

	ALINEACION getAlineacion() { return alineacion; }

	void move(int widhtScreen, int heightScreen) {
		x += dx * speed; 
		y += dy * speed; 
		
		//limites con rebote
		if (x < 0) { x = 0; dx = 1; } 
		if (y < 0) { y = 0; dy = 1; }
		if (x > widhtScreen - (widthFrame * scale)) { x = widhtScreen - (widthFrame * scale); dx = -1; }
		if (y > heightScreen - (heightFrame * scale)) { y = heightScreen - (heightFrame * scale); dy = -1; }

		animate();
	};

	void animate() {
		if (alineacion == ALINEACION::horizontal) {
			if (dx > 0) indexY = 2; 
			else indexY = 1;
		}
		else if (alineacion == ALINEACION::vertical) {
			if (dy > 0) indexY = 0;
			else indexY = 3;
		}

		indexX++;
		if (indexX >= columns) indexX = 0;
	}
private:
	ALINEACION alineacion;
};
