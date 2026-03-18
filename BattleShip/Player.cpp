#include "Player.h"
bool Player::canPlace(int x, int y, int size, int dx, int dy)
{
    int nx;
    int ny;
    int cx;
    int cy;
    std::vector<Pos> newShip;
    for (int i = 0; i < size; i++) {
        nx = x + i * dx;
        ny = y + i * dy;
        if (nx < MIN_X || nx >= MAX_X || ny < MIN_Y || ny >= MAX_Y) {
            return false;
        }
        newShip.push_back({ nx,ny });
    }
    for (auto& cell : newShip)
    {
        for (auto& s : ShipsCoord)
        {
            if (cell.y == s.y && cell.x == s.x)return false;
        }
    }
    // Для каждой клетки нового корабля проверяем всех соседей (8 направлений)
    for (const auto& cell : newShip) {
        for (int ox = -1; ox <= 1; ++ox) {
            for (int oy = -1; oy <= 1; ++oy) {
                if (ox == 0 && oy == 0) continue; // пропускаем саму клетку

                int nx = cell.x + ox;
                int ny = cell.y + oy;

                // Если сосед за границей — игнорируем (это не ошибка)
                if (nx < MIN_X || nx >= MAX_X || ny < MIN_Y || ny >= MAX_Y)
                    continue;

                // Проверяем, не является ли соседняя клетка частью этого же нового корабля
                bool isPartOfNew = false;
                for (const auto& nc : newShip) {
                    if (nc.x == nx && nc.y == ny) {
                        isPartOfNew = true;
                        break;
                    }
                }
                if (isPartOfNew) continue; // это часть нашего же корабля — ок

                // Проверяем, не занята ли соседняя клетка другим кораблём
                for (const auto& s : ShipsCoord) {
                    if (s.x == nx && s.y == ny)
                        return false; // сосед занят — нельзя ставить
                }
            }
        }
    }


    return true;
}

bool Player::spawnAllShips()
{

    ShipsCoord.clear(); // очищаем список перед началом
    const int MAX_ATTEMPTS = 10000;
    //int itteration_counter = 0;
    int x = 0, y = 0;
    int dx = 0, dy = 0;
    int dir = 0;
    int ships_counter = 0;
    bool placed = false;
    int attempts = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int c = 0; c < ships[i].counter; c++)
        {
            placed = false;
            attempts = 0;
            while (placed != true && attempts < MAX_ATTEMPTS)
            {

                dir = rand() % 4;
                switch (dir)
                {
                case 0:
                    dx = 1; dy = 0;
                    break;
                case 1:
                    dx = -1; dy = 0;
                    break;
                case 2:
                    dx = 0; dy = 1;
                    break;
                case 3:
                    dx = 0; dy = -1;
                    break;
                }
                x = MIN_X + rand() % (MAX_X - MIN_X + 1);
                y = MIN_Y + rand() % (MAX_Y - MIN_Y + 1);
                if (canPlace(x, y, ships[i].size, dx, dy))
                {
                    ships[i].dir = dir; // сохраняем направление, если нужно
                    for (int j = 0; j < ships[i].size; j++) {
                        ShipsCoord.push_back({ x + j * dx, y + j * dy });
                    }
                    placed = true;
                }
                attempts++;
            }
        }

    }
    return false;
}


vector<Pos> Player::getShipsCoord()
{
    return ShipsCoord;
}

void Player::PlaceShips()
{
    for (int i = 0; i < ShipsCoord.size(); i++)just_map[ShipsCoord[i].y][ShipsCoord[i].x] = 's';
}

int Player::convertXCoord(char hit_x)
{
    int x_shot = 0;
    if (hit_x == 'A' || hit_x == 'a')x_shot = 2;
    else if (hit_x == 'B' || hit_x == 'b')x_shot = 3;
    else if (hit_x == 'C' || hit_x == 'c')x_shot = 4;
    else if (hit_x == 'D' || hit_x == 'd')x_shot = 5;
    else if (hit_x == 'E' || hit_x == 'e')x_shot = 6;
    else if (hit_x == 'F' || hit_x == 'f')x_shot = 7;
    else if (hit_x == 'G' || hit_x == 'g')x_shot = 8;
    else if (hit_x == 'H' || hit_x == 'h')x_shot = 9;
    else if (hit_x == 'I' || hit_x == 'i')x_shot = 10;
    else if (hit_x == 'J' || hit_x == 'j')x_shot = 11;
    else if (hit_x == 'K' || hit_x == 'k')x_shot = 12;
    else if (hit_x == 'L' || hit_x == 'l')x_shot = 13;
    else if (hit_x == 'M' || hit_x == 'm')x_shot = 14;
    else if (hit_x == 'N' || hit_x == 'n')x_shot = 15;
    else if (hit_x == 'O' || hit_x == 'o')x_shot = 16;
    else if (hit_x == 'P' || hit_x == 'p')x_shot = 17;
    return x_shot;
}

bool Player::TakeShot(int y, int x, Player& obj)
{
       
    bool hit = false;
    for (int i=0;i<obj.ShipsCoord.size();i++)
    {
        if (y == obj.ShipsCoord[i].y && x == obj.ShipsCoord[i].x)
        {
            hit = true;
            obj.ShipsCoord[i].is_hit = true;
            break;
        }
    }
    
    if (hit)
    {
        hit_counter++;
        shot_counter++;
        obj.just_map[y][x] = 'x';
        if (IsLinkorDestroyed(obj))Kaboom(obj,1);
        if (IsCruiser1Destroyed(obj)) Kaboom(obj, 2);
        if (IsCruiser2Destroyed(obj))Kaboom(obj, 3);
        if (IsDestroyer1Destroyed(obj))Kaboom(obj, 4);
        if(IsDestroyer2Destroyed(obj))Kaboom(obj, 5);
        if (IsDestroyer3Destroyed(obj))Kaboom(obj, 6);
        if (IsBoat1Destroyed(obj))Kaboom(obj, 7);
        if (IsBoat2Destroyed(obj))Kaboom(obj, 8);
        if (IsBoat3Destroyed(obj))Kaboom(obj, 9);
        if (IsBoat4Destroyed(obj))Kaboom(obj, 10);
    }
    else {
        obj.just_map[y][x] = '-';
        shot_counter++;
    }
    
    return hit;
}

void Player::ShowPlayerMap(Player& o)
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            cout << o.just_map[i][j];
        }
        cout << endl;
    }
}

bool Player::IsLinkorDestroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[0].is_hit ==true&&temp[1].is_hit ==true&& temp[2].is_hit ==true&& temp[3].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsCruiser1Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[4].is_hit == true && temp[5].is_hit == true && temp[6].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsCruiser2Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[7].is_hit == true && temp[8].is_hit == true && temp[9].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsDestroyer1Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[10].is_hit == true && temp[11].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsDestroyer2Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[12].is_hit == true && temp[13].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsDestroyer3Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[14].is_hit == true && temp[15].is_hit == true)
    {
        return true;
    }
    return false;
}

bool Player::IsBoat1Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[16].is_hit == true)
    {
        return true;
    }
    return false;
}
bool Player::IsBoat2Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[17].is_hit == true)
    {
        return true;
    }
    return false;
}
bool Player::IsBoat3Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[18].is_hit == true)
    {
        return true;
    }
    return false;
}
bool Player::IsBoat4Destroyed(Player& o)
{
    vector<Pos> temp = o.getShipsCoord();
    if (temp[19].is_hit == true)
    {
        return true;
    }
    return false;
}

void Player::Kaboom(Player& o,int ship)
{
    int nx = 0;
    int ny = 0;
    if (ship == 1)
    {
        for (int i = 0; i < 4; i++)
        {
            for (int j = -1; j <=1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <=1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                       if(!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 0; i < 4; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 2)
    {
        for (int i = 4; i < 7; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <= 1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                        if (!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 4; i < 7; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 3)
    {
        for (int i = 7; i < 10; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <= 1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                        if (!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 7; i < 10; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 4)
    {
        for (int i = 10; i < 12; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <= 1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                        if (!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 10; i < 12; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 5)
    {
        for (int i = 12; i < 14; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <= 1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                        if (!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 12; i < 14; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 6)
    {
        for (int i = 14; i < 16; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                nx = o.ShipsCoord[i].x + j;
                for (int k = -1; k <= 1; k++)
                {
                    ny = o.ShipsCoord[i].y + k;
                    if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                    {
                        if (!(nx == o.ShipsCoord[i].x && ny == o.ShipsCoord[i].y)) o.just_map[ny][nx] = '-';
                    }
                }
            }
            o.ShipsCoord[i].is_hit = true;
        }
        for (int i = 14; i < 16; i++)o.just_map[o.ShipsCoord[i].y][o.ShipsCoord[i].x] = 'x';
    }
    if (ship == 7)
    {
        for (int j = -1; j <= 1; j++)
        {
            nx = o.ShipsCoord[16].x + j;
            for (int k = -1; k <= 1; k++)
            {
                ny = o.ShipsCoord[16].y + k;
                if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                {
                    if (!(nx == o.ShipsCoord[16].x && ny == o.ShipsCoord[16].y)) o.just_map[ny][nx] = '-';
                }
            }
        }
        o.ShipsCoord[16].is_hit = true;
        o.just_map[o.ShipsCoord[16].y][o.ShipsCoord[16].x] = 'x';
    }
    if (ship == 8)
    {
        for (int j = -1; j <= 1; j++)
        {
            nx = o.ShipsCoord[17].x + j;
            for (int k = -1; k <= 1; k++)
            {
                ny = o.ShipsCoord[17].y + k;
                if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                {
                    if (!(nx == o.ShipsCoord[17].x && ny == o.ShipsCoord[17].y)) o.just_map[ny][nx] = '-';
                }
            }
        }
        o.ShipsCoord[17].is_hit = true;
        o.just_map[o.ShipsCoord[17].y][o.ShipsCoord[17].x] = 'x';
    }
    if (ship == 9)
    {
        for (int j = -1; j <= 1; j++)
        {
            nx = o.ShipsCoord[18].x + j;
            for (int k = -1; k <= 1; k++)
            {
                ny = o.ShipsCoord[18].y + k;
                if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                {
                    if (!(nx == o.ShipsCoord[18].x && ny == o.ShipsCoord[18].y)) o.just_map[ny][nx] = '-';
                }
            }
        }
        o.ShipsCoord[18].is_hit = true;
        o.just_map[o.ShipsCoord[18].y][o.ShipsCoord[18].x] = 'x';
    }
    if (ship == 10)
    {
        for (int j = -1; j <= 1; j++)
        {
            nx = o.ShipsCoord[19].x + j;
            for (int k = -1; k <= 1; k++)
            {
                ny = o.ShipsCoord[19].y + k;
                if (nx >= MIN_X && nx <= MAX_X && ny >= MIN_Y && ny <= MAX_Y)
                {
                    if (!(nx == o.ShipsCoord[19].x && ny == o.ShipsCoord[19].y)) o.just_map[ny][nx] = '-';
                }
            }
        }
        o.ShipsCoord[19].is_hit = true;
        o.just_map[o.ShipsCoord[19].y][o.ShipsCoord[19].x] = 'x';
    }
}

bool Player::CanShoot(char x, char y,Player& obj)
{
    int x_sh = convertXCoord(x);
    int y_sh = convertYCoord(y);
    for (auto& s : obj.ShipsCoord)
    {
   
       if (s.x == x_sh && s.y == y_sh && s.is_hit == true)return false;
    }
    if (obj.just_map[y_sh][x_sh] == '-')return false;
    return true;
}

bool Player::GameCheck()
{
    int counter = 0;
    for (auto& s : ShipsCoord)
    {
        if (s.is_hit == true)counter++;
    }
    return counter == 20;
}

int Player::getHitCounter() const
{
    return hit_counter;
}

int Player::getShotCounter() const
{
    return shot_counter;
}

int Player::convertYCoord(char hit_y)
{
    int y_shot = 0;
    if (hit_y == '0')y_shot = 2;
    else if (hit_y == '1')y_shot = 3;
    else if (hit_y == '2')y_shot = 4;
    else if (hit_y == '3')y_shot = 5;
    else if (hit_y == '4')y_shot = 6;
    else if (hit_y == '5')y_shot = 7;
    else if (hit_y == '6')y_shot = 8;
    else if (hit_y == '7')y_shot = 9;
    else if (hit_y == '8')y_shot = 10;
    else if (hit_y == '9')y_shot = 11;
    return y_shot;
}

