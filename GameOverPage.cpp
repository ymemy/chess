/*
* Implementation de la classe GameOverPage. Cette classe est responsable de l'affichage
* lors de la fin de partie du jeu.
*
* \file   GameOverPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#include "GameOverPage.hpp"
#include "OptionsPage.hpp"

namespace view {
	static constexpr int LAYOUT_SPACING = 20;
	GameOverPage::GameOverPage(QWidget* parent) : QWidget(parent) {

		messageLabel_ = new QLabel("Game Over!", this);
		messageLabel_->setAlignment(Qt::AlignCenter);
		messageLabel_->setStyleSheet("font-size: 24px; font-weight: bold;");

		optionsPage_ = new QPushButton("Restart New Game", this);
		optionsPage_->setStyleSheet(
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

		exitGame_ = new QPushButton("Exit", this);
		exitGame_->setStyleSheet(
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

		layout_ = new QVBoxLayout(this);
		layout_->addWidget(messageLabel_);
		layout_->addSpacing(LAYOUT_SPACING);
		layout_->addWidget(optionsPage_);
		layout_->addWidget(exitGame_);
		layout_->setAlignment(Qt::AlignCenter);

		setLayout(layout_);

		connect(optionsPage_, &QPushButton::clicked, this, &GameOverPage::openOptionsPage);
		connect(exitGame_, &QPushButton::clicked, this, &GameOverPage::exitGame);
	}
}