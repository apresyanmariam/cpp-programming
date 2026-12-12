#include "Food.h"


Food::Food() : gen(std::random_device{}()), foodBlock{0, 0}{}

const Point& Food::getPosition() const {
    return foodBlock;
}

Point Food::generateFood(const std::deque<Point>& snakeBody, const std::vector<Point>& obstacles, int width, int height){
    std::uniform_int_distribution<int> xDist(0, width - 1);
    std::uniform_int_distribution<int> yDist(0, height - 1);

    while (true) {
        Point food{xDist(gen), yDist(gen)};
        bool occupied = false;

        for (const Point& point : snakeBody) {
            if (food == point) {
                occupied = true;
                break;
            }
        }

        if (occupied)
            continue;

        for (const Point& obstacle : obstacles) {
            if (food == obstacle) {
                occupied = true;
                break;
            }
        }

        if (!occupied)
            return food;
    }
}

void Food::respawn(const std::deque<Point>& snakeBody, const std::vector<Point>& obstacles, int width, int height){
    foodBlock = generateFood(snakeBody, obstacles, width, height);
}