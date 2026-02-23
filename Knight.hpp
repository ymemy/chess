/*
* Definition de la classe Knight, heritant de Piece.
* Cette classe représente le cavalier dans le jeu d'échecs.
*
* \file   Knight.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef KNIGHT_HPP
#define KNIGHT_HPP

#include "Piece.hpp"
#include "Maze.hpp"

namespace model {

	class Knight : public Piece {

	public:
		Knight(const Position& initialPosition, const PieceColor color, const int& iD);
		~Knight() = default;

		Knight(Knight&&) = default;
		Knight& operator=(Knight&&) = default;
		Knight(const Knight&) = delete;
		Knight& operator=(const Knight&) = delete;

		const PieceType getPieceType() const override { return pieceType_; };
		PlayablePositions& getPlayablePosition() override;
		void updateUnfilteredPlayablePosition(const Position& currentPosition) override;


		void move(Position& position) override;
		void updatePosition(const Position& newPosition) override;

	private:
		inline static PieceType pieceType_ = PieceType::KNIGHT;

	};
}

#endif