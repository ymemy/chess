/*
* Definition de la classe MainWindow. Cette classe est responsable de la gestion
* du jeu d'echecs, y compris l'affichage de la page de depart, de l'echiquier
* et de la page de fin de jeu.
*
* \file   Board.hpp
* \author Abdoulhakim Ibrahim, Emy Xiao
* \date   6 mai 2025
* Cree le 25 avril 2025
*/

#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QLabel>
#include <QStatusBar>
#include <memory>

#include "StartPage.hpp"
#include "OptionsPage.hpp"
#include "Board.hpp"
#include "GameOverPage.hpp"

namespace view {

	class MainWindow : public QMainWindow {
		Q_OBJECT

	public:
		MainWindow(QWidget* parent = nullptr);
		//~MainWindow() = default;

	private slots:
		void showGameBoard(int gameChoice);
		void showOptionsPage();
		void showGameOverPage(const QString& message);
		void exitApplication();
		void updatePlayerTurn(const QString& player); //?

	private:
		std::unique_ptr<QStackedWidget> stackedWidget_;
		std::unique_ptr<StartPage> startPage_;
		std::unique_ptr<OptionsPage> optionsPage_;
		std::unique_ptr<Board> boardPage_;
		std::unique_ptr<GameOverPage> gameOverPage_;

		std::unique_ptr<QLabel> playerTurnLabel_;
	};

}

#endif