/*
* Implementation de la classe StartPage. Cette classe est responsable de l'affichage
* du menu du jeu de l'echiquier.
*
* \file   StartPage.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#include "StartPage.hpp"

namespace view {
	static constexpr int LAYOUT_SPACING = 20;
	StartPage::StartPage(QWidget* parent) : QWidget(parent) {

		startButton_ = new QPushButton("Start Game", this);
		startButton_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #4CAF50;"
			"    border: 2px solid #4CAF50;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #45a049;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #3e8e41;"
			"}"
		);

		exitButton_ = new QPushButton("Exit", this);
		exitButton_->setStyleSheet(
			"QPushButton {"
			"    font-size: 20px;"
			"    font-weight: bold;"
			"    color: white;"
			"    background-color: #f44336;"
			"    border: 2px solid #f44336;"
			"    border-radius: 10px;"
			"    padding: 10px;"
			"}"
			"QPushButton:hover {"
			"    background-color: #e53935;"
			"}"
			"QPushButton:pressed {"
			"    background-color: #d32f2f;"
			"}"
		);

		layout_ = new QVBoxLayout(this);
		layout_->addSpacing(LAYOUT_SPACING);
		layout_->addWidget(startButton_);
		layout_->addWidget(exitButton_);
		layout_->setAlignment(Qt::AlignCenter);

		setLayout(layout_);

		connect(startButton_, &QPushButton::clicked, this, &StartPage::startGame);
		connect(exitButton_, &QPushButton::clicked, this, &StartPage::exitGame);
	}
}