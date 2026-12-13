#pragma once
#include "Sprite.h"

class CazaFantasmas : public Sprite {
public:
	CazaFantasmas(int x, int y, int Speed, int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale) :
		Sprite(x, y, Speed, WidthSpriteSheet, HeightSpriteSheet, Rows, Columns, Scale) {};
	~CazaFantasmas() {};

	void move(Directions keyPressed, int widthScreen, int HeightScreen) {
		dx = dy = 0;

		if (keyPressed == Directions::Up)		dy = -1;
		if (keyPressed == Directions::Down)		dy = 1;
		if (keyPressed == Directions::Left)		dx = -1;
		if (keyPressed == Directions::Right)	dx = 1;

		x += speed * dx;
		y += speed * dy;

		//limits

		if (x < 0) x = 0;
		if (y < 0) y = 0;
		if (x > widthScreen - (widthFrame * scale)) x = widthScreen - (widthFrame * scale);
		if (y > HeightScreen - (heightFrame * scale)) y = HeightScreen - (heightFrame * scale);

		animateWalking(keyPressed);
	};

	void animateWalking(Directions keyPressed) {
		if (keyPressed == Directions::Up)		indexY = 3;
		if (keyPressed == Directions::Down)		indexY = 0;
		if (keyPressed == Directions::Left)		indexY = 1;
		if (keyPressed == Directions::Right)	indexY = 2;

		if (keyPressed != Directions::None) {
			indexX++;
			if (indexX >= columns) indexX = 0;
		}
	};

};

