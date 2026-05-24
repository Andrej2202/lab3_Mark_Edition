#pragma once
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QStackedWidget;
class MainScreenWidget;
class LinearFormWidget;
class AdjustmentFireWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QStackedWidget *stackedWidget;
    MainScreenWidget *mainScreen;
    LinearFormWidget *linearFormScreen;
    AdjustmentFireWidget *adjustmentFireScreen;

    void setupPages();
    void connectActions();
};