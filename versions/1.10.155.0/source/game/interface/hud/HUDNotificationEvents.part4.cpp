#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a64370
// ExperienceModelData::ExperienceModelData   hudnotificationevents.cpp:56
namespace f4m_140a64380 {
struct Object;
struct ExperienceModelData;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct ExperienceModelData
{
    uint32_t m0; // +0x0
    uint32_t m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    float FinalExperiencePoints; // +0x10
    float CurrentLevelThreshhold; // +0x14
    float NextLevelThresshold; // +0x18
    float PointsInThisLevel; // +0x1c
    float InitialLevelProgress; // +0x20
    float FinalLevelProgress; // +0x24
};

float GamePlayFormulas_GetRequiredExperiencePoints(int) throw();
void* ExperienceModelData_ctor(ExperienceModelData* apThis, Object* arData)
{
    apThis->m0 = arData->m0;
    apThis->m4 = arData->m4;
    apThis->m8 = arData->m8;
    (&apThis->mc)[0] = arData->mc;
    apThis->FinalExperiencePoints = (*(float*)&apThis->m8) + (*(float*)&apThis->m4);
    float result;
    result = GamePlayFormulas_GetRequiredExperiencePoints(apThis->m0);
    apThis->CurrentLevelThreshhold = result;
    float result2 = GamePlayFormulas_GetRequiredExperiencePoints((apThis->m0 + 1));
    float value5 = apThis->CurrentLevelThreshhold;
    apThis->NextLevelThresshold = result2;
    apThis->PointsInThisLevel = result2 - value5;
    apThis->InitialLevelProgress = (((*(float*)&apThis->m4) - value5) * (1.0f / (result2 - value5)));
    apThis->FinalLevelProgress = (1.0f / (result2 - value5)) * ((apThis->FinalExperiencePoints) - value5);
    return apThis;
}
}   // namespace f4m_140a64380

// @f4 0x140a644b0
// HUDNotificationEvent::HUDNotificationEvent   hudnotificationevents.cpp:88
namespace f4m_140a644c0 {
struct HUDNotificationEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct HUDNotificationEvent
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    Object5* pQuest;
    void* pObjective;
    void* pMarkerData;
    uint8_t pad28[0x10];
    bool m38;
    uint8_t pad39[0x3];
    bool m3c;
};

struct Object2
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50;
};

struct StackObj20
{
    Object4* m0;
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
void BSStringT_Set(void*, void*, int);
void BGSQuestInstanceText_ParseString(void*, void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_ctor(void*, void*);
void BSFixedStringCS_ctor(void*);
void** BSFixedStringCS_op_shift_left(void*, void*);

void* HUDNotificationEvent_ctor(HUDNotificationEvent* apThis, void* arMessageType, Object2* arQuest)
{
    StackObj20 tmp;
    BSFixedString_ctor(apThis, arMessageType);
    BSFixedStringCS_ctor(&apThis->m8);
    int bSuppress = 0;
    apThis->pQuest = (Object5*)arQuest;
    apThis->pObjective = 0;
    apThis->pMarkerData = 0;
    (&apThis->m38)[0] = 0;
    apThis->m3c = 0;
    Object3* sub = (Object3*)&arQuest->m28;
    void* result3 = sub->vf8();
    tmp.m0 = 0;
    tmp.m8 = 0;
    BSStringT_Set(&tmp, result3, 0);
    if (tmp.m0 == 0 || tmp.m0->m0 == 0)
    {
        bSuppress = 1;
    }
    *(char*)&apThis->m3c = (char)bSuppress;
    if ((char)bSuppress == 0)
    {
        BGSQuestInstanceText_ParseString(&tmp, apThis->pQuest, apThis->pQuest->m50);
        BSFixedStringCS_op_shift_left(&apThis->m8, (tmp.m0 != 0 ? (void*)(tmp.m0) : (void*)(DAT_142c4bb83)));
    }
    Object4* pTemp = tmp.m0;
    if (pTemp != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pTemp, 0);
    }
    return apThis;
}
}   // namespace f4m_140a644c0

// @f4 0x140a64700
// HUDNotificationEvent::HUDNotificationEvent   hudnotificationevents.cpp:126
namespace f4m_140a64710 {

// HUD notification event and the quest objective it names. The layouts are copied from the type information of the
// game's development build: HUDNotificationEvent is 64 bytes, BGSQuestObjective 40, BSFixedString 8.
struct BSStringPoolEntry;

struct BSFixedString;
struct BSFixedStringCS;
void BSFixedString_ctor(BSFixedString* string, const BSFixedString* source);
void BSFixedStringCS_ctor(BSFixedStringCS* string);
struct BSFixedString {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedString() {}
    BSFixedString(const BSFixedString& r) { BSFixedString_ctor(this, &r); }
};

struct BSFixedStringCS {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedStringCS() { BSFixedStringCS_ctor(this); }
};

// A heap string: buffer, length and capacity.
struct BSStringT {
    char* pString;             // 0x00
    unsigned short sLen;       // 0x08
    unsigned short sMaxLen;    // 0x0a
};

class BGSLocalizedString {
public:
    BSStringPoolEntry* pData;  // 0x00
};

class TESQuestTarget;

class TESQuest {
public:
    unsigned char unknown_00[0x50];  // fields this constructor does not touch
    unsigned int uiCurrentInstanceID;  // 0x50
};

class BGSQuestObjective {
public:
    BGSLocalizedString strDisplayText;  // 0x00
    TESQuest* pOwnerQuest;              // 0x08
    TESQuestTarget** pTargetsA;         // 0x10
    unsigned int uiNumTargets;          // 0x18
    unsigned short usIndex;             // 0x1c
    bool bInitialized;                  // 0x1e
    char cState;                        // 0x1f
    unsigned int uiFlags;               // 0x20
};

struct XPChangeData {
    unsigned char bytes[16];
};

template <class T>
struct BSTOptional {
    T value;                 // 0x00
    bool hasValue;           // 0x10
    unsigned char pad[3];
    BSTOptional() : hasValue(false) {}
};

struct MapMarkerData;

class HUDNotificationEvent {
public:
    HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective);

    BSFixedString MessageType;           // 0x00
    BSFixedStringCS MessageTitle;        // 0x08
    TESQuest* pQuest;                    // 0x10
    BGSQuestObjective* pObjective;        // 0x18
    const MapMarkerData* pMarkerData;     // 0x20
    BSTOptional<XPChangeData> XPChange;   // 0x28
    bool SuppressNotification;            // 0x3c
};

char* BGSLocalizedString_QString(const BGSLocalizedString* localized);
void BSStringT_Set(BSStringT* string, const char* source, int length);
void BGSQuestInstanceText_ParseString(BSStringT* string, TESQuest* quest, unsigned int instanceID);
void BSStringT_SPrintF(BSStringT* string, const char* format, ...);
void BSFixedStringCS_op_shift_left(BSFixedStringCS* string, const char* text);
void MemoryManager_UpdateInitState(void* manager, unsigned int* initFence);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern const char DAT_142c4bb83[];    // an empty string
extern const char DAT_142c7cb40[];    // "%s: %s"
extern const char DAT_142c7cb48[];    // "%s %s"
extern const char* DAT_14372fe00;     // the localized word of a completed objective
extern const char* DAT_14372fe18;     // the localized word of a failed objective
extern const char* DAT_14372fe48;     // the localized word "or"
extern BSStringPoolEntry* HUDCRC32_HDT_OBJECTIVE_ADDED;  // the message type of an added objective
extern BSStringPoolEntry* HUDCRC32_HDT_OBJECTIVE_COMPLETED;  // the message type of a completed objective
extern unsigned char DAT_1438cc980[];     // the memory manager
extern unsigned int DAT_1438cce00;        // its init state

// src: PC_PDB_2019 0x140a64710
HUDNotificationEvent::HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective)
    : MessageType(arMessageType), pQuest(arObjective.pOwnerQuest), pObjective(&arObjective), pMarkerData(nullptr), XPChange(), SuppressNotification(false)
{

    char* titleText = BGSLocalizedString_QString(&arObjective.strDisplayText);

    BSStringT tempTitleString;
    tempTitleString.pString = nullptr;
    tempTitleString.sLen = 0;
    tempTitleString.sMaxLen = 0;
    BSStringT_Set(&tempTitleString, titleText, 0);

    char* title = tempTitleString.pString;
    this->SuppressNotification = title == nullptr || *title == '\0';

    if (!this->SuppressNotification)
    {
        BGSQuestInstanceText_ParseString(&tempTitleString, this->pQuest, this->pQuest->uiCurrentInstanceID);

        BSStringT finalString;
        finalString.pString = nullptr;
        finalString.sLen = 0;
        finalString.sMaxLen = 0;

        if (this->MessageType.pData == HUDCRC32_HDT_OBJECTIVE_ADDED)
        {
            if ((this->pObjective->uiFlags & 1) > 0)
                BSStringT_SPrintF(&finalString, DAT_142c7cb48, DAT_14372fe48,
                              tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
            else
                BSStringT_Set(&finalString, tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83, 0);
        }
        else if (this->MessageType.pData == HUDCRC32_HDT_OBJECTIVE_COMPLETED)
        {
            BSStringT_SPrintF(&finalString, DAT_142c7cb40, DAT_14372fe00,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
        }
        else
        {
            BSStringT_SPrintF(&finalString, DAT_142c7cb40, DAT_14372fe18,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)DAT_142c4bb83);
        }

        char* messageText = finalString.pString;
        BSFixedStringCS_op_shift_left(&this->MessageTitle,
                      finalString.pString ? messageText : (char*)DAT_142c4bb83);
        if (messageText != nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, messageText, false);
        }
    }

    char* leftovers = tempTitleString.pString;
    if (leftovers != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, leftovers, false);
    }
}
}   // namespace f4m_140a64710

// @f4 0x140a648c0
// HUDNotificationEvent::HUDNotificationEvent   hudnotificationevents.cpp:173
namespace f4m_140a648d0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* text) throw();
    uint32_t QLength() const throw();

    const char* data;
};

extern BSFixedString HUDCRC32_HDT_LOCATION_DISCOVERED;

class MapMarkerData
{
public:
    const char* GetLocationName() const throw();

    char LocationName[0x10];
    unsigned char cFlags;
    unsigned char cOriginalFlags;
    unsigned short sType;
};

struct XPChangeData
{
    unsigned int PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

template <class T>
struct BSTOptional
{
    BSTOptional(const T& value) throw() : hasValue(false)
    {
        new (&storage) T(value);
        hasValue = true;
    }

    T storage;
    bool hasValue;
};

class TESQuest;
class BGSQuestObjective;

struct HUDNotificationEvent
{
    HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange);

    BSFixedString MessageType;          // 0x00
    BSFixedStringCS MessageTitle;       // 0x08
    TESQuest* pQuest;                   // 0x10
    BGSQuestObjective* pObjective;      // 0x18
    const MapMarkerData* pMarkerData;   // 0x20
    BSTOptional<XPChangeData> XPChange; // 0x28
    bool SuppressNotification;          // 0x3c
};

// src: PC_PDB_2019 0x140a648d0
HUDNotificationEvent::HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange)
    : MessageType(HUDCRC32_HDT_LOCATION_DISCOVERED)
    , MessageTitle(arMarkerData.GetLocationName())
    , pQuest(0)
    , pObjective(0)
    , pMarkerData(&arMarkerData)
    , XPChange(arXPChange)
{
    SuppressNotification = MessageTitle.QLength() == 0;
}
}   // namespace f4m_140a648d0

// @f4 0x142a7fc90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7fca0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a7fca0

// @f4 0x142a7fcc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7fcd0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7fcd0

// @f4 0x142bca260
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca270 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bca270() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca270
