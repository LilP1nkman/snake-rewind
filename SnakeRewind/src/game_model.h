#pragma once

#include <QObject>
#include <QPoint>
#include <QTimer>
#include <QVector>

namespace snake_rewind {

class GameModel final : public QObject {
    Q_OBJECT

public:
    enum class Direction { Up, Down, Left, Right };
    enum class State { Ready, Running, Paused, GameOver };

    explicit GameModel(QObject* parent = nullptr);

    [[nodiscard]] const QVector<QPoint>& snake() const noexcept;
    [[nodiscard]] QPoint food() const noexcept;
    [[nodiscard]] int score() const noexcept;
    [[nodiscard]] State state() const noexcept;
    [[nodiscard]] static constexpr int columns() noexcept { return 24; }
    [[nodiscard]] static constexpr int rows() noexcept { return 20; }

public slots:
    void start();
    void pause();
    void restart();
    void setDirection(Direction direction);

signals:
    void changed();
    void scoreChanged(int score);
    void stateChanged(snake_rewind::GameModel::State state);

private slots:
    void advance();

private:
    void resetBoard();
    void placeFood();
    [[nodiscard]] bool isOpposite(Direction direction) const noexcept;

    QVector<QPoint> snake_;
    QPoint food_;
    QTimer timer_;
    Direction direction_{Direction::Right};
    Direction pendingDirection_{Direction::Right};
    State state_{State::Ready};
    int score_{0};
};

}  // namespace snake_rewind

Q_DECLARE_METATYPE(snake_rewind::GameModel::State)
