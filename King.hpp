/*
* Definition de la classe King, heritant de Piece.
* Cette classe représente le roi dans le jeu d'échecs.
*
* \file   King.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef KING_HPP
#define KING_HPP

#include "Piece.hpp"
#include "Maze.hpp"

namespace model {

	class King : public Piece {

	public:
		King(const Position& initialPosition, const PieceColor color, const int& iD);
		~King();

		King(King&&) = default;
		King& operator=(King&&) = default;
		King(const King&) = delete;
		King& operator=(const King&) = delete;


		const PieceType getPieceType() const override { return pieceType_; };


		void move(Position& position) override;
		void updatePosition(const Position& newPosition) override;

		std::vector<Position>& getPlayablePosition() override;
		void updateUnfilteredPlayablePosition(const Position& currentPosition) override;

	private:
		inline static PieceType pieceType_ = PieceType::KING;
		static int nKingCount_;
	};
}

#endif