
#include "GameWindow.h"
#include "GameBoard.h"
#include <QComboBox>
#include <QApplication>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QShowEvent>
#include <QScreen>
#include <QGuiApplication>
#include <QTimer>
#include <QSizePolicy>

QWidget *GameWindow::createPage()
{
    return new QWidget;
}

QLabel *GameWindow::makeLabel(const QString &text, int size)
{
    QLabel *label = new QLabel(text);
    label->setStyleSheet(
        QString("color: #e7eee8; font-size: %1px;").arg(size));
    return label;
}

QPushButton *GameWindow::makeButton(const QString &text)
{
    QPushButton *button = new QPushButton(text);
    button->setMinimumHeight(42);

    button->setStyleSheet(
        "QPushButton {"
        "background-color: #65e572;"
        "color: #102015;"
        "border: none;"
        "border-radius: 8px;"
        "font-size: 15px;"
        "font-weight: bold;"
        "padding: 8px;"
        "}"
        "QPushButton:hover { background-color: #83f18d; }");

    return button;
}

void GameWindow::setupStyle()
{
    setStyleSheet(
        "QWidget { background-color: #17211a; }"
        "QFrame#panel {"
        "background-color: #202d23;"
        "border-radius: 12px;"
        "}");
}

void GameWindow::setupMenu()
{
    QWidget *page = createPage();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(100, 50, 100, 50);
    layout->setSpacing(18);

    QLabel *title = makeLabel("SNAKE", 42);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "color: #65e572; font-size: 42px; font-weight: bold;");

    QLabel *subtitle = makeLabel("Classic Snake Game", 16);
    subtitle->setAlignment(Qt::AlignCenter);
    QComboBox *difficultyBox = new QComboBox;
    difficultyBox->addItem("Easy");
    difficultyBox->addItem("Hard");
    // Show the saved mode.
    difficultyBox->setCurrentIndex(
        game.isHardMode() ? 1 : 0
    );

    // Save whenever the selection changes.
    connect(difficultyBox, &QComboBox::currentIndexChanged,
            this, [this](int index) {
        game.setHardMode(index == 1);
    });
    difficultyBox->setStyleSheet("color: white;");
    QPushButton *startButton = makeButton("START GAME");
    QPushButton *quitButton = makeButton("QUIT");

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addWidget(difficultyBox);
    layout->addSpacing(20);
    layout->addWidget(startButton);
    layout->addWidget(quitButton);
    layout->addStretch();

    connect(startButton, &QPushButton::clicked,
            this, [this, difficultyBox]() {
            game.setHardMode(difficultyBox->currentIndex() == 1);
            game.reset();
            resetGameDisplay();

            pages->setCurrentIndex(1);
            timer->start(150);
            board->setFocus();
            board->update();
    });

    connect(quitButton, &QPushButton::clicked,
            qApp, &QApplication::quit);

    pages->addWidget(page);
}

void GameWindow::setupGame()
{
    QWidget *page = createPage();
    QHBoxLayout *layout = new QHBoxLayout(page);

    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(18);

    board = new GameBoard;
    board->setGame(&game);

    QFrame *panel = new QFrame;
    panel->setObjectName("panel");
    panel->setFixedWidth(180);

    QVBoxLayout *side = new QVBoxLayout(panel);
    side->setContentsMargins(16, 20, 16, 20);
    side->setSpacing(12);

    QLabel *heading = makeLabel("SNAKE", 22);
    heading->setStyleSheet(
        "color: #65e572; font-size: 22px; font-weight: bold;");

    scoreLabel = makeLabel("0", 30);
    bestScoreLabel = makeLabel(QString::number(game.getBestScore()), 22);
    statusLabel = makeLabel("Ready");

    side->addWidget(heading);
    side->addSpacing(12);
    side->addWidget(makeLabel("SCORE"));
    side->addWidget(scoreLabel);
    side->addWidget(makeLabel("BEST SCORE"));
    side->addWidget(bestScoreLabel);
    side->addSpacing(20);

    pauseButton = makeButton("PAUSE");
    QPushButton *restartButton = makeButton("RESTART");
    QPushButton *menuButton = makeButton("MAIN MENU");

    side->addWidget(pauseButton);
    side->addWidget(restartButton);
    side->addWidget(menuButton);
    side->addStretch();
    side->addWidget(statusLabel);

    layout->addWidget(board);
    layout->addWidget(panel);

    connect(pauseButton, &QPushButton::clicked, this, [this]()
{
    bool paused = pauseButton->text() == "PAUSE";

    pauseButton->setText(paused ? "RESUME" : "PAUSE");
    statusLabel->setText(paused ? "Paused" : "Ready");

    if (paused)
    {
        timer->stop();
    }
    else
    {
        timer->start(150);
        board->setFocus();
    }
});

    connect(restartButton, &QPushButton::clicked, this, [this]()
{
    timer->stop();
    game.reset();
    board->update();
    resetGameDisplay();

    timer->start(150);
    board->setFocus();
});

    connect(menuButton, &QPushButton::clicked, this, [this]()
{
    timer->stop();
    pages->setCurrentIndex(0);
});

    pages->addWidget(page);
}

void GameWindow::setupGameOver()
{
    QWidget *page = createPage();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(100, 60, 100, 60);
    layout->setSpacing(18);

    gameOverTitleLabel = makeLabel("GAME OVER", 36);
    gameOverTitleLabel->setAlignment(Qt::AlignCenter);
    gameOverTitleLabel->setStyleSheet(
    "color: #ff626c; font-size: 36px; font-weight: bold;");

    finalScoreLabel = makeLabel("Final score: 0", 18);
    finalScoreLabel->setAlignment(Qt::AlignCenter);

    QPushButton *againButton = makeButton("PLAY AGAIN");
    QPushButton *menuButton = makeButton("MAIN MENU");

    layout->addStretch();
    layout->addWidget(gameOverTitleLabel);
    layout->addWidget(finalScoreLabel);
    layout->addWidget(againButton);
    layout->addWidget(menuButton);
    layout->addStretch();

 connect(againButton, &QPushButton::clicked, this, [this]()
{
    game.reset();
    resetGameDisplay();

    pages->setCurrentIndex(1);

    timer->start(150);
    board->setFocus();
    board->update();
});

    connect(menuButton, &QPushButton::clicked, this, [this]()
    {
        pages->setCurrentIndex(0);
    });

    pages->addWidget(page);
}



void GameWindow::resetGameDisplay() {
    scoreLabel->setText("0");

    bestScoreLabel->setText(
        QString::number(game.getBestScore())
    );

    pauseButton->setText("PAUSE");
    statusLabel->setText("Ready");
}

GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Snake Game");
    setMinimumSize(840, 480);
    resize(840, 480);

    setupStyle();

    pages = new QStackedWidget(this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pages);

    setupMenu();
    setupGame();
    setupGameOver();

    timer = new QTimer(this);

connect(timer, &QTimer::timeout, this, [this]()
{
    game.update();

    scoreLabel->setText(QString::number(game.getScore()));
    bestScoreLabel->setText(QString::number(game.getBestScore()));

    board->update();

    if (game.isGameOver()) {
    timer->stop();

    if (game.hasWon()) {
        gameOverTitleLabel->setText("YOU WIN!");
        statusLabel->setText("You win!");
    } else {
        gameOverTitleLabel->setText("GAME OVER");
        statusLabel->setText("Game Over");
    }

    finalScoreLabel->setText(
        "Final score: " + QString::number(game.getScore())
    );

    pages->setCurrentIndex(2);
}
});

    pages->setCurrentIndex(0);
}

void GameWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    QScreen *screen = QGuiApplication::primaryScreen();

    if (screen)
    {
        QRect area = screen->availableGeometry();
        move(area.center() - rect().center());
    }
}
