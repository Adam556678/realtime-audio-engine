#include "producer.h"
#include "constants.h"
#include "../include/PlaybackState.h"
#include <chrono>
#include <thread>
#include <iostream>

void producer(
    Decoder* decoder, 
    RingBuffer* buffer,
    PlaybackState* state
)
{
    {
        float bucket[constants::BUCKET_SIZE]; // A temporary buffer for chunk decoding

        // Streaming loop
        while (!state->stopRequested)
        {
            uint64_t framesDecoded;

            if (state->audioExtension == MP3){
                framesDecoded = decoder->decodeMp3Chunk(
                    bucket, 
                    constants::BUCKET_SIZE / constants::CHANNELS
                );  
            }else if (state->audioExtension == WAV){
                framesDecoded = decoder->decodeWAVChunk(
                    bucket, 
                    constants::BUCKET_SIZE / constants::CHANNELS
                );  
            }   

            // DEBUG
            std::cout << "---> BUCKET: " << framesDecoded * constants::CHANNELS << " samples filled" << std::endl;
            
            if (framesDecoded == 0){ // end of file
                state->finished = true;
                break;
            }
            while (!state->stopRequested &&
                    !buffer->push(bucket, framesDecoded * constants::CHANNELS)
            ){
                // buffer is full (wait)

                // DEBUG
                std::cout << "---> BUFFER: " << "Buffer is full, waiting for consuming..."<< std::endl;

                std::this_thread::sleep_for(
                    std::chrono::milliseconds(1)
                );
            }
        }
    }
}
