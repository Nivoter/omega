#include "paintwindow.h"
#include <QPainter>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFileDialog>

PaintWindow::PaintWindow(QWidget *parent) : QWidget(parent)
{
    this->setAttribute(Qt::WA_StyledBackground);
    this->setStyleSheet("background-color: white;");
    this->setMouseTracking(true);
    this->setFocusPolicy(Qt::StrongFocus);
}

void PaintWindow::setCurrentMode(paintMode _mode)
{
    clearSettings();
    m_currentPaintMode = _mode;
}

void PaintWindow::save()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Сохранить файл"),
        QDir::currentPath(),
        tr("JSON файлы (*json);; Все файлы (*)"));
    if(fileName.isEmpty())
    {
        return;
    }
    if(!fileName.endsWith(".json", Qt::CaseInsensitive))
    {
        fileName += ".json";
    }
    QJsonArray jsonArr;
    for(auto &shape : shapeList)
    {
        QJsonObject obj;
        obj["type"] = shape->getInfo().mode;
        obj["firstX"] = shape->getInfo().topLeftPoint.x();
        obj["firstY"] = shape->getInfo().topLeftPoint.y();
        obj["secondX"] = shape->getInfo().bottomRightPoint.x();
        obj["secondY"] = shape->getInfo().bottomRightPoint.y();
        jsonArr.append(obj);
    }
    for(auto &con : connectionList)
    {
        QJsonObject obj;
        QPair<QPoint, QPoint> points = con->countCenterPoints();
        obj["type"] = paintMode::connection;
        obj["firstX"] = points.first.x();
        obj["firstY"] = points.first.y();
        obj["secondX"] = points.second.x();
        obj["secondY"] = points.second.y();
        jsonArr.append(obj);
    }
    QJsonDocument doc(jsonArr);
    QFile file(fileName);
    if(file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());
        file.close();
    }

}

void PaintWindow::load()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Выберите файл"),
        QDir::currentPath(),
        tr("JSON файлы (*json);; Все файлы (*)"));
    if (fileName.isEmpty())
        return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly))
        return;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray())
        return;

    QJsonArray jsonArr = doc.array();

    shapeList.clear();
    connectionList.clear();

    for (int i = 0; i < jsonArr.size(); ++i)
    {
        QJsonObject obj = jsonArr[i].toObject();
        paintMode type = (paintMode)(obj["type"].toInt());
        QPoint p1(obj["firstX"].toInt(), obj["firstY"].toInt());
        QPoint p2(obj["secondX"].toInt(), obj["secondY"].toInt());
        //когда цикл зайдет сюда, то все Фигуры уже должны быть построены
        if(type != paintMode::connection)
        {
            ShapeInfo info = {type, p1, p2};
            shapeList.push_back(std::move(Shape::create(info)));
            continue;
        }
        auto firstConShape = findShapeByPoint(p1);
        auto secondConShape = findShapeByPoint(p2);
        connectionList.push_back(std::make_unique<ConnectionLine>(firstConShape, secondConShape));
    }
    update();
}

Shape *PaintWindow::findShapeByPoint(QPoint point)
{
    for(auto &shape : shapeList)
    {
        if(shape->containsPoint(point))
            return shape.get();
    }
    return nullptr;
}



void PaintWindow::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::RightButton)
    {
        clearSettings();
        update();
        return;
    }
    switch(m_currentPaintMode)
    {
    case none:
    {
        return;
    }
    case rectangle:
    case triangle:
    case circle:
    {
        ShapeInfo info = {m_currentPaintMode, event->pos(), event->pos()};
        m_currentBottomRightPoint = event->pos();
        m_currentMovingShape = std::move(Shape::create(info));

        break;
    }
    case connection:
    {
        Shape *clickedShape = nullptr;
        for(qint16 i = shapeList.size() - 1; i >= 0; --i)
        {
            if(shapeList[i]->containsPoint(event->pos()))
            {
                clickedShape = shapeList[i].get();
                break;
            }
        }
        if(!clickedShape)
        {
            clearSettings();
            update();
            return;
        }
        if(!firstShape)
        {
            firstShape = clickedShape;
            m_currentBottomRightPoint = event->pos();
            update();
            return;
        }
        if(firstShape == clickedShape)
        {
            clearSettings();
            update();
            return;
        }
        connectionList.push_back(std::make_unique<ConnectionLine>(firstShape, clickedShape));
        firstShape = nullptr;
        break;
    }
    case moving:
    {
        for(qint16 i = shapeList.size() - 1; i >= 0; --i)
        {
            if(shapeList[i]->containsPoint(event->pos()))
            {
                startedMoving();
                movingShapeIndex = i;
                break;
            }
        }
        break;
    }
    case deletePic:
    {
        for(qint16 i = shapeList.size() - 1; i >= 0; --i)
        {
            if(shapeList[i]->containsPoint(event->pos()))
            {
                for(qint16 j = 0; j < connectionList.size(); ++j)
                {
                    if(connectionList[j].get()->containsShape(shapeList[i].get()))
                    {
                        connectionList.erase(connectionList.begin() + j);
                        j--;
                    }
                }
                shapeList.erase(shapeList.begin() + i);

                break;
            }
        }
        break;
    }
    }
    update();
}

void PaintWindow::mouseMoveEvent(QMouseEvent *event)
{
    switch(m_currentPaintMode)
    {

    case rectangle:
    case triangle:
    case circle:
    {
        m_currentBottomRightPoint = event->pos();
        break;
    }
    case connection:
    {
        if(firstShape)
        {
            m_currentBottomRightPoint = event->pos();
            break;
        }
    }
    case moving:
    {
        if(movingShapeIndex == -1)
        {
            return;
        }
        QPoint delta = QPoint();
        if(lastMovingPoint != QPoint())
        {
            delta = event->pos() - lastMovingPoint;
        }
        lastMovingPoint = event->pos();
        shapeList[movingShapeIndex].get()->moveShape(delta);
    }
        break;
    }

    update();
}

void PaintWindow::mouseReleaseEvent(QMouseEvent *event)
{
    lastMovingPoint = QPoint();
    if(movingShapeIndex != -1)
    {
        stoppedMoving();
    }
    movingShapeIndex = -1;
    if(!m_currentMovingShape)
    {
        return;
    }
    shapeList.push_back(std::move(m_currentMovingShape));
}

void PaintWindow::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Escape)
    {
        clearSettings();
        m_currentMovingShape = nullptr;
        update();
    }

}

void PaintWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this); // Создаем объект-рисовальщик
    QPen pen(Qt::black);
    painter.setPen(pen);
    painter.fillRect(this->rect(), Qt::white);

    for(auto &shape : shapeList)
    {
        shape->draw(painter);
    }
    for(auto &con : connectionList)
    {
        con->draw(painter);
    }
    if(firstShape)
    {
        auto first = firstShape->getPoints();
        QPoint point1 = QPoint((first.first.x() + first.second.x())/2, (first.first.y() + first.second.y())/2);
        painter.drawLine(point1, m_currentBottomRightPoint);
    }
    if(!m_currentMovingShape)
    {
        return;
    }
    m_currentMovingShape.get()->setBottomRightPoint(m_currentBottomRightPoint);
    m_currentMovingShape->draw(painter);
}

void PaintWindow::clearSettings()
{
    lastMovingPoint = QPoint();
    if(movingShapeIndex != -1)
    {
        stoppedMoving();
    }
    movingShapeIndex = -1;
    firstShape = nullptr;
    m_currentMovingShape = nullptr;
    m_currentBottomRightPoint = QPoint();
}

