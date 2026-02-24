#pragma once

#include <QtWidgets>

namespace Aero {

class GlowingButton : public QToolButton {
public:
    GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QPixmap disabledImage, QString tooltipText, QWidget* parent = nullptr);
    GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QPixmap disabledImage, QWidget* parent = nullptr);
    GlowingButton(QPixmap idleImage, QPixmap hoverImage, QPixmap pressImage, QWidget* parent = nullptr);
    GlowingButton(QWidget* parent = nullptr);

    void setDrawIdleOnHover(bool drawIdle);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
private:
    void setup();

	float hoverProgress = 0.0;
	QVariantAnimation* animator = nullptr;

	bool drawIdleOnHover = false;
	QPixmap idleImage;
	QPixmap hoverImage;
	QPixmap pressImage;
	QPixmap disabledImage; // optional
};

}