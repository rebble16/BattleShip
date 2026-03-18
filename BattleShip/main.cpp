// BattleShip.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include"Bot.h"
using namespace std;
void menu();
int choice=0;
int main()
{
    srand(time(NULL));
    menu();
    cin >> choice;
    if (choice > 2 && choice < 0)cin >> choice;
    char shot_x='A', shot_y='1';
    int x_shot = 0, y_shot = 0;
    bool IsRunning = true;
    bool Shot = true;
    bool hit_status_bot = false;
    bool hit_status_player1 = false;
    bool hit_status_player2 = false;
    Player player1;
    Player player2;
    Bot bot;
    player1.spawnAllShips();
    player1.PlaceShips();//отображение кораблей на карте
    system("cls");

    if (choice == 1)
    {
        bot.spawnAllShips();
        bot.PlaceShips();
    }
    else
    {
        player2.spawnAllShips();
        player2.PlaceShips();//отображение кораблей на карте
    }
    while (IsRunning)
    {
        hit_status_bot = false;
        hit_status_player1 = false;
        hit_status_player2 = false;
        if (choice == 1)
        {
            cout << "BOT'S TURN:" << endl;
            cout << "Hits=" << bot.getHitCounter() << endl;
            cout << "Shots made=" << bot.getShotCounter() << endl;
            bot.ShowPlayerMap(player1);
            Sleep(4000);
            do
            {
                hit_status_bot=bot.CreateShot(player1);
                system("cls");
                Sleep(1000);
                cout << "BOT'S TURN:" << endl;
                cout << "Hits=" << bot.getHitCounter() << endl;
                cout << "Shots made=" << bot.getShotCounter() << endl;
                bot.ShowPlayerMap(player1);
                Sleep(1000);
                if (player1.GameCheck())
                {
                    cout << "Bot has won!" << endl;
                    IsRunning = false;
                    return 0;
                }
            } while (hit_status_bot);
            Sleep(4000);
            system("cls");
            do
            {
                cout << "PLAYER'S 1 TURN:" << endl;
                cout << "Hits=" << player1.getHitCounter() << endl;
                cout << "Shots made=" << player1.getShotCounter() << endl;
                player1.ShowPlayerMap(bot);
                cout << "Enter your shot coordinates:";
                cin >> shot_x >> shot_y;
                while ((player1.CanShoot(shot_x, shot_y, bot)!=true)||(shot_x<'A'||shot_x>'P'||shot_y<'0'||shot_y>'9'))
                {
                    system("cls");
                    player1.ShowPlayerMap(bot);
                    if (player1.CanShoot(shot_x, shot_y, bot) == false)cout << "This cell has already been shot!Enter your shot coordinates:";
                    else cout << "You entered lowercase literal!Enter your shot coordinates:";
                    cin >> shot_x >> shot_y;
                }
                y_shot = player1.convertYCoord(shot_y);
                x_shot = player1.convertXCoord(shot_x);
                hit_status_player1 = player1.TakeShot(y_shot, x_shot, bot);
                if (hit_status_player1 == true)player1_hit_counter++;
                system("cls");
                Sleep(1000);
                cout << "PLAYER'S 1 TURN:" << endl;
                cout << "Hits=" << player1.getHitCounter() << endl;
                cout << "Shots made=" << player1.getShotCounter() << endl;
                player1.ShowPlayerMap(bot);
                Sleep(2000);
                system("cls");
                if (bot.GameCheck())
                {
                    cout << "Player 1 has won!" << endl;
                    IsRunning = false;
                    return 0;
                }
            } while (hit_status_player1);
            Sleep(1000);
            system("cls");
        }
        else
        {
            cout << "PLAYER'S 1 TURN:" << endl;
            cout << "Hits=" << player1.getHitCounter() << endl;
            cout << "Shots made=" << player1.getShotCounter() << endl;
            player1.ShowPlayerMap(player2);
            do
            {
                cout << "Enter your shot coordinates:";
                cin >> shot_x >> shot_y;
                while ((player1.CanShoot(shot_x, shot_y, player2) != true) || (shot_x < 'A' || shot_x>'P' || shot_y < '0' || shot_y>'9'))
                {
                    system("cls");
                    player1.ShowPlayerMap(player2);
                    if (player1.CanShoot(shot_x, shot_y, player2) == false)cout << "This cell has already been shot!Enter your shot coordinates:";
                    else cout << "You entered lowercase literal!Enter your shot coordinates:";
                    cin >> shot_x >> shot_y;
                }
                y_shot = player1.convertYCoord(shot_y);
                x_shot = player1.convertXCoord(shot_x);
                hit_status_player1 = player1.TakeShot(y_shot, x_shot, player2);
                if (hit_status_player1 == true && player2.just_map[y_shot][x_shot] != 'x')player1_hit_counter++;
                system("cls");
                cout << "PLAYER'S 1 TURN:" << endl;
                player1.ShowPlayerMap(player2);
                cout << "Hits=" << player1.getHitCounter() << endl;
                cout << "Shots made=" << player1.getShotCounter() << endl;
                if (player2.GameCheck())
                {
                    cout << "Player 1 has won!" << endl;
                    IsRunning = false;
                    return 0;
                }
            } while (hit_status_player1);
            system("cls");
            cout << "PLAYER'S 2 TURN:" << endl;
            cout << "Hits=" << player2.getHitCounter() << endl;
            cout << "Shots made=" << player2.getShotCounter() << endl;
            player2.ShowPlayerMap(player1);
            do
            {
                cout << "Enter your shot coordinates:";
                cin >> shot_x >> shot_y;
                while ((player2.CanShoot(shot_x, shot_y, player1) != true) || (shot_x < 'A' || shot_x>'P' || shot_y < '0' || shot_y>'9'))
                {
                    system("cls");
                    player2.ShowPlayerMap(player1);
                    if (player2.CanShoot(shot_x, shot_y, player1) == false)cout << "This cell has already been shot!Enter your shot coordinates:";
                    else cout << "You entered lowercase literal!Enter your shot coordinates:";
                    cin >> shot_x >> shot_y;
                }
                y_shot = player2.convertYCoord(shot_y);
                x_shot = player2.convertXCoord(shot_x);
                hit_status_player2 = player2.TakeShot(y_shot, x_shot, player1);
                if (hit_status_player2 == true && player1.just_map[y_shot][x_shot] != 'x')player2_hit_counter++;
                system("cls");
                cout << "PLAYER'S 2 TURN:" << endl;
                cout << "Hits=" << player2.getHitCounter() << endl;
                cout << "Shots made=" << player2.getShotCounter() << endl;
                player2.ShowPlayerMap(player1);
                if (player1.GameCheck())
                {
                    cout << "Player 2 has won!" << endl;
                    IsRunning = false;
                    return 0;
                }
            } while (hit_status_player2);
            system("cls");
        }
        
    }
 
    return 0;
}
void menu()
{
    cout << "--------MENU---------" << endl;
    cout << "1.Player with bot" << endl;
    cout << "2.Player with player" << endl;
}
