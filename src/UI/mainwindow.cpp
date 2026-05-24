#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include "MainScreenWidget.hpp"
#include "LinearFormWidget.hpp"
#include "AdjustmentFireWidget.hpp"
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setupPages();
    connectActions();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupPages() {
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    mainScreen = new MainScreenWidget(this);
    linearFormScreen = new LinearFormWidget(this);
    adjustmentFireScreen = new AdjustmentFireWidget(this);

    stackedWidget->addWidget(mainScreen);
    stackedWidget->addWidget(linearFormScreen);
    stackedWidget->addWidget(adjustmentFireScreen);

    stackedWidget->setCurrentWidget(mainScreen);
}

void MainWindow::connectActions() {
    connect(ui->actionButton_MainMenu, &QAction::triggered, [this]() {
        stackedWidget->setCurrentWidget(mainScreen);
    });

    connect(ui->actionButton_LinearForm, &QAction::triggered, [this]() {
        stackedWidget->setCurrentWidget(linearFormScreen);
    });

    connect(ui->actionButton_AdjustmentFire, &QAction::triggered, [this]() {
        stackedWidget->setCurrentWidget(adjustmentFireScreen);
    });
}