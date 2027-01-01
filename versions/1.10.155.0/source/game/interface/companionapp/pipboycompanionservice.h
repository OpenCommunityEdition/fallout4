#pragma once
#include "bscompanion/bsbytebuffer.h"
#include "bscompanion/bscompanionservice.h"
#include "bscore/bstevent.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedStringCS;
class NiTexture;
class PipboyCommand;
class PipboyCompanionService;
template <class T> class BSTEventSource;
namespace Json { class Value; }
namespace LocalMapPostRendered { struct Event; }
namespace LocalMapRendered { struct Event; }

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService>, private BSTEventSink<LocalMapRendered::Event>, private BSTEventSink<LocalMapPostRendered::Event> {
public:
    enum PIPBOY_COMMAND_TYPE {
        USE_ITEM,
        DROP_ITEM,
        SET_FAVORITE,
        TOGGLE_COMPONENT_FAVORITE,
        SORT_INVENTORY,
        TOGGLE_QUEST_ACTIVE_STATUS,
        SET_CUSTOM_MAP_MARKER,
        REMOVE_CUSTOM_MAP_MARKER,
        CHECK_FAST_TRAVEL,
        FAST_TRAVEL,
        MOVE_LOCAL_MAP,
        ZOOM_LOCAL_MAP,
        TOGGLE_RADIO_STATION,
        LOCAL_MAP_SNAPSHOT,
        CLEAR_IDLE,
        CHECK_HARDCORE_FAST_TRAVEL,
    };
    static void InitSDM();
    static void KillSDM();
    static void Update();
    void EndOfFrame();
    PipboyCompanionService();
    virtual ~PipboyCompanionService();
    void SendDataUpdate();
    void ReceiveCompanionCommands();
protected:
    virtual BSEventNotifyControl ProcessEvent(const LocalMapPostRendered::Event &, BSTEventSource<LocalMapPostRendered::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const LocalMapRendered::Event &, BSTEventSource<LocalMapRendered::Event> *);
    virtual void OnClientStarted();
    void WriteInt(int value, int index, unsigned char * buffer);
    void WriteFloat(float value, int index, unsigned char * buffer);
private:
    static PipboyCommand * CreateCommand(Json::Value & arCommandData);
    void InitializeSettings();
    void SendCachedMapData();
    static const BSFixedStringCS CommandIdKeySC;
    static const BSFixedStringCS CommandTypeKeySC;
    static const BSFixedStringCS CommandArgumentsKeySC;
    static const BSFixedStringCS SettingsVersionKeySC;
    static const BSFixedStringCS SettingsLangKeySC;
    static const unsigned int SerializationBufferSize;
    static const float SerializationBufferExpansionFactor;
    volatile bool bFullSyncDone;  // 0x1a8
    volatile int UpdateSentThisFrame;  // 0x1ac
    unsigned char * pCachedMapData;  // 0x1b0
    unsigned int pCachedMapMemorySize;  // 0x1b8
    NiPointer<NiTexture> spLocalMapTexture;  // 0x1c0
    BSByteBuffer SerializationBuffer;  // 0x1c8
};
