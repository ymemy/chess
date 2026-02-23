/*
* Definition de la classe abstraite Piece.
* Cette classe est la classe de base pour toutes les pieces du jeu.
*
* \file   Piece.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef PIECE_HPP
#define PIECE_HPP

#include <iostream>
#include <utility>
#include <QApplication>

#include "Position.hpp"

namespace model {

	using PlayablePositions = std::vector<model::Position>;

	enum class PieceType {
		KING = 0,
		ROOK,
		KNIGHT,
		BISHOP
	};

	enum class PieceColor {
		BLACK = 0,
		WHITE
	};

	class Piece {
	public:
		Piece(Position pos, PieceColor color, int id)
			: position_(pos), color_(color), id_(id) {
		}
		virtual ~Piece() noexcept = default;

		Position& getPosition() { return position_; }
		const PieceColor getPieceColor() { return color_; }
		const int getPieceId() const { return id_; }
		virtual const PieceType getPieceType() const = 0;
		virtual PlayablePositions& getPlayablePosition() = 0;

		virtual void updateUnfilteredPlayablePosition(const Position& currentPosition) = 0;
		virtual void move(Position& position) = 0;
		virtual void updatePosition(const Position& newPosition) = 0;

	protected:
		Position position_;
		PieceColor color_;
		int id_;
		PlayablePositions unfilteredPlayablePosition_ = {};
	};

}

#endif