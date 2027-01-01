#pragma once

class BSIMusicType;
struct BSMusicEvent;

struct BSMusicEvent {
    enum MUSIC_MESSAGE_TYPE {
        MMT_ADD,
        MMT_REMOVE,
        MMT_REMOVE_IMMEDIATE,
        MMT_PAUSE,
        MMT_UNPAUSE,
    };
    static void ProcessEvent(const BSMusicEvent & arEvt);
private:
    BSMusicEvent(const BSMusicEvent &);
public:
    BSMusicEvent(BSIMusicType * apMusicType, BSMusicEvent::MUSIC_MESSAGE_TYPE aeMsgType, const char * apDebugMessage) :
        pMusicType(apMusicType),
        eMsgType(aeMsgType),
        pDebugMessage(apDebugMessage) {
    }
private:
    BSMusicEvent & operator=(const BSMusicEvent &);
public:
    BSIMusicType * pMusicType;  // 0x0
    const BSMusicEvent::MUSIC_MESSAGE_TYPE eMsgType;  // 0x8
    const char * pDebugMessage;  // 0x10
};
