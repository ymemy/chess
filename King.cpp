/*
* Implementation classe King dans model
* \file   King.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "King.hpp"
#include "Position.hpp"
#include "TemporaryMove.hpp"

namespace model {

	int King::nKingCount_ = 0;

	King::King(const Position& initialPosition, const PieceColor color, const int& iD)
		: Piece(initialPosition, color, iD)
	{
	}

	King::~King()
	{
	}

	void King::move(Position& position)
	{
		updatePosition(position);
	}

	void King::updatePosition(const Position& position) {
		position_ = position;
	}

	std::vector<Position>& King::getPlayablePosition()
	{
		return unfilteredPlayablePosition_;
	}

	void King::updateUnfilteredPlayablePosition(const Position& position)
	{
		unfilteredPlayablePosition_.clear();
		for (int row = -1; row <= 1; ++row) {
			for (int col = -1; col <= 1; ++col) {
				if (row == 0 && col == 0) continue;
				unfilteredPlayablePosition_.emplace_back(position.row + row, position.col + col);
			}
		}
	}

}

