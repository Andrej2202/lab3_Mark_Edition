#include "LinearFormWidget.hpp"
#include "NumberDelegate.hpp"
#include "ui_LinearFormWidget.h"
#include <QMessageBox>
#include <QLocale>
#include <QSignalBlocker>

LinearFormWidget::LinearFormWidget(QWidget *parent) : QWidget(parent), ui(new Ui::LinearFormWidget){
    ui->setupUi(this);
    ui->firstList->setItemDelegate(new NumberDelegate(this));
    ui->firstList->setEditTriggers(QAbstractItemView::DoubleClicked);
    ui->firstList->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->secondList->setItemDelegate(new NumberDelegate(this));
    ui->secondList->setEditTriggers(QAbstractItemView::DoubleClicked);
    ui->secondList->setSelectionMode(QAbstractItemView::SingleSelection);

    connect(ui->firstList, &QListWidget::itemChanged, this, &LinearFormWidget::on_firstList_itemChanged);
    connect(ui->secondList, &QListWidget::itemChanged, this, &LinearFormWidget::on_secondList_itemChanged);
    connect(ui->freeCoef, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this](double) {
        if (thirdElems && thirdElems->GetLength() > 0 && resultForm) {
            thirdElems->Set(0, ui->freeCoef->value());
            on_resultTableCellChanged(0, 1);
        }
        else {
            updateResultLabel(ui->freeCoef->value());
        }
    });

    connect(ui->resultTable, &QTableWidget::cellChanged,
            this, &LinearFormWidget::on_resultTableCellChanged);

    connect(ui->operationButton, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int index) {
                if (resultForm && thirdElems && ui->resultTable->rowCount() > 0) {
                    on_equityButton_clicked();
                }
            });

    firstElems = new MutableArraySequence<double>();
    secondElems = new MutableArraySequence<double>();
    thirdElems = new MutableArraySequence<double>();
    resultForm = new LinearForm<Sequence, double>(thirdElems);
}

LinearFormWidget::~LinearFormWidget() {
    delete ui;
    delete firstElems;
    delete secondElems;
    delete thirdElems;
    delete resultForm;
}


void LinearFormWidget::on_addElemFirstMass_clicked(){
    QListWidgetItem *item = new QListWidgetItem("0");
    item->setFlags(item->flags() | Qt::ItemIsEditable);
    item->setData(Qt::UserRole, "coef");
    ui->firstList->addItem(item);

    firstElems->Append(0.0);
}

void LinearFormWidget::on_addElemSecondMass_clicked(){
    QListWidgetItem *item = new QListWidgetItem("0");
    item->setFlags(item->flags() | Qt::ItemIsEditable);
    item->setData(Qt::UserRole, "arg");
    ui->secondList->addItem(item);


    secondElems->Append(0.0);
}

void LinearFormWidget::on_firstList_itemChanged(QListWidgetItem *item) {
    bool ok = false;
    double val = QLocale::system().toDouble(item->text(), &ok);
    if (!ok) return;

    int index = ui->firstList->row(item);
    if (index >= 0 && index < firstElems->GetLength()) {
        firstElems->Set(index, val);
    }
}

void LinearFormWidget::on_secondList_itemChanged(QListWidgetItem *item) {
    bool ok = false;
    double val = QLocale::system().toDouble(item->text(), &ok);
    if (!ok) return;

    int index = ui->secondList->row(item);
    if (index >= 0 && index < secondElems->GetLength()) {
        secondElems->Set(index, val);
    }
}



void LinearFormWidget::on_equityButton_clicked() {
    QVector<double> savedArgs;
    int oldRowCount = ui->resultTable->rowCount();
    QLocale locale = QLocale::system();

    for (int i = 0; i < oldRowCount; ++i) {
        QTableWidgetItem* argItem = ui->resultTable->item(i, 1);
        if (argItem) {
            bool ok = false;
            double val = locale.toDouble(argItem->text(), &ok);
            savedArgs.append(ok ? val : 0.0);
        } else {
            savedArgs.append(0.0);
        }
    }


    QSignalBlocker tableBlocker(ui->resultTable);
    int count = std::max(firstElems->GetLength(), secondElems->GetLength());
    ui->resultTable->clear();
    ui->resultTable->setRowCount(count);
    ui->resultTable->setColumnCount(2);
    ui->resultTable->setHorizontalHeaderLabels({"Коэффициент", "Значение Xᵢ"});
    QString operation = ui->operationButton->currentText().trimmed();
    bool isAddition = (operation == "+" || operation.contains("+"));

    delete resultForm;
    resultForm = nullptr;
    thirdElems = new MutableArraySequence<double>();
    thirdElems->Append(0.0);

    for (int i = 0; i < count; ++i) {
        double coef1 = 0, coef2 = 0;
        if (i < firstElems->GetLength())  coef1 = firstElems->Get(i);
        if (i < secondElems->GetLength()) coef2 = secondElems->Get(i);

        double sumCoef = isAddition ? (coef1 + coef2) : (coef1 - coef2);
        thirdElems->Append(sumCoef);

        QTableWidgetItem* itemSum = new QTableWidgetItem(locale.toString(sumCoef, 'g', 15));
        itemSum->setFlags(itemSum->flags() & ~Qt::ItemIsEditable);
        itemSum->setData(Qt::UserRole, "sum");

        double argValue = (i < savedArgs.size()) ? savedArgs[i] : 0.0;
        QTableWidgetItem* itemArg = new QTableWidgetItem(locale.toString(argValue, 'g', 15));
        itemArg->setFlags(itemArg->flags() | Qt::ItemIsEditable);
        itemArg->setData(Qt::UserRole, "arg");
        itemArg->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        ui->resultTable->setItem(i, 0, itemSum);
        ui->resultTable->setItem(i, 1, itemArg);
    }
    thirdElems->Set(0, ui->freeCoef->value());
    resultForm  = new LinearForm<Sequence, double>(thirdElems);
    on_resultTableCellChanged(0, 1);
}

void LinearFormWidget::on_resultTableCellChanged(int row, int column) {
    if (column != 1) return;

    QTableWidgetItem* item = ui->resultTable->item(row, column);
    if (!item || item->data(Qt::UserRole).toString() != "arg") return;
    if (!resultForm || !thirdElems) return;
    thirdElems->Set(0, ui->freeCoef->value());


    MutableArraySequence<double> args;
    int count = ui->resultTable->rowCount();
    QLocale locale = QLocale::system();

    for (int i = 0; i < count; ++i) {
        QTableWidgetItem* argItem = ui->resultTable->item(i, 1);
        if (argItem) {
            bool ok = false;
            double val = locale.toDouble(argItem->text(), &ok);
            args.Append(ok ? val : 0.0);  // если не распарсилось — считаем 0
        } else {
            args.Append(0.0);
        }
    } // вот до сюда парсим тэйбл
    podshet(args);
}



void LinearFormWidget::podshet(MutableArraySequence<double>& args){

    double result = 0.0;
    try {
        if (thirdElems->GetLength() > 0 && args.GetLength() > 0) {
            result = resultForm->Evaluate(args);
        }
    }
    catch (const std::length_error& e) {
        result = 0.0;
        qDebug() << "Evaluate: empty coefficients";
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", QString("Вычисление: %1").arg(e.what()));
        return;
    }

    updateResultLabel(result);
}



void LinearFormWidget::updateResultLabel(double value) {
    ui->resultLabel->setText(QString("Результат: %1").arg(QLocale::system().toString(value, 'g', 15)));
}

void LinearFormWidget::on_clearButton_clicked() {
    ui->firstList->clear();
    ui->secondList->clear();

    delete firstElems;
    delete secondElems;
    firstElems = new MutableArraySequence<double>();
    secondElems = new MutableArraySequence<double>();

    /*
    ui->resultTable->clear();
    ui->resultTable->setRowCount(0);
    delete resultForm;
    thirdElems = new MutableArraySequence<double>();
    resultForm = new LinearForm<Sequence, double>(thirdElems);
    ui->freeCoef->setValue(0.0);
    updateResultLabel(0.0);
    // ui->operationButton->setCurrentIndex(0);
    qDebug() << "Все списки и данные очищены";
    */
}
