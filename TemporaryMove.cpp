/*
* Implementation de la classe TemporaryMove, utilisant le RAII pour
* permettre de bouger temporairement une pièce à un endroit sur l’échiquier
* et que la pièce revienne automatiquement à son ancienne position à la
* destruction de l’instance.
*
* Cette classe sera utilisee dans la classe King pour verifier si le roi
* est en echec ou non.
*
* \file   TemporaryMove.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "TemporaryMove.hpp"
#include "Piece.hpp"
#include "Position.hpp"

namespace model {

	TemporaryMove::TemporaryMove(Piece* piece, const Position& nextPosition) : piece_(*piece)
	{
		formerPosition_ = piece_.getPosition();
		currentPosition_ = nextPosition;

		piece_.updatePosition(nextPosition);
	}

	TemporaryMove::~TemporaryMove()
	{
		piece_.updatePosition(formerPosition_);
	}

}