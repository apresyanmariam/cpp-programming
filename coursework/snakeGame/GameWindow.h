
#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include <QTimer>
#include "Game.h"

class GameBoard;

class QStackedWidget;
class QLabel;
class QPushButton;

class GameWindow : public QWidget
{
    Q_OBJECT

private:
    Game game{30, 20};
    GameBoard *board = nullptr;
    QTimer *timer = nullptr;
    QStackedWidget *pages;

    QLabel *scoreLabel;
    QLabel *bestScoreLabel;
    QLabel *statusLabel;
    QLabel *finalScoreLabel;
    QLabel *gameOverTitleLabel;

    QPushButton *pauseButton;

    QWidget *createPage();
    QLabel *makeLabel(const QString &text, int size = 14);
    QPushButton *makeButton(const QString &text);

    void setupStyle();
    void setupMenu();
    void setupGame();
    void setupGameOver();
    void resetGameDisplay();

public:
    explicit GameWindow(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;
};

#endif
