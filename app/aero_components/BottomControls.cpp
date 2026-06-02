#include "BottomControls.hpp"

using namespace Aero;

BottomControlsContainer::BottomControlsContainer(QWidget *parent) : QWidget(parent) {
    setObjectName("bottomControlsContainer");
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

QSize BottomControlsContainer::sizeHint() const
{
    return QSize(406, 57);
}

SevenPhotoBottomControls::SevenPhotoBottomControls(QWidget *parent) : BottomControlsContainer(parent) {
    slideshowButton = new GlowingButton(QPixmap(":/aero_components/slideshow_button/normal"), QPixmap(":/aero_components/slideshow_button/hover"), QPixmap(":/aero_components/slideshow_button/press"), QPixmap(":/aero_components/slideshow_button/disabled"), this);
    slideshowButton->setFixedSize(44, 48);
    slideshowButton->move(181, 5);

    backButton = new GlowingButton(QPixmap(":/aero_components/back_button/normal"), QPixmap(":/aero_components/back_button/hover"), QPixmap(":/aero_components/back_button/press"), QPixmap(":/aero_components/back_button/disabled"), this);
    backButton->setFixedSize(51, 25);
    backButton->move(130, 17);
    backButton->setDrawIdleOnHover(true);
    forwardButton = new GlowingButton(QPixmap(":/aero_components/forward_button/normal"), QPixmap(":/aero_components/forward_button/hover"), QPixmap(":/aero_components/forward_button/press"), QPixmap(":/aero_components/forward_button/disabled"), this);
    forwardButton->setFixedSize(51, 25);
    forwardButton->move(225, 17);
    forwardButton->setDrawIdleOnHover(true);

    zoomButton = new GlowingButton(QPixmap(":/aero_components/zoom_button/normal"), QPixmap(":/aero_components/zoom_button/hover"), QPixmap(":/aero_components/zoom_button/press"), QPixmap(":/aero_components/zoom_button/disabled"), this);
    zoomButton->setFixedSize(37, 25);
    zoomButton->move(27, 17);

    contentButton = new GlowingButton(QPixmap(":/aero_components/fit_button/normal"), QPixmap(":/aero_components/fit_button/hover"), QPixmap(":/aero_components/fit_button/press"), QPixmap(":/aero_components/fit_button/disabled"), this);
    contentButton->setFixedSize(27, 25);
    contentButton->move(85, 17);

    rotateCCWButton = new GlowingButton(QPixmap(":/aero_components/rotate_ccw_button/normal"), QPixmap(":/aero_components/rotate_ccw_button/hover"), QPixmap(":/aero_components/rotate_ccw_button/press"), QPixmap(":/aero_components/rotate_ccw_button/disabled"), this);
    rotateCCWButton->setFixedSize(25, 25);
    rotateCCWButton->move(288, 17);

    rotateCWButton = new GlowingButton(QPixmap(":/aero_components/rotate_cw_button/normal"), QPixmap(":/aero_components/rotate_cw_button/hover"), QPixmap(":/aero_components/rotate_cw_button/press"), QPixmap(":/aero_components/rotate_cw_button/disabled"), this);
    rotateCWButton->setFixedSize(25, 25);
    rotateCWButton->move(321, 17);

    deleteButton = new GlowingButton(QPixmap(":/aero_components/delete_button/normal"), QPixmap(":/aero_components/delete_button/hover"), QPixmap(":/aero_components/delete_button/press"), QPixmap(":/aero_components/delete_button/disabled"), this);
    deleteButton->setFixedSize(25, 25);
    deleteButton->move(367, 17);
}
