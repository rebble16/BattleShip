#pragma once
#include"Player.h"
//РЕАЛИЗОВАТЬ "УМНОГО" БОТА,КОТОРЫЙ БУДЕТ ПРИ ПОПАДАНИИ ПЫТАТЬСЯ УНИЧТОЖИТЬ КОРАБЛЬ
class Bot :public Player
{
private:
	int first_y_shot, first_x_shot;
	int last_y_shot, last_x_shot;//последние координаты попадания
	bool isHunting;//режим охоты
	int huntDir;//направление охоты

public:
	Bot():Player(),first_y_shot(0),first_x_shot(0),last_y_shot(0),last_x_shot(0),isHunting(false),huntDir(-1){}
	bool CreateShot(Player& obj);
	bool TakeShot(int y, int x, Player& obj);
	bool IsValidShot(int y, int x, Player& obj);
};