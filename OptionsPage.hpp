/*
* Definition de la classe OptionsPage. Cette classe est responsable de l'affichage
* des options de depart du jeu de l'echiquier.
*
* \file   OptionsPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#ifndef OPTIONSPAGE_HPP
#define OPTIONSPAGE_HPP

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

namespace view {

	class OptionsPage : public QWidget {
		Q_OBJECT

	public:
		OptionsPage(QWidget* parent = nullptr);

	signals:
		void startGame1();
		void startGame2();
		void startGame3();
		void startGame4();

	private:
		QLabel* messageLabel_;
		QPushButton* game1_;
		QPushButton* game2_;
		QPushButton* game3_;
		QPushButton* game4_;
		QVBoxLayout* layout_;

	};
}

#endif