/*
* Implementation de la classe Knight, heritant de Piece
* \file   Knight.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "Knight.hpp"
#include "Position.hpp"

namespace model {
	static constexpr int OFFSET_TWO = 2;
	static constexpr int OFFSET_ONE = 1;

	Knight::Knight(const Position& initialPosition, const PieceColor color, const int& iD)
		: Piece(initialPosition, color, iD)
	{
	}

	void Knight::move(Position& position)
	{
		updatePosition(position);
	}

	void Knight::updatePosition(const Position& position)
	{
		position_ = position;
	}

	PlayablePositions& Knight::getPlayablePosition()
	{
		return unfilteredPlayablePosition_;
	}

	void Knight::updateUnfilteredPlayablePosition(const Position& position)
	{
		unfilteredPlayablePosition_.clear();

		Position position1 = Position(position.row - OFFSET_ONE, position.col + OFFSET_TWO);
		unfilteredPlayablePosition_.push_back(position1);

		Position position2 = Position(position.row - OFFSET_TWO, position.col + OFFSET_ONE);
		unfilteredPlayablePosition_.push_back(position2);

		Position position3 = Position(position.row - OFFSET_TWO, position.col - OFFSET_ONE);
		unfilteredPlayablePosition_.push_back(position3);

		Position position4 = Position(position.row - OFFSET_ONE, position.col - OFFSET_TWO);
		unfilteredPlayablePosition_.push_back(position4);

		Position position5 = Position(position.row + OFFSET_ONE, position.col + OFFSET_TWO);
		unfilteredPlayablePosition_.push_back(position5);

		Position position6 = Position(position.row + OFFSET_TWO, position.col + OFFSET_ONE);
		unfilteredPlayablePosition_.push_back(position6);

		Position position7 = Position(position.row + OFFSET_TWO, position.col - OFFSET_ONE);
		unfilteredPlayablePosition_.push_back(position7);

		Position position8 = Position(position.row + OFFSET_ONE, position.col - OFFSET_TWO);
		unfilteredPlayablePosition_.push_back(position8);
	}

}