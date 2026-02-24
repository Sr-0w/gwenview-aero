#pragma once

#include <QtWidgets>
#include <QGridLayout>

namespace Aero {

class GlassWindow : public QMainWindow {
public:
    GlassWindow(QWidget* parent = nullptr);

    void showEvent(QShowEvent* event) override;
};

class WindowWithChin : public GlassWindow {
	QGridLayout* containerGrid;
	QWidget* bottomContainer;

public:
    WindowWithChin(QWidget* parent = nullptr);

    QWidget *chin() const;

	// The real central widget contains the glassy bit so we've got to lie to the API user
    QWidget *centralWidget() const;
    void setCentralWidget(QWidget *widget);
    QWidget *takeCentralWidget();
};

}