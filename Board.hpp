/*
* Definition de la classe Board. Cette classe est responsable de l'affichage
* de l'echiquier et de la gestion des evenements de clic sur les boutons.
*
* \file   Board.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef BOARD_HPP
#define BOARD_HPP

#include <QtWidgets/QApplication>
#include <QButtonGroup>
#include <QPushButton>
#include <QMessageBox>
#include <QGridLayout>
#include <algorithm>

#include <utility>
#include <memory>
#include <vector>

#include "Piece.hpp"
#include "Maze.hpp"
#include "GameConfiguration.hpp"
#include "ChessButton.hpp"

namespace view {

	constexpr int BUTTON_HEIGHT = 80;
	constexpr int BUTTON_WIDTH = 80;
	constexpr int ICON_HEIGHT = 70;
	constexpr int ICON_WIDTH = 70;

	class Board : public QWidget {
		Q_OBJECT

	public:
		Board(const GameConfiguration& config, QWidget* parent = nullptr);
		void initializePieceIcons(ChessButton* button, model::Position position);
		void setupGame(const GameConfiguration& gameConfig);
		void setPieceIcon(ChessButton* button, const std::string& filePath);

	signals:
		void updatedPosition(const model::Position& positionSrc, const model::Position& positionDst);
		void gameOverBoard(const QString& winner); 
		void playerTurnChanged(const QString& player);

	public slots:

		void handlePressedButton();
		void updatePosition(const model::Position& positionSrc, const model::Position& positionDst);
		void illegalMoveMessage();
		void updatePlayerTurn(const QString& player);
		void showGameOverPage(const QString& winner);
		void showPlayablePositions(const model::PlayablePositions& playablePositions);
		void hidePlayablePositions();

	private:
		model::Maze maze_;
		QGridLayout* layout_;
		ChessButton* selectedButton_ = nullptr;
		GameConfiguration currentConfig_;
		model::PlayablePositions lastPlayablePositions_ = {};
	};

}

#endif