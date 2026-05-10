#include "connectionline.h"


ConnectionLine::ConnectionLine(Shape *first, Shape *second)
{
    shapes.first = first;
    shapes.second = second;
}

void ConnectionLine::draw(QPainter &painter)
{
    if(shapes.first == nullptr || shapes.second == nullptr)
    {
        return;
    }

    // auto first = shapes.first->getPoints();
    // QPoint point1 = QPoint((first.first.x() + first.second.x())/2, (first.first.y() + first.second.y())/2);
    // first = shapes.second->getPoints();
    // QPoint point2 = QPoint((first.first.x() + first.second.x())/2, (first.first.y() + first.second.y())/2);
    auto points = countCenterPoints();
    painter.drawLine(points.first, points.second);
}

bool ConnectionLine::containsShape(Shape *shape)
{
    if(shapes.first == shape)
    {
        return true;
    }
    if(shapes.second == shape)
    {
        return true;
    }
    return false;
}

QPair<QPoint, QPoint> ConnectionLine::countCenterPoints()
{
    auto first = shapes.first->getPoints();
    QPoint point1 = QPoint((first.first.x() + first.second.x())/2, (first.first.y() + first.second.y())/2);
    first = shapes.second->getPoints();
    QPoint point2 = QPoint((first.first.x() + first.second.x())/2, (first.first.y() + first.second.y())/2);

    return {point1, point2};
}
