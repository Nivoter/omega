#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QFrame>
#include <QLineEdit>
#include <paintwindow.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    QVBoxLayout* vb_mainLayout  = new QVBoxLayout();

    QHBoxLayout* hb_buttonLayout = new QHBoxLayout();

    QPushButton* pb_rectangle    = new QPushButton("Прямоугольник");
    QPushButton* pb_triangle     = new QPushButton("Треугольник");
    QPushButton* pb_circle       = new QPushButton("Круг");
    QPushButton* pb_connection   = new QPushButton("Связь");
    QPushButton* pb_moving       = new QPushButton("Перемещение");
    QPushButton* pb_delete       = new QPushButton("Удалить");
    QPushButton* pb_load         = new QPushButton("Загрузить");
    QPushButton* pb_save         = new QPushButton("Сохранить");

    pw_paintWindow = new PaintWindow();

    connect(pb_rectangle, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
       pw_paintWindow->setCurrentMode(paintMode::rectangle);
    });
    connect(pb_triangle, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
       pw_paintWindow->setCurrentMode(paintMode::triangle);
    });
    connect(pb_circle, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
       pw_paintWindow->setCurrentMode(paintMode::circle);
    });
    connect(pb_moving, &QPushButton::clicked, [=](){
        setCursor(Qt::OpenHandCursor);
        pw_paintWindow->setCurrentMode(paintMode::moving);
    });
    connect(pb_delete, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
        pw_paintWindow->setCurrentMode(paintMode::deletePic);
    });
    connect(pb_connection, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
        pw_paintWindow->setCurrentMode(paintMode::connection);
    });
    connect(pb_save, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
        pw_paintWindow->save();
    });
    connect(pb_load, &QPushButton::clicked, [=](){
        setCursor(Qt::ArrowCursor);
        pw_paintWindow->load();
    });

    connect(pw_paintWindow, &PaintWindow::startedMoving, [=](){
        setCursor(Qt::ClosedHandCursor);
    });
    connect(pw_paintWindow, &PaintWindow::stoppedMoving, [=](){
        setCursor(Qt::OpenHandCursor);
    });

    hb_buttonLayout->addWidget(pb_rectangle);
    hb_buttonLayout->addWidget(pb_triangle);
    hb_buttonLayout->addWidget(pb_circle);
    hb_buttonLayout->addWidget(createVLine());
    hb_buttonLayout->addWidget(pb_connection);
    hb_buttonLayout->addWidget(createVLine());
    hb_buttonLayout->addWidget(pb_moving);
    hb_buttonLayout->addWidget(pb_delete);
    hb_buttonLayout->addWidget(createVLine());
    hb_buttonLayout->addWidget(pb_load);
    hb_buttonLayout->addWidget(pb_save);

    vb_mainLayout->addLayout(hb_buttonLayout);
    vb_mainLayout->addWidget(pw_paintWindow);

    //vb_mainLayout->setStretchFactor(pw_paintWindow, 1);

    this->centralWidget()->setLayout(vb_mainLayout);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    pw_paintWindow->keyPressEvent(event);
}

QFrame *MainWindow::createVLine()
{
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    return line;
}

