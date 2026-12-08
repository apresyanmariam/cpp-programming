#pragma once

struct Point{
    int x;
    int y;

    bool operator==(const Point& next) const {
        return x == next.x && y == next.y;
    }
    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};