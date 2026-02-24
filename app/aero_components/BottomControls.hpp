#pragma once

#include <QtWidgets>
#include "GlowingButton.hpp"

namespace Aero {

class BottomControlsContainer : public QWidget {
public:
    BottomControlsContainer(QWidget* parent);
protected:
    void paintEvent(QPaintEvent* event) override;
};

class SevenPhotoBottomControls : public BottomControlsContainer {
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