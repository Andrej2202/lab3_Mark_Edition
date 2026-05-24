#include "MainScreenWidget.hpp"
#include "ui_MainScreenWidget.h"

MainScreenWidget::MainScreenWidget(QWidget *parent)
    : QWidget(parent), ui(new Ui::MainScreenWidget) {
    ui->setupUi(this);
}

MainScreenWidget::~MainScreenWidget() {
    delete ui;
}