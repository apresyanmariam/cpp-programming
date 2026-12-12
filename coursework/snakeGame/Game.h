#pragma once
#include "Snake.h"
#include "Food.h"
#include <vector>
#include <random>

class Game{
    private:
        Snake snake;
        Food food;

        int boardWidth;
        int boardHeight;

        int score;
        bool gameOver;
        bool won = false;

        static int bestEasyScore; //having 2 diff best scores for each mode
        static int bestHardScore;        

        bool hardMode = false;
        std::vector<Point> obstacles;

        void generateObstacles();

    public:
        Game(int width, int height);

        void update();
        void changeDirection(int dx, int dy);
        void updateBestScore();
        void reset();

        const Snake& getSnake() const;
        const Point& getFoodPosition() const;

        int getScore() const;
        bool isGameOver() const;
        bool hasWon() const;
        int getBestScore() const;
        const std::vector<Point>& getObstacles() const;
        void setHardMode(bool hard);

        void loadSettings();
        void saveSettings() const;
        bool isHardMode() const;
};