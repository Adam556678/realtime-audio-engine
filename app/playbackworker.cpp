#include "playbackworker.h"

PlaybackWorker::PlaybackWorker(Engine& engine)
    : engine(engine)
{
}

void PlaybackWorker::play()
{
    engine.play();

    emit playbackFinished();
}