#include "Snake.h"


Snake::Snake(){
    reset();
}

void Snake::move(bool grow){
    body.push_front(getNextHeadPosition());
    if(!grow) body.pop_back();
    directionChanged = false;
}

const std::deque<Point>& Snake::getBody() const{
    return body;
}

void Snake::changeDirection(Directions newDirection){
    if (directionChanged || newDirection == direction) return;
    
    switch (direction){
        case Directions::Right:
            if(newDirection == Directions::Left)return;
            break;
        case Directions::Left:
            if(newDirection == Directions::Right)return;
            break;
        case Directions::Up:
            if(newDirection == Directions::Down)return;
            break;
        case Directions::Down:
            if(newDirection == Directions::Up)return;
            break;
    }
    direction = newDirection;
    directionChanged = true;
}

Point Snake::getNextHeadPosition() const{
    Point next = body[0];
    switch (direction){
        case Directions::Right:
            next = {next.x + 1, next.y};
            break;
        case Directions::Left:
            next = {next.x - 1, next.y};
            break;
        case Directions::Up:
            next = {next.x, next.y - 1};
            break;
        case Directions::Down:
            next = {next.x, next.y + 1};
            break;
    }
    return next;
}


void Snake::reset(){
    body.clear();
    body.push_back(Point{5, 5});
    body.push_back(Point{4, 5});
    body.push_back(Point{3, 5});
    direction = Directions::Right;
    directionChanged = false;
}
