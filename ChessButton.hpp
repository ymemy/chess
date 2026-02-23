#ifndef CHESSBUTTON_HPP
#define CHESSBUTTON_HPP

#include <QPainter>
#include <QPushButton>

namespace view {

	class ChessButton : public QPushButton {
		Q_OBJECT
	public:

		explicit ChessButton(QWidget* parent = nullptr, bool highlighted = false) :
			QPushButton(parent), highlited_(highlighted) {
		};

		void setHighlight(bool enable);

	protected:

		void paintEvent(QPaintEvent* paintEvent) override;

	private:
		bool highlited_;
	};
}


#endif // !CHESSBUTTON_HPP
