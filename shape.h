#ifndef SHAPE_H
#define SHAPE_H

#include <QObject>
#include <QPainter>
#include <memory>
#include "shape_types.h"



class Shape
{
public:
    Shape(ShapeInfo info);
    virtual ~Shape();
    Shape(const Shape &) = default;
    Shape(Shape &&) = default;

    static std::unique_ptr<Shape> create(ShapeInfo info);

    virtual void draw(QPainter &painter) = 0;
    virtual bool containsPoint(QPoint pos) = 0;
    QPair<QPoint, QPoint> getPoints();
    ShapeInfo getInfo();

    void setBottomRightPoint(QPoint point);

    void moveShape(QPoint delta);

protected:

    ShapeInfo m_info = {};

};


// namespace
// {
class Rectangle: public Shape
{
public:
    Rectangle(ShapeInfo info);
    virtual ~Rectangle();
    virtual void draw(QPainter &painter) override;
    virtual bool containsPoint(QPoint pos) override;
};

class Triangle: public Shape
{
public:
    Triangle(ShapeInfo info);
    virtual ~Triangle();
    virtual void draw(QPainter &painter) override;
    virtual bool containsPoint(QPoint pos) override;
private:
    QPolygon createTriangle();
};

class Circle: public Shape
{
public:
    Circle(ShapeInfo info);
    virtual ~Circle();
    virtual void draw(QPainter &painter) override;
    virtual bool containsPoint(QPoint pos) override;
};



// }

#endif // SHAPE_H
