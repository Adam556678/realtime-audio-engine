// Author: Mahmoud Ramadan
// The public interface of the audio engine

#include "../include/engine.h"
#include "../include/file_dialog.h"
#include "../include/extensions.h"
#include "../include/helpers.h"
#include "producer.h"
#include "consumer.h"
#include "constants.h"

#include <thread>

Engine::Engine()
    :buffer(constants::BUFFER_FRAMES * constants::CHANNELS){

}

bool Engine::pickSong(){
    // Open file dialog to pick an audio file
    std::string filePath = openFileDialog();

    if (filePath.empty()) {
        return false;
    }

    // Capture file's name & extension
    Extension ext = Helpers::getExtension(filePath);
    std::string title = Helpers::getSongTitle(filePath);

    // Open audio file
    if (ext == MP3){
        if (!decoder.openMp3(filePath.c_str())){
            std::cerr << "Failed to open file";
            return false;
        }
    } else if (ext == WAV){
        if (!decoder.openWAV(filePath.c_str())){
            std::cerr << "Failed to open file";
            return false;
        }
    }else
    {
        std::cerr << "Uknown file extension";
        return false;
    }

    playbackState.audioExtension = ext;
    playbackState.songTitle = title;

    return true;
}

void Engine::process(){
    // std::thread producerThread(
    //     producer,
    //     &decoder,
    //     &buffer,
    //     &playbackState
    // );
}

void Engine::play(){

    playbackState.controlEvent = CreateEvent(
        nullptr,
        FALSE,
        FALSE,
        nullptr
    );

    if (playbackState.controlEvent == nullptr)
    {
        std::cerr << "Failed to create control event\n";
        return ;
    }

    std::thread producerThread(
        producer,
        &decoder,
        &buffer,
        &playbackState
    );

    std::thread consumerThread(
        consume,
        &buffer,
        &playbackState,
        decoder.getAudioData()
    );

    producerThread.join();
    consumerThread.join();

    return ;
}

void Engine::pause(){
    // request a temporary pause
    playbackState.paused = true;
    SetEvent(playbackState.controlEvent);
}

void Engine::resume(){
    // request resume
    playbackState.paused = false;
    SetEvent(playbackState.controlEvent);
}

void Engine::stop(){
    // Stopping producer from producing more samples 
    playbackState.stopRequested = true;
    SetEvent(playbackState.controlEvent); // Signal the control event to wake up the consumer thread
}

bool Engine::isPaused(){
    return playbackState.paused;
}