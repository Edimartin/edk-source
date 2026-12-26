#include "AudioBuffer.h"

/*
Library AudioBuffer - Load an entire audio file
Copyright 2013 Eduardo Moura Sales Martins (edimartin@gmail.com)

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be
included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

#ifdef printMessages
#pragma message "            Inside AudioBuffer.cpp"
#endif

#if defined(EDK_USE_MINI_AUDIO)
edk::uint64 edk::AudioBuffer::haveMiniAudio=0uL;
ma_engine edk::AudioBuffer::miniEngine;
#endif

edk::AudioBuffer::AudioBuffer(){
    this->classThis=NULL;
    this->Constructor();
}

edk::AudioBuffer::~AudioBuffer(){
    this->Destructor();
}

void edk::AudioBuffer::Constructor(){
    edk::ObjectWithName::Constructor();
    if(this->classThis!=this){
        this->classThis=this;
#if defined(EDK_USE_SFML)
        this->buffer=NULL;
#endif

#if defined(EDK_USE_MINI_AUDIO)
        this->buffer=NULL;
        this->decoder=NULL;
        //load miniAudio
        if(!edk::AudioBuffer::haveMiniAudio){
            ma_engine_config config = ma_engine_config_init();
            config.listenerCount = 1;
            ma_result result = ma_engine_init(&config, &edk::AudioBuffer::miniEngine);
            if (result == MA_SUCCESS) {
                //load the miniAudio
                edk::AudioBuffer::haveMiniAudio++;
            }
        }
        else{
            edk::AudioBuffer::haveMiniAudio++;
        }
#endif
    }
}
void edk::AudioBuffer::Destructor(){
    if(this->classThis==this){
        this->classThis=NULL;
        //can destruct the class
        //delete the buffer
        this->deleteBuffer();

#if defined(EDK_USE_MINI_AUDIO)
        //unload miniAudio
        if(edk::AudioBuffer::haveMiniAudio==1uL){
            ma_engine_uninit(&edk::AudioBuffer::miniEngine);
            edk::AudioBuffer::haveMiniAudio=0uL;
        }
        else{
            edk::AudioBuffer::haveMiniAudio--;
        }
#endif
    }
    edk::ObjectWithName::Destructor();
}

//LOAD
//load the buffer from a file
bool edk::AudioBuffer::loadBufferFromFile(const edk::char8* name){
    return loadBufferFromFile((edk::char8*) name);
}
bool edk::AudioBuffer::loadBufferFromFile(edk::char8* name){
    //delete the last buffer
    this->deleteBuffer();
    //test if the file exist
    if(edk::File::fileExist(name)){
#if defined(EDK_USE_SFML)
        //open the file using SFML
        this->buffer=new sf::SoundBuffer;
        if(this->buffer){
            //load from the file
            //if(this->buffer->LoadFromFile((const edk::char8*)name) ){//1.6
            if(this->buffer->loadFromFile((const edk::char8*)name) ){//2.0
                //then set the name
                this->setName(name);
                //return true
                return true;
            }
            delete this->buffer;
            this->buffer=NULL;
        }
#endif
#if defined(EDK_USE_MINI_AUDIO)
        //open the file using SFML
        this->buffer=new ma_sound;
        if(this->buffer){
            ma_result result = ma_sound_init_from_file(&edk::AudioBuffer::miniEngine,
                                                       name,
                                                       MA_SOUND_FLAG_DECODE,
                                                       NULL,
                                                       NULL,
                                                       this->buffer
                                                       );
            if(result == MA_SUCCESS){
                //then set the name
                this->setName(name);
                //return true
                return true;
            }
            delete this->buffer;
            this->buffer=NULL;
        }
#endif
    }
    //else return false
    return false;
}
bool edk::AudioBuffer::loadBufferFromMemory(const edk::char8* name,edk::classID vector,edk::uint32 size){
    return this->loadBufferFromMemory((edk::char8*) name,vector,size);
}
bool edk::AudioBuffer::loadBufferFromMemory(edk::char8* name,edk::classID vector,edk::uint32 size){
    //delete the last buffer
    this->deleteBuffer();
    //test if the file exist
    if(name && vector && size){
#if defined(EDK_USE_SFML)
        //open the file using SFML
        this->buffer=new sf::SoundBuffer;
        if(this->buffer){
            //load from the file
            //if(this->buffer->loadFromMemory(vector,size)){//1.6
            if(this->buffer->loadFromMemory(vector,size)){//2.0
                //then set the name
                this->setName(name);
                //return true
                return true;
            }
            delete this->buffer;
            this->buffer=NULL;
        }
#endif
#if defined(EDK_USE_MINI_AUDIO)
        //open the file using SFML
        this->buffer=new ma_sound;
        if(this->buffer){
            this->decoder = new ma_decoder;
            if(this->decoder){
                ma_result result = ma_decoder_init_memory(
                            vector,
                            size,
                            NULL,
                            this->decoder
                            );
                if(result == MA_SUCCESS){
                    result = ma_sound_init_from_data_source(&edk::AudioBuffer::miniEngine,
                                                            this->decoder,
                                                            0,
                                                            NULL,
                                                            this->buffer
                                                            );
                    if(result == MA_SUCCESS){
                        //then set the name
                        this->setName(name);
                        //return true
                        return true;
                    }
                }
                delete this->decoder;
                this->decoder=NULL;
            }
            delete this->buffer;
            this->buffer=NULL;
        }
#endif
    }
    //else return false
    return false;
}
bool edk::AudioBuffer::loadBufferFromPack(edk::pack::FilePackage* pack,const edk::char8* name){
    return this->loadBufferFromPack(pack,(edk::char8*) name);
}
bool edk::AudioBuffer::loadBufferFromPack(edk::pack::FilePackage* pack,edk::char8* name){
    //delete the last buffer
    this->deleteBuffer();
    if(pack && name){
        //test if the file exist
        pack->mutex.lock();
        if(pack->goToFile(name)){
            if(pack->readFileToBuffer()){
#if defined(EDK_USE_SFML)
                //if(pack->readFileToBuffer(name)){
                //open the file using SFML
                this->buffer=new sf::SoundBuffer;
                if(this->buffer){
                    //load from the file
                    //if(this->buffer->Memory(pack->getBuffer(),pack->getBufferSize()) ){//1.6
                    if(this->buffer->loadFromMemory(pack->getBuffer(),pack->getBufferSize())){//2.0
                        pack->mutex.unlock();
                        //then set the name
                        this->setName(name);
                        //return true
                        return true;
                    }
                    else{
                        pack->mutex.unlock();
                    }
                    delete this->buffer;
                    this->buffer=NULL;
                }
                else{
                    pack->mutex.unlock();
                }
                //}
#endif
#if defined(EDK_USE_MINI_AUDIO)
                //open the file using SFML
                this->buffer=new ma_sound;
                if(this->buffer){
                    this->decoder = new ma_decoder;
                    if(this->decoder){
                        ma_result result = ma_decoder_init_memory(
                                    pack->getBuffer(),
                                    pack->getBufferSize(),
                                    NULL,
                                    this->decoder
                                    );
                        if(result == MA_SUCCESS){
                            result = ma_sound_init_from_data_source(&edk::AudioBuffer::miniEngine,
                                                                    this->decoder,
                                                                    0,
                                                                    NULL,
                                                                    this->buffer
                                                                    );
                            if(result == MA_SUCCESS){
                                //then set the name
                                this->setName(name);
                                //return true
                                return true;
                            }
                        }
                        delete this->decoder;
                        this->decoder=NULL;
                    }
                    delete this->buffer;
                    this->buffer=NULL;
                }
#endif
            }
            else{
                pack->mutex.unlock();
            }
        }
        else{
            pack->mutex.unlock();
        }
    }
    //else return false
    return false;
}

//DELETE
//delete the buffer
void edk::AudioBuffer::deleteBuffer(){
#if defined(EDK_USE_SFML)
    //test if the buffer are alloced//then delete
    if(this->buffer){
        delete this->buffer;
    }
    this->buffer=NULL;
#endif
#if defined(EDK_USE_MINI_AUDIO)
    //test if the buffer are alloced//then delete
    if(this->decoder){
        ma_decoder_uninit(this->decoder);
        delete this->decoder;
    }
    if(this->buffer){
        ma_sound_uninit(this->buffer);
        delete this->buffer;
    }
    this->buffer=NULL;
#endif
}

//GETER
#if defined(EDK_USE_SFML)
//return the buffer pointer
sf::SoundBuffer* edk::AudioBuffer::getBufferPointer(){
    //
    return this->buffer;
}
#elif defined(EDK_USE_MINI_AUDIO)
ma_sound* edk::AudioBuffer::getBufferPointer(){
    return this->buffer;
}
#else
//return the buffer pointer
edk::classID edk::AudioBuffer::getBufferPointer(){
    //
    return NULL;
}
#endif
#if defined(EDK_USE_MINI_AUDIO)
#endif
//return the channels
edk::uint32 edk::AudioBuffer::getChannels(){
#if defined(EDK_USE_SFML)
    //test if the buffer is alloc
    if(this->buffer){
        //this->buffer->GetChannelsCount(); //1.6
        this->buffer->getChannelCount(); //2.0
    }
#elif defined(EDK_USE_MINI_AUDIO)
    ma_result result;
    ma_format format;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    //load the audio status
    result = ma_sound_get_data_format(
                this->buffer,
                &format,
                &channels,
                &sampleRate,
                NULL,
                0
                );
    if(result == MA_SUCCESS){
        return channels;
    }
#endif
    //else return 0u
    return 0u;
}
//return the audio duration
edk::float32 edk::AudioBuffer::getDuration(){
#if defined(EDK_USE_SFML)
    //test if the buffer is alloc
    if(this->buffer){
        //this->buffer->GetDuration(); //1.6
        sf::Time ret = this->buffer->getDuration(); //2.0
        return ret.asSeconds();
    }
#elif defined(EDK_USE_MINI_AUDIO)
    ma_result result;
    ma_format format;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    ma_uint64 totalFrames;
    //load the audio status
    result = ma_sound_get_data_format(
                this->buffer,
                &format,
                &channels,
                &sampleRate,
                NULL,
                0
                );
    if(result == MA_SUCCESS){
        // Obtém a quantidade total de frames
        result = ma_sound_get_length_in_pcm_frames(
                    this->buffer,
                    &totalFrames
                    );
        if(result == MA_SUCCESS){
            return (edk::float32)totalFrames/(edk::float32)sampleRate;
        }
    }
#endif
    //else return 0.0
    return 0.0f;
}
