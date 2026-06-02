#pragma once

#include <QWidget>
#include "GlowingButton.hpp"

namespace Aero {

class BottomControlsContainer : public QWidget {
    Q_OBJECT
public:
    BottomControlsContainer(QWidget* parent);
protected:
    void paintEvent(QPaintEvent* event) override;
    QSize sizeHint() const override;
};

class SevenPhotoBottomControls : public BottomControlsContainer {
    Q_OBJECT
public:
	GlowingButton* slideshowButton;
	GlowingButton* backButton;
	GlowingButton* forwardButton;
	GlowingButton* zoomButton;
	GlowingButton* contentButton;
	GlowingButton* rotateCCWButton;
	GlowingButton* rotateCWButton;
	GlowingButton* deleteButton;

    SevenPhotoBottomControls(QWidget* parent);
};

}
