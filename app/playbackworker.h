#ifndef PLAYBACKWORKER_H
#define PLAYBACKWORKER_H
#include <QObject>
#include "../include/engine.h"

class PlaybackWorker : public QObject
{
    Q_OBJECT

public:
    explicit PlaybackWorker(Engine& engine);

public slots:
    void play();

signals:
    void playbackFinished();

private:
    Engine& engine;
};

#endif // PLAYBACKWORKER_H
