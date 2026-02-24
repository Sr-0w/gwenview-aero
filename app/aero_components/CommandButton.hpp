#include <QPushButton>
#include <QString>
#include <QWidget>
#include <QIcon>
#include <QPixmap>
#include <QPaintEvent>
#include <QPainter>

namespace Aero {

class CommandButton : public QPushButton {
	Q_OBJECT
public:
	CommandButton(QWidget* parent = nullptr);
	CommandButton(QString newText, QWidget* parent = nullptr);
	CommandButton(QString newText, bool dropdown, QWidget* parent = nullptr);

	void setText(QString newText);
	void setImage(QIcon newImage);
	void setImage(QPixmap newImage);
protected:
	void paintEvent(QPaintEvent* event) override;
private:
	void setup();
	void adjustWidth();

	QFont font;
	QIcon image;
	QString text;
	QString tooltip;
	bool hasDropdown = false;
};

}