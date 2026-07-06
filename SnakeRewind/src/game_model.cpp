#include "game_model.h"

#include <QRandomGenerator>

namespace snake_rewind {

namespace {
constexpr int kTickIntervalMs = 130;
}

GameModel::GameModel(QObject* parent) : QObject(parent) {
    timer_.setInterval(kTickIntervalMs);
    connect(&timer_, &QTimer::timeout, this, &GameModel::advance);
    resetBoard();
}

const QVector<QPoint>& GameModel::snake() const noexcept { return snake_; }
QPoint GameModel::food() const noexcept { return food_; }
int GameModel::score() const noexcept { return score_; }
GameModel::State GameModel::state() const noexcept { return state_; }

void GameModel::start() {
    if (state_ == State::GameOver || state_ == State::Running) {
        return;
    }
    state_ = State::Running;
    timer_.start();
    emit stateChanged(state_);
    emit changed();
}

void GameModel::pause() {
    if (state_ != State::Running) {
        return;
    }
    timer_.stop();
    state_ = State::Paused;
    emit stateChanged(state_);
    emit changed();
}

void GameModel::restart() {
    timer_.stop();
    resetBoard();
    state_ = State::Running;
    timer_.start();
    emit scoreChanged(score_);
    emit stateChanged(state_);
    emit changed();
}

void GameModel::setDirection(Direction direction) {
    // 一次移动只接受一次转向，避免同一帧内连续按键造成反向碰撞。
    if (pendingDirection_ == direction_ && !isOpposite(direction) && direction != direction_) {
        pendingDirection_ = direction;
    }
}

void GameModel::advance() {
    direction_ = pendingDirection_;
    QPoint next = snake_.front();
    switch (direction_) {
    case Direction::Up:    next.ry() -= 1; break;
    case Direction::Down:  next.ry() += 1; break;
    case Direction::Left:  next.rx() -= 1; break;
    case Direction::Right: next.rx() += 1; break;
    }

    const bool hitWall = next.x() < 0 || next.x() >= columns() ||
                         next.y() < 0 || next.y() >= rows();
    const bool eating = next == food_;
    // 未吃食物时尾部会同时移走，因此允许蛇头进入当前尾格。
    const int collisionLength = snake_.size() - (eating ? 0 : 1);
    bool hitSelf = false;
    for (int index = 0; index < collisionLength; ++index) {
        if (snake_.at(index) == next) {
            hitSelf = true;
            break;
        }
    }

    if (hitWall || hitSelf) {
        timer_.stop();
        state_ = State::GameOver;
        emit stateChanged(state_);
        emit changed();
        return;
    }

    snake_.prepend(next);
    if (eating) {
        score_ += 10;
        placeFood();
        emit scoreChanged(score_);
    } else {
        snake_.removeLast();
    }
    emit changed();
}

void GameModel::resetBoard() {
    snake_ = {QPoint(7, 10), QPoint(6, 10), QPoint(5, 10)};
    direction_ = Direction::Right;
    pendingDirection_ = Direction::Right;
    score_ = 0;
    state_ = State::Ready;
    placeFood();
}

void GameModel::placeFood() {
    if (snake_.size() >= columns() * rows()) {
        return;
    }
    do {
        food_ = QPoint(QRandomGenerator::global()->bounded(columns()),
                       QRandomGenerator::global()->bounded(rows()));
    } while (snake_.contains(food_));
}

bool GameModel::isOpposite(Direction direction) const noexcept {
    return (direction_ == Direction::Up && direction == Direction::Down) ||
           (direction_ == Direction::Down && direction == Direction::Up) ||
           (direction_ == Direction::Left && direction == Direction::Right) ||
           (direction_ == Direction::Right && direction == Direction::Left);
}

}  // namespace snake_rewind
