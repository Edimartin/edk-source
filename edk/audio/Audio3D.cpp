#include "Audio3D.h"

/*
Library Audio3D - edk::Audio in a 3D World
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
#pragma message "            Inside Audio3D.cpp"
#endif

edk::Audio3D::Audio3D(){
    this->classThis=NULL;
    this->Constructor();
}

edk::Audio3D::~Audio3D(){
    this->Destructor();
}

void edk::Audio3D::Constructor(){
    edk::Audio::Constructor();
    if(this->classThis!=this){
        this->classThis=this;
    }
}
void edk::Audio3D::Destructor(){
    if(this->classThis==this){
        this->classThis=NULL;
        //can destruct the class
    }
    edk::Audio::Destructor();
}

//OPEN
bool edk::Audio3D::open(const edk::char8* name){
    //
    return this->open((edk::char8*) name);
}
bool edk::Audio3D::open(edk::char8* name){
    //open the audio
    if(edk::Audio::open(name)){
#if defined(EDK_USE_MINI_AUDIO)
        ma_sound_set_spatialization_enabled(this->sound,MA_TRUE);
        ma_sound_set_attenuation_model(this->sound,ma_attenuation_model_inverse);
#endif
        //save haveListener
        this->haveListener=true;
        //then set the position of the audio
        this->setPosition3D(this->position);
        //then return true
        return true;
    }
    //else return false
    return false;
}
bool edk::Audio3D::openFromMemory(const edk::char8* name,edk::classID vector,edk::uint32 size){
    return this->openFromMemory((edk::char8*) name,vector,size);
}
bool edk::Audio3D::openFromMemory(edk::char8* name,edk::classID vector,edk::uint32 size){
    //open the audio
    if(edk::Audio::openFromMemory(name,vector,size)){
#if defined(EDK_USE_MINI_AUDIO)
        ma_sound_set_spatialization_enabled(this->sound,MA_TRUE);
        ma_sound_set_attenuation_model(this->sound,ma_attenuation_model_inverse);
#endif
        //save haveListener
        this->haveListener=true;
        //then set the position of the audio
        this->setPosition3D(this->position);
        //then return true
        return true;
    }
    //else return false
    return false;
}
bool edk::Audio3D::openFromPack(edk::pack::FilePackage* pack,const edk::char8* name){
    return this->openFromPack(pack,(edk::char8*) name);
}
bool edk::Audio3D::openFromPack(edk::pack::FilePackage* pack,edk::char8* name){
    //open the audio
    if(edk::Audio::openFromPack(pack,name)){
#if defined(EDK_USE_MINI_AUDIO)
        ma_sound_set_spatialization_enabled(this->sound,MA_TRUE);
        ma_sound_set_attenuation_model(this->sound,ma_attenuation_model_inverse);
#endif
        //save haveListener
        this->haveListener=true;
        //then set the position of the audio
        this->setPosition3D(this->position);
        //then return true
        return true;
    }
    //else return false
    return false;
}

//Set the listener position
void edk::Audio3D::setListenerPosition3D(edk::vec3f32 position){
#if defined(EDK_USE_SFML)
    //
    //sf::Listener::SetPosition(position.x,position.y,position.z); //1.6
    sf::Listener::setPosition(position.x,position.y,position.z); //2.0
#endif
#if defined(EDK_USE_MINI_AUDIO)
    ma_engine_listener_set_position(
                &edk::AudioBuffer::miniEngine, 0,
                position.x, position.y, position.z
                );
#endif
}
//Set the listener lookAt
void edk::Audio3D::setListenerLookAt3D(edk::vec3f32 lookAt){
#if defined(EDK_USE_SFML)
    //
    //sf::Listener::SetTarget(lookAt.x,lookAt.y,lookAt.z); //1.6
    sf::Listener::setDirection(lookAt.x,lookAt.y,lookAt.z); //2.0
#endif
#if defined(EDK_USE_MINI_AUDIO)
    ma_engine_listener_set_direction(
                &edk::AudioBuffer::miniEngine, 0,
                lookAt.x, lookAt.y, lookAt.z
                );
#endif
}

//SETERS
//Set the position of the audio in the cene
bool edk::Audio3D::setPosition3D(edk::vec3f32 position){
    //save the position
    this->position=position;
#if defined(EDK_USE_SFML)
    //
    if(this->sound){
        //
        //this->sound->SetPosition(sf::Vector3f(this->position.x,this->position.y,this->position.z)); //1.6
        this->sound->setPosition(sf::Vector3f(this->position.x,this->position.y,this->position.z)); //2.0
        return true;
    }
#endif
#if defined(EDK_USE_MINI_AUDIO)
    if(this->sound){
        ma_sound_set_position(
                    this->sound,
                    position.x, position.y, position.z
                    );
        return true;
    }
#endif
    //else return false
    return false;
}
//set if are using the listener
bool edk::Audio3D::useListener(bool use){
    //clean haveListener
    this->haveListener=false;
#if defined(EDK_USE_SFML)
    //test if have a sound
    if(this->sound){
        //the set are using the listener
        //this->sound->SetRelativeToListener(use); //1.6
        this->sound->setRelativeToListener(use); //2.0
        //save haveListener
        this->haveListener=use;
        //return true
        return true;
    }
#endif
#if defined(EDK_USE_MINI_AUDIO)
    if(this->sound){
        ma_sound_set_spatialization_enabled(this->sound,use?MA_TRUE:MA_FALSE);
        //save haveListener
        this->haveListener=use;
        return true;
    }
#endif
    //else return false
    return false;
}

//GETERS
//return if are using the listener
bool edk::Audio3D::usingListener(){
    //
    return this->haveListener;
}
