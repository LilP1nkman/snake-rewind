#pragma once

#include "game_model.h"

#include <QWidget>
#include <QPixmap>

namespace snake_rewind {

class GameWidget final : public QWidget {
    Q_OBJECT

public:
    explicit GameWidget(GameModel& model, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    GameModel& model_;
    QPixmap snakeTexture_;
};

}  // namespace snake_rewind
