#pragma once
#include <deque>
#include "Point.h"

enum class Directions{
    Up,
    Down,
    Left,
    Right
};

class Snake{
    private:
        std::deque<Point> body;
        Directions direction;
        bool directionChanged = false;
    public:
        Snake();
        void move(bool grow = false);
        const std::deque<Point>& getBody() const;
        void changeDirection(Directions newDirection);
        Point getNextHeadPosition() const;
        void reset();
};