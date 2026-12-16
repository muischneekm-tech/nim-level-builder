#pragma once

namespace FMOD {
class System {};
class Sound {};
class Channel {};

enum RESULT {
    OK = 0,
    ERR_INVALID_HANDLE = -1,
    ERR_FILE_NOTFOUND = -2,
};

class System {
public:
    static RESULT create(System** system);
    RESULT init(int maxchannels, int flags, void* extradriverdata);
    RESULT createSound(const char* name, int mode, void* exinfo, Sound** sound);
    RESULT playSound(Sound* sound, Channel* channelgroup, bool paused, Channel** channel);
    RESULT update();
};

class Sound {
public:
    RESULT setMode(int mode);
};

class Channel {
public:
    RESULT setVolume(float volume);
    RESULT setPaused(bool paused);
};

} // namespace FMOD