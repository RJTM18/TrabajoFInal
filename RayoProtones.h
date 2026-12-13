#pragma once
#include "Sprite.h"

class RayoProtones : public Sprite {
public:
	RayoProtones(int centroX, int centroY, int Speed, 
		int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale, 
		int orientacionCazadorY) : Sprite(centroX, centroY, Speed, WidthSpriteSheet, HeightSpriteSheet, Rows, Columns, Scale){
		if (orientacionCazadorY == 0) dy = 1; //abajo
		if (orientacionCazadorY == 1) dx = -1; //izquierda
		if (orientacionCazadorY == 2) dx = 1; //derecha
		if (orientacionCazadorY == 3) dy = -1; //arriba
	};
	~RayoProtones() {};

	void move() {
		x += dx * speed;
		y += dy * speed;
	};

	bool IsBallOutsideScreen(int widhtScreen, int HeightScreen) {
		return x < 0 || y < 0 || x > widhtScreen - (widthFrame * scale) || y > HeightScreen - (heightFrame * scale);
	};


};
