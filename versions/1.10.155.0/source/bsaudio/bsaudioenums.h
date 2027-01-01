#pragma once

enum PROCESS_AUDIO_MESSAGE_RESULT {
    PAMR_PROCESSED,
    PAMR_DEFERRED,
    PAMR_THREAD_SUSPENDED,
};

enum BSXAudio2LoopState : unsigned char {
    Prologue,
    Active,
    Exiting,
};
