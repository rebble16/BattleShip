#include "Bot.h"
bool Bot::CreateShot(Player& obj)
{
    if (!isHunting) {
        // Случайный выстрел (избегаем уже отмеченных клеток)
        int x, y;
        do {
            x = MIN_X + rand() % (MAX_X - MIN_X + 1);
            y = MIN_Y + rand() % (MAX_Y - MIN_Y + 1);
        } while (IsValidShot(y,x,obj)!=true);
        return TakeShot(y, x, obj);
    }
    else {
        // Режим охоты
        if (huntDir == -1)
        {
            // Направление ещё не выбрано – пробуем все четыре стороны от первого попадания
            for (int d = 0; d < 4; ++d)
            {
                int ny = first_y_shot + dy[d];
                int nx = first_x_shot + dx[d];
                if (ny >= MIN_Y && ny <= MAX_Y && nx >= MIN_X && nx <= MAX_X &&
                    obj.just_map[ny][nx] != 'x' && obj.just_map[ny][nx] != '-')
                {
                    huntDir = d;
                    last_y_shot = first_y_shot;
                    last_x_shot = first_x_shot;
                    break;
                }
            }
            if (huntDir == -1) // нет доступных направлений – выходим из охоты
            {
                isHunting = false;
                return CreateShot(obj);
            }
        }

        // Вычисляем следующую клетку в текущем направлении
        int next_y = last_y_shot + dy[huntDir];
        int next_x = last_x_shot + dx[huntDir];

        // Проверяем, можно ли туда стрелять
        if (!IsValidShot(next_y,next_x,obj))
        {
            // Текущее направление непригодно – переключаемся на следующее
            int startDir = (huntDir + 1) % 4;
            bool found = false;
            for (int d = 0; d < 4; ++d)
            {
                int dir = (startDir + d) % 4;
                int ny = first_y_shot + dy[dir];
                int nx = first_x_shot + dx[dir];
                if (IsValidShot(ny,nx,obj))
                {
                    huntDir = dir;
                    last_y_shot = first_y_shot;
                    last_x_shot = first_x_shot;
                    found = true;
                    break;
                }
            }
            if (!found) // все направления перебраны – выходим из охоты
            {
                isHunting = false;
                return CreateShot(obj);
            }
            // Пересчитываем следующую клетку после смены направления
            next_y = last_y_shot + dy[huntDir];
            next_x = last_x_shot + dx[huntDir];
        }

        // Выполняем выстрел
        bool hit = TakeShot(next_y, next_x, obj);
        // Если попали – last обновится в TakeShot, направление остаётся тем же
        // Если промах – last не меняется, и при следующем вызове мы переключим направление
        return hit;
    }
}
bool Bot::TakeShot(int y, int x, Player& obj)
{
    bool hit = false;
    for (int i = 0; i < obj.ShipsCoord.size(); i++)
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
        // Логика определения режима охоты
        if (!isHunting) {
            // Первое попадание
            isHunting = true;
            first_x_shot = x;
            first_y_shot = y;
            huntDir = -1;
        }
        else {
            shot_counter++;
            // Второе и последующие попадания – определяем направление, если ещё не определено
            if (huntDir == -1) {
                if (x == last_x_shot) {
                    // Вертикальное направление
                    huntDir = (y > last_y_shot) ? 2 : 0; // 2 = вниз, 0 = вверх
                }
                else if (y == last_y_shot) {
                    // Горизонтальное направление
                    huntDir = (x > last_x_shot) ? 1 : 3; // 1 = вправо, 3 = влево
                }
            }
        }
        last_x_shot = x;
        last_y_shot = y;
        if (IsLinkorDestroyed(obj))
        {
            Kaboom(obj, 1);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsCruiser1Destroyed(obj))
        {
            Kaboom(obj, 2);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsCruiser2Destroyed(obj))
        {
            Kaboom(obj, 3);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsDestroyer1Destroyed(obj))
        {
            Kaboom(obj, 4);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsDestroyer2Destroyed(obj))
        {
            Kaboom(obj, 5);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsDestroyer3Destroyed(obj))
        {
            Kaboom(obj, 6);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsBoat1Destroyed(obj))
        {
            Kaboom(obj, 7);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsBoat2Destroyed(obj))
        {
            Kaboom(obj, 8);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsBoat3Destroyed(obj))
        {
            Kaboom(obj, 9);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
        if (IsBoat4Destroyed(obj))
        {
            Kaboom(obj, 10);
            isHunting = false;
            huntDir = -1;
            last_x_shot = 0;
            last_y_shot = 0;
        }
    }
    else obj.just_map[y][x] = '-';
    shot_counter++;
    return hit;
}

bool Bot::IsValidShot(int y, int x,Player& obj)
{
    if (x >= MIN_X && x <= MAX_X && y >= MIN_Y && y <= MAX_Y && obj.just_map[y][x] != 'X' && obj.just_map[y][x] != '-')return true;
    return false;
}

