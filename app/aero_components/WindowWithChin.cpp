#include "WindowWithChin.hpp"

#ifdef Q_OS_LINUX
#include <KF6/KWindowSystem/kwindoweffects.h>
#elif defined(Q_OS_WIN)
#include <windows.h>
#include <dwmapi.h>
#endif

using namespace Aero;

class InnerWindowFrame : public QWidget {
public:
	InnerWindowFrame(QWidget* parent = nullptr) : QWidget(parent) {
		// setAttribute(Qt::WA_TranslucentBackground);  // Idk what the point of a translucent bg was meant to be, content will always be opaque
	}
#ifndef Q_OS_WIN
// only draw a custom border if not on windows
protected:
	void paintEvent(QPaintEvent* event) override {
		Q_UNUSED(event);
		QPainter painter(this);
		painter.setRenderHint(QPainter::Antialiasing, false);
		painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

		painter.setPen(QPen(QColor(0, 0, 0, 192), 1));
		painter.drawRect(1, 1, width() - 3, height() - 3);

		painter.setPen(QPen(QColor(255, 255, 255, 127), 1));
		painter.drawLine(0, 1, 0, height() - 2); // left edge
		painter.drawLine(width() - 1, 1, width() - 1, height() - 2); // right edge
		painter.drawLine(1, 0, width() - 2, 0); // top edge
		painter.drawLine(1, height() - 1, width() - 2, height() - 1); // bottom edge

		painter.drawPoint(1, 1); // TL
		painter.drawPoint(width() - 2, 1); // TR
		painter.drawPoint(1, height() - 2); // BL
		painter.drawPoint(width() - 2, height() - 2); // BR
	}
#endif
};

GlassWindow::GlassWindow() : KXmlGuiWindow() {
    this->setObjectName("mainWindow");
}

void GlassWindow::showEvent(QShowEvent *event) {
    QMainWindow::showEvent(event);
#ifdef Q_OS_LINUX
    // reference: https://gitgud.io/wackyideas/aero-glass-pane/-/blob/master/mainwindow.cpp
    KWindowEffects::enableBlurBehind(QGuiApplication::topLevelWindows().at(0), true, QRegion(0, 0, 0, 0));
#elif defined(Q_OS_WIN)
    HWND hwnd = reinterpret_cast<HWND>(this->winId());
    MARGINS margins = {0, 0, 0, 57}; // left, right, top, bottom
    HRESULT hr = DwmExtendFrameIntoClientArea(hwnd, &margins);
#endif
}

WindowWithChin::WindowWithChin() : GlassWindow() {
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_NoSystemBackground, true);

    QWidget* mainContainer = new QWidget(this);
    this->QMainWindow::setCentralWidget(mainContainer);

    QVBoxLayout* containerLayout = new QVBoxLayout(mainContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    containerLayout->setSpacing(0);

    QWidget* contentContainer = new InnerWindowFrame(mainContainer);
    contentContainer->setObjectName("contentContainer");
    contentContainer->setGeometry(0, 0, this->size().width(), this->size().height() - 57);

    containerGrid = new QGridLayout(contentContainer);
#ifdef Q_OS_LINUX
    containerGrid->setContentsMargins(2, 2, 2, 2);
#else
    containerGrid->setContentsMargins(0, 0, 0, 0);
#endif
    containerGrid->setSpacing(0);

    // Chin
    bottomContainer = new QWidget(mainContainer);
    bottomContainer->setObjectName("bottomContainer");
    bottomContainer->setGeometry(0, contentContainer->size().height(), this->size().width(), /*57*/0);

    containerLayout->addWidget(contentContainer);
    containerLayout->addWidget(bottomContainer);
}

QWidget *WindowWithChin::chin() const {
    return bottomContainer;
}

QWidget *WindowWithChin::centralWidget() const {
    return (containerGrid->count() > 0) ? containerGrid->itemAt(0)->widget() : nullptr;
}

void WindowWithChin::setCentralWidget(QWidget *widget) {
    if (containerGrid->count() > 0)
        takeCentralWidget()->deleteLater();

    containerGrid->addWidget(widget);
}

QWidget *WindowWithChin::takeCentralWidget() {
    return (containerGrid->count() > 0) ? containerGrid->takeAt(0)->widget() : nullptr;
}
