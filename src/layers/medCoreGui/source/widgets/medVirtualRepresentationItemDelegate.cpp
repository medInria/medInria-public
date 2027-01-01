#include "medVirtualRepresentationItemDelegate.h"

#include <QPainter>

// The header declares an explicit default constructor, which suppresses the
// implicit one (`using QStyledItemDelegate::QStyledItemDelegate` does not
// inherit default constructors), but no definition was ever provided. That
// leaves libmedCoreGui.so with an undefined reference to the constructor and
// breaks the final link of bin/medInria. Provide the missing definition.
medVirtualRepresentationItemDelegate::medVirtualRepresentationItemDelegate()
    : QStyledItemDelegate()
{
}

void medVirtualRepresentationItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
}