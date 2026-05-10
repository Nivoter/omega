#ifndef SHAPE_TYPES_H
#define SHAPE_TYPES_H

#include <QPoint>

enum paintMode
{
    none,
    rectangle,
    triangle,
    circle,
    connection,
    moving,
    deletePic,
};

struct ShapeInfo
{
    paintMode mode = paintMode::none;
    QPoint topLeftPoint;
    QPoint bottomRightPoint;
};

#endif // SHAPE_TYPES_H
