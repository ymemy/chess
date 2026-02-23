/*
* Implementation de la classe Position et Direction dans model.
*
* \file   Position.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "Position.hpp"

namespace model {

	Position::Position(const int& x, const int& y)
	{
		row = x;
		col = y;
	}

	bool Position::operator==(const Position& otherPosition) const
	{
		return (row == otherPosition.row && col == otherPosition.col);
	}

	Position Position::operator+(const Direction& direction) const
	{
		return Position(row + direction.rowDelta, col + direction.colDelta);
	}

	Position& Position::operator+=(const Direction& direction)
	{
		this->row += direction.rowDelta;
		this->col += direction.colDelta;
		return *this;
	}

	Direction::Direction(const int& xDelta, const int& yDelta)
	{
		rowDelta = xDelta;
		colDelta = yDelta;
	}

	Direction& Direction::operator+=(const Direction& direction)
	{
		this->colDelta += direction.colDelta;
		this->rowDelta += direction.rowDelta;

		return *this;
	}

}