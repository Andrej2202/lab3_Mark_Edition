#pragma once
#include <QWidget>
#include <QStandardItemModel>
namespace Ui { class AdjustmentFireWidget; }
class TrajectoryDialog;

class AdjustmentFireWidget : public QWidget {
    Q_OBJECT
public:
    explicit AdjustmentFireWidget(QWidget *parent = nullptr);
    ~AdjustmentFireWidget();

private slots:
    void on_evaluateButton_clicked();
    void onTableRowClicked(const QModelIndex &index);

private:
    Ui::AdjustmentFireWidget *ui;
    QStandardItemModel *model;
    TrajectoryDialog *trajectoryDialog;
};