/*
* Implementation classe Board dans view. Cette classe est responsable de l'affichage
* de l'echiquier et de la gestion des evenements de clic sur les boutons.
*
* \file   Board.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include <QtWidgets/QApplication>
#include <QButtonGroup>
#include <QPushButton>
#include <QMessageBox>
#include <QGridLayout>
#include <QPainter>
#include <QDebug>

#include <memory>
#include "Bishop.hpp"
#include "Board.hpp"
#include "Piece.hpp"
#include "King.hpp"
#include "Rook.hpp"
#include "Knight.hpp"
#include "ChessButton.hpp"

namespace view {

	//using team = std::vector<std::unique_ptr<model::Piece>>;

	Board::Board(const GameConfiguration& config, QWidget* parent) : QWidget(parent),
		maze_([&config]() {
		std::vector<std::unique_ptr<model::Piece>> pieces;
		int idCounter = 1;

		for (const auto& [position, pieceType, pieceColor] : config.pieces) {
			if (pieceType == model::PieceType::KING) {
				pieces.emplace_back(std::make_unique<model::King>(position, pieceColor, idCounter++));
			}
			else if (pieceType == model::PieceType::ROOK) {
				pieces.emplace_back(std::make_unique<model::Rook>(position, pieceColor, idCounter++));
			}
			else if (pieceType == model::PieceType::KNIGHT) {
				pieces.emplace_back(std::make_unique<model::Knight>(position, pieceColor, idCounter++));
			}
			else if (pieceType == model::PieceType::BISHOP) {
				pieces.emplace_back(std::make_unique<model::Bishop>(position, pieceColor, idCounter++));
			}
		}
		return model::Maze(std::move(pieces));
			}())

	{ // add catching 3 kings exception
		this->setWindowTitle(" Board ");
		layout_ = new QGridLayout(this);
		layout_->setSpacing(0);
		layout_->setContentsMargins(0, 0, 0, 0);

		for (int row = 0; row < model::NUMBER_OF_ROW; ++row) {
			for (int col = 0; col < model::NUMBER_OF_COLUMNS; ++col) {
				ChessButton* button = new ChessButton(this, false);
				model::Position buttonPosition = model::Position(row, col);

				button->setFixedSize(BUTTON_HEIGHT, BUTTON_WIDTH);
				if ((row + col) % 2 == 0)
					button->setStyleSheet("background-color: #9A6203");
				else {
					button->setStyleSheet("background-color: #D3AE70");
				}

				button->setProperty("Row", row);
				button->setProperty("Col", col);

				connect(button, &ChessButton::clicked, this, &Board::handlePressedButton);

				//initializePieceIcons(button, buttonPosition);
				layout_->addWidget(button, row, col);
			}
		}
		//connect(maze_, &model::Maze::positionChanged, this, &view::Board::updatePosition);
		QObject::connect(&maze_, &model::Maze::positionChanged, this, &Board::updatePosition);
		QObject::connect(&maze_, &model::Maze::invalidMoveOccured, this, &Board::illegalMoveMessage);
		QObject::connect(&maze_, &model::Maze::turnChanged, this, &Board::updatePlayerTurn);
		QObject::connect(&maze_, &model::Maze::gameOver, this, &Board::showGameOverPage);
		QObject::connect(&maze_, &model::Maze::transferPlayablePositions, this, &Board::showPlayablePositions);
		QObject::connect(&maze_, &model::Maze::hidePossiblePositions, this, &Board::hidePlayablePositions);

		this->setLayout(layout_);
	}

	void Board::setupGame(const GameConfiguration& gameConfig) {
		for (int row = 0; row < model::NUMBER_OF_ROW; ++row) {
			for (int col = 0; col < model::NUMBER_OF_COLUMNS; ++col) {
				QLayoutItem* item = layout_->itemAtPosition(row, col);
				if (item) {
					ChessButton* button = qobject_cast<ChessButton*>(item->widget());
					if (button) button->setIcon(QIcon());
				}
			}
		}
		maze_.clear();

		int kingCount = 0;
		for (const auto& [position, pieceType, pieceColor] : gameConfig.pieces) {
			if (pieceType == model::PieceType::KING) kingCount++;
		}

		try {
			if (kingCount > 2) {
				throw std::runtime_error("Invalid configuration: Maximum 2 kings allowed");
			}

			int idCounter = 1;
			for (const auto& [position, pieceType, pieceColor] : gameConfig.pieces) {
				std::unique_ptr<model::Piece> piece;
				switch (pieceType) {
				case model::PieceType::KING:
					piece = std::make_unique<model::King>(position, pieceColor, idCounter++);
					break;
				case model::PieceType::ROOK:
					piece = std::make_unique<model::Rook>(position, pieceColor, idCounter++);
					break;
				case model::PieceType::KNIGHT:
					piece = std::make_unique<model::Knight>(position, pieceColor, idCounter++);
					break;
				case model::PieceType::BISHOP:
					piece = std::make_unique<model::Bishop>(position, pieceColor, idCounter++);
					break;
				default: break;
				}
				if (piece) maze_.addPiece(piece);
			}

			for (const auto& piecePtr : maze_.getTeam()) {
				QLayoutItem* item = layout_->itemAtPosition(
					piecePtr->getPosition().row,
					piecePtr->getPosition().col
				);
				if (item) {
					ChessButton* button = qobject_cast<ChessButton*>(item->widget());
					if (button) {
						QString colorPrefix = (piecePtr->getPieceColor() == model::PieceColor::BLACK)
							? "Black" : "White";
						QString iconPath;
						switch (piecePtr->getPieceType()) {
						case model::PieceType::KING:
							iconPath = "ImagesPieces/" + colorPrefix + "King.png";
							break;
						case model::PieceType::ROOK:
							iconPath = "ImagesPieces/" + colorPrefix + "Rook.png";
							break;
						case model::PieceType::KNIGHT:
							iconPath = "ImagesPieces/" + colorPrefix + "Knight.png";
							break;
						case model::PieceType::BISHOP:
							iconPath = "ImagesPieces/" + colorPrefix + "Bishop.png";
						default: break;
						}
						button->setIcon(QIcon(iconPath));
						button->setIconSize(QSize(ICON_HEIGHT, ICON_WIDTH));
					}
				}
			}

		}
		catch (const std::runtime_error& e) {
			maze_.clear();
			qCritical() << e.what();
			QMessageBox::critical(this, "Error", e.what());
		}
	}

	void Board::initializePieceIcons(ChessButton* button, model::Position position)
	{
		for (auto&& piecePointer : maze_.getTeam()) {

			if (piecePointer->getPieceType() == model::PieceType::KING &&
				piecePointer->getPieceColor() == model::PieceColor::BLACK &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/BlackKing.png");
			}

			else if (piecePointer->getPieceType() == model::PieceType::KING &&
				piecePointer->getPieceColor() == model::PieceColor::WHITE &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/WhiteKing.png");
			}

			else if (piecePointer->getPieceType() == model::PieceType::ROOK &&
				piecePointer->getPieceColor() == model::PieceColor::BLACK &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/BlackRook.png");
			}
			else if (piecePointer->getPieceType() == model::PieceType::ROOK &&
				piecePointer->getPieceColor() == model::PieceColor::WHITE &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/WhiteRook.png");
			}
			else if (piecePointer->getPieceType() == model::PieceType::KNIGHT &&
				piecePointer->getPieceColor() == model::PieceColor::BLACK &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/BlackKnight.png");
			}
			else if (piecePointer->getPieceType() == model::PieceType::KNIGHT &&
				piecePointer->getPieceColor() == model::PieceColor::WHITE &&
				piecePointer->getPosition() == position) {

				setPieceIcon(button, "ImagesPieces/WhiteKnight.png");
			}
			
		}
	}

	void Board::handlePressedButton()
	{
		ChessButton* senderButton = qobject_cast<ChessButton*>(sender());

		int rowDst = senderButton->property("Row").toInt();
		int colDst = senderButton->property("Col").toInt();
		model::Position positionDst = model::Position(rowDst, colDst);

		if (selectedButton_ == nullptr) { // il s'agit du premier appui
			if (senderButton->icon().isNull()) {
				return;
			}

			selectedButton_ = senderButton;
			int colSrc = selectedButton_->property("Col").toInt();
			int rowSrc = selectedButton_->property("Row").toInt();
			model::Position positionSrc = model::Position(rowSrc, colSrc);

			emit(maze_.selectedSourceBoardPosition(positionDst));
			return;

		}

		emit(maze_.selectedDestinationBoardPosition(positionDst));

		selectedButton_ = nullptr;
	}

	void Board::updatePosition(const model::Position& positionSrc, const model::Position& positionDst)
	{
		QLayoutItem* itemAtInitialLayout = layout_->itemAtPosition(positionSrc.row, positionSrc.col);

		ChessButton* initialButton = qobject_cast<ChessButton*>(itemAtInitialLayout->widget());

		QIcon initialButtonIcon = initialButton->icon();

		if (initialButton) {
			initialButton->setIcon(QIcon(""));
		}

		QLayoutItem* itemFinalPosition = layout_->itemAtPosition(positionDst.row, positionDst.col);

		ChessButton* finalButton = qobject_cast<ChessButton*>(itemFinalPosition->widget());

		if (finalButton) {
			finalButton->setIcon(initialButtonIcon);
			finalButton->setIconSize(QSize(ICON_HEIGHT, ICON_WIDTH));
		}
	}

	void Board::setPieceIcon(ChessButton* button, const std::string& filePath)
	{
		QIcon icon = QIcon(QString::fromStdString(filePath));
		button->setIcon(icon);
		button->setIconSize(QSize(ICON_HEIGHT, ICON_WIDTH));
	}


	void Board::illegalMoveMessage()
	{
		QMessageBox::warning(this, "Illegal Move", "You cannot move there!");
	}

	void Board::updatePlayerTurn(const QString& player)
	{
		emit playerTurnChanged(player);
	}

	void Board::showGameOverPage(const QString& winner)
	{
		emit gameOverBoard(winner);
	}

	void Board::showPlayablePositions(const model::PlayablePositions& playablePositions)
	{
		lastPlayablePositions_ = playablePositions;
		for (const model::Position& position : lastPlayablePositions_) {

			QLayoutItem* itemAtPosition = layout_->itemAtPosition(position.row, position.col);
			if (!itemAtPosition) {
				continue;
			}

			ChessButton* chessButton = qobject_cast<ChessButton*>(itemAtPosition->widget());

			if (chessButton) {
				chessButton->setHighlight(true);
			}
		}
	}

	void Board::hidePlayablePositions()
	{
		for (const model::Position& position : lastPlayablePositions_) {
			QLayoutItem* itemAtPosition = layout_->itemAtPosition(position.row, position.col);
			if (!itemAtPosition) continue;

			ChessButton* chessButton = qobject_cast<ChessButton*>(itemAtPosition->widget());

			if (chessButton) {
				chessButton->setHighlight(false);
			}
		}
		lastPlayablePositions_.clear();
	}
}