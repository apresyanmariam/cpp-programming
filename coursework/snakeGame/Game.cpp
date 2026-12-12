#include "Game.h"
#include <fstream>

int Game::bestEasyScore = 0;
int Game::bestHardScore = 0;

Game::Game(int width, int height): boardWidth(width), boardHeight(height), score(0), gameOver(false){
    loadSettings();
    reset();
}

void Game::generateObstacles() {
    obstacles.clear();

    if (!hardMode)
        return;

    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> xDist(0, boardWidth - 1);
    std::uniform_int_distribution<int> yDist(0, boardHeight - 1);

    Point head = snake.getBody().front();

    while (obstacles.size() < 8) {
        Point block{xDist(gen), yDist(gen)};
        bool occupied = false;

        if (std::abs(block.x - head.x) <= 3 && std::abs(block.y - head.y) <= 2){
            continue; //3 columns and 2 rows gap between starting position of head
        }

        for (const Point& point : snake.getBody()) {
            if (block == point) {
                occupied = true;
                break;
            }
        }

        if (occupied) continue;

        for (const Point& obstacle : obstacles) {
            if (std::abs(block.x - obstacle.x) <= 1 && std::abs(block.y - obstacle.y) <= 1){
                occupied = true; //checks overlapping and 1 block distance
                break;
            }
        }

        if (!occupied)
            obstacles.push_back(block);
    }
}


void Game::update(){
    if (gameOver) return;
    Point next = snake.getNextHeadPosition();
    const auto& body = snake.getBody();
    bool growSnake = false;
    
    if(next == food.getPosition()) growSnake = true;


    if(next.x < 0 || next.x >= boardWidth || next.y < 0 || next.y >= boardHeight){
        gameOver = true;
        updateBestScore();
        return;
    }


    for(const Point& point : body){
        if(next == point){
            if(point != body.back() || growSnake){
                gameOver = true;
                updateBestScore();
                return;
            }
        }
    }

    for (const Point& block : obstacles){
        if (next == block) {
            gameOver = true;
            updateBestScore();
            return;
        }
    }

    

    snake.move(growSnake);

    if (growSnake){
        score++;
        if(snake.getBody().size() + obstacles.size() == boardWidth * boardHeight){
            won = true;
            gameOver = true;
            updateBestScore();
            return;
        }
        food.respawn(snake.getBody(), obstacles, boardWidth, boardHeight);
    }
    
}


void Game::changeDirection(int dx, int dy){
    if (dx == 1 && dy == 0)
        snake.changeDirection(Directions::Right);
    else if (dx == -1 && dy == 0)
        snake.changeDirection(Directions::Left);
    else if (dx == 0 && dy == -1)
        snake.changeDirection(Directions::Up);
    else if (dx == 0 && dy == 1)
        snake.changeDirection(Directions::Down);
}

void Game::updateBestScore() {
    if (hardMode) {
        if (score > bestHardScore){
            bestHardScore = score;
            saveSettings();
        }
    } 
    else {
        if (score > bestEasyScore){
            bestEasyScore = score;
            saveSettings();
        }
    }
}

void Game::reset(){
    snake.reset();
    score = 0;
    gameOver = false;
    won = false;
    generateObstacles(); //generating obstacles before food to check while generating food
    food.respawn(snake.getBody(), obstacles, boardWidth, boardHeight);
}


const Snake& Game::getSnake() const{
    return snake;
}

const Point& Game::getFoodPosition() const{
    return food.getPosition();
}

int Game::getScore() const{
    return score;
}

bool Game::isGameOver() const{
    return gameOver;
}


bool Game::hasWon() const {
    return won;
}


int Game::getBestScore() const {
    if (hardMode) return bestHardScore;

    return bestEasyScore;
}

const std::vector<Point>& Game::getObstacles() const {
    return obstacles;
}

void Game::setHardMode(bool hard) {
    hardMode = hard; //0 means easy mode, 1 means hard mode
    saveSettings();
}

bool Game::isHardMode() const {
    return hardMode;
}


void Game::saveSettings() const{
    std::ofstream file("settings.txt");

    if (file) {
        file << bestEasyScore << ' ' << bestHardScore << ' ' << hardMode;
    }
}

void Game::loadSettings(){
    std::ifstream file("settings.txt");

    int easyScore;
    int hardScore;
    int savedMode;

    if (file >> easyScore >> hardScore >> savedMode) {
        if (easyScore >= 0 && hardScore >= 0 && (savedMode == 0 || savedMode == 1)) {
            bestEasyScore = easyScore;
            bestHardScore = hardScore;
            hardMode = (savedMode == 1);
        }
    }
}