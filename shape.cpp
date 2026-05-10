#include "shape.h"

Shape::Shape(ShapeInfo info)
{
    m_info = info;
}

Shape::~Shape()
{

}

std::unique_ptr<Shape> Shape::create(ShapeInfo info)
{
    switch (info.mode)
    {
        case paintMode::rectangle:
        {
            return std::move(std::make_unique<Rectangle>(info));
        }
        case paintMode::triangle:
        {
            return std::move(std::make_unique<Triangle>(info));
        }
        case paintMode::circle:
        {
            return std::move(std::make_unique<Circle>(info));
        }
    }
    return nullptr;
}

QPair<QPoint, QPoint> Shape::getPoints()
{
    return QPair<QPoint, QPoint>(m_info.topLeftPoint, m_info.bottomRightPoint);
}

ShapeInfo Shape::getInfo()
{
    return m_info;
}

void Shape::setBottomRightPoint(QPoint point)
{
    m_info.bottomRightPoint = point;
}

void Shape::moveShape(QPoint delta)
{
    m_info.topLeftPoint += delta;
    m_info.bottomRightPoint += delta;
}

Rectangle::Rectangle(ShapeInfo info) : Shape(info)
{

}

Rectangle::~Rectangle()
{

}

void Rectangle::draw(QPainter &painter)
{
    painter.drawRect(QRect(m_info.topLeftPoint, m_info.bottomRightPoint));
}

bool Rectangle::containsPoint(QPoint pos)
{
    auto rect = QRect(m_info.topLeftPoint, m_info.bottomRightPoint);
    return rect.contains(pos);
}

Triangle::Triangle(ShapeInfo info) : Shape(info)
{

}

Triangle::~Triangle()
{

}

void Triangle::draw(QPainter &painter)
{
    painter.drawPolygon(createTriangle());
}

bool Triangle::containsPoint(QPoint pos)
{
    return (createTriangle().containsPoint(pos, Qt::OddEvenFill));
}

QPolygon Triangle::createTriangle()
{
    QPolygon poly;

    poly << QPoint(m_info.topLeftPoint.x() + (m_info.bottomRightPoint.x() - m_info.topLeftPoint.x())/2, m_info.topLeftPoint.y())          // Вершина
         << QPoint(m_info.topLeftPoint.x(), m_info.bottomRightPoint.y()) // Лево
         << m_info.bottomRightPoint; // Право
    return poly;
}

Circle::Circle(ShapeInfo info) : Shape(info)
{

}

Circle::~Circle()
{

}

void Circle::draw(QPainter &painter)
{
    painter.drawEllipse(QRect(m_info.topLeftPoint, m_info.bottomRightPoint));
}

bool Circle::containsPoint(QPoint pos)
{
    QRegion cir(QRect(m_info.topLeftPoint, m_info.bottomRightPoint).normalized(), QRegion::Ellipse);
    return cir.contains(pos);
}
