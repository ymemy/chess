/*
* Definition de la classe TemporaryMove, utilisant le RAII pour
* permettre de bouger temporairement une pièce à un endroit sur l’échiquier
* et que la pièce revienne automatiquement à son ancienne position à la
* destruction de l’instance.
*
* Cette classe sera utilisee dans la classe King pour verifier si le roi
* est en echec ou non.
*
* \file   TemporaryMove.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#ifndef TEMPORARYMOVE_HPP
#define TEMPORARYMOVE_HPP

#include <memory>
#include "Position.hpp"
#include "Piece.hpp"

namespace model {

	class TemporaryMove {

	public:
		TemporaryMove(Piece* piece, const Position& nextPosition);

		TemporaryMove(const TemporaryMove& otherTemporaryMove) = delete;
		TemporaryMove(TemporaryMove&& otherTemporaryMove) = delete;

		~TemporaryMove();

	private:
		Position currentPosition_;
		Position formerPosition_;
		Piece& piece_;

	};
}

#endif
