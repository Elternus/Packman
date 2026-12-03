#ifndef ENUMS_H
#define ENUMS_H

enum class Dir { //Направление игрока и врагов
    Up,
    Down,
    Left,
    Right
};

enum class EnemyState { //Поведение призрака
    Normal,
    Scared
};

enum class PointType { //Тип точки
    Normal,
    Buff
};

#endif