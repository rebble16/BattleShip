#pragma once
#include<iostream>
#include<vector>
#include<cstdlib>
#include"Globals.h"
#include<ctime>
#include<Windows.h>
using namespace std;
class Player
{
protected:
	int linkor_counter = 0;
	int cruiser_counter[2]{ 0 };
;	int destroyer_counter[3]{ 0 };
	int boat_counter[4]{ 0 };
	int hit_counter;
	int shot_counter;
public:
	vector<Pos> ShipsCoord;//координаты кораблей
	char just_map[HEIGHT][WIDTH]=
	{ {' ',' ','A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',' '},
{' ','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#'},
{'0','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'1','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'2','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'3','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'4','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'5','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'6','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'7','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'8','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{'9','#',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ','#'},
{' ','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#','#'}
	};
	Player() {
		hit_counter = 0;
		shot_counter = 0;
	}
	bool canPlace(int x, int y, int size, int dx, int dy);//проверка на возможность размещения корабля
	bool spawnAllShips();//рандомная расстановка координат корабля
	vector<Pos> getShipsCoord();//предполагалось что переменная ShipsCoord private,но в какой-то момент все поменялось, а эта функция так и осталась,мне просо лень было переписывать код :)
	void PlaceShips();//показать корабли на карте
	int convertYCoord(char y_hit);//преобразовать координаты char вводимые пользователем в int
	int convertXCoord(char x_hit);//преобразовать координаты char вводимые пользователем в int
	virtual bool TakeShot(int y, int x,Player& obj);//сделать выстрел
	void ShowPlayerMap(Player& o);//отобразить карту
	bool IsLinkorDestroyed(Player& o);//проверка уничтожен ли линкор
	bool IsCruiser1Destroyed(Player& o);//проверка уничтожен ли круизер 1
	bool IsCruiser2Destroyed(Player& o);//проверка уничтожен ли круизер 2
	bool IsDestroyer1Destroyed(Player& o);//проверка уничтожен ли эсминец 1
	bool IsDestroyer2Destroyed(Player& o);//проверка уничтожен ли эсминец 2
	bool IsDestroyer3Destroyed(Player& o);//проверка уничтожен ли эсминец 3
	bool IsBoat1Destroyed(Player& o);//проверка уничтожена ли лодка 1
	bool IsBoat2Destroyed(Player& o);//проверка уничтожена ли лодка 2
	bool IsBoat3Destroyed(Player& o);//проверка уничтожена ли лодка 3
	bool IsBoat4Destroyed(Player& o);//проверка уничтожена ли лодка 4
	void Kaboom(Player& o,int ship);//взорвать корабль
	bool CanShoot(char x, char y,Player& obj);//проверить можно ли шмальнуть по данным координатам
	bool GameCheck();
	int getHitCounter()const;
	int getShotCounter()const;
};