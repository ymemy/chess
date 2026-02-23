/*
* Definition de la classe QtChessGame, utilisee pour l'interface graphique
* de l'application d'echecs.
* 
* \file   QtChessGame.cpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   18 avril 2025
* Cree le 17 avril 2025
*/

#include "QtChessGame.h"

QtChessGame::QtChessGame(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
}

QtChessGame::~QtChessGame()
{}
