#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141164940
// CombatBehaviorContextMelee::CombatBehaviorContextMelee   combatbehaviormelee.cpp:169
namespace f4m_141164950 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
struct SubgraphIdentifier;
extern "C" void SubgraphIdentifier_ctor(SubgraphIdentifier*);
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    SubgraphIdentifier(){SubgraphIdentifier_ctor(this);}
};
class TESForm;
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer {T* ptr;};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> spInstanceData;
    BGSObjectInstance(TESForm* object=0,TBO_InstanceData* data=0);
};
class BGSEquipIndex {public:unsigned int uiIndex;BGSEquipIndex():uiIndex(~0u) {}};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class CombatAttackData;
class CombatMeleeAimController;
class CombatBehaviorContextMelee:public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    enum ATTACK_TYPE {DEFAULT_ATTACK=0};
    ATTACK_TYPE eType;
    float fReach,fMinAttackDistance,fMaxAttackDistance,fSpeedMult;
    SubgraphIdentifier CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
    CombatBehaviorContextMelee();
};
// src: PC_PDB_2019 0x141164950
CombatBehaviorContextMelee::CombatBehaviorContextMelee()
    :eType(DEFAULT_ATTACK),fReach(-1.0f),fMinAttackDistance(-FLT_MAX),fMaxAttackDistance(-FLT_MAX),fSpeedMult(1.0f) {}
}   // namespace f4m_141164950

// @f4 0x141166140
// CombatBehaviorContextMelee::GetAttackData   combatbehaviormelee.cpp:680
namespace f4m_141166150 {
class BSFixedString
{
public:
    const void* pData;
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
};

class BGSAttackData
{
public:
    char pad00[0x10];
    BSFixedString event;            // 0x10
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;     // 0x00
    char data[0x28];
};

template <class T>
struct SimpleArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class CombatBehaviorContextMelee
{
public:
    const CombatAttackData* GetAttackData(const BSFixedString& arEvent) const;

    SimpleArray<CombatAttackData> AttackDataArray;      // 0x00
};

// src: PC_PDB_2019 0x141166150
const CombatAttackData* CombatBehaviorContextMelee::GetAttackData(const BSFixedString& arEvent) const
{
    unsigned int found = 0xffffffff;
    for (unsigned int i = 0; i < AttackDataArray.size && found == 0xffffffff; ++i)
    {
        if (AttackDataArray.data[i].pAttackData->event == arEvent)
            found = i;
    }
    return found < 0xffffffff ? &AttackDataArray.data[found] : 0;
}
}   // namespace f4m_141166150

// @f4 0x1411661b0
// CombatBehaviorContextMelee::SaveGame   combatbehaviormelee.cpp:688
namespace f4m_1411661c0 {
class BGSSaveGameBuffer;
class BGSSaveFormBuffer;
class BGSLoadGameBuffer;

class BGSSaveGameBuffer {
public:
    void* unk00;
    uint8_t* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiUnknown);

    template <class T>
    void SaveData(T aData) {
        uint32_t uiNewPos = uiPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > uiSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aData;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize) {
        if (auiSize == 4) {
            SaveData(*reinterpret_cast<const uint32_t*>(apData));
        } else {
            SaveDataEndian(apData, auiSize, auiSize, 0);
        }
    }

protected:
    void ExpandBuffer(uint32_t auiNewSize);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint64_t Header0;
    uint64_t Header1;
    void* pForm;
};

class AITimer {
public:
    float fStartTime;
    float fLength;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

struct CombatAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    AITimer CooldownTimer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const {
        return size;
    }

    const T& operator[](uint32_t i) const {
        return static_cast<const T*>(data)[i];
    }
};

class BGSObjectInstance {
public:
    void* pObject;
    void* pInstanceData;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
    uint32_t unk04;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatObject {
public:
    void* vftable;
};

class CombatMeleeAimController : public CombatObject {
public:
    uint64_t unk08;
};

class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuf, class LoadBuf>
class CombatObjectT {
public:
    static void Save(SaveBuf* apSaveGameBuffer, T* apObject);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class CombatBehaviorContextBase {};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboard {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > {};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    enum ATTACK_TYPE {
        ATTACK_TYPE_NONE = 0
    };

    BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
    BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411661c0
void CombatBehaviorContextMelee::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(fReach);
    apSaveGameBuffer->SaveData(fSpeedMult);
    apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
    Item.SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer,
        spAimController.m_pObject);

    uint32_t uiattackDataCount = AttackDataArray.GetSize();
    apSaveGameBuffer->SaveData(&uiattackDataCount, sizeof(uiattackDataCount));

    for (uint32_t i = 0; i < AttackDataArray.GetSize(); ++i) {
        AttackDataArray[i].CooldownTimer.SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1411661c0

// @f4 0x1411662d0
// CombatBehaviorContextMelee::LoadGame   combatbehaviormelee.cpp:708
namespace f4m_1411662e0 {
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

void LoadFourByteField(unsigned int& arField, BGSLoadGameBuffer* apBuffer);

class CombatObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
    }
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static T* Load(LoadBuffer* apBuffer);
};

class CombatMeleeAimController : public CombatObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) {}
    void LoadGame(BGSLoadGameBuffer* apBuffer);

    float fStart;
    float fEnd;
};

class BGSAttackData;

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

template <class T>
class BSTArray
{
public:
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }
    unsigned int GetSize() const { return uiSize; }

    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
};

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    enum ATTACK_TYPE
    {
    };

    void LoadGame(BGSLoadFormBuffer* apBuffer);

protected:
    void GatherAttackData();

public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
};

// src: PC_PDB_2019 0x1411662e0
void CombatBehaviorContextMelee::LoadGame(BGSLoadFormBuffer* apBuffer)
{
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase> >::LoadGame(apBuffer);
    apBuffer->LoadDataEndian(&fReach, 4, 4);
    apBuffer->LoadDataEndian(&fSpeedMult, 4, 4);
    apBuffer->LoadDataEndian(&eType, 4, 4);
    Item.LoadGame(apBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apBuffer);
    spAimController = static_cast<CombatMeleeAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    GatherAttackData();
    unsigned int uiattackDataCount = 0;
    apBuffer->LoadDataEndian(&uiattackDataCount, 4, 4);
    for (unsigned int i = 0; i < uiattackDataCount; ++i)
    {
        if (AttackDataArray.GetSize() > i)
            AttackDataArray[i].RecoveryTimer.LoadGame(apBuffer);
        else
        {
            CombatAttackData temp;
            temp.RecoveryTimer.LoadGame(apBuffer);
        }
    }
}
}   // namespace f4m_1411662e0

// @f4 0x1411675b0
// CombatBehaviorAttack::SaveGame   combatbehaviormelee.cpp:837
namespace f4m_1411675c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BGSSaveGameBuffer_SaveString(void*, void*, int);
void AITimer_SaveGame(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_QString(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void CombatBehaviorAttack_SaveGame(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg1->m8 != 0)
    {
        value3 = &apArg1->m8->m0->m10;
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        value3 = DAT_1458d4170;
    }
    void* result3 = BSFixedString_QString(value3);
    BGSSaveGameBuffer_SaveString(apArg2, result3, 0);
    AITimer_SaveGame(&apArg1->m10, apArg2);
}
}   // namespace f4m_1411675c0

// @f4 0x141167ca0
// CombatMeleeDebugData::SaveGame   combatbehaviormelee.cpp:986
namespace f4m_141167cb0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::QString)
    const char* BSFixedString_QString() const;

    const char* m_data;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatMeleeDebugData)
class CombatMeleeDebugData : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 (CombatMeleeDebugData::AttackData)
    struct AttackData
    {
        // src: reasoned name (the attack's angle and distance limits, saved as one block of floats)
        struct AttackLimits
        {
            float values[6];
        };

        enum RESULT
        {
        };

        BSFixedString sAttack;      // 00 src: reasoned name
        AttackLimits Limits;        // 08 src: reasoned name
        NiPoint3 Location;          // 20 src: reasoned name
        float fScore;               // 2c src: reasoned name
        RESULT eResult;             // 30 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    NiPoint3 AttackerLocation;          // 10
    NiPoint3 AttackerRotation;          // 1c
    NiPoint3 TargetLocation;            // 28
    ActorHandle hTarget;                // 34
    BSTArray<AttackData> ResultArray;   // 38
};

// src: PC_PDB_2019 0x141167cb0
void CombatMeleeDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(AttackerRotation);
    apSaveGameBuffer->Write(TargetLocation);
    SaveActor(apSaveGameBuffer, hTarget);
    const BSTArray<AttackData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const AttackData& data = (*results)[i];
        apSaveGameBuffer->SaveString(data.sAttack.BSFixedString_QString(), 0);
        apSaveGameBuffer->SaveDataEndian(&data.Limits, sizeof(data.Limits), sizeof(float), 0);
        apSaveGameBuffer->Write(data.Location);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
}
}   // namespace f4m_141167cb0

// @f4 0x141167f50
// CombatMeleeDebugData::LoadGame   combatbehaviormelee.cpp:1006
namespace f4m_141167f60 {
// src: checked FO4 Buffer serialization reference; nested 56-byte record stride and all read widths independently reconstructed.
struct Point{float x,y,z;};struct Bounds{Point minimum,maximum;};struct String{const char* value;};struct Handle{unsigned value;};struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(Handle*);unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadStringA(String*);};struct Record{String name;Bounds bounds;Point field20;unsigned field2c,field30,field34;};struct Array{Record* data;unsigned count,capacity;void BSTArray_SetSize(unsigned);};
struct Object{void* unk0;void* unk8;Point field10,field1c,field28;Handle field34;Array records;void CombatObjectT_LoadGame(Buffer*);void CombatMeleeDebugData_LoadGame(Buffer*);};
void Object::CombatMeleeDebugData_LoadGame(Buffer* b){CombatObjectT_LoadGame(b);b->BGSLoadGameBuffer_LoadDataEndian(&field10,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field1c,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field28,12,4);b->BGSLoadGameBuffer_LoadFormID(&field34);unsigned count=b->BGSLoadGameBuffer_LoadVariableSizedValue();records.BSTArray_SetSize(count);for(unsigned i=0;i<count;++i){Record& r=records.data[i];b->BGSLoadGameBuffer_LoadStringA(&r.name);b->BGSLoadGameBuffer_LoadDataEndian(&r.bounds,24,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field20,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field2c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&r.field30,4,4);}}
}   // namespace f4m_141167f60

// @f4 0x141168990
// `anonymous namespace'::CheckEquipSlotCrippled   combatbehaviormelee.cpp:513
namespace f4m_1411689a0 {
struct Node_1411689a0
{
    char pad00[0x20];
    Node_1411689a0** children;        // 0x20
    char pad28[8];
    uint32_t count;                   // 0x30
    char pad34[4];
    uint8_t flags;                    // 0x38
    char pad39[7];
    void* leaf;                       // 0x40

    Node_1411689a0* const* Items() const { return children; }
    Node_1411689a0* At(uint32_t i) const { Node_1411689a0** d = children; return d[i]; }
};

struct Evaluator_1411689a0
{
    bool CheckEquipSlotCrippled_f(Node_1411689a0* node);
};

bool Actor_IsCrippled(Evaluator_1411689a0* self, void* leaf);

bool Evaluator_1411689a0::CheckEquipSlotCrippled_f(Node_1411689a0* node)
{
    bool result = false;
    if (node->count != 0)
    {
        if (node->flags & 1)
        {
            for (uint32_t i = 0; i < node->count && !result; ++i)
                result = CheckEquipSlotCrippled_f(node->At(i));
        }
        else
        {
            result = true;
            for (uint32_t i = 0; i < node->count && result; ++i)
                result = CheckEquipSlotCrippled_f(node->At(i));
        }
    }
    else if (node->leaf)
    {
        return Actor_IsCrippled(this, node->leaf);
    }
    return result;
}
}   // namespace f4m_1411689a0

// @f4 0x141168a60
// <lambda_c9021b2b18ca72d6367aa2177653fca5>::operator()   combatbehaviormelee.cpp:583
namespace f4m_141168a70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    unsigned int m28; // +0x28
    int8_t pad2c[0x24];
    void* m50; // +0x50
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    uint32_t m30; // +0x30
    uint8_t pad34[0x2c];
    int m60; // +0x60
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};


Object6* TESObjectREFR_GetEquipIndex(void*, void*, void*);
void BSTArray_Add(void*, void*);

int lambda_c9021b2b_op_call(Object3* apArg1, void* apArg2, Object* apArg3)
{
    int8_t tmp;
    void* tmp2;
    void* tmp3;
    if ((((unsigned int)apArg3->m0->m28 >> 1) & 1) == (apArg1->m0->m30 == 1))
    {
        if (apArg3->m0->m50)
        {
            int value = apArg1->m0->m60;
            auto t1 = apArg3->m0->m50;
            auto t2 = apArg1->m8->m8;
            Object6* result = (Object6*)(TESObjectREFR_GetEquipIndex(t2, &tmp, t1));
            if (result->m0 != value)
            {
                return 1;
            }
        }
        void* value4;
        value4 = apArg3->m0;
        if (apArg3->m0 != 0)
        {
            void* __restrict value3 = apArg3->m0;
            _InterlockedIncrement((long*)&apArg3->m0->m8);
            value4 = value3;
        }
        void* value5 = apArg1->m0;
        tmp2 = value4;
        BSTArray_Add(value5, &tmp2);
        if (((1 & (uint8_t)(apArg3->m0->m28 >> 3))) != 0)
        {
            void* value9 = apArg3->m0;
            if (apArg3->m0 != 0)
            {
                void* value8 = apArg3->m0;
                _InterlockedIncrement((long*)&apArg3->m0->m8);
                value9 = value8;
            }
            tmp3 = value9;
            BSTArray_Add(&apArg1->m0->m18, &tmp3);
        }
    }
    return 1;
}
}   // namespace f4m_141168a70

// @f4 0x141168b20
// FindAttackAnimation   combatbehaviormelee.cpp:605
namespace f4m_141168b30 {
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner_141168b30
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool FindAttackAnimation_f(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner_141168b30::FindAttackAnimation_f(void* const& a_handle) const
{
	return m_handle == a_handle;
}
}   // namespace f4m_141168b30

// @f4 0x141168b40
// <lambda_5835962dd391fd592195ec315ed22ddc>::operator()   combatbehaviormelee.cpp:647
namespace f4m_141168b50 {
// Compares the 64-bit value at the given address with a candidate value.
bool lambda_5835962d_op_call(const void* unused, const uint64_t* value, uint64_t candidate)
{
    return *value == candidate;
}
}   // namespace f4m_141168b50

// @f4 0x141168b50
// <lambda_5835962dd391fd592195ec315ed22ddc>::<helper_func_cdecl>   combatbehaviormelee.cpp:647
namespace f4m_141168b60 {
struct UnkObject_141168b60 {
    uint64_t unk00;
};

// Compares the object's 64-bit value with a candidate.
bool lambda_5835962d(UnkObject_141168b60* obj, uint64_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_141168b60

// @f4 0x141168b70
// <lambda_5f3b6869354e6560c89362869b3137c2>::operator()   combatbehaviormelee.cpp:681
namespace f4m_141168b80 {
struct FUN_141168b80_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: a predicate: whether the node has the key (the predicate object is not used).
struct FUN_141168b80_Match
{
    bool lambda_5f3b6869_op_call(FUN_141168b80_Node* const* node, void* const* key) const;
};

bool FUN_141168b80_Match::lambda_5f3b6869_op_call(FUN_141168b80_Node* const* node, void* const* key) const
{
    return (*node)->key == *key;
}
}   // namespace f4m_141168b80

// @f4 0x141168b90
// <lambda_5f3b6869354e6560c89362869b3137c2>::<helper_func_cdecl>   combatbehaviormelee.cpp:681
namespace f4m_141168ba0 {
struct FUN_141168ba0_Node
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// Reasoned: whether the node held here has the key.
struct FUN_141168ba0_Ref
{
    FUN_141168ba0_Node* node;
    bool lambda_5f3b6869(void* const* key) const;
};

bool FUN_141168ba0_Ref::lambda_5f3b6869(void* const* key) const
{
    return node->key == *key;
}
}   // namespace f4m_141168ba0

// @f4 0x141168bc0
// <lambda_6c9e92a3ac8059111caa1eac5ddce15f>::<lambda_6c9e92a3ac8059111caa1eac5ddce15f>   combatbehaviormelee.cpp:885
namespace f4m_141168bd0 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_6c9e92a3_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_141168bd0

// @f4 0x141168be0
// <lambda_6c9e92a3ac8059111caa1eac5ddce15f>::operator()   combatbehaviormelee.cpp:870
namespace f4m_141168bf0 {
// src: PC_PDB_2019 0x141168bf0

class Actor {
public:
    bool CanMeleeAttack() const;
};
class CombatGroup {
public:
    bool GetTargetKnown(Actor* apTarget) const;
};
class CombatController {
public:
    void SetTarget(Actor* apTarget);
};
class CombatDialogueManager {
public:
    bool StartDialogue(CombatController* controller, int a3, int a4, bool a5, float a6) const;
};
class AttackFlags {
public:
    uint8_t pad28[0x28];
    uint32_t uiFlags;
    bool QB2() const { return (uiFlags >> 2) & 1; }
    bool QB3() const { return (uiFlags >> 3) & 1; }
};
class CombatAttackData {
public:
    AttackFlags* pData;
};
class CombatBehaviorContextMelee {
public:
    const CombatAttackData* StartAttack(Actor& a, Actor& b);
};

extern CombatDialogueManager* DAT_145a5c978;
extern float DAT_142c4b1f0;
extern float DAT_142c4b1f4;
extern float DAT_14371d528;
extern float AITimer_fTimer;

struct AttackerHolder {
    uint8_t pad8[8];
    Actor* attacker;
};
struct AttackHolder {
    uint8_t pad8[8];
    const CombatAttackData* attackData;
    float field10;
    float field14;
};
struct ControllerHolder {
    uint8_t pad68[0x68];
    CombatController* controller;
};
struct PoolEntry {
    uint64_t pad0;
    uint32_t id;
    uint32_t pad12;
};
struct Pool {
    uint64_t base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    union {
        PoolEntry* ptr;
        PoolEntry inlineBuf[1];
    };
};
struct BigObject {
    uint8_t pad128[0x128];
    Pool* pool;
    uint32_t index130;
    uint32_t pad134;
    uint8_t pad138[0x20];
    ControllerHolder* holder158;
};


extern __declspec(thread) BigObject* CombatBehaviorController_pCurrentThread;

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_6c9e92a3ac8059111caa1eac5ddce15f {
    BSContainer::ForEachResult operator()(Actor* apTarget) const;
    AttackerHolder* field0;
    CombatGroup** field8;
    AttackHolder* field10;
};

BSContainer::ForEachResult Lambda_6c9e92a3ac8059111caa1eac5ddce15f::operator()(Actor* apTarget) const {
    bool result = false;
    Actor* pactor = field0->attacker;
    if (pactor->CanMeleeAttack()) {
        if ((*field8)->GetTargetKnown(apTarget)) {
            Actor* attacker = field0->attacker;
            Pool* pool = CombatBehaviorController_pCurrentThread->pool;
            PoolEntry* data = (pool->flags & 0x80000000) ? pool->inlineBuf : pool->ptr;
            uint32_t id = data[CombatBehaviorController_pCurrentThread->index130].id;
            CombatBehaviorContextMelee* ctx = reinterpret_cast<CombatBehaviorContextMelee*>(pool->base + id);
            field10->attackData = ctx->StartAttack(*attacker, *apTarget);
            if (field10->attackData != nullptr) {
                CombatBehaviorController_pCurrentThread->holder158->controller->SetTarget(apTarget);
                DAT_145a5c978->StartDialogue(
                    CombatBehaviorController_pCurrentThread->holder158->controller,
                    3,
                    field10->attackData->pData->QB2() ? 26 : 25,
                    result,
                    DAT_142c4b1f0);
                AttackHolder* pholder = field10;
                const float fdelay = pholder->attackData->pData->QB3() ? DAT_14371d528 : DAT_142c4b1f4;
                const float fvalue = AITimer_fTimer;
                pholder->field14 = fdelay;
                pholder->field10 = fvalue;
            }
        }
    }
    return field10->attackData == nullptr ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141168bf0

// @f4 0x1411691c0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>::AddMember<AITimer>   combatblackboard.inl:725
namespace f4m_1411691d0 {
void* BSTSingletonImplicit_QInstance(void*);
void CombatStaticBlackboardMemberArray_AddMember(void*, void*, uint32_t);

void CombatBehaviorStaticBlackboardBase_AddMember(void* object)
{
    CombatStaticBlackboardMemberArray_AddMember(BSTSingletonImplicit_QInstance(object), object, 112);
}
}   // namespace f4m_1411691d0

// @f4 0x141169550
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::ConstructItems<NiPointer<BGSAttackData> >   bstarray.inl:1352
namespace f4m_141169560 {
struct ReferencedObject {
    virtual ~ReferencedObject();
    virtual void deleteThis();
    long references;

    void release() {
        if (_InterlockedDecrement(&references) == 0)
            deleteThis();
    }
};

struct ObjectRef {
    ReferencedObject* object;
    ObjectRef(const ObjectRef& other);
    ~ObjectRef() {
        if (object)
            object->release();
    }
};

struct Point3 {
    float x, y, z;
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern Point3 NiPoint3_ZERO;

struct SampleRecord {
    ReferencedObject* object;
    Point3 start, end;
    void* context;
    float startTime, endTime;
    SampleRecord(ReferencedObject* source)
        : object(source), start(NiPoint3_ZERO), end(NiPoint3_ZERO), context(0),
          startTime(-FLT_MAX), endTime(-FLT_MAX) {}
};

struct SampleArray {
    SampleRecord* records;
};

void BSTArray_ConstructItems(SampleArray* array, unsigned first, unsigned count, ObjectRef source) {
    SampleRecord* record = array->records + first;
    for (unsigned i = 0; i < count; ++i, ++record)
        new (record) SampleRecord(source.object);
}
}   // namespace f4m_141169560

// @f4 0x141169b10
// Find<CombatAttackData,<lambda_5835962dd391fd592195ec315ed22ddc>,BSTArrayHeapAllocator,BGSAttackData *>   bstarrayalg.h:197
namespace f4m_141169b20 {
struct Item
{
    uint64_t value;
    uint8_t unknown008[0x28];
};

struct Object
{
    Item* items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_2(Object* object, uint64_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->items[startIndex].value == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141169b20

// @f4 0x141169b60
// Find<CombatAttackData,<lambda_5f3b6869354e6560c89362869b3137c2>,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_141169b70 {
// src: PDB 1.10.155 (NiRefObject base: vtable pointer, refcount; Event at 0x10)
struct BGSAttackData {
    void* __vftable;
    uint32_t m_uiRefCount;
    BSFixedString Event;
};

// src: PDB 1.10.155
struct AITimer {
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatAttackData {
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

// src: PDB 1.10.155
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<CombatAttackData, lambda, BSTArrayHeapAllocator, BSFixedString>: returns the index of
// the first attack whose event name matches the given string, starting at aiStartIndex.
// src: PDB 1.10.155
uint32_t Find_3(const CombatAttackDataArray* arArray, const BSFixedString* arValue,
                       uint32_t aiStartIndex, const void*)
{
    uint32_t iSize = arArray->size;
    uint32_t result = -1;
    unsigned int i = aiStartIndex;

    while (i < iSize) {
        if (result != -1)
            break;

        const CombatAttackData* pItem =
            (const CombatAttackData*)((const char*)arArray->data + sizeof(CombatAttackData) * i);
        if (pItem->pAttackData->Event.pData == arValue->pData)
            result = i;

        ++i;
    }
    return result;
}
}   // namespace f4m_141169b70

// @f4 0x141169bb0
// Find<CombatAttackData,<lambda_81da6fc1eb408312a850e4df1d7cf7f9>,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_141169bc0 {
struct BSStringPoolEntry_141169bc0;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPoolEntry_141169bc0* pData;
};

class BGSAttackData
{
public:
    char pad00[0x10];
    BSFixedString strEventName;     // 0x10
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;     // 0x00
    char pad08[0x28];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }
};

// The lambda passed in by CombatBehaviorMelee: matches an attack by its event name.
struct AttackEventMatch_141169bc0
{
    bool operator()(const CombatAttackData& arData, const BSFixedString& arValue) const
    {
        return arData.pAttackData->strEventName == arValue;
    }
};

// src: PC_PDB_2019 0x141169bc0 (Find<CombatAttackData,<lambda>,BSTArrayHeapAllocator,BSFixedString>)
uint32_t Find_4(const BSTArray<CombatAttackData, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    uint32_t aiStartIndex, const AttackEventMatch_141169bc0& arFunctor)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_141169bc0

// @f4 0x141169ca0
// BGSEquipSlot::ForEachBaseSlot<<lambda_82cba00aff8bdf5128d95207c5bdf7ec>,<lambda_e3f12d5f4680b1f8e58861c5243e54dd> >   bgsequipslot.h:126
namespace f4m_141169cb0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141169cb0

// @f4 0x141169d70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1505
namespace f4m_141169d80 {
int lambda_c9021b2b_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_c9021b2b_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141169d80

// @f4 0x141169e20
// CombatGroup::ForEachTargetT<<lambda_6c9e92a3ac8059111caa1eac5ddce15f> const >   combatgroup.h:632
namespace f4m_141169e30 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct CountedLock {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long count;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CountedLock lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

struct OwnerArray {
    void* unk00;                // +0
    Record* data;               // +8
    uint32_t unk10;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t size;              // +0x18
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* key, void** out);
extern "C" uint32_t lambda_6c9e92a3_op_call(void* context, FoundObject* found);

uint32_t CombatGroup_ForEachTargetT(OwnerArray* owner, void* context, void* skip)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < owner->size; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = owner->data[i].key;
        LookupResult r;
        r.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&key, &r.ptr);
        FoundObject* found = (FoundObject*)r.ptr;
        r.found = found;
        if (found)
        {
            if ((void*)found != skip)
                result = lambda_6c9e92a3_op_call(context, found);

            CountedLock* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->count) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace f4m_141169e30

// @f4 0x14116a650
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,   combatblackboard.inl:580
namespace f4m_14116a660 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x70 is described by a layout.
struct LayoutData40 {
    char unk00[0x70];
    char block[1];  // 70
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14116a660

// @f4 0x14116a6d0
// CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>,AITimer>::CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBe   combatblackboard.inl:526
namespace f4m_14116a6e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* DAT_142d71788[];
void CombatBlackboardMemberBase_ctor();
unsigned __int64 BSTSingletonImplicit_QInstance();
void CombatStaticBlackboardMemberArray_AddMember(unsigned __int64, Object*, unsigned int);

Object* CombatStaticBlackboardMember_ctor(Object* apThis)
{
	CombatBlackboardMemberBase_ctor();
	apThis->pVtable = DAT_142d71788;
	apThis->u10 = 0;
	unsigned __int64 r1 = BSTSingletonImplicit_QInstance();
	CombatStaticBlackboardMemberArray_AddMember(r1, apThis, 0x70);
	return apThis;
}
}   // namespace f4m_14116a6e0

// @f4 0x14116a850
// BSScrapArray<BSTTuple<CombatAttackData *,float> >::~BSScrapArray<BSTTuple<CombatAttackData *,float> >
namespace f4m_14116a860 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14116a860

// @f4 0x14116a920
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::~BSTArray<CombatAttackData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14116a930 {
struct CombatAttackData;  // CombatAttackData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatAttackDataArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14116a930

// @f4 0x14116b320
// CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>,AITimer>::`scalar deleting destructor'
namespace f4m_14116b330 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimer;

class CombatBehaviorContextBase;

class CombatBehaviorContextMelee;

template <class T0, class T1> class CombatBehaviorStaticBlackboardBase;

template <class T0, class T1> class CombatStaticBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object);  // CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s vtable, .?AV?$CombatStaticBlackboardMember@V?$CombatBehaviorStaticBlackboardBase@VCombatBehaviorContextMelee@@VCombatBehaviorContextBase@@@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b330

// @f4 0x14116b3e0
// CombatAttackData::`scalar deleting destructor'
namespace f4m_14116b3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatAttackData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14116b3f0

// @f4 0x14116b910
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14116b920 {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatAttackDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14116b920

// @f4 0x14116c660
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_14116c670 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_14116c670

// @f4 0x142abe5e0
// `dynamic initializer for 'SpecialAttackRestrictionTimer''   combatbehaviormelee.cpp:894
namespace f4m_142abe5f0 {
extern void* SpecialAttackRestrictionTimer_f;
extern uint32_t DAT_145ad9a38;
extern unsigned char DAT_142d71788[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void destroy_SpecialAttackRestrictionTimer();
void atexit_f(void (*destroy)());

struct MeleeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

MeleeBlackboardMembers* BSTSingletonImplicit_QInstance();

static inline void RegisterBlackboardMember(MeleeBlackboardMembers* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 0x70;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abe5f0
void InitSpecialAttackRestrictionTimer()
{
    void** timer = &SpecialAttackRestrictionTimer_f;
    CombatBlackboardMemberBase_ctor(timer, "SpecialAttackRestrictionTimer");
    DAT_145ad9a38 = 0;
    SpecialAttackRestrictionTimer_f = DAT_142d71788;

    RegisterBlackboardMember(BSTSingletonImplicit_QInstance(), timer, DAT_145ad9a38);
    atexit_f(destroy_SpecialAttackRestrictionTimer);
}
}   // namespace f4m_142abe5f0

// @f4 0x142becb10
// `dynamic atexit destructor for 'SpecialAttackRestrictionTimer''
namespace f4m_142becb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpecialAttackRestrictionTimer_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_SpecialAttackRestrictionTimer() { CombatBlackboardMemberBase_dtor(&SpecialAttackRestrictionTimer_f); }
}   // namespace f4m_142becb20
