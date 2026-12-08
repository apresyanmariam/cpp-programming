
#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>

class Game;

class GameBoard : public QWidget
{
public:
    explicit GameBoard(QWidget *parent = nullptr);

    void setGame(Game *game);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    Game *game = nullptr;
};

#endif
