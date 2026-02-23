/*
* Definition de la classe Position et Direction.
* Cette classe représente la position d'une pièce sur l'échiquier.
*
* \file   Position.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef POSITION_HPP
#define POSITION_HPP

namespace model {

	class Direction {
	public:
		Direction(const int& xDelta, const int& yDelta);

		Direction& operator+=(const Direction& direction);
		int rowDelta, colDelta;
	};

	class Position {
	public:
		Position() = default;
		Position(const int& x, const int& y);

		bool operator==(const Position& otherPosition) const;
		bool operator!=(const Position& otherPosition) const {
			return !(*this == otherPosition);
		}

		int row, col;
		Position operator+(const Direction& direction) const ;
		Position& operator+=(const Direction& direction);
	};
}

#endif