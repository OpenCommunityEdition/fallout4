#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x140b37bb0
// nsHUDTypes::NotificationInfo::NotificationInfo   hudtypes.cpp:69
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b37bc0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);

    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& aOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apText);

    BSStringPool::Entry* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    unsigned int Add(U aItem);
};

// The value is kept only while bHasValue is set (field names are guesses).
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& aOther) : bHasValue(false) {
        if (aOther.bHasValue) {
            new (&Value) T(aOther.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

// Experience change shown with a notification; the four values are copied as a whole.
struct XPChangeData {
    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
    uint32_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
};

// The interface clock in milliseconds (name unknown; meaning reasoned from its use as a start time).
extern uint64_t DAT_145b5b6d8;

// Counts down from the moment it is built (field names are guesses).
class CountdownTimer {
public:
    CountdownTimer(unsigned int auiDuration) {
        uiStartTime = DAT_145b5b6d8;
        uiEndTime = DAT_145b5b6d8 + auiDuration;
        bRunning = true;
    }

    uint64_t uiStartTime;
    uint64_t uiEndTime;
    bool bRunning;
};

struct QUEST_DATA {
    float fQuestDelayTime;   // name is a guess
    uint16_t usFlags;        // name is a guess
    uint8_t ucPriority;      // name is a guess
    uint8_t ucQuestType;     // name reasoned: picks the faction's completion music
};

// Partial declaration: only the fields up to the quest data, at their real offsets.
class TESQuest {
public:
    uint64_t uiUnknown00;                      // TESForm, meaning unknown
    uint64_t uiUnknown08;                      // meaning unknown
    uint64_t uiUnknown10;                      // meaning unknown
    uint64_t uiUnknown18;                      // meaning unknown
    uint64_t uiUnknown20;                      // BGSStoryManagerTreeForm, meaning unknown
    uint64_t uiUnknown28;                      // TESFullName, meaning unknown
    uint64_t uiUnknown30;                      // TESFullName, meaning unknown
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    uint64_t uiAliasedLocMap88;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap90;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMap98;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA0;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapA8;                // pAliasedLocMap, meaning unknown
    uint64_t uiAliasedLocMapB0;                // pAliasedLocMap, meaning unknown
    BSTArray<void*> hAliasedHandlesA;
    uint64_t uiAliasAccessLock;                // BSReadWriteLock, meaning unknown
    void* pNonDormantLocation;                 // BGSLocation*
    void* pQuestCompleteXPGlobal;              // TESGlobal*
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class BGSQuestObjective;

enum MARKER_TYPE : int;

class MapMarkerData {
public:
    MARKER_TYPE GetMarkerType() const;
};

struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aOther);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// Both are named nsHUDNotifications::IsObjectiveNotification in the symbols; the first tests the three quest
// message types, the second three other types. Neither is bound in the symbol map.
bool nsHUDNotifications_IsQuestNotification(const BSFixedString& aMessageType);
bool nsHUDNotifications_IsObjectiveNotification(const BSFixedString& aMessageType);

extern SettingT<GameSettingCollection> iObjectivesWaitTime;
extern SettingT<GameSettingCollection> iQuestWaitTime;
extern SettingT<GameSettingCollection> sHUDStarted;
extern SettingT<GameSettingCollection> sHUDCompleted;
extern SettingT<GameSettingCollection> sHUDFailed;
extern SettingT<GameSettingCollection> sDiscoveredText;

// The quest message types (real names unknown; meaning from the prefix each one gets).
extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;   // quest started
extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;   // quest completed
extern BSFixedString HUDCRC32_HDT_QUEST_FAILED;   // quest failed

extern BSFixedString strNewQuestSound_f;   // strNewQuestSound
extern BSFixedString strCompleteQuestSound_f;   // strCompleteQuestSound
extern BSFixedString strUpdateQuestSound_f;   // strUpdateQuestSound
extern BSFixedString strMarkerSoundTown_f;   // strMarkerSoundTown
extern BSFixedString strMarkerSoundCity_f;   // strMarkerSoundCity
extern BSFixedString strMarkerSoundDungeon_f;   // strMarkerSoundDungeon
extern BSFixedString strMarkerSoundSanctuary_f;   // strMarkerSoundSanctuary
extern BSFixedString strMarkerSoundBoS_f;   // strMarkerSoundBoS
extern BSFixedString strMarkerSoundInstitute_f;   // strMarkerSoundInstitute
extern BSFixedString strMarkerSoundMinutemen_f;   // strMarkerSoundMinutemen
extern BSFixedString strMarkerSoundRailroad_f;   // strMarkerSoundRailroad
extern BSFixedString strMarkerSoundGeneric_f;   // strMarkerSoundGeneric
extern BSFixedString strMUSQuestComplete_BoS_f;   // strMUSQuestComplete_BoS
extern BSFixedString strMUSQuestComplete_Inst_f;   // strMUSQuestComplete_Inst
extern BSFixedString strMUSQuestComplete_MQ_f;   // strMUSQuestComplete_MQ
extern BSFixedString strMUSQuestComplete_MM_f;   // strMUSQuestComplete_MM
extern BSFixedString strMUSQuestComplete_RR_f;   // strMUSQuestComplete_RR

namespace nsHUDTypes {

class ObjectiveData;

class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& arEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    BSTArray<ObjectiveData> ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

// src: PC_PDB_2019 0x140b37bc0
NotificationInfo::NotificationInfo(const HUDNotificationEvent& arEvent)
    : Title(arEvent.MessageTitle),
      MessageType(arEvent.MessageType),
      pQuest(arEvent.pQuest),
      WaitTime(nsHUDNotifications_IsQuestNotification(MessageType) ? iQuestWaitTime.uValue.u : iObjectivesWaitTime.uValue.u),
      XPChange(arEvent.XPChange)
{
    if (MessageType == HUDCRC32_HDT_QUEST_ADDED) {
        Prefix << sHUDStarted.uValue.str;
        strSoundName = strNewQuestSound_f;
    } else if (MessageType == HUDCRC32_HDT_QUEST_COMPLETED) {
        Prefix << sHUDCompleted.uValue.str;
        switch (arEvent.pQuest->data.ucQuestType) {
        case 1:
            strSoundName = strMUSQuestComplete_MQ_f;
            break;
        case 2:
            strSoundName = strMUSQuestComplete_BoS_f;
            break;
        case 3:
            strSoundName = strMUSQuestComplete_Inst_f;
            break;
        case 4:
            strSoundName = strMUSQuestComplete_MM_f;
            break;
        case 5:
            strSoundName = strMUSQuestComplete_RR_f;
            break;
        default:
            strSoundName = strCompleteQuestSound_f;
            break;
        }
    } else if (MessageType == HUDCRC32_HDT_QUEST_FAILED) {
        Prefix << sHUDFailed.uValue.str;
        strSoundName = strUpdateQuestSound_f;
    } else if (nsHUDNotifications_IsObjectiveNotification(MessageType)) {
        ObjectivesA.Add(arEvent);
    } else {
        Prefix << sDiscoveredText.uValue.str;
        switch (arEvent.pMarkerData->GetMarkerType()) {
        case 0:
        case 6:
        case 14:
            strSoundName = strMarkerSoundDungeon_f;
            break;
        case 1:
        case 2:
            strSoundName = strMarkerSoundCity_f;
            break;
        case 10:
        case 13:
        case 29:
        case 49:
        case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73:
        case 74: case 75: case 76: case 77: case 78: case 79: case 80:
            strSoundName = strMarkerSoundTown_f;
            break;
        case 12:
            strSoundName = strMarkerSoundSanctuary_f;
            break;
        case 16:
        case 50:
        case 59:
            strSoundName = strMarkerSoundBoS_f;
            break;
        case 34:
        case 48:
            strSoundName = strMarkerSoundInstitute_f;
            break;
        case 53:
        case 57:
            strSoundName = strMarkerSoundMinutemen_f;
            break;
        case 60:
            strSoundName = strMarkerSoundRailroad_f;
            break;
        default:
            strSoundName = strMarkerSoundGeneric_f;
            break;
        }
    }
}

}
}   // namespace f4m_140b37bc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
