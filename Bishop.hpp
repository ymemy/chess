#ifndef BISHOP_HPP
#define BISHOP_HPP

#include "Piece.hpp"

namespace model {
	class Bishop : public Piece {
	public:
		Bishop(const Position& pos, const PieceColor& color, const int& id) : Piece(pos, color, id) {};

		Bishop(Bishop&&) = default;
		Bishop& operator=(Bishop&&) = default;
		Bishop(const Bishop&) = delete;
		Bishop& operator=(const Bishop&) = delete;

		const PieceType getPieceType() const override { return pieceType_; };
		PlayablePositions& getPlayablePosition() override;

		void updateUnfilteredPlayablePosition(const Position& currentPosition) override ;
		void move(Position& position) override;
		void updatePosition(const Position& newPosition) override;

	private:
		inline static PieceType pieceType_ = PieceType::BISHOP;
	};
}

#endif // !BISHOP_HPP

