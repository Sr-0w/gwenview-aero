#include <QToolButton>
#include <QString>
#include <QWidget>
#include <QIcon>
#include <QPixmap>
#include <QPaintEvent>
#include <QPainter>

namespace Aero {

class CommandButton : public QToolButton {
	Q_OBJECT
public:
	CommandButton(QWidget* parent = nullptr);
	CommandButton(QString newText, QWidget* parent = nullptr);

	void setText(QString newText);
	void setIcon(QIcon newImage);
protected:
	void paintEvent(QPaintEvent* event) override;
	QSize sizeHint() const override;
private:
	void setup();

	bool hasIcon() const {
		return (!this->icon().isNull()) && (toolButtonStyle() != Qt::ToolButtonTextOnly);
	}

	bool hasText() const {
		return (!this->text().isEmpty()) && (toolButtonStyle() != Qt::ToolButtonIconOnly);
	}

	QFont font;
};

}