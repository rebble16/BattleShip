#include"Globals.h"
int all_ships = 10;
int possible_hits = 20;
int bot_hit_counter = 0;
int player1_hit_counter = 0;
int player2_hit_counter = 0;
Ships ships[4]
{
    {4,0,1},
    {3,0,2},
    {2,0,3},
    {1,0,4}
};
const int diract[2]{ 1,-1};
int shot_counter = 0;
int dy[4] = { -1,0,1,0 };
int dx[4] = { 0,-1,0,1 };