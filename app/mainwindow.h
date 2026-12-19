#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../include/engine.h"
#include "playbackworker.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(Engine& engine, QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void startPlayback();

    void on_pushButton_clicked();

private:
    Ui::MainWindow *ui;
    Engine& engine;

    QThread* playbackThread = nullptr;
    PlaybackWorker* playbackWorker = nullptr;
};
#endif // MAINWINDOW_H
