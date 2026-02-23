/*
* Definition de la classe StartPage. Cette classe est responsable de l'affichage
* du menu du jeu de l'echiquier.
*
* \file   StartPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#ifndef STARTPAGE_HPP
#define STARTPAGE_HPP

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

namespace view {

	class StartPage : public QWidget {
		Q_OBJECT

	public:
		StartPage(QWidget* parent = nullptr);

	signals:
		void startGame();
		void exitGame();

	private:
		QPushButton* startButton_;
		QPushButton* exitButton_;
		QVBoxLayout* layout_;

	};
}

#endif