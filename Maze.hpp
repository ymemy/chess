/*
* Definition de la classe Tile et Maze.
* Le Maze est en sorte une matrice de cases (Tile) qui est un
* 'miroir' du board, mais pour gerer la logique dans le modele.
*
* \file   Maze.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef MAZE_HPP
#define MAZE_HPP

#include <QtWidgets/QApplication>
#include <QButtonGroup>
#include <QPushButton>
#include <QMessageBox>
#include <QGridLayout>

#include <vector>
#include <memory>
#include <map>
#include "Piece.hpp"
#include "TemporaryMove.hpp"
namespace model {

	constexpr int NUMBER_OF_ROW = 8;
	constexpr int NUMBER_OF_COLUMNS = 8;

	class Tile {
	public:
		Tile() = default;
		Tile(const Position& initialPosition) { position = initialPosition; };
		bool operator==(const Tile& otherTile);
		Position position;
		bool isOccupied = false;
	};

	class Maze : public QObject {

		Q_OBJECT

	public:

		Maze(std::vector<std::unique_ptr<Piece>>&& team);

		Maze(const Maze&) = delete; 
		Maze& operator=(const Maze&) = delete;
		Maze(Maze&& other) noexcept = default; 
		Maze& operator=(Maze&& other) noexcept;

		std::vector<std::unique_ptr<Piece>>& getTeam();

		std::unique_ptr<Piece>* findPieceAtPosition(const Position& position);
		PlayablePositions getPlayablePosition(std::unique_ptr<Piece>& piecePointer);
		void sendPlayablePositionsToBeHighlighted(const Position& position);

		bool isThereAPieceAtPosition(const Position& position) const;
		bool isThePositionInTheBoard(const Position& position) const;
		bool isThereATeamate(const Position& position, const std::unique_ptr<Piece>& currentPiecePointer);
		bool isTherePieceInBetween(const Position& currentPosition, const Position& targetPosition) const;
		
		bool isItTheRightTurn(std::unique_ptr<Piece>& currentPiecePointer) const;
		void changeTurn();
		void filterSpecifically(const Position& currentPosition, const std::unique_ptr<Piece>& currentPiecePointer,
								PlayablePositions& playablePositions);

		bool isKingInCheck(const Position& kingPosition, PieceColor kingColor);

		void setRookFilteredPosition(const Position& currentPosition, 
			std::unique_ptr<Piece>& currentPiecePointer);
		bool canGoThereRook(const Position& currentPosition, const Position& nextPosition,
			std::unique_ptr<Piece>& currentPiecePointer);

		void setKingFilteredPosition(const Position& currentPosition, 
			std::unique_ptr<Piece>& currentPiecePointer);
		bool canGoThereKing(const Position& currentPosition, const Position& nextPosition,
			std::unique_ptr<Piece>& currentPiecePointer);

		void setKnightFilteredPosition(const Position& currentPosition,
			std::unique_ptr<Piece>& currentPiecePointer);
		bool canGoThereKnight(const Position& currentPosition, const Position& nextPosition,
			std::unique_ptr<Piece>& currentPiecePointer);

		void setBishopFilteredPosition(const Position& currentPosition,
			std::unique_ptr<Piece>& currentPiecePointer);
		bool canGoThereBishop(const Position& currentPosition, const Position& nextPosition,
			std::unique_ptr<Piece>& currentPiecePointer);

		bool canGoThere(const Position& currentPosition, const Position& nextPosition,
			std::unique_ptr<Piece>& currentPiecePointer);

		void eatPiece(Piece* pieceToEat);

		void handleMove();
		void clear();
		void addPiece(std::unique_ptr<Piece>& piece);
		~Maze() noexcept override = default;

		class TooManyKingsException : public std::exception {
		public:
			const char* what() const noexcept override {
				return "Error: There cannot be more than 2 kings in the game!";
			}
		};

	signals:

		void selectedDestinationBoardPosition(const Position& positionDst);
		void selectedSourceBoardPosition(const Position& positionSrc);
		void positionChanged(const Position& positionSrc, const Position& positionDst);
		void turnChanged(const QString& player);
		void invalidMoveOccured();
		void gameOver(const QString& winner);
		void transferPlayablePositions(const PlayablePositions& playablePositions);
		void hidePossiblePositions();

	public slots:

		void receiveDestinationBoardPosition(const Position& positionDst);
		void receiveSourceBoardPosition(const Position& positionSrc);

	private:

		std::vector<std::unique_ptr<Piece>> team_;
		Position selectedFormerTile_ = Position(0, 0);
		Position selectedCurrentTile_ = Position(0, 1);

		PlayablePositions rookFilteredPosition_;
		PlayablePositions kingFilteredPosition_;
		PlayablePositions knightFilteredPosition_;
		PlayablePositions bishopFilteredPosition_;

		bool blackIsPlaying_ = false;
		bool whiteIsPlaying_ = true;
	};

}

#endif