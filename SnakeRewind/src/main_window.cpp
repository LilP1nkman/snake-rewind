#include "main_window.h"

#include "game_widget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace snake_rewind {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), model_() {
    setWindowTitle(tr("Snake Rewind - 贪吃蛇"));
    resize(800, 500);
    setMinimumSize(760, 480);

    auto* central = new QWidget(this);
    auto* rootLayout = new QHBoxLayout(central);
    gameWidget_ = new GameWidget(model_, central);
    rootLayout->addWidget(gameWidget_, 1);

    auto* sidebar = new QWidget(central);
    sidebar->setFixedWidth(190);
    auto* sideLayout = new QVBoxLayout(sidebar);
    auto* title = new QLabel(tr("游戏规则"), sidebar);
    title->setStyleSheet("font-size: 20px; font-weight: bold;");
    auto* rules = new QLabel(
        tr("使用方向键控制蛇移动。\n\n吃到红色食物得 10 分并增长。\n\n撞墙或撞到自己，游戏结束。"), sidebar);
    rules->setWordWrap(true);
    scoreLabel_ = new QLabel(tr("分数：0"), sidebar);
    scoreLabel_->setStyleSheet("font-size: 22px; font-weight: bold; color: #38b000;");
    startButton_ = new QPushButton(tr("开始"), sidebar);
    pauseButton_ = new QPushButton(tr("暂停"), sidebar);
    auto* restartButton = new QPushButton(tr("重新开始"), sidebar);

    sideLayout->addWidget(title);
    sideLayout->addWidget(rules);
    sideLayout->addStretch();
    sideLayout->addWidget(scoreLabel_);
    sideLayout->addWidget(startButton_);
    sideLayout->addWidget(pauseButton_);
    sideLayout->addWidget(restartButton);
    rootLayout->addWidget(sidebar);
    setCentralWidget(central);

    connect(startButton_, &QPushButton::clicked, &model_, &GameModel::start);
    connect(pauseButton_, &QPushButton::clicked, &model_, &GameModel::pause);
    connect(restartButton, &QPushButton::clicked, &model_, &GameModel::restart);
    connect(&model_, &GameModel::scoreChanged, this, [this](int score) {
        scoreLabel_->setText(tr("分数：%1").arg(score));
    });
    connect(&model_, &GameModel::stateChanged, this, &MainWindow::updateState);
    updateState(model_.state());
}

void MainWindow::updateState(GameModel::State state) {
    startButton_->setEnabled(state == GameModel::State::Ready || state == GameModel::State::Paused);
    startButton_->setText(state == GameModel::State::Paused ? tr("继续") : tr("开始"));
    pauseButton_->setEnabled(state == GameModel::State::Running);
    gameWidget_->setFocus();
}

}  // namespace snake_rewind
