#pragma once

#include "game_model.h"

#include <QMainWindow>
#include <QPointer>

class QLabel;
class QPushButton;

namespace snake_rewind {

class GameWidget;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void updateState(GameModel::State state);

private:
    GameModel model_;
    QPointer<GameWidget> gameWidget_;
    QPointer<QLabel> scoreLabel_;
    QPointer<QPushButton> startButton_;
    QPointer<QPushButton> pauseButton_;
};

}  // namespace snake_rewind
