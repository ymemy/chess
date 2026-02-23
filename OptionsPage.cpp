/*
* Implementation de la classe OptionsPage. Cette classe est responsable de l'affichage
* des options de depart du jeu de l'echiquier.
*
* \file   OptionsPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#include "OptionsPage.hpp"

namespace view {

	OptionsPage::OptionsPage(QWidget* parent) : QWidget(parent) {

		messageLabel_ = new QLabel("Please choose from one of these start positions:", this);
		messageLabel_->setAlignment(Qt::AlignCenter);
		messageLabel_->setStyleSheet("font-size: 24px; font-weight: bold;");

		game1_ = new QPushButton("Game 1", this);
		game1_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #FE9900;"
			"    border: 2px solid #FE9900;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #FFAD30;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #EC8F00;"
			"}"
		);

		game2_ = new QPushButton("Game 2", this);
		game2_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #FFDE59;"
			"    border: 2px solid #FFDE59;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #FFEA92;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #FBCF1E;"
			"}"
		);

		game3_ = new QPushButton("Game 3", this);
		game3_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #7DDA58;"
			"    border: 2px solid #7DDA58;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #9FF57C;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #56C729;"
			"}"
		);

		game4_ = new QPushButton("Game 4", this);
		game4_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #3EB5FF;"
			"    border: 2px solid #3EB5FF;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #69C6FF;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #099CF8;"
			"}"
		);

		layout_ = new QVBoxLayout(this);
		layout_->addWidget(messageLabel_);
		layout_->addSpacing(20);
		layout_->addWidget(game1_);
		layout_->addWidget(game2_);
		layout_->addWidget(game3_);
		layout_->addWidget(game4_);
		layout_->setAlignment(Qt::AlignCenter);

		setLayout(layout_);

		connect(game1_, &QPushButton::clicked, this, &OptionsPage::startGame1);
		connect(game2_, &QPushButton::clicked, this, &OptionsPage::startGame2);
		connect(game3_, &QPushButton::clicked, this, &OptionsPage::startGame3);
		connect(game4_, &QPushButton::clicked, this, &OptionsPage::startGame4);
	}
}