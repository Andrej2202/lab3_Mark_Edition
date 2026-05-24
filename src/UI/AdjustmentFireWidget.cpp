#include "AdjustmentFireWidget.hpp"
#include "ui_AdjustmentFireWidget.h"
#include "TrajectoryDialog.hpp"
#include "BallisticSimulator.hpp"
#include "MutableArraySequence.hpp"
#include <QMessageBox>

AdjustmentFireWidget::AdjustmentFireWidget(QWidget *parent)
    : QWidget(parent), ui(new Ui::AdjustmentFireWidget) {
    ui->setupUi(this);

    trajectoryDialog = new TrajectoryDialog(this);

    model = new QStandardItemModel(0, 3, this);
    model->setHorizontalHeaderLabels({"Угол (°)", "Дальность (м)", "Статус"});
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    connect(ui->tableView, &QTableView::doubleClicked,
            this, &AdjustmentFireWidget::onTableRowClicked);

    connect(ui->xBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double val) {
                if (val >= ui->xBox2->value())
                    ui->xBox2->setValue(val + 0.1);
            });
    connect(ui->xBox2, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double val) {
                if (val <= ui->xBox->value())
                    ui->xBox->setValue(val - 0.1);
            });
}

AdjustmentFireWidget::~AdjustmentFireWidget() {
    delete ui;
}

void AdjustmentFireWidget::onTableRowClicked(const QModelIndex &index) {
    if (!index.isValid()) return;
    int row = index.row();
    if (row < 0 || row >= model->rowCount()) return;

    double angle = model->item(row, 0)->text().toDouble();
    double distance = model->item(row, 1)->text().toDouble();
    double m = ui->mBox->value();
    double k = ui->kBox->value();
    double v0 = ui->vBox->value();
    double g = ui->gBox->value();
    double x1 = ui->xBox->value();
    double x2 = ui->xBox2->value();
    double dt = 0.05;

    BallisticSimulator<MutableArraySequence, double> sim(m, k, v0, x1, x2, dt, g);

    double angle_rad = angle * M_PI / 180.0;
    sim.SimulateAndStore(angle_rad);

    const auto& raw_path = sim.GetTrajectoryPath();

    MutableListSequence<std::pair<double, double>> display_path;
    for (size_t i = 0; i < raw_path.GetLength(); i++) {
        const auto& p = raw_path.Get(i);
        display_path.Append({
            static_cast<double>(p.first),
            static_cast<double>(p.second)
        });
    }

    trajectoryDialog->setTrajectoryData(angle, distance, m, k, v0, g, x1, x2, display_path);
    trajectoryDialog->exec();
}

void AdjustmentFireWidget::on_evaluateButton_clicked() {
    model->removeRows(0, model->rowCount());

    try {
        double m  = ui->mBox->value();
        double k  = ui->kBox->value();
        double v0 = ui->vBox->value();
        double g  = ui->gBox->value();
        double dt = 0.05;
        double x1 = ui->xBox->value();
        double x2 = ui->xBox2->value();

        if (m <= 0 || k <= 0 || v0 <= 0 || dt <= 0 || x1 <= 0) {
            QMessageBox::warning(this, "Ошибка ввода",
                                 "Проверьте: m, k, v0, dt, x1 > 0");
            return;
        }

        BallisticSimulator<MutableArraySequence, double> sim(m, k, v0, x1, x2, dt, g);
        auto report = sim.Run();
        const auto& history = sim.GetHistory();

        for (size_t i = 0; i < history.GetLength(); ++i) {
            const auto& step = history.Get(i);
            QString status = step.hit ? "Пробитие" :
                                 (step.range < x1 ? "Недолет" : "Перелет");

            model->appendRow({
                new QStandardItem(QString::number(step.angle_deg, 'f', 4)),
                new QStandardItem(QString::number(step.range, 'f', 4)),
                new QStandardItem(status)
            });
        }

        if (report.success) {
            QMessageBox::information(this, "Результат",
                                     QString("Успешно!\nУгол: %1°\nДальность: %2 м\nИтераций: %3")
                                         .arg(report.optimal_angle_deg, 0, 'f', 4)
                                         .arg(report.final_x, 0, 'f', 4)
                                         .arg(report.dichotomy_iters));
        } else {
            QMessageBox::warning(this, "Результат",
                                 QString("Точное попадание не найдено.\nПричина: %1\nБлижайший результат: %2 м при %3°")
                                     .arg(report.status_msg.c_str())
                                     .arg(report.final_x, 0, 'f', 4)
                                     .arg(report.optimal_angle_deg, 0, 'f', 4));
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Исключение",
                              QString("Ошибка: %1").arg(e.what()));
    }
}