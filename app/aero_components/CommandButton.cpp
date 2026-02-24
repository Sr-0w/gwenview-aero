#include "CommandButton.hpp"

using namespace Aero;

CommandButton::CommandButton(QWidget* parent) : QPushButton(parent) {
	this->setup();
}
CommandButton::CommandButton(QString newText, QWidget* parent) : QPushButton(parent), text(newText) {
	this->setup();
}
CommandButton::CommandButton(QString newText, bool dropdown, QWidget* parent) : QPushButton(parent), text(newText), hasDropdown(dropdown) {
	this->setup();
}
void CommandButton::setText(QString newText) {
	QAbstractButton::setText(newText);
	this->text = newText;
	this->adjustWidth();
}
void CommandButton::setImage(QIcon newImage) {
	this->image = QIcon(newImage);
	this->adjustWidth();
}
void CommandButton::setImage(QPixmap newImage) {
	this->image = QIcon(newImage);
	this->adjustWidth();
}

void CommandButton::paintEvent(QPaintEvent* event) {
	QPainter painter = QPainter(this);
	bool hasImage = !this->image.isNull();
	bool isDown = this->isDown();

	if (hasImage) {
		this->image.paint(&painter, (isDown ? 16 : 15), (isDown ? 6 : 5), 16, 16);
	}

	if (!this->text.isEmpty()) {
		painter.setPen(QColor(30, 57, 91));
		painter.setFont(this->font);
		QPoint textPoint = QPoint((isDown ? 16 : 15) + (hasImage ? 20 : 0), (isDown ? 18 : 17));

		QFontMetrics fm(this->font);
		QRect bounding = fm.boundingRect(QString(this->text));

		painter.drawText(QRect(textPoint.x(), textPoint.y() - 13, bounding.width(), bounding.height()), Qt::TextShowMnemonic, this->text);
	}

	if (this->hasDropdown) {
		painter.drawPixmap(this->width() - 26 + (isDown ? 1 : 0), (isDown ? 9 : 8), QPixmap(":/command_bar/dropdown"));
	}
}

void CommandButton::setup() {
	this->setFixedHeight(26);
	this->setAttribute(Qt::WA_StyledBackground, true);

	this->setObjectName("commandButton");
	this->font = QFont("Segoe UI", 9);

	this->setText(this->text);

	this->adjustWidth();
}
void CommandButton::adjustWidth() {
	int width = 30; // 15px padding on each side
	if (!this->image.isNull()) width += 20; // 16px image + 4px padding
	if (!this->text.isEmpty()) {
		QFontMetrics fm(this->font);
		width += fm.boundingRect(QString(this->text).replace("&", "")).width();
	}
	if (this->hasDropdown) width += 16;
	this->setFixedWidth(width);
}