#ifndef CONNECTIONLINE_H
#define CONNECTIONLINE_H


#include "shape.h"

class ConnectionLine
{
public:

    ConnectionLine(Shape* first);

    ConnectionLine(Shape* first, Shape* second);

    void draw(QPainter &painter);
    bool containsShape(Shape* shape);
    QPair<QPoint, QPoint> countCenterPoints();

private:

    QPair<Shape*, Shape*> shapes = {};

};

#endif // CONNECTIONLINE_H
