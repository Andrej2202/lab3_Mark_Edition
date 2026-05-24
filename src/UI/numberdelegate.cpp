#include "numberdelegate.hpp"

NumberDelegate::NumberDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *NumberDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                      const QModelIndex &index) const
{
    QLineEdit *editor = new QLineEdit(parent);

    // Для целых:
    //editor->setValidator(new QIntValidator(-1000000, 1000000, editor));

    editor->setValidator(new QDoubleValidator(-1000000, 1000000, 2, editor));

    return editor;
}