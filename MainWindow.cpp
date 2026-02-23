#include "MainWindow.hpp"
#include <QVBoxLayout>

namespace view {
	static constexpr int MESSAGE_DISPLAY_TIMEOUT = 3000;

	MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {

		stackedWidget_ = std::make_unique<QStackedWidget>(this);
		startPage_ = std::make_unique<StartPage>();
		optionsPage_ = std::make_unique<OptionsPage>();
		boardPage_ = std::make_unique<view::Board>(gameOption1);
		gameOverPage_ = std::make_unique<GameOverPage>();

		stackedWidget_->addWidget(startPage_.get());
		stackedWidget_->addWidget(optionsPage_.get());
		stackedWidget_->addWidget(boardPage_.get());
		stackedWidget_->addWidget(gameOverPage_.get());

		setCentralWidget(stackedWidget_.get());

		playerTurnLabel_ = std::make_unique<QLabel>("White's Turn", this);
		playerTurnLabel_->setAlignment(Qt::AlignCenter);
		playerTurnLabel_->setStyleSheet("font-size: 16px; font-weight: bold;");
		playerTurnLabel_->setVisible(false);

		QWidget* topWidget = new QWidget(this);
		QVBoxLayout* topLayout = new QVBoxLayout(topWidget);
		topLayout->addWidget(playerTurnLabel_.get());
		topLayout->addWidget(stackedWidget_.get());
		topWidget->setLayout(topLayout);
		setCentralWidget(topWidget);

		connect(startPage_.get(), &StartPage::startGame, this, &MainWindow::showOptionsPage);
		connect(startPage_.get(), &StartPage::exitGame, this, &MainWindow::exitApplication);

		connect(optionsPage_.get(), &OptionsPage::startGame1, this, [this]() { showGameBoard(1); });
		connect(optionsPage_.get(), &OptionsPage::startGame2, this, [this]() { showGameBoard(2); });
		connect(optionsPage_.get(), &OptionsPage::startGame3, this, [this]() { showGameBoard(3); });
		connect(optionsPage_.get(), &OptionsPage::startGame4, this, [this]() { showGameBoard(4); });

		connect(boardPage_.get(), &Board::gameOverBoard, this, &MainWindow::showGameOverPage);
		connect(boardPage_.get(), &Board::playerTurnChanged, this, &MainWindow::updatePlayerTurn);

		connect(gameOverPage_.get(), &GameOverPage::openOptionsPage, this, &MainWindow::showOptionsPage);
		connect(gameOverPage_.get(), &GameOverPage::exitGame, this, &MainWindow::exitApplication);
	}

	void MainWindow::showGameBoard(int gameChoice) {
		if (gameChoice == 1) {
			boardPage_->setupGame(gameOption1);
		}
		else if (gameChoice == 2) {
			boardPage_->setupGame(gameOption2);
		}
		else if (gameChoice == 3) {
			boardPage_->setupGame(gameOption3);
		}
		else if (gameChoice == 4) {
			boardPage_->setupGame(gameOption4);
		}
		playerTurnLabel_->setVisible(true);
		stackedWidget_.get()->setCurrentWidget(boardPage_.get());
	}

	void MainWindow::showOptionsPage() {
		stackedWidget_.get()->setCurrentWidget(optionsPage_.get());
	}

	void MainWindow::showGameOverPage(const QString& winner) {
		QString message = QString("Game Over: %1 won!").arg(winner);

		statusBar()->showMessage(message, MESSAGE_DISPLAY_TIMEOUT);
		stackedWidget_.get()->setCurrentWidget(gameOverPage_.get());
	}

	void MainWindow::updatePlayerTurn(const QString& player) {
		playerTurnLabel_->setText(player + "'s Turn");
	}

	void MainWindow::exitApplication() {
		close();
	}

}