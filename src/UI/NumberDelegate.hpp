#pragma once

#include <QStyledItemDelegate>
#include <QLineEdit>
// #include <QIntValidator>  // для целых
#include <QDoubleValidator>

class NumberDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit NumberDelegate(QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;
};