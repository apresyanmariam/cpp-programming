#pragma once
#include "Point.h"
#include <deque>
#include <random>
#include <vector>



class Food{
    private:
        Point foodBlock;
        std::mt19937 gen;
        Point generateFood(const std::deque<Point>& snakeBody, const std::vector<Point>& obstacles, int width, int height);
    public:
        Food();
        const Point& getPosition() const;
        void respawn(const std::deque<Point>& snakeBody, const std::vector<Point>& obstacles, int width, int height);
};