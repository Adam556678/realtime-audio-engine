#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../include/engine.h"
#include "playbackworker.h"
#include <QThread>
#include <QObject>

MainWindow::MainWindow(Engine& engine, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    engine(engine)
{
    ui->setupUi(this);

}

void MainWindow::startPlayback(){
    if (playbackThread && playbackThread->isRunning())
        return ;

    playbackThread = new QThread(this);
    playbackWorker = new PlaybackWorker(engine);

    playbackWorker->moveToThread(playbackThread);

    // Execute playback when thread starts
    connect(playbackThread, &QThread::started,
        playbackWorker, &PlaybackWorker::play);

    // Stop the thread's event loop when playback finishes
    connect(playbackWorker, &PlaybackWorker::playbackFinished,
            playbackThread, &QThread::quit);

    // Destroy the worker after its thread finishes
    connect(playbackThread, &QThread::finished,
            playbackWorker, &QObject::deleteLater);

    playbackThread->start();
}

MainWindow::~MainWindow()
{
    delete ui;
}
