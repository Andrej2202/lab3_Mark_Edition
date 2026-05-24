#pragma once
#include <QWidget>

namespace Ui { class MainScreenWidget; }

class MainScreenWidget : public QWidget {
    Q_OBJECT
public:
    explicit MainScreenWidget(QWidget *parent = nullptr);
    ~MainScreenWidget();
private:
    Ui::MainScreenWidget *ui;
};