#include "CommandButton.hpp"

using namespace Aero;

CommandButton::CommandButton(QWidget* parent) : QToolButton(parent) {
	this->setup();
}
CommandButton::CommandButton(QString newText, QWidget* parent) : QToolButton(parent) {
	this->setup();
	setText(newText);
}
void CommandButton::setText(QString newText) {
	QToolButton::setText(newText);
	this->updateGeometry();
}
void CommandButton::setIcon(QIcon newImage) {
	QToolButton::setIcon(newImage);
	this->updateGeometry();
}

void CommandButton::paintEvent(QPaintEvent* event) {
	QPainter painter = QPainter(this);
	bool isDown = this->isDown();

	if (hasIcon()) {
		this->icon().paint(&painter, (isDown ? 16 : 15), (isDown ? 6 : 5), 16, 16);
	}

	if (hasText()) {
		painter.setPen(QColor(30, 57, 91));
		painter.setFont(this->font);
		QPoint textPoint = QPoint((isDown ? 16 : 15) + (hasIcon() ? 20 : 0), (isDown ? 18 : 17));

		QFontMetrics fm(this->font);
		QRect bounding = fm.boundingRect(QString(this->text()));

		painter.drawText(QRect(textPoint.x(), textPoint.y() - 13, bounding.width(), bounding.height()), Qt::TextShowMnemonic, this->text());
	}

	if (this->menu()) {
		painter.drawPixmap(this->width() - 26 + (isDown ? 1 : 0), (isDown ? 9 : 8), QPixmap(":/aero_components/command_bar/dropdown"));
	}
}

void CommandButton::setup() {
	this->setFixedHeight(26);
	this->setAttribute(Qt::WA_StyledBackground, true);
	this->setPopupMode(QToolButton::InstantPopup);
	this->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

	this->setObjectName("commandButton");
	this->font = QFont("Segoe UI", 9);

	this->updateGeometry();
}

QSize CommandButton::sizeHint() const {
	int width = 30; // 15px padding on each side
	if (hasIcon()) width += 20; // 16px image + 4px padding
	if (hasText()) {
		QFontMetrics fm(this->font);
		width += fm.boundingRect(QString(this->text()).replace("&", "")).width();
	}
	if (this->menu()) width += 16;
	
	QSize ret(width, -1);
	return ret;
}