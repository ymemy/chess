/*
* Implementation de la classe Rook, heritant de Piece
* \file   Rook.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "Rook.hpp"
#include "Position.hpp"

namespace model {

	void Rook::move(Position& position)
	{
		updatePosition(position);
	}

	void Rook::updatePosition(const Position& position)
	{
		position_ = position;
	}

	std::vector<Position>& Rook::getPlayablePosition()
	{
		return unfilteredPlayablePosition_;
	}

	void Rook::updateUnfilteredPlayablePosition(const Position& position)
	{
		unfilteredPlayablePosition_.clear();

		for (int i = 0; i < NUMBER_OF_ROW; ++i) {
			unfilteredPlayablePosition_.push_back(Position(position.row, i)); // vertical tiles
			unfilteredPlayablePosition_.push_back(Position(i, position.col)); // horizontal tiles
		}
	}

}