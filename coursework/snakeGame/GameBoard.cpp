
#include "GameBoard.h"
#include "Game.h"
#include <QSizePolicy>
#include <QPainter>
#include <QKeyEvent>

GameBoard::GameBoard(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setFocusPolicy(Qt::StrongFocus);
}

void GameBoard::setGame(Game *newGame)
{
    game = newGame;
    update();
}

void GameBoard::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    const int cellSize = 20;
    const int cols = 30;
    const int rows = 20;

    painter.fillRect(rect(), QColor("#101713"));
    double scaleX = width() / 600.0;
    double scaleY = height() / 400.0;
    double scale = qMin(scaleX, scaleY);

    double offsetX = (width() - 600 * scale) / 2;
    double offsetY = (height() - 400 * scale) / 2;

    painter.translate(offsetX, offsetY);
    painter.scale(scale, scale);
    painter.setPen(QColor("#29372e"));

    for (int x = 0; x <= cols; x++)
        painter.drawLine(x * cellSize, 0,
                         x * cellSize, rows * cellSize);

    for (int y = 0; y <= rows; y++)
        painter.drawLine(0, y * cellSize,
                         cols * cellSize, y * cellSize);

    if (game == nullptr)
        return;

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#87938b"));

    for (const Point& block : game->getObstacles()) {
        painter.drawRect(
            block.x * cellSize,
            block.y * cellSize,
            cellSize,
            cellSize
        );
    }
    
    // Draw the snake using its current body coordinates.
    const auto &body = game->getSnake().getBody();

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#65e572"));

    for (const Point &point : body)
    {
        painter.drawRect(
            point.x * cellSize,
            point.y * cellSize,
            cellSize,
            cellSize
        );
    }

    if (game->hasWon()) return;

    // Draw the food using its current coordinates.
    const Point &food = game->getFoodPosition();

    painter.setBrush(QColor("#ff626c"));

    painter.drawEllipse(
        food.x * cellSize + 2,
        food.y * cellSize + 2,
        cellSize - 4,
        cellSize - 4
    );
}

void GameBoard::keyPressEvent(QKeyEvent *event)
{
    if (game == nullptr)
        return;

    switch (event->key())
    {
    case Qt::Key_Up:
        game->changeDirection(0, -1);
        break;

    case Qt::Key_Down:
        game->changeDirection(0, 1);
        break;

    case Qt::Key_Left:
        game->changeDirection(-1, 0);
        break;

    case Qt::Key_Right:
        game->changeDirection(1, 0);
        break;

    default:
        QWidget::keyPressEvent(event);
        return;
    }

    event->accept();
}
