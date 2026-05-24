#include "TrajectoryDialog.hpp"
#include <QVBoxLayout>
#include <QPainterPath>
#include <QPen>
#include <QGraphicsTextItem>
#include <QFont>
#include <cmath>
#include <algorithm>

TrajectoryDialog::TrajectoryDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle("Траектория полета");
    resize(850, 650);
    setMinimumSize(800, 600);

    scene = new QGraphicsScene(this);
    view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("background-color: #2b2b2b;");

    auto layout = new QVBoxLayout(this);
    layout->addWidget(view);
}

void TrajectoryDialog::setTrajectoryData(double angle, double distance,
                                         double mass, double dragCoeff,
                                         double velocity, double gravity,
                                         double targetX1, double targetX2,
                                         const MutableListSequence<std::pair<double, double>>& trajectory) {
    drawTrajectory(angle, distance, mass, dragCoeff, velocity, gravity, targetX1, targetX2, trajectory);
}

void TrajectoryDialog::drawTrajectory(double angleDeg, double distance,
                                      double mass, double dragCoeff,
                                      double velocity, double gravity,
                                      double targetX1, double targetX2,
                                      const MutableListSequence<std::pair<double, double>>& trajectory) {
    scene->clear();

    double maxY = 0.0;
    for (size_t i = 0; i < trajectory.GetLength(); i++){
        if (trajectory.Get(i).second > maxY)
            maxY = trajectory.Get(i).second;
    }

    const int sceneWidth = 800;
    const int sceneHeight = 600;
    const int margin = 70;
    const double graphAreaW = sceneWidth - 2 * margin;
    const double graphAreaH = sceneHeight - 2 * margin;

    double plotMaxX = std::max(distance, targetX2) * 1.15;
    double plotMaxY = std::max(maxY, plotMaxX * 0.2) * 1.2;

    double scaleX = graphAreaW / plotMaxX;
    double scaleY = graphAreaH / plotMaxY;
    double scale = std::min(scaleX, scaleY);

    scene->setSceneRect(0, 0, sceneWidth, sceneHeight);
    const double originX = margin;
    const double originY = sceneHeight - margin;


    QPen axisPen(Qt::white, 2);
    scene->addLine(originX, originY, originX + plotMaxX * scale, originY, axisPen);
    scene->addLine(originX, originY, originX, originY - plotMaxY * scale, axisPen);

    QFont font("Arial", 12, QFont::Bold);
    auto xLabel = scene->addText("Дальность (м)", font);
    xLabel->setDefaultTextColor(Qt::white);
    xLabel->setPos(sceneWidth / 2 - 50, sceneHeight - 35);

    auto yLabel = scene->addText("Высота (м)", font);
    yLabel->setDefaultTextColor(Qt::white);
    yLabel->setPos(15, sceneHeight / 2);
    yLabel->setRotation(-90);


    QPainterPath path;
    if (trajectory.GetLength() > 0){
        double px = originX + trajectory.Get(0).first * scale;
        double py = originY - trajectory.Get(0).second * scale;
        path.moveTo(px, py);

        for (size_t i = 1; i < trajectory.GetLength(); ++i){
            double cx = originX + trajectory.Get(i).first * scale;
            double cy = originY - trajectory.Get(i).second * scale;
            path.lineTo(cx, cy);
        }
    }

    QPen trajPen(QColor(255, 80, 80), 4, Qt::SolidLine, Qt::RoundCap);
    scene->addPath(path, trajPen);


    double targetX1Px = originX + targetX1 * scale;
    double targetX2Px = originX + targetX2 * scale;
    double targetW = targetX2Px - targetX1Px;
    QBrush targetBrush(QColor(0, 255, 0, 60));
    QPen targetPen(Qt::green, 2, Qt::DashLine);
    scene->addRect(targetX1Px, originY - 15, targetW, 30, targetPen, targetBrush);
    auto targetText = scene->addText(QString("Цель: [%1, %2] м").arg(targetX1).arg(targetX2), font);
    targetText->setDefaultTextColor(Qt::green);
    targetText->setPos(targetX1Px, originY + 20);


    double impactX_px = originX + distance * scale;
    QPen impactPen(Qt::yellow, 2);
    QBrush impactBrush(Qt::yellow);
    scene->addEllipse(impactX_px - 6, originY - 6, 12, 12, impactPen, impactBrush);
    auto impactLabel = scene->addText(QString("Точка прилета: %1 м").arg(distance, 0, 'f', 2), font);
    impactLabel->setDefaultTextColor(Qt::yellow);
    impactLabel->setPos(impactX_px - 80, originY - 60);


    QFont infoFont("Arial", 14, QFont::Bold);
    QString infoStr = QString("Угол: %1°").arg(angleDeg, 0, 'f', 2);
    auto infoItem = scene->addText(infoStr, infoFont);
    infoItem->setDefaultTextColor(Qt::white);
    infoItem->setPos(sceneWidth - 200, 20);
}