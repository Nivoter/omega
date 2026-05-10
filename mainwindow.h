#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "shape_types.h"
#include "paintwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QFrame;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();



private:

    virtual void keyPressEvent(QKeyEvent *event) override;

    PaintWindow* pw_paintWindow = nullptr;
    QFrame* createVLine();

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
