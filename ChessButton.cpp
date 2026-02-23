#include "ChessButton.hpp"

#include <QPainter>
#include <QPushButton>

namespace view {

	void ChessButton::setHighlight(bool enable) {
		if (highlited_ != enable) {
			highlited_ = enable;
			repaint();
		}
	}

	void ChessButton::paintEvent(QPaintEvent* paintEvent) {
		QPushButton::paintEvent(paintEvent);

		if (highlited_ == true) {
			QPainter painter(this);
			painter.setRenderHint(QPainter::Antialiasing);

			QColor green(0, 255, 0, 200);
			painter.setBrush(green);
			painter.setPen(Qt::NoPen);

			int diameter = width() / 2;
			QRect circleRect((width() - diameter) / 2, (height() - diameter) / 2, diameter, diameter);
			painter.drawEllipse(circleRect);
		}

	}
}
