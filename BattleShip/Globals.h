#pragma once
const int HEIGHT = 13;
const int WIDTH = 19;
const int MIN_X = 2;
const int MAX_X = 17;
const int MIN_Y = 2;
const int MAX_Y = 11;
struct Pos { int x; int y; bool is_hit=false; };
struct Ships { int size; int dir; int counter; };
extern const int diract[2];
// Объявления глобальных переменных (определения будут в Globals.cpp)
extern int all_ships;
extern int possible_hits;
extern Ships ships[4];
extern char player_map[HEIGHT][WIDTH];
extern char player2_map[HEIGHT][WIDTH];
extern char bot_map[HEIGHT][WIDTH];
extern int player1_hit_counter;//количество попаданий игрока 1
extern int player2_hit_counter;//количество попаданий игрока 2
extern  int dx[4];
extern int dy[4];


