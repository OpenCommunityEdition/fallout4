#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140ff9550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ff9560 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ff9560

// @f4 0x140ff95a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ff95b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff95b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff95b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff95b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ff95b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ff95b0** item)
{
    EntryManager140ff95b0* manager = DAT_1458cd0a0;
    Entry140ff95b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff95b0

// @f4 0x140ff98a0
// CombatAnimation::Check   combatanimation.cpp:125
namespace f4m_140ff98b0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0x50];
	unsigned int u58;
};



void CombatAnimation_Check(Object* apThis)
{
	apThis->u58 = 1;
	apThis->V5();
}
}   // namespace f4m_140ff98b0

// @f4 0x140ff98c0
// CombatAnimation::Execute   combatanimation.cpp:133
namespace f4m_140ff98d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void CombatAnimation_Execute(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_140ff98d0

// @f4 0x140ff98d0
// CombatAnimation::ExecuteTween   combatanimation.cpp:141
namespace f4m_140ff98e0 {
class Object;
class Type1_8;
struct Localm18;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5();
	Type1_8* p8;
	char pad10[0x38];
	unsigned __int64 u48;
};

class Type1_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual float V199();
};

struct Localm18
{
	unsigned __int64 u0;
	float f8;
	char pad0c[0x4];
};

unsigned char Actor_SetupTweenerForNextIdleTargetLocAndOrient(Type1_8*, unsigned __int64, unsigned __int64, void*);
void Actor_ClearTweenerData(Type1_8*);

unsigned char CombatAnimation_ExecuteTween(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	float r0 = apThis->p8->V199();
	unsigned __int64 v0 = apThis->u48;
	Type1_8* v1 = apThis->p8;
	kLocalm18.f8 = r0;
	kLocalm18.u0 = 0;
	unsigned char r1 = Actor_SetupTweenerForNextIdleTargetLocAndOrient(v1, v0, auiArg1, &kLocalm18);
	if ((unsigned char)r1)
	{
	unsigned char r2 = apThis->V5();
	unsigned int v2 = (unsigned char)r2;
	if (!(unsigned char)r2)
	{
	Actor_ClearTweenerData(apThis->p8);
	}
	return (unsigned char)(unsigned char)v2;
	}
	return 0;
}
}   // namespace f4m_140ff98e0

// @f4 0x140ff9b10
// CombatAnimation::CanExecute   combatanimation.cpp:184
namespace f4m_140ff9b20 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern unsigned __int64 DAT_1458d0aa0;
void TESIdleManager_HasAction(unsigned __int64, unsigned __int64, unsigned __int64);

void CombatAnimation_CanExecute(Object* apThis)
{
	TESIdleManager_HasAction(DAT_1458d0aa0, apThis->u8, apThis->u18);
}
}   // namespace f4m_140ff9b20

// @f4 0x140ff9b30
// CombatAnimation::GetEventData   combatanimation.cpp:211
namespace f4m_140ff9b40 {
struct EventSource
{
    uint8_t header[0x60];
    uint8_t table[0x8];  // 0x60

    bool CombatAnimation_LoadClipData();
    bool CombatAnimation_GetEventData(void* key, void* value);
};

bool AnimationSystemUtils_GetEventTimeFromClipData(void* table, void* key, void* value, int flags);

// Adds the entry to the table at 0x60 when the source is ready for it.
bool EventSource::CombatAnimation_GetEventData(void* key, void* value)
{
    if (CombatAnimation_LoadClipData())
        return AnimationSystemUtils_GetEventTimeFromClipData(table, key, value, 0);
    return false;
}
}   // namespace f4m_140ff9b40

// @f4 0x140ff9b90
// CombatAnimation::GetEventData   combatanimation.cpp:230
namespace f4m_140ff9ba0 {
// src: PC_PDB_2019 0x140ff9ba0
// CombatAnimation::GetEventData (Game/AI/Combat/CombatAnimation.cpp): time of an animation event in the clip data and
// the clip's translation up to it, scaled by the actor's scale.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    float GetScale() const;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;
}

// src: PC_PDB_2019 (BSScrapArray<T>, reduced)
template <class T>
class BSScrapArray
{
public:
    T* pData;
};

namespace AnimationSystemUtils
{
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClipData, const BSFixedString& arEvent,
                                  float& arfTime, bool abLast);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

// src: PC_PDB_2019 (TESActionData, reduced)
struct TESActionData
{
    void* vtable;                   // 00
    TESObjectREFR* pSource;         // 08
    char unk10[0x60 - 0x10];
};

// src: PC_PDB_2019 (CombatAnimation, reduced)
class CombatAnimation
{
public:
    bool GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation);

protected:
    bool LoadClipData();

public:
    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
};

bool CombatAnimation::GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation)
{
    bool bResult = false;
    if (LoadClipData()) {
        if (AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false)) {
            AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arTranslation);
            arTranslation *= ActionData.pSource->GetScale();
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140ff9ba0

// @f4 0x140ff9c40
// CombatAnimation::GetTranslation   combatanimation.cpp:246
namespace f4m_140ff9c50 {
struct Vector3_140ff9c50
{
    float x, y, z;
};

struct Owner_140ff9c50;

struct Sub_140ff9c50
{
    char pad[0x20];
};

struct Object_140ff9c50
{
    char pad000[8];
    Owner_140ff9c50* owner;     // 0x08
    char pad010[0x60 - 0x10];
    Sub_140ff9c50 sub;          // 0x60
};

bool CombatAnimation_LoadClipData(Object_140ff9c50* self);
bool AnimationSystemUtils_GetAnimationTranslation(Sub_140ff9c50* sub, Vector3_140ff9c50* v);
float TESObjectREFR_GetScale(Owner_140ff9c50* owner);

bool CombatAnimation_GetTranslation(Object_140ff9c50* self, Vector3_140ff9c50* v)
{
    if (CombatAnimation_LoadClipData(self) && AnimationSystemUtils_GetAnimationTranslation(&self->sub, v))
    {
        float scale = TESObjectREFR_GetScale(self->owner);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
        return true;
    }
    return false;
}
}   // namespace f4m_140ff9c50

// @f4 0x140ff9cc0
// CombatAnimation::GetTranslationForDistance   combatanimation.cpp:263
namespace f4m_140ff9cd0 {
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        uint8_t data[16];
    };

    class BSScrapArray
    {
    public:
        UtilsClipData* data;
        uint32_t count;
    };

    bool GetAnimationTimeForDistance(const BSScrapArray& clipData, float distance, float& time);
    void GetTranslationFromClipData(const BSScrapArray& clipData, float time, NiPoint3& translation);
}

class TESObjectREFR
{
public:
    float GetScale() const;
};

class CombatAnimation
{
public:
    bool GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation);

private:
    uint8_t pad00[8];
    TESObjectREFR* reference;
    uint8_t pad10[0x50];
    AnimationSystemUtils::BSScrapArray clipData;
    uint8_t pad80[8];

    bool LoadClipData();
};

bool CombatAnimation_LoadClipData(CombatAnimation* animation);
bool AnimationSystemUtils_GetAnimationTimeForDistance(const AnimationSystemUtils::BSScrapArray& clipData, float distance, float& time);
void AnimationSystemUtils_GetTranslationFromClipData(const AnimationSystemUtils::BSScrapArray& clipData, float time, NiPoint3& translation);
float TESObjectREFR_GetScale(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140ff9cd0
bool CombatAnimation::GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation)
{
    bool result = false;

    if (CombatAnimation_LoadClipData(this)) {
        if (AnimationSystemUtils_GetAnimationTimeForDistance(clipData, afDistance, arfTime)) {
            AnimationSystemUtils_GetTranslationFromClipData(clipData, arfTime, arTranslation);

            float scale = TESObjectREFR_GetScale(reference);
            arTranslation.x *= scale;
            arTranslation.y *= scale;
            arTranslation.z *= scale;

            result = true;
        }
    }

    return result;
}
}   // namespace f4m_140ff9cd0

// @f4 0x140ff9d70
// CombatAnimation::GetLocationForDistance   combatanimation.cpp:281
namespace f4m_140ff9d80 {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    explicit NiPoint3A(DirectX::FXMVECTOR v) { _mm_store_ps(&x, v); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint4 m_pEntry[3];
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                   // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;             // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;  // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;// +38
    unsigned char cNotifying;                           // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;
    float GetScale() const;

    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
};

class BGSActionData
{
public:
    virtual ~BGSActionData();

    TESObjectREFR* pSource;       // +08 guess
    uint64_t uiUnknown10;           // meaning unknown
    uint64_t uiUnknown18;           // meaning unknown
    uint64_t uiUnknown20;           // meaning unknown
    uint64_t uiUnknown28;           // meaning unknown
    uint64_t uiUnknown30;           // meaning unknown
    uint64_t uiUnknown38;           // meaning unknown
    uint64_t uiUnknown40;           // meaning unknown
    uint64_t uiUnknown48;           // meaning unknown
    uint64_t uiUnknown50;           // meaning unknown
    uint64_t uiUnknown58;           // meaning unknown
};

class TESActionData : public BGSActionData
{
};

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;             // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;

    bool GetAnimationTimeForDistance(const BSScrapArray<UtilsClipData>& arClipData, float afDistance, float& arfTime);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    bool GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation);

protected:
    bool LoadClipData();

    TESActionData ActionData;                                     // +00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // +60
    STATE eState;                                                 // +80
};

// src: PC_PDB_2019 0x140ff9d80
bool CombatAnimation::GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation)
{
    bool bFound = false;
    if (LoadClipData() && AnimationSystemUtils::GetAnimationTimeForDistance(ClipData, afDistance, arfTime)) {
        AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arLocation);

        TESObjectREFR* pSource = ActionData.pSource;
        NiMatrix3 orientation;
        const NiMatrix3& rotation = pSource->GetOrientation(orientation);
        const NiPoint3A offset(
            arLocation.x * rotation.m_pEntry[0].x + arLocation.y * rotation.m_pEntry[1].x + arLocation.z * rotation.m_pEntry[2].x,
            arLocation.x * rotation.m_pEntry[0].y + arLocation.y * rotation.m_pEntry[1].y + arLocation.z * rotation.m_pEntry[2].y,
            arLocation.x * rotation.m_pEntry[0].z + arLocation.y * rotation.m_pEntry[1].z + arLocation.z * rotation.m_pEntry[2].z);
        const NiPoint3A scaled(DirectX::XMVectorScale(offset, pSource->GetScale()));
        const NiPoint3A location(DirectX::XMVectorAdd(ActionData.pSource->data.Location, scaled));
        arLocation.x = location.x;
        arLocation.y = location.y;
        arLocation.z = location.z;
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_140ff9d80

// @f4 0x140ff9ec0
// CombatAnimation::GetEventTime   combatanimation.cpp:298
namespace f4m_140ff9ed0 {
struct BSFixedString;
struct CombatAnimation;

bool CombatAnimation_LoadClipData(CombatAnimation* apCombatAnimation);
bool AnimationSystemUtils_GetEventTimeFromClipData(const void* apClipData, const BSFixedString& arEvent, float& aftime, bool aCheck);

struct CombatAnimation
{
    uint64_t ActionData[12];
    uint64_t ClipData[4];
    uint8_t eState;

    float CombatAnimation_GetEventTime(const BSFixedString& arEvent);
};

float CombatAnimation::CombatAnimation_GetEventTime(const BSFixedString& arEvent)
{
    float ftime = 0.0f;
    if (CombatAnimation_LoadClipData(this))
    {
        AnimationSystemUtils_GetEventTimeFromClipData(ClipData, arEvent, ftime, false);
    }
    return ftime;
}
}   // namespace f4m_140ff9ed0

// @f4 0x140ff9f10
// CombatAnimation::GetLength   combatanimation.cpp:307
namespace f4m_140ff9f20 {
// The object that owns the queried sub-object.
struct Self
{
    unsigned char pad60[0x60];
    float field60;            // 0x60
};

extern "C" bool CombatAnimation_LoadClipData(void* self);
extern "C" float AnimationSystemUtils_GetAnimationEndTime(float* value);

// Returns the sub-object's value when the owner is ready, otherwise zero.
extern "C" float CombatAnimation_GetLength(Self* self)
{
    if (CombatAnimation_LoadClipData(self))
        return AnimationSystemUtils_GetAnimationEndTime(&self->field60);
    return 0.0f;
}
}   // namespace f4m_140ff9f20

// @f4 0x140ffa060
// CombatAnimation::FindAnimation   combatanimation.cpp:355
namespace f4m_140ffa070 {
void CombatAnimation_FindAnimation(__int64, __int64);

void CombatAnimation_FindAnimation_2(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    CombatAnimation_FindAnimation((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_140ffa070

// @f4 0x140ffa070
// CombatAnimation::FindAnimation   combatanimation.cpp:366
namespace f4m_140ffa080 {
struct SearchState;

struct SearchBounds
{
    const float* centerX;
    const float* centerY;
    const float* centerZ;
    const float* radius;
};

bool CombatAnimation_FindAnimation_3(SearchState* search, const SearchBounds& bounds);

bool CombatAnimation_FindAnimation_4(SearchState* search, float centerX, float centerY, float centerZ, float radius)
{
    const SearchBounds bounds = { &centerX, &centerY, &centerZ, &radius };
    return CombatAnimation_FindAnimation_3(search, bounds);
}
}   // namespace f4m_140ffa080

// @f4 0x140ffa0c0
// CombatAnimation::Execute   combatanimation.cpp:403
namespace f4m_140ffa0d0 {
struct String_140ffa0d0 {
    void* data;                          
};

struct ClipData_140ffa0d0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
};

struct ScrapAllocator_140ffa0d0 {
    uint32_t capacity;                   
    uint32_t unk04;                      
    ClipData_140ffa0d0* data;            
    uint32_t unk10;                      
    uint32_t unk14;                      
};

struct Anim_140ffa0d0 {
    void** vtable;                       
    uint64_t unk08;                      
    uint64_t unk10;                      
    void* reference;                     
    uint64_t unk20;                      
    String_140ffa0d0 name1;
    String_140ffa0d0 name2;
    uint32_t flags;                      
    uint32_t unk3c;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint32_t unk50;                      
    uint32_t unk54;                      
    uint32_t unk58;                      
    uint32_t unk5c;                      
    ScrapAllocator_140ffa0d0 allocator;  
    BSTArrayBase arrayBase;
    uint32_t unk7c;
    uint32_t unk80;                      
};

struct Object2_140ffa0d0 {
    uint8_t unk00[0x20];                 
    void* objects[1];                    
};

extern void* DAT_142c4a270[];
extern void* DAT_142c4a2a8[];
extern int32_t pCombatAnimationActionArray[];

void ActionInput_ctor(Anim_140ffa0d0* self, uint32_t priority, void* actor, void* action, void* target, uint32_t data);
void BSFixedString_ctor(String_140ffa0d0* self);
void BSFixedString_dtor(String_140ffa0d0* self);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator_140ffa0d0* self);
void AnimationSystemUtils_UtilsClipData_dtor(ClipData_140ffa0d0* self);
Object2_140ffa0d0* BSTSingletonImplicit_QInstance();
void ActionInput_dtor(Anim_140ffa0d0* self);

typedef bool (*ExecuteFn_140ffa0d0)(Anim_140ffa0d0* self);

// src: PC_PDB_2019 0x140ffa0d0
bool CombatAnimation_Execute_2(void* apActor, int aeAnim, uint32_t aActionData)
{
    Anim_140ffa0d0 anim;
    ActionInput_ctor(&anim, 2, apActor, 0, 0, aActionData);
    BSFixedString_ctor(&anim.name1);
    BSFixedString_ctor(&anim.name2);

    __m128 zeroVector_140ffa0d0 = _mm_setzero_ps();
    anim.flags = 0;
    _mm_store_si128((__m128i*)&anim.unk40, _mm_castps_si128(zeroVector_140ffa0d0));
    _mm_store_si128((__m128i*)&anim.allocator, _mm_castps_si128(zeroVector_140ffa0d0));
    anim.unk50 = 0;
    anim.unk58 = 0;
    anim.allocator.unk10 = 0;
    anim.vtable = DAT_142c4a2a8;
    BSTArrayBase_ctor(&anim.arrayBase);

    int32_t index = pCombatAnimationActionArray[aeAnim];
    anim.unk80 = 0;
    Object2_140ffa0d0* manager = BSTSingletonImplicit_QInstance();
    anim.reference = manager->objects[index];

    bool executed = ((ExecuteFn_140ffa0d0)anim.vtable[5])(&anim);

    ClipData_140ffa0d0* clip = anim.allocator.data;
    if (clip != 0) {
        uint32_t count = anim.arrayBase.size;
        if (count != 0) {
            size_t remaining = count;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(clip);
                ++clip;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(&anim.allocator);
        anim.arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&anim.arrayBase);
    anim.vtable = DAT_142c4a270;
    BSFixedString_dtor(&anim.name2);
    BSFixedString_dtor(&anim.name1);
    ActionInput_dtor(&anim);
    return executed;
}
}   // namespace f4m_140ffa0d0

// @f4 0x140ffa200
// CombatAnimation::Execute   combatanimation.cpp:415
namespace f4m_140ffa210 {
// src: PC_PDB_2019 0x140ffa210
// CombatAnimation::Execute (Game/AI/Combat/CombatAnimation.cpp): builds a combat animation for the actor and runs its
// action once.

class TESObjectREFR;
class Actor;
class BGSAction;
class TESForm;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_TRY_NOW = 2
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable.
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    void* pSequence;                    // 18
    void* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: RTTI (BGSActionData)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        BGSActionData(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BGSDefaultObjectManager, reduced)
class BGSDefaultObjectManager
{
public:
    void* unk00[4];                 // 00
    TESForm* pDefaultObjectA[1];    // 20 (one per default object)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        void* pClip;        // 00
        void* pBinding;     // 08
        void* pAnimation;   // 10
        float fDuration;    // 18
    };
}

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    void* pScrapHeap;           // 00
    void* pBuffer;              // 08
    unsigned int uiBufferSize;  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);   // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);   // BSTArrayBase::~BSTArrayBase

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(pBuffer);
        if (pData)
        {
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i, ++pData)
                pData->~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

extern const int pCombatAnimationActionArray[16];   // default object per CombatAnimation::ANIM

// src: PC_PDB_2019 (CombatAnimation)
class CombatAnimation
{
public:
    enum ANIM
    {
    };

    enum STATE
    {
        STATE_NONE = 0
    };

    __forceinline CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) :
        ActionData(ActionInput::ACTIONPRIORITY_TRY_NOW, (TESObjectREFR*)apActor, 0, apTarget, aActionData),
        eState(STATE_NONE)
    {
        const int iDefaultObject = pCombatAnimationActionArray[aeAnim];
        ActionData.pAction = (BGSAction*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultObjectA[iDefaultObject];
    }

    bool Start() { return ActionData.DoIt(); }

    static bool Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw();

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

bool CombatAnimation::Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw()
{
    CombatAnimation anim(apActor, apTarget, aeAnim, aActionData);
    return anim.Start();
}
}   // namespace f4m_140ffa210

// @f4 0x140ffa930
// CombatMovementAnimation::FindAnimation   combatanimation.cpp:480
namespace f4m_140ffa940 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point)
    {
        vector.m128_f32[0] = point.x;
        vector.m128_f32[1] = point.y;
        vector.m128_f32[2] = point.z;
    }

    NiPoint3 operator+(const NiPoint3& offset) const
    {
        const NiPoint3A delta(offset);
        __m128 sum = _mm_add_ps(vector, delta.vector);
        NiPoint3 point;
        _mm_store_ss(&point.x, sum);
        const __m128 y = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(1, 1, 1, 1));
        _mm_store_ss(&point.y, y);
        sum = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 2, 2, 2));
        _mm_store_ss(&point.z, sum);
        return point;
    }

private:
    __m128 vector;
};

class Actor {
public:
    unsigned char referenceData[0xd0];
    NiPoint3A position;
};

class CombatAnimation;

struct AnimationLimits {
    const float& minDistance;
    const float& maxDistance;
    const float& directionAngle;
    const float& maxAngleDelta;
};

extern "C" bool CombatAnimation_FindAnimation_3(CombatAnimation*, const AnimationLimits&);

class CombatAnimation {
public:
    float GetDistance();

protected:
    bool SelectAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
    {
        const AnimationLimits limits = {minDistance, maxDistance, directionAngle, maxAngleDelta};
        return CombatAnimation_FindAnimation_3(this, limits);
    }

    unsigned char actionData[8];
    Actor* actor;
    unsigned char animationData[0x78];
};

class CombatMovementAnimation : public CombatAnimation {
public:
    bool FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta);

private:
    NiPoint3 direction;
    NiPoint3 destination;
};

extern "C" const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140ffa940
bool CombatMovementAnimation::FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
{
    const bool found = SelectAnimation(minDistance, maxDistance, directionAngle, maxAngleDelta);
    destination = found ? actor->position + direction * GetDistance()
                        : NiPoint3(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    return found;
}
}   // namespace f4m_140ffa940

// @f4 0x140ffaa40
// CombatMovementAnimation::Execute   combatanimation.cpp:489
namespace f4m_140ffaa50 {
struct Object;

struct Object
{
	char pad00[0xa0];
	float fa0;
};

void CombatAnimation_ExecuteTween_2(Object*, float);

void CombatMovementAnimation_Execute(Object* apThis)
{
	CombatAnimation_ExecuteTween_2(apThis, apThis->fa0);
}
}   // namespace f4m_140ffaa50

// @f4 0x140ffaa60
// <lambda_0dd91ace56884174836ae4572f3998c9>::operator()   combatanimation.cpp:356
namespace f4m_140ffaa70 {
extern void CombatAnimation_LoadClipData(void* value);

void lambda_0dd91ace_op_call(void*, void* value)
{
    CombatAnimation_LoadClipData(value);
}
}   // namespace f4m_140ffaa70

// @f4 0x140ffaa70
// <lambda_0dd91ace56884174836ae4572f3998c9>::<helper_func_cdecl>   combatanimation.cpp:356
namespace f4m_140ffaa80 {
void CombatAnimation_LoadClipData();

void lambda_0dd91ace(void)
{
    CombatAnimation_LoadClipData();
    return;
}
}   // namespace f4m_140ffaa80

// @f4 0x140ffaa80
// <lambda_0dd91ace56884174836ae4572f3998c9>::operator bool (__cdecl*)(CombatAnimation &)   combatanimation.cpp:356
namespace f4m_140ffaa90 {
// lambda_0dd91ace_op_convert: returns the address of lambda_0dd91ace.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void lambda_0dd91ace();
void* lambda_0dd91ace_op_convert(void* self) { return (void*)&lambda_0dd91ace; }
}   // namespace f4m_140ffaa90

// @f4 0x140ffaa90
// <lambda_a537aee3b724c4ec2751534dbc196acf>::<lambda_a537aee3b724c4ec2751534dbc196acf>   combatanimation.cpp:367
namespace f4m_140ffaaa0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};



Object* lambda_a537aee3_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace f4m_140ffaaa0

// @f4 0x140ffaab0
// <lambda_a537aee3b724c4ec2751534dbc196acf>::operator()   combatanimation.cpp:367
namespace f4m_140ffaac0 {
extern "C" void CombatAnimation_CheckAnimation(void* self, float a, float b, float c, float d);

extern "C" void lambda_a537aee3_op_call(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float* f0 = *reinterpret_cast<float**>(p + 0x00);
    float* f1 = *reinterpret_cast<float**>(p + 0x08);
    float* f2 = *reinterpret_cast<float**>(p + 0x10);
    float* f3 = *reinterpret_cast<float**>(p + 0x18);
    float v3 = f3[0];
    float v2 = f2[0];
    float v1 = f1[0];
    float v0 = f0[0];
    CombatAnimation_CheckAnimation(out, v0, v1, v2, v3);
}
}   // namespace f4m_140ffaac0

// @f4 0x140ffab00
// <lambda_628fd897b0783a82700d11d39f9ad5d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ffab10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_628fd897_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffab10

// @f4 0x140ffab80
// <lambda_f79616027f3b00041064cfda1514d842>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ffab90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f7961602_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffab90

// @f4 0x140ffac10
// <lambda_57eace999681975adc351a63748a1a3e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ffac20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_57eace99_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ffac20

// @f4 0x140ffac30
// <lambda_57eace999681975adc351a63748a1a3e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ffac40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_57eace99(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ffac40

// @f4 0x140ffac80
// <lambda_316b61638cdefc22edf670ed7dc62f64>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ffac90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ffac90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ffac90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ffac90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140ffac90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_316b6163_op_call(void* context, Entry140ffac90** item)
{
    EntryManager140ffac90* manager = DAT_1438ccfd0;
    Entry140ffac90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ffac90

// @f4 0x140ffacd0
// <lambda_316b61638cdefc22edf670ed7dc62f64>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fface0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_316b6163(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fface0

// @f4 0x140ffad30
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::ConstructItems<AnimationSystemUtils::UtilsClipData const &>   bstarray.inl:1352
namespace f4m_140ffad40 {
void AnimationSystemUtils_UtilsClipData_ctor(void* entry, void* context);

struct Entry
{
    uint8_t unk00[0x20];
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

void BSTArray_ConstructItems(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            AnimationSystemUtils_UtilsClipData_ctor(entry, context);
        ++entry;
    }
}
}   // namespace f4m_140ffad40

// @f4 0x140ffaed0
// CombatAnimation::FindAnimation<<lambda_a537aee3b724c4ec2751534dbc196acf> >   combatanimation.cpp:375
namespace f4m_140ffaee0 {
void BSTArrayBase_ctor(BSTArrayBase* self) throw();
void BSTArrayBase_dtor(BSTArrayBase* self) throw();

namespace BSRandom { unsigned int UnsignedInt(unsigned int auiMax) throw(); }

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther) throw();
    BSStringPool::Entry* pData;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void clear() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            base.size = 0;
        }
    }

    T& operator[](uint32_t i) const { return ((T*)alloc.data)[i]; }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

class TESIdleForm
{
public:
    uint8_t unk00[0x50];
    BSFixedString name;
};

class BGSActionData
{
public:
    uint8_t unk00[0x28];
    BSFixedString idleName;
    uint8_t unk30[0x60 - 0x30];
};

class TESIdleManager
{
public:
    bool CollectIdles(BGSActionData& arActionData, BSScrapArray<const TESIdleForm*>& arIdles) throw();
};

extern TESIdleManager* DAT_1458d0aa0;

class CombatAnimation
{
public:
    struct Finder
    {
        float* a;
        float* b;
        float* c;
        float* d;
    };

    bool CombatAnimation_FindAnimation_3(const Finder& arFunctor) throw();

protected:
    bool CheckAnimation(float a, float b, float c, float d) throw();

    BGSActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    uint32_t eState;
};

// CombatAnimation_FindAnimation_3 is CombatAnimation::FindAnimation over a lambda type, whose name cannot be spelled.
bool CombatAnimation::CombatAnimation_FindAnimation_3(const Finder& arFunctor) throw()
{
    bool bFound = false;
    BSScrapArray<const TESIdleForm*> idleArray;
    if (DAT_1458d0aa0->CollectIdles(ActionData, idleArray))
    {
        if (idleArray.base.size > 1)
        {
            for (uint32_t i = idleArray.base.size - 1; i > 0; --i)
            {
                uint32_t j = BSRandom::UnsignedInt(i + 1);
                const TESIdleForm*& rA = idleArray[i];
                const TESIdleForm*& rB = idleArray[j];
                const TESIdleForm* tmp = rA;
                rA = rB;
                rB = tmp;
            }
        }
        for (uint32_t i = 0; i < idleArray.base.size && !bFound; i++)
        {
            ActionData.idleName = idleArray[i]->name;
            ClipData.clear();
            eState = 0;
            bFound = CheckAnimation(*arFunctor.a, *arFunctor.b, *arFunctor.c, *arFunctor.d);
        }
    }
    return bFound;
}
}   // namespace f4m_140ffaee0

// @f4 0x140ffb060
// Shuffle<TESIdleForm const *,BSScrapArrayAllocator>   bstarrayalg.inl:471
namespace f4m_140ffb070 {
class TESIdleForm;
class ScrapHeap;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x140ffb070
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace f4m_140ffb070

// @f4 0x140ffb0c0
// BSScrapArray<TESIdleForm const *>::BSScrapArray<TESIdleForm const *>   bsscraparray.inl:23
namespace f4m_140ffb0d0 {
struct InitializedOwner140ffb0d0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140ffb0d0* BSScrapArray_ctor(InitializedOwner140ffb0d0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140ffb0d0

// @f4 0x140ffb0f0
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::BSTArray<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140ffb100 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ffb100

// @f4 0x140ffb120
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140ffb130 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void AnimationSystemUtils_UtilsClipData_ctor(void* a_elem, const void* a_src);

struct Functor_140ffb130 {
    void* vftable;
    void* m_allocator;
};

struct Array_140ffb130 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add(Array_140ffb130* a_this, const void* a_src) {
    Functor_140ffb130 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x20);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 5);
        if (elem) {
            AnimationSystemUtils_UtilsClipData_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140ffb130

// @f4 0x140ffb1b0
// CombatAnimation::SetEvent   combatanimation.h:103
namespace f4m_140ffb1c0 {
void BSFixedString_op_assign(BSSpinLock* lock);
void AnimationSystemUtils_UtilsClipData_dtor(void* element);

struct FUN_140ffb1c0_Object {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	BSSpinLock lock;	// 0x28
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint8_t* data;		// 0x68
	uint64_t unk70;
	uint32_t count;		// 0x78
	uint32_t unk7C;
	uint32_t capacity;	// 0x80
};

void CombatAnimation_SetEvent(FUN_140ffb1c0_Object* self)
{
	BSFixedString_op_assign(&self->lock);

	uint8_t* element = self->data;
	if (element != NULL) {
		uint32_t count = self->count;
		if (count != 0) {
			uintptr_t remaining = count;
			do {
				AnimationSystemUtils_UtilsClipData_dtor(element);
				element += 0x20;
				--remaining;
			} while (remaining != 0);
		}
		self->count = 0;
		self->capacity = 0;
	} else {
		self->capacity = 0;
	}
}
}   // namespace f4m_140ffb1c0

// @f4 0x142ab7640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab7650 {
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
}   // namespace f4m_142ab7650

// @f4 0x142ab7670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab7680 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab7680

// @f4 0x142ab7680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab7690 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab7690

// @f4 0x142ab7690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab76a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab76a0

// @f4 0x142ab76a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab76b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab76b0

// @f4 0x142ab76b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab76c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab76c0

// @f4 0x142ab76d0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142ab76e0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142ab76e0

// @f4 0x142ab76f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab7700 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab7700

// @f4 0x142ab7710
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ab7720 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142ab7720

// @f4 0x142ab7730
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab7740 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab7740

// @f4 0x142ab7740
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab7750 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab7750

// @f4 0x142ab7760
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab7770 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab7770

// @f4 0x142ab7780
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab7790 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab7790

// @f4 0x142ab77a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab77b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab77b0

// @f4 0x142ab77c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab77d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad72f4;
extern float DAT_145ad72f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad72f4 = fBS2HkScaleSC_f;
	DAT_145ad72f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab77d0

// @f4 0x142ab77f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab7800 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad72e4;
extern float DAT_145ad72e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad72e4 = fHk2BSScaleSC;
	DAT_145ad72e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab7800

// @f4 0x142be9de0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be9df0 {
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
void DestroyNiPtrArray_142be9df0() {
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
}   // namespace f4m_142be9df0

// @f4 0x142be9e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be9e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be9e50

// @f4 0x142be9e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be9e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be9e60

// @f4 0x142be9e60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be9e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be9e70
