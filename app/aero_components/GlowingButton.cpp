#include "GlowingButton.hpp"

using namespace Aero;

GlowingButton::GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QPixmap disabledImage, QString tooltipText, QWidget *parent) : QAbstractButton(parent) {
    this->idleImage = idleImage;
    this->hoverImage = hoverImage;
    this->pressImage = pressImage;
    this->disabledImage = disabledImage;
    this->setToolTip(tooltipText);
    this->setup();
}

GlowingButton::GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QPixmap disabledImage, QWidget *parent) : QAbstractButton(parent) {
    this->idleImage = idleImage;
    this->hoverImage = hoverImage;
    this->pressImage = pressImage;
    this->disabledImage = disabledImage;
    this->setup();
}

GlowingButton::GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QWidget *parent) : QAbstractButton(parent) {
    this->idleImage = idleImage;
    this->hoverImage = hoverImage;
    this->pressImage = pressImage;
    this->setup();
}

GlowingButton::GlowingButton(QWidget *parent) : QAbstractButton(parent) {
    this->setup();
}

void GlowingButton::setDisabled(bool disable) {
    QWidget::setDisabled(disable);
    this->disabled = disable;
    this->update();
}

void GlowingButton::setDrawIdleOnHover(bool drawIdle) {
    this->drawIdleOnHover = drawIdle;
}

void GlowingButton::enterEvent(QEnterEvent *event) {
    QWidget::enterEvent(event);
    if (this->animator->state() == QAbstractAnimation::Running) this->animator->pause();
    this->animator->setDuration(125);
    this->animator->setDirection(QAbstractAnimation::Forward);
    this->animator->start();
}

void GlowingButton::leaveEvent(QEvent *event) {
    QWidget::leaveEvent(event);
    if (this->animator->state() == QAbstractAnimation::Running) this->animator->pause();
    this->animator->setDuration(250);
    this->animator->setDirection(QAbstractAnimation::Backward);
    this->animator->start();
}

void GlowingButton::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    if (this->disabled) {
        if (this->disabledImage.isNull()) {
            painter.drawPixmap(0, 0, this->width(), this->height(), idleImage);
        } else {
            painter.drawPixmap(0, 0, this->width(), this->height(), disabledImage);
        }
    } else {
        // priority: press > hover > idle
        if (this->isDown()) { // pressed
            painter.drawPixmap(0, 0, this->width(), this->height(), pressImage);
        } else {
            if (this->hoverProgress >= 1.0f) { // only hover
                if (this->drawIdleOnHover) painter.drawPixmap(0, 0, this->width(), this->height(), idleImage);
                painter.drawPixmap(0, 0, this->width(), this->height(), hoverImage);
            } else if (this->hoverProgress <= 0.0f) { // only idle
                painter.drawPixmap(0, 0, this->width(), this->height(), idleImage);
            } else { // somewhere in the middle
                //painter.setOpacity(1.0f - (this->hoverProgress)); looks wonky so i'll skip this for now
                painter.drawPixmap(0, 0, this->width(), this->height(), idleImage);
                painter.setOpacity(this->hoverProgress);
                painter.drawPixmap(0, 0, this->width(), this->height(), hoverImage);
            }
        }
    }
}

void GlowingButton::setup() {
    this->setAttribute(Qt::WA_Hover, true);

    this->animator = new QVariantAnimation(this);
    this->animator->setDuration(125);
    this->animator->setStartValue(0.0f);
    this->animator->setEndValue(1.0f);

    QWidget::connect(this->animator, &QVariantAnimation::valueChanged, [this](QVariant currentValue) {
        this->hoverProgress = currentValue.toFloat();
        this->update();
    });
}
