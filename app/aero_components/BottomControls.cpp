#include "BottomControls.hpp"

using namespace Aero;

BottomControlsContainer::BottomControlsContainer(QWidget *parent) : QWidget(parent) {
    this->setObjectName("bottomControlsContainer");
    this->setFixedSize(406, 57);
}

void BottomControlsContainer::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.drawPixmap(0, 13, QPixmap(":/aero_components/bottom_controls/left_edge"));
    painter.drawPixmap(183, 4, QPixmap(":/aero_components/bottom_controls/slideshow_bg"));
    painter.drawPixmap(390, 13, QPixmap(":/aero_components/bottom_controls/right_edge"));

    painter.drawPixmap(16, 13, 167, 33, QPixmap(":/aero_components/bottom_controls/bg"));
    painter.drawPixmap(223, 13, 167, 33, QPixmap(":/aero_components/bottom_controls/bg"));

    painter.drawPixmap(356, 19, QPixmap(":/aero_components/bottom_controls/separator"));
}

SevenPhotoBottomControls::SevenPhotoBottomControls(QWidget *parent) : BottomControlsContainer(parent) {
    slideshowButton = new GlowingButton(QPixmap(":/aero_components/slideshow_button/normal"), QPixmap(":/aero_components/slideshow_button/hover"), QPixmap(":/aero_components/slideshow_button/press"), QPixmap(":/aero_components/slideshow_button/disabled"), "Play slide show (F11)",  this);
    slideshowButton->setFixedSize(44, 48);
    slideshowButton->move(181, 5);
    slideshowButton->setDisabled(true); // will re-enable in the future

    backButton = new GlowingButton(QPixmap(":/aero_components/back_button/normal"), QPixmap(":/aero_components/back_button/hover"), QPixmap(":/aero_components/back_button/press"), QPixmap(":/aero_components/back_button/disabled"), "Previous (Left arrow)",  this);
    backButton->setFixedSize(51, 25);
    backButton->move(130, 17);
    backButton->setDrawIdleOnHover(true);
    forwardButton = new GlowingButton(QPixmap(":/aero_components/forward_button/normal"), QPixmap(":/aero_components/forward_button/hover"), QPixmap(":/aero_components/forward_button/press"), QPixmap(":/aero_components/forward_button/disabled"), "Next (Right arrow)",  this);
    forwardButton->setFixedSize(51, 25);
    forwardButton->move(225, 17);
    forwardButton->setDrawIdleOnHover(true);

    zoomButton = new GlowingButton(QPixmap(":/aero_components/zoom_button/normal"), QPixmap(":/aero_components/zoom_button/hover"), QPixmap(":/aero_components/zoom_button/press"), QPixmap(":/aero_components/zoom_button/disabled"), "Changes the display size", this);
    zoomButton->setFixedSize(37, 25);
    zoomButton->setDisabled(true);
    zoomButton->move(27, 17);

    contentButton = new GlowingButton(QPixmap(":/aero_components/fit_button/normal"), QPixmap(":/aero_components/fit_button/hover"), QPixmap(":/aero_components/fit_button/press"), QPixmap(":/aero_components/fit_button/disabled"), "Fit to window (Ctrl+0)", this);
    contentButton->setFixedSize(27, 25);
    contentButton->setDisabled(true);
    contentButton->move(85, 17);

    rotateCCWButton = new GlowingButton(QPixmap(":/aero_components/rotate_ccw_button/normal"), QPixmap(":/aero_components/rotate_ccw_button/hover"), QPixmap(":/aero_components/rotate_ccw_button/press"), QPixmap(":/aero_components/rotate_ccw_button/disabled"), "Rotate counterclockwise (Ctrl+,)", this);
    rotateCCWButton->setFixedSize(25, 25);
    rotateCCWButton->move(288, 17);

    rotateCWButton = new GlowingButton(QPixmap(":/aero_components/rotate_cw_button/normal"), QPixmap(":/aero_components/rotate_cw_button/hover"), QPixmap(":/aero_components/rotate_cw_button/press"), QPixmap(":/aero_components/rotate_cw_button/disabled"), "Rotate clockwise (Ctrl+.)", this);
    rotateCWButton->setFixedSize(25, 25);
    rotateCWButton->move(321, 17);

    deleteButton = new GlowingButton(QPixmap(":/aero_components/delete_button/normal"), QPixmap(":/aero_components/delete_button/hover"), QPixmap(":/aero_components/delete_button/press"), QPixmap(":/aero_components/delete_button/disabled"), "Delete (Del)", this);
    deleteButton->setFixedSize(25, 25);
    deleteButton->move(367, 17);
}
