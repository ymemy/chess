/*
* Implementation classe Maze dans model.
*
* \file   Maze.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include <vector>
#include <memory>
#include "Maze.hpp"

namespace model {
	static constexpr int MAX_NUMBER_ROW_OR_COLUMN = 7;

	bool Tile::operator==(const Tile& otherTile)
	{
		return position == otherTile.position;
	}

	Maze::Maze(std::vector<std::unique_ptr<Piece>>&& team)
	{
		int kingCount = 0;

		for (auto&& piecePointer : team) {
			if (piecePointer->getPieceType() == PieceType::KING) {
				++kingCount;
			}

			team_.push_back(std::move(piecePointer));
		}

		if (kingCount > 2) {
			throw TooManyKingsException();
		}

		connect(this, &Maze::selectedSourceBoardPosition, this, &Maze::receiveSourceBoardPosition);
		connect(this, &Maze::selectedDestinationBoardPosition, this, &Maze::receiveDestinationBoardPosition);
	}

	Maze& Maze::operator=(Maze&& other) noexcept {
		if (this != &other) {
			team_ = std::move(other.team_);
			selectedFormerTile_ = std::move(other.selectedFormerTile_);
			selectedCurrentTile_ = std::move(other.selectedCurrentTile_);
			rookFilteredPosition_ = std::move(other.rookFilteredPosition_);
			kingFilteredPosition_ = std::move(other.kingFilteredPosition_);
			knightFilteredPosition_ = std::move(other.knightFilteredPosition_);
			blackIsPlaying_ = other.blackIsPlaying_;
			whiteIsPlaying_ = other.whiteIsPlaying_;
		}
		return *this;
	}

	std::vector<std::unique_ptr<Piece>>& Maze::getTeam()
	{
		return team_;
	}

	std::unique_ptr<Piece>* Maze::findPieceAtPosition(const Position& position)
	{
		for (auto&& piecePointer : team_) {
			if (piecePointer->getPosition() == position) return &piecePointer;
		}
		return nullptr;
	}

	PlayablePositions Maze::getPlayablePosition(std::unique_ptr<Piece>& piecePointer)
	{
		Position currentPosition = piecePointer->getPosition();

		if (piecePointer->getPieceType() == PieceType::KING) {
			setKingFilteredPosition(currentPosition, piecePointer);
			return kingFilteredPosition_;
		}
		else if (piecePointer->getPieceType() == PieceType::ROOK) {
			setRookFilteredPosition(currentPosition, piecePointer);
			return rookFilteredPosition_;
		}
		else if (piecePointer->getPieceType() == PieceType::KNIGHT){
			setKnightFilteredPosition(currentPosition, piecePointer);
			return knightFilteredPosition_;
		}
		else if (piecePointer->getPieceType() == PieceType::BISHOP) {
			setBishopFilteredPosition(currentPosition, piecePointer);
			return bishopFilteredPosition_;
		}
	}

	void Maze::sendPlayablePositionsToBeHighlighted(const Position& position)
	{
		auto pointerToPiecePointer = findPieceAtPosition(position);
		const PlayablePositions playablePositions = getPlayablePosition(*pointerToPiecePointer);
		if (!playablePositions.empty() && isItTheRightTurn(*pointerToPiecePointer)) {
			emit transferPlayablePositions(playablePositions);
		}
	}

	bool Maze::isThereAPieceAtPosition(const Position& position) const
	{
		for (const auto& piecePointer : team_) {
			if (piecePointer->getPosition() == position) {
				return true;
			}
		}
		return false;
	}

	bool Maze::isThePositionInTheBoard(const Position& position) const
	{
		return position.row >= 0 && position.row <= MAX_NUMBER_ROW_OR_COLUMN &&
			position.col >= 0 && position.col <= MAX_NUMBER_ROW_OR_COLUMN;
	}


	bool Maze::isThereATeamate(const Position& position, const std::unique_ptr<Piece>& currentPiecePointer)
	{
		auto ptr = findPieceAtPosition(position);
		if (ptr == nullptr) {
			return false;
		}
		else if ((*ptr)->getPieceColor() == currentPiecePointer->getPieceColor()) {
			return true;
		}
		return false;
	}

	bool model::Maze::isItTheRightTurn(std::unique_ptr<Piece>& currentPiecePointer) const
	{
		if (blackIsPlaying_ && currentPiecePointer->getPieceColor() == PieceColor::BLACK) {
			return true;
		}
		if (whiteIsPlaying_ && currentPiecePointer->getPieceColor() == PieceColor::WHITE) {
			return true;
		}
		return false;
	}

	void Maze::changeTurn()
	{
		blackIsPlaying_ = !blackIsPlaying_;
		whiteIsPlaying_ = !whiteIsPlaying_;

		if (blackIsPlaying_) {
			emit turnChanged("Black");
		}
		else {
			emit turnChanged("White");
		}
	}

	void Maze::filterSpecifically(const Position& currentPosition, const std::unique_ptr<Piece>& currentPiecePointer,
								  PlayablePositions& playablePositions)
	{
		for(auto it = playablePositions.begin(); it != playablePositions.end(); )
		{
			if (!isThePositionInTheBoard(*it) || isThereATeamate(*it, currentPiecePointer) ||
				isTherePieceInBetween(currentPosition, *it)) {
				it = playablePositions.erase(it);
			}
			else {
				++it;
			}
		}
	}

	void Maze::receiveSourceBoardPosition(const Position& positionSource)
	{
		selectedFormerTile_ = positionSource;
		sendPlayablePositionsToBeHighlighted(positionSource);
	}

	void Maze::receiveDestinationBoardPosition(const Position& positionDst)
	{
		selectedCurrentTile_ = positionDst;
		handleMove();
		emit hidePossiblePositions();
	}

	void Maze::handleMove()
	{
		if (selectedFormerTile_ == selectedCurrentTile_) {
			return; 
		}

		auto piecePointer = findPieceAtPosition(selectedFormerTile_);

		if (!piecePointer || !isItTheRightTurn(*piecePointer)) {
			return; // not right turn/no piece selected
		}

		else if (!canGoThere(selectedFormerTile_, selectedCurrentTile_, *piecePointer)) {
			emit invalidMoveOccured();
			return; // invalid move
		}

		auto targetPiecePointer = findPieceAtPosition(selectedCurrentTile_);
		if (targetPiecePointer) {
			if ((*targetPiecePointer)->getPieceColor() != (*piecePointer)->getPieceColor()) {

				if ((*targetPiecePointer)->getPieceType() == PieceType::KING) {
					QString winner = blackIsPlaying_ ? "Black" : "White";
					emit gameOver(winner);
					return; 
				}
				(*piecePointer)->move(selectedCurrentTile_);
				eatPiece(targetPiecePointer->get());
				changeTurn();
				emit positionChanged(selectedFormerTile_, selectedCurrentTile_);
				return;
			}
			else {
				return; 
			}
		}
		(*piecePointer)->move(selectedCurrentTile_);
		changeTurn();
		emit positionChanged(selectedFormerTile_, selectedCurrentTile_);
		return;
	}

	void Maze::eatPiece(Piece* pieceToEat)
	{
		auto itToEat = std::find_if(team_.begin(), team_.end(), [pieceToEat](const std::unique_ptr<Piece>& piecePtr) {
			return pieceToEat == piecePtr.get();
			});

		if (itToEat != team_.end()) {
			//enleve le 
			team_.erase(itToEat);
		}
	}

	void Maze::setKingFilteredPosition(const Position& currentPosition, std::unique_ptr<Piece>& currentPiecePointer)
	{
		kingFilteredPosition_.clear();
		currentPiecePointer->updateUnfilteredPlayablePosition(currentPosition);

		auto unfilteredPlayable = currentPiecePointer->getPlayablePosition();

		unfilteredPlayable.erase(
			std::remove_if(unfilteredPlayable.begin(),
				unfilteredPlayable.end(),
				[&](const Position& position)
				{
					if (!isThePositionInTheBoard(position) || isThereATeamate(position, currentPiecePointer)) {
						return true;
					}

					//TemporaryMove tempMove(currentPiecePointer.get(), position);

					return isKingInCheck(position, currentPiecePointer->getPieceColor());
				}),
			unfilteredPlayable.end());

		kingFilteredPosition_ = unfilteredPlayable;
	}

	bool Maze::isKingInCheck(const Position& nextPosition, PieceColor kingColor)
	{
		for (const auto& piecePointer : team_) {
			if (piecePointer->getPieceColor() == kingColor) {
				continue;
			}

			piecePointer->updateUnfilteredPlayablePosition(piecePointer->getPosition());

			auto filteredPlayablePositions = piecePointer->getPlayablePosition();
			filteredPlayablePositions.erase(
				remove_if(filteredPlayablePositions.begin(),
					filteredPlayablePositions.end(),
					[&](const Position& position) {
						return !isThePositionInTheBoard(position) ||
							isThereATeamate(position, piecePointer);
					}),
				filteredPlayablePositions.end());

			if (find(filteredPlayablePositions.begin(), filteredPlayablePositions.end(), nextPosition) != filteredPlayablePositions.end()) {
				return true; 
			}
		}

		return false;
	}

	
	bool Maze::canGoThereKing(const Position& currentPosition, const Position& nextPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		setKingFilteredPosition(currentPosition, currentPiecePointer);
		auto it = std::find(kingFilteredPosition_.begin(), kingFilteredPosition_.end(), nextPosition);
		bool isInCheck = not isKingInCheck(nextPosition, currentPiecePointer->getPieceColor());
		return ((it!=kingFilteredPosition_.end() && isInCheck));
	}

	void Maze::setRookFilteredPosition(const Position& currentPosition, std::unique_ptr<Piece>& currentPiecePointer)
	{
		rookFilteredPosition_.clear();
		currentPiecePointer->updateUnfilteredPlayablePosition(currentPosition);
		auto unfilteredPlayable = currentPiecePointer->getPlayablePosition();


		/*unfilteredPlayable.erase(
			std::remove_if(unfilteredPlayable.begin(),
				unfilteredPlayable.end(),
				[&](const Position& position)
				{return !isThePositionInTheBoard(position) || 
				isThereATeamate(position, currentPiecePointer) ||
				isTherePieceInBetween(currentPosition, position);}),
			unfilteredPlayable.end());*/

		filterSpecifically(currentPosition, currentPiecePointer, unfilteredPlayable);

		rookFilteredPosition_ = unfilteredPlayable;
	}

	bool Maze::isTherePieceInBetween(const Position& currentPosition, const Position& targetPosition) const
	{
		/*if (currentPosition.row != targetPosition.row && currentPosition.col != targetPosition.col) {
			return false;
		}

		int rowStep = (targetPosition.row > currentPosition.row) ? 1 : (targetPosition.row < currentPosition.row) ? -1 : 0;
		int colStep = (targetPosition.col > currentPosition.col) ? 1 : (targetPosition.col < currentPosition.col) ? -1 : 0;

		Position checkPosition = currentPosition;
		checkPosition.row += rowStep;
		checkPosition.col += colStep;

		while (checkPosition != targetPosition) {
			if (isThereAPieceAtPosition(checkPosition)) {
				return true; 
			}
			checkPosition.row += rowStep;
			checkPosition.col += colStep;
		}

		return false; */

		Direction directionInBetween = Direction(targetPosition.row - currentPosition.row,
			targetPosition.col - currentPosition.col);

		Position randomPo = currentPosition;
		randomPo += directionInBetween;

		while (randomPo != targetPosition) {
			if (isThereAPieceAtPosition(randomPo)) {
				return true;
			}
			randomPo += directionInBetween;
		}
		return false;
	}

	bool Maze::canGoThereRook(const Position& currentPosition, const Position& nextPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		setRookFilteredPosition(currentPosition, currentPiecePointer);
		auto iteratorToPosition = std::find(rookFilteredPosition_.begin(), rookFilteredPosition_.end(), nextPosition);
		return (iteratorToPosition != rookFilteredPosition_.end());
	}

	void Maze::setKnightFilteredPosition(const Position& currentPosition, std::unique_ptr<Piece>& currentPiecePointer)
	{
		knightFilteredPosition_.clear();
		currentPiecePointer->updateUnfilteredPlayablePosition(currentPosition);
		
		auto filterPositions = currentPiecePointer->getPlayablePosition();

		filterPositions.erase(
			std::remove_if(filterPositions.begin(),
				filterPositions.end(),
				[&](const Position& position)
				{return !isThePositionInTheBoard(position) || isThereATeamate(position, currentPiecePointer);}),
			filterPositions.end());

		knightFilteredPosition_ = filterPositions;
	}

	bool Maze::canGoThereKnight(const Position& currentPosition, const Position& nextPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		setKnightFilteredPosition(currentPosition, currentPiecePointer);
		auto it = std::find(knightFilteredPosition_.begin(), knightFilteredPosition_.end(), nextPosition);
		return (it != knightFilteredPosition_.end());
	}

	void Maze::setBishopFilteredPosition(const Position& currentPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		bishopFilteredPosition_.clear();

		currentPiecePointer->updateUnfilteredPlayablePosition(currentPosition);
		PlayablePositions toFilterPositions = currentPiecePointer->getPlayablePosition();

		filterSpecifically(currentPosition, currentPiecePointer, toFilterPositions);

		bishopFilteredPosition_ = toFilterPositions;
	}

	bool Maze::canGoThereBishop(const Position& currentPosition, const Position& nextPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		setBishopFilteredPosition(currentPosition, currentPiecePointer);
		auto it = std::find(bishopFilteredPosition_.begin(), bishopFilteredPosition_.end(), nextPosition);
		return (it != bishopFilteredPosition_.end());
	}

	bool Maze::canGoThere(const Position& currentPosition, const Position& nextPosition,
		std::unique_ptr<Piece>& currentPiecePointer)
	{
		switch (currentPiecePointer->getPieceType()) {
		case PieceType::KING:
			return canGoThereKing(currentPosition, nextPosition, currentPiecePointer);
			break;
		case PieceType::ROOK:
			return canGoThereRook(currentPosition, nextPosition, currentPiecePointer);
			break;
		case PieceType::KNIGHT:
			return canGoThereKnight(currentPosition, nextPosition, currentPiecePointer);
			break;
		case PieceType::BISHOP:
			return canGoThereBishop(currentPosition, nextPosition, currentPiecePointer);
			break;
		default:
			return false;
			break;
		}
	}

	void Maze::clear()
	{
		team_.clear();
	}

	void Maze::addPiece(std::unique_ptr<Piece>& piece)
	{
		team_.emplace_back(std::move(piece));
	}

}

