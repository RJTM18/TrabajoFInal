#pragma once

using namespace System::Drawing;

enum Directions { None, Up, Down, Left, Right};

class Sprite {
public:
	Sprite(int x, int y, int Speed, int WidthSpriteSheet, int HeightSpriteSheet, int Rows, int Columns, int Scale) :
		x(x), y(y), speed(Speed), widthSpriteSheet(WidthSpriteSheet), heightSpriteSheet(HeightSpriteSheet),
		rows(Rows), columns(Columns), scale(Scale),
		widthFrame((int)(WidthSpriteSheet / columns)), heightFrame((int)(HeightSpriteSheet / rows)),
		dx(0), dy(0), indexX(0), indexY(0) {};
	~Sprite() {};

	void draw(Graphics^ g, Bitmap^ image) {
		Rectangle cut ( indexX * widthFrame, indexY * heightFrame, widthFrame, heightFrame );
		Rectangle destinyPaste ( x, y, widthFrame * scale, heightFrame * scale );

		g->DrawImage(image, destinyPaste, cut, GraphicsUnit::Pixel);
	};

	int getCenterX() { return x + (widthFrame * scale) / 2; }
	int getCenterY() { return y + (heightFrame * scale) / 2; }
	int getSpeed() { return speed; }
	int getScale() { return scale; }
	int getIndexY() { return indexY; }
	int getModifiedWidthFrame() { return widthFrame * scale; }
	int getModifiedHeightFrame() { return heightFrame * scale; }

protected:
	//sprites charts.
	int indexX, indexY;
	int widthSpriteSheet, heightSpriteSheet;
	int rows, columns;
	int widthFrame, heightFrame;
	int scale;

	//movement
	int x, y;
	int dx, dy;
	int speed;
};
