#pragma once
#include <QWidget>
#include <QStyledItemDelegate>
#include <QDoubleValidator>
#include <QListWidgetItem>
#include <QTableWidgetItem>
#include <MutableArraySequence.hpp>
#include <LinearForm.hpp>


namespace Ui { class LinearFormWidget; }

class LinearFormWidget : public QWidget {
    Q_OBJECT
public:
    explicit LinearFormWidget(QWidget *parent = nullptr);
    ~LinearFormWidget();


private:
    Ui::LinearFormWidget *ui;
    Sequence<double>* firstElems;
    Sequence<double>* secondElems;
    Sequence<double>* thirdElems;
    LinearForm<Sequence,  double>* resultForm;


private slots:
    void on_addElemFirstMass_clicked();
    void on_addElemSecondMass_clicked();

    void on_firstList_itemChanged(QListWidgetItem *item);
    void on_secondList_itemChanged(QListWidgetItem *item);

    void on_equityButton_clicked();
    void on_resultTableCellChanged(int row, int column);
    void updateResultLabel(double value);

    void on_clearButton_clicked();
    void podshet(MutableArraySequence<double>& args);
};