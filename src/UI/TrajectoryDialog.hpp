#pragma once
#include <QDialog>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <utility>
#include "MutableListSequence.hpp"

class TrajectoryDialog : public QDialog {
    Q_OBJECT
public:
    explicit TrajectoryDialog(QWidget *parent = nullptr);

    void setTrajectoryData(double angle, double distance,
                           double mass, double dragCoeff,
                           double velocity, double gravity,
                           double targetX1, double targetX2,
                           const MutableListSequence<std::pair<double, double>>& trajectory);

private:
    QGraphicsScene *scene;
    QGraphicsView *view;

    void drawTrajectory(double angle, double distance,
                        double mass, double dragCoeff,
                        double velocity, double gravity,
                        double targetX1, double targetX2,
                        const MutableListSequence<std::pair<double, double>>& trajectory);
};