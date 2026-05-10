#ifndef QPAINTWINDOW_H
#define QPAINTWINDOW_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>

#include "shape.h"
#include "shape_types.h"
#include "connectionline.h"


class PaintWindow : public QWidget
{
    Q_OBJECT
public:
    explicit PaintWindow(QWidget *parent = nullptr);

    virtual void keyPressEvent(QKeyEvent *event) override;

    void setCurrentMode(paintMode _mode);

    void save();
    void load();

protected:

    Shape* findShapeByPoint(QPoint point);

    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;

    virtual void paintEvent(QPaintEvent *event) override;

    void clearSettings();

    paintMode m_currentPaintMode = paintMode::none;
    std::unique_ptr<Shape> m_currentMovingShape = nullptr;
    QPoint m_currentBottomRightPoint = QPoint();

    qint16 movingShapeIndex = -1;
    QPoint lastMovingPoint = QPoint();

    std::vector<std::unique_ptr<Shape>> shapeList = {};

    Shape *firstShape = nullptr;
    std::vector<std::unique_ptr<ConnectionLine>> connectionList = {};
signals:

    void startedMoving();
    void stoppedMoving();

};

#endif // QPAINTWINDOW_H
