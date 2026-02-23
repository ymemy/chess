/*
* Definition de la struct GameConfiguration.
* Cette struct contient une liste de pieces definies
* par leur position, type et couleur.
*
* \file   GameConfiguration.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 29 avril 2025
*/

#ifndef GAMECONFIGURATION_HPP
#define GAMECONFIGURATION_HPP

#include <vector>
#include "Position.hpp"
#include "Piece.hpp"

namespace view {

    struct GameConfiguration {
        std::vector<std::tuple<model::Position, model::PieceType, model::PieceColor>> pieces;
    };

    const GameConfiguration gameOption1 = {
        {
            {model::Position(0, 0), model::PieceType::ROOK, model::PieceColor::BLACK},
            {model::Position(0, 4), model::PieceType::KING, model::PieceColor::BLACK},
            {model::Position(7, 4), model::PieceType::KING, model::PieceColor::WHITE},
        }
    };

    const GameConfiguration gameOption2 = {
        {
            {model::Position(0, 0), model::PieceType::ROOK, model::PieceColor::BLACK},
            {model::Position(0, 4), model::PieceType::KING, model::PieceColor::BLACK},
            {model::Position(7, 4), model::PieceType::KING, model::PieceColor::WHITE},
            {model::Position(7, 7), model::PieceType::ROOK, model::PieceColor::WHITE},
        }
    };

    const GameConfiguration gameOption3 = {
        {
            {model::Position(0, 3), model::PieceType::KNIGHT, model::PieceColor::BLACK},
            {model::Position(0, 4), model::PieceType::KING, model::PieceColor::BLACK},
            {model::Position(7, 4), model::PieceType::KING, model::PieceColor::WHITE},
        }
    };

    const GameConfiguration gameOption4 = {
        {
            {model::Position(0, 0), model::PieceType::ROOK, model::PieceColor::BLACK},
            {model::Position(0, 4), model::PieceType::KING, model::PieceColor::BLACK},
            {model::Position(7, 4), model::PieceType::KING, model::PieceColor::WHITE},
            {model::Position(7, 7), model::PieceType::ROOK, model::PieceColor::WHITE},
            {model::Position(3, 3), model::PieceType::KNIGHT, model::PieceColor::WHITE},
            {model::Position(4, 5), model::PieceType::BISHOP, model::PieceColor::WHITE},
            {model::Position(6, 5), model::PieceType::BISHOP, model::PieceColor::BLACK}
        }
    };

}

#endif