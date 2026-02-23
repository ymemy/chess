/*
* Definition de la classe GameOverPage. Cette classe est responsable de l'affichage
* lors de la fin de partie du jeu.
*
* \file   GameOverPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#ifndef GAMEOVERPAGE_HPP
#define GAMEOVERPAGE_HPP

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

namespace view {

	class GameOverPage : public QWidget {
		Q_OBJECT

	public:
		enum class GameType {
			GAME1,
			GAME2,
			GAME3,
			GAME4
		};

		GameOverPage(QWidget* parent = nullptr);

	signals:
		void openOptionsPage();
		void exitGame();

	private:
		QLabel* messageLabel_;
		QPushButton* restartGame_;
		QPushButton* optionsPage_;
		QPushButton* exitGame_;
		QVBoxLayout* layout_;
		GameType currentGame_;

	};
}

#endif