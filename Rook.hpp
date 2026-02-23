/*
* Definition de la classe Rook, heritant de Piece.
* Cette classe représente la tour dans le jeu d'échecs.
*
* \file   Rook.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef ROOK_HPP
#define ROOK_HPP

#include "Piece.hpp"
#include "Maze.hpp"

namespace model {

	class Rook : public Piece {

	public:
		Rook(const Position& initialPosition, const PieceColor color, const int& iD)
			: Piece(initialPosition, color, iD) {
		}

		~Rook() = default;

		Rook(Rook&&) = default;
		Rook& operator=(Rook&&) = default;
		Rook(const Rook&) = delete;
		Rook& operator=(const Rook&) = delete;

		const PieceType getPieceType() const override { return pieceType_; };

		std::vector<Position>& getPlayablePosition() override;
		void updateUnfilteredPlayablePosition(const Position& currentPosition) override;


		void move(Position& position) override;
		void updatePosition(const Position& newPosition) override;

	private:

		inline static PieceType pieceType_ = PieceType::ROOK;
	};
}

#endif