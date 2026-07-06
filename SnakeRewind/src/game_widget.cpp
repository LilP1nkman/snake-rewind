#include "game_widget.h"

#include <QKeyEvent>
#include <QPainter>
#include <QPainterPath>

namespace snake_rewind {

GameWidget::GameWidget(GameModel& model, QWidget* parent)
    : QWidget(parent), model_(model), snakeTexture_(":/images/snake.jpg") {
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(560, 460);
    connect(&model_, &GameModel::changed, this, qOverload<>(&GameWidget::update));
}

void GameWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor("#14213d"));

    const qreal cellWidth = static_cast<qreal>(width()) / GameModel::columns();
    const qreal cellHeight = static_cast<qreal>(height()) / GameModel::rows();

    painter.setPen(QPen(QColor(255, 255, 255, 18), 1));
    for (int x = 1; x < GameModel::columns(); ++x) {
        painter.drawLine(QPointF(x * cellWidth, 0), QPointF(x * cellWidth, height()));
    }
    for (int y = 1; y < GameModel::rows(); ++y) {
        painter.drawLine(QPointF(0, y * cellHeight), QPointF(width(), y * cellHeight));
    }

    const auto cellRect = [cellWidth, cellHeight](const QPoint& point) {
        return QRectF(point.x() * cellWidth + 2, point.y() * cellHeight + 2,
                      cellWidth - 4, cellHeight - 4);
    };

    // 食物绘制成小鱼：椭圆身体、三角尾巴和眼睛。
    const QRectF foodRect = cellRect(model_.food());
    const QRectF fishBody(foodRect.left() + foodRect.width() * 0.12,
                          foodRect.top() + foodRect.height() * 0.22,
                          foodRect.width() * 0.62,
                          foodRect.height() * 0.56);
    QPainterPath fishPath;
    fishPath.addEllipse(fishBody);
    fishPath.moveTo(foodRect.right(), foodRect.top() + foodRect.height() * 0.18);
    fishPath.lineTo(foodRect.left() + foodRect.width() * 0.68, foodRect.center().y());
    fishPath.lineTo(foodRect.right(), foodRect.bottom() - foodRect.height() * 0.18);
    fishPath.closeSubpath();
    painter.setPen(QPen(QColor("#f77f00"), 1));
    painter.setBrush(QColor("#fcbf49"));
    painter.drawPath(fishPath);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#14213d"));
    painter.drawEllipse(QPointF(fishBody.left() + fishBody.width() * 0.22,
                                fishBody.top() + fishBody.height() * 0.35), 1.8, 1.8);

    for (int index = model_.snake().size() - 1; index >= 0; --index) {
        const QRectF target = cellRect(model_.snake().at(index));
        if (index == 0) {
            QPainterPath clipPath;
            clipPath.addRoundedRect(target, 5, 5);
            painter.save();
            painter.setClipPath(clipPath);
            painter.drawPixmap(target, snakeTexture_, snakeTexture_.rect());
            painter.restore();
        } else {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#8d99ae"));
            painter.drawRoundedRect(target, 5, 5);
        }

        // 用亮色边框突出猫咪蛇头，蛇身使用柔和的灰色描边。
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(index == 0 ? QColor("#80ed99") : QColor("#c8d0dc"),
                            index == 0 ? 3 : 1));
        painter.drawRoundedRect(target, 5, 5);
    }

    if (model_.state() != GameModel::State::Running) {
        painter.fillRect(rect(), QColor(0, 0, 0, 115));
        painter.setPen(Qt::white);
        QFont font = painter.font();
        font.setBold(true);
        font.setPointSize(24);
        painter.setFont(font);
        QString text = tr("点击开始");
        if (model_.state() == GameModel::State::Paused) text = tr("已暂停");
        if (model_.state() == GameModel::State::GameOver) text = tr("游戏结束");
        painter.drawText(rect(), Qt::AlignCenter, text);
    }
}

void GameWidget::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Up:    model_.setDirection(GameModel::Direction::Up); break;
    case Qt::Key_Down:  model_.setDirection(GameModel::Direction::Down); break;
    case Qt::Key_Left:  model_.setDirection(GameModel::Direction::Left); break;
    case Qt::Key_Right: model_.setDirection(GameModel::Direction::Right); break;
    default: QWidget::keyPressEvent(event); return;
    }
    event->accept();
}

}  // namespace snake_rewind
