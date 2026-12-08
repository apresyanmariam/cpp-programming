#include "Food.h"


Food::Food() : gen(std::random_device{}()), foodBlock{0, 0}{}

const Point& Food::getPosition() const {
    return foodBlock;
}

Point Food::generateFood(const std::deque<Point>& snakeBody, int width, int height){
    std::uniform_int_distribution<int> xDist(0, width - 1);
    std::uniform_int_distribution<int> yDist(0, height - 1);
    int x, y;
    bool occupied;
    do{
        x = xDist(gen);
        y = yDist(gen);
        occupied = false;
        for(const Point& point : snakeBody){
            if(x == point.x && y == point.y) {
                occupied = true;
                break;
            }
        }
    } while(occupied);
   
    return Point{x, y};
}

void Food::respawn(const std::deque<Point>& snakeBody, const std::vector<Point>& obstacles, int width, int height){
    std::deque<Point> occupiedPositions = snakeBody; //adding snakes body and obstacles in one deque

    for (const Point& obstacle : obstacles) {
        occupiedPositions.push_back(obstacle);
    }

    foodBlock = generateFood(occupiedPositions, width, height);
}