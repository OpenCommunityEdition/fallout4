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

// @f4 0x1411646c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1411646d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411646d0

// @f4 0x1411646e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1411646f0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1411646f0

// @f4 0x141164720
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141164730 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141164730

// @f4 0x141164730
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141164740 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141164740

// @f4 0x141164780
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141164790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141164790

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

// @f4 0x141166d50
// CombatBehaviorAttack::CombatBehaviorAttack   combatbehaviormelee.cpp:738
namespace f4m_141166d60 {
// src: reasoned layout from this function: the initialized object (a part at +1, a pointer at +8, two floats)
struct LowestFloatsObject {
    uint8_t unk00;
    uint8_t part[7];   // 01
    void* unk08;       // 08
    float first;       // 10
    float second;      // 14
};

void CombatBehaviorEventSink_ctor(void* part);   // initializes the +1 part

// src: the function's name is not known. Initializes the object: the +1 part, a null pointer and two floats at
// -FLT_MAX. Returns it.
LowestFloatsObject* CombatBehaviorAttack_ctor(LowestFloatsObject* object)
{
    CombatBehaviorEventSink_ctor(object->part);
    object->unk08 = 0;
    object->first = -3.402823466e+38f;
    object->second = -3.402823466e+38f;
    return object;
}
}   // namespace f4m_141166d60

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

// @f4 0x1411680e0
// CombatBehaviorTreeMelee::Initialize   combatbehaviormelee.cpp:148
namespace f4m_1411680f0 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}



struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState { bool Actor_CanMeleeAttack() const; };
struct ActorCondition { bool (Actor::*test)() const; };
struct IdleNode : TreeNode { float duration; };
struct ConditionalNode : TreeNode { ActorCondition condition; bool enabled; };
struct Attacker {};
struct Target {};
struct ActorChance { float (*evaluate)(Actor*); Attacker attacker; };
struct PairChance { float (*evaluate)(Actor*,Actor*); Attacker attacker; Target target; };
template <class Chance> struct RandomExpression { bool (*test)(float); Chance chance; };
template <class Chance> struct RandomNode : TreeNode { RandomExpression<Chance> condition; bool enabled; };
struct EquipContext;
struct InventoryItem;
struct MeleeContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); int attackType; };
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatAIFormulas_CalcMeleeAttackChance(Actor*,Actor*);
float CombatAIFormulas_CalcMeleeRetargetAttackChance(Actor*);
float CombatAIFormulas_CalcSpecialAttackChance(Actor*);
bool RandomBoolChance(float);
extern float DAT_14371d678, DAT_14371d660;
extern const char DAT_142d0b948;
extern const char DAT_142d6f648;
extern const char DAT_142d71a98;
extern const char DAT_142d0de88;
extern const char DAT_142d719d8;
extern const char DAT_142d698b8;
extern const char DAT_142d71918;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d71858;

void CombatBehaviorTreeMelee_Initialize(BehaviorTree* tree)
{
    float quickDuration = DAT_14371d678;
    float idleDuration = DAT_14371d660;
    ActorCondition condition = { &Actor::Actor_CanMeleeAttack };
    IdleNode* quickIdle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = quickDuration;
        quickIdle = storage;
    } else {
        quickIdle = 0;
    }
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = idleDuration;
        idle = storage;
    } else {
        idle = 0;
    }
    ConditionalNode* idleCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6f648;
        storage->condition = condition;
        storage->enabled = true;
        idleCondition = storage;
    } else {
        idleCondition = 0;
    }
    char idleConditionLabel[260];
    FormatTextBuffer(idleConditionLabel, sizeof(idleConditionLabel), "ConditionalNode - %s", "Attack Idle");
    FixedString idleConditionText;
    BSFixedString_op_assign(&idleCondition->name, BSFixedString_ctor(&idleConditionText, idleConditionLabel));
    BSFixedString_dtor(&idleConditionText);
    CombatBehaviorTreeNode_AddChild(idleCondition, idle);
    TreeBranch idleBranch;
    CombatBehaviorTree_AddNode(&idleBranch, "Attack Idle", idle);
    TreeNode* retarget;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d71a98;
        retarget = storage;
    } else {
        retarget = 0;
    }
    ActorChance retargetChanceInput;
    retargetChanceInput.evaluate = CombatAIFormulas_CalcMeleeRetargetAttackChance;
    RandomExpression<ActorChance> retargetChanceTest = { RandomBoolChance, retargetChanceInput };
    RandomNode<ActorChance>* retargetChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->condition = retargetChanceTest;
        storage->enabled = true;
        retargetChance = storage;
    } else {
        retargetChance = 0;
    }
    char retargetChanceLabel[260];
    FormatTextBuffer(retargetChanceLabel, sizeof(retargetChanceLabel), "RandomNode - %s", "RetargetAttack");
    FixedString retargetChanceText;
    BSFixedString_op_assign(&retargetChance->name, BSFixedString_ctor(&retargetChanceText, retargetChanceLabel));
    BSFixedString_dtor(&retargetChanceText);
    CombatBehaviorTreeNode_AddChild(retargetChance, retarget);
    TreeBranch retargetBranch;
    CombatBehaviorTree_AddNode(&retargetBranch, "RetargetAttack", retarget);
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d719d8;
        attack = storage;
    } else {
        attack = 0;
    }
    PairChance attackChanceInput;
    attackChanceInput.evaluate = CombatAIFormulas_CalcMeleeAttackChance;
    RandomExpression<PairChance> attackChanceTest = { RandomBoolChance, attackChanceInput };
    RandomNode<PairChance>* attackChance;
    if (RandomNode<PairChance>* storage = AllocateNode<RandomNode<PairChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d698b8;
        storage->condition = attackChanceTest;
        storage->enabled = true;
        attackChance = storage;
    } else {
        attackChance = 0;
    }
    char attackChanceLabel[260];
    FormatTextBuffer(attackChanceLabel, sizeof(attackChanceLabel), "RandomNode - %s", "Attack");
    FixedString attackChanceText;
    BSFixedString_op_assign(&attackChance->name, BSFixedString_ctor(&attackChanceText, attackChanceLabel));
    BSFixedString_dtor(&attackChanceText);
    CombatBehaviorTreeNode_AddChild(attackChance, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Attack", attack);
    TreeNode* special;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d71918;
        special = storage;
    } else {
        special = 0;
    }
    ActorChance specialChanceInput;
    specialChanceInput.evaluate = CombatAIFormulas_CalcSpecialAttackChance;
    RandomExpression<ActorChance> specialChanceTest = { RandomBoolChance, specialChanceInput };
    RandomNode<ActorChance>* specialChance;
    if (RandomNode<ActorChance>* storage = AllocateNode<RandomNode<ActorChance>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0de88;
        storage->condition = specialChanceTest;
        storage->enabled = true;
        specialChance = storage;
    } else {
        specialChance = 0;
    }
    char specialChanceLabel[260];
    FormatTextBuffer(specialChanceLabel, sizeof(specialChanceLabel), "RandomNode - %s", "Special Attack");
    {
        FixedString specialChanceText;
        BSFixedString_op_assign(&specialChance->name, BSFixedString_ctor(&specialChanceText, specialChanceLabel));
        BSFixedString_dtor(&specialChanceText);
    }
    CombatBehaviorTreeNode_AddChild(specialChance, special);
    TreeBranch specialBranch;
    CombatBehaviorTree_AddNode(&specialBranch, "Special Attack", special);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    MeleeContextNode* context;
    if (MeleeContextNode* storage = AllocateNode<MeleeContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d71858;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        storage->attackType = 0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch quickIdleBranch;
    TreeBranch* quickIdleBranchResult = CombatBehaviorTree_AddNode(&quickIdleBranch, "Attack Idle Quick", quickIdle);
    TreeBranch* specialBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(&specialBranch, &attackBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(specialBranchChildren, &retargetBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(specialBranchChildren, &idleBranch);
    specialBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(specialBranchChildren, quickIdleBranchResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchResult = CombatBehaviorTree_AddNode(&selectorBranch, "Attack Selector", selector);
    TreeBranch* selectorBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(selectorBranchResult, specialBranchChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchResult = CombatBehaviorTree_AddNode(&repeatBranch, "Attack Repeat", repeat);
    TreeBranch* repeatBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(repeatBranchResult, selectorBranchChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchResult = CombatBehaviorTree_AddNode(&contextBranch, "Melee Context", context);
    TreeBranch* contextBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(contextBranchResult, repeatBranchChildren);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(contextBranchChildren);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    specialBranch.Release();
    attackBranch.Release();
    retargetBranch.Release();
    idleBranch.Release();
    quickIdleBranch.Release();
}
}   // namespace f4m_1411680f0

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

// @f4 0x141168b60
// <lambda_5835962dd391fd592195ec315ed22ddc>::operator bool (__cdecl*)(CombatAttackData const &,BGSAttackData const *)   combatbehaviormelee.cpp:647
namespace f4m_141168b70 {
void lambda_5835962d();

// Returns the callback.
void (*lambda_5835962d_op_convert())()
{
    return lambda_5835962d;
}
}   // namespace f4m_141168b70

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

// @f4 0x141168bb0
// <lambda_5f3b6869354e6560c89362869b3137c2>::operator bool (__cdecl*)(CombatAttackData const &,BSFixedString const &)   combatbehaviormelee.cpp:681
namespace f4m_141168bc0 {
// A global singleton instance.
extern char lambda_5f3b6869_2[];

// Returns the global instance at lambda_5f3b6869_2.
void* lambda_5f3b6869_op_convert()
{
    return lambda_5f3b6869_2;
}
}   // namespace f4m_141168bc0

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

// @f4 0x141168d80
// <lambda_53f9bf6d80883ef8ca1319903aa8decf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141168d90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_53f9bf6d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141168d90

// @f4 0x141168e00
// <lambda_c6b3653f417a542269507183061d8504>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141168e10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c6b3653f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141168e10

// @f4 0x141168e90
// <lambda_e1abca71bd119a19ed1186d4644ce598>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141168ea0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e1abca71_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141168ea0

// @f4 0x141168eb0
// <lambda_e1abca71bd119a19ed1186d4644ce598>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141168ec0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e1abca71(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141168ec0

// @f4 0x141168f00
// <lambda_6f5396b844541c75b30ad6387c795dec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141168f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6f5396b8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141168f10

// @f4 0x141168f50
// <lambda_6f5396b844541c75b30ad6387c795dec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141168f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6f5396b8(ManagedObject* const& object)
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
}   // namespace f4m_141168f60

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

// @f4 0x141169280
// CombatBehaviorStack::Allocate<CombatBehaviorAttack>   combatbehaviorstack.inl:74
namespace f4m_141169290 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141169290

// @f4 0x141169360
// CombatBehaviorStack::Allocate<CombatBehaviorContextMelee,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEqui   combatbehaviorstack.inl:99
namespace f4m_141169370 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern int _tls_index;
extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_2(Callback* cb, uint32_t* arg);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextMelee_ctor(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_2(Callback* cb, uint32_t* arg)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextMelee_ctor(ptr, *res, *arg);
    }
    return r;
}
}   // namespace f4m_141169370

// @f4 0x141169430
// CombatBehaviorStack::Allocate<CombatBehaviorRetargetAttack>   combatbehaviorstack.inl:74
namespace f4m_141169440 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_3(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141169440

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

// @f4 0x141169c00
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_c6af1097c8ffe6181c540aa433119099> >   bstarray.h:712
namespace f4m_141169c10 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141169c10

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

// @f4 0x14116a0a0
// AutoRegisterCombatObject<CombatMeleeDebugData>::AutoRegisterCombatObject<CombatMeleeDebugData>   combatobject.h:106
namespace f4m_14116a0b0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d71660;
extern char DAT_142d716a0;
extern unsigned int DAT_145ad9a60;
extern unsigned int DAT_145ad9a64;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad9a64 & 1) == 0) {
        DAT_145ad9a64 |= 1;
        DAT_145ad9a60 = CombatObjectBase_GenerateClassType("CombatMeleeDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad9a60;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d71660;
    Manager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d716a0;
    return object;
}
}   // namespace f4m_14116a0b0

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

// @f4 0x14116a720
// CombatMeleeDebugData::AttackData::AttackData   combatbehaviormelee.h:214
namespace f4m_14116a730 {
void BSFixedString_ctor_2(void* apThis);

void* CombatMeleeDebugData_AttackData_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14116a730

// @f4 0x14116a740
// CombatBehaviorRetargetAttack::CombatBehaviorRetargetAttack
namespace f4m_14116a750 {
// src: reasoned layout from this function: the initialized object (a part at +1, a pointer at +8, two floats)
struct LowestFloatsObject {
    uint8_t unk00;
    uint8_t part[7];   // 01
    void* unk08;       // 08
    float first;       // 10
    float second;      // 14
};

void CombatBehaviorEventSink_ctor(void* part);   // initializes the +1 part

// src: the function's name is not known. Initializes the object: the +1 part, a null pointer and two floats at
// -FLT_MAX. Returns it.
LowestFloatsObject* CombatBehaviorRetargetAttack_ctor(LowestFloatsObject* object)
{
    CombatBehaviorEventSink_ctor(object->part);
    object->unk08 = 0;
    object->first = -3.402823466e+38f;
    object->second = -3.402823466e+38f;
    return object;
}
}   // namespace f4m_14116a750

// @f4 0x14116a770
// CombatBehaviorTreeMelee::CombatBehaviorTreeMelee   combatbehaviormelee.cpp:142
namespace f4m_14116a780 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const DAT_142d716c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Melee": constructor of CombatBehaviorTreeMelee
CombatBehaviorTreeMelee* ConstructCombatBehaviorTreeMelee(CombatBehaviorTreeMelee* tree)
{
    CombatBehaviorTree_ctor(tree, "Melee");
    tree->vtable = DAT_142d716c0;
    return tree;
}
}   // namespace f4m_14116a780

// @f4 0x14116a7a0
// CombatMeleeDebugData::CombatMeleeDebugData   combatbehaviormelee.h:208
namespace f4m_14116a7b0 {
// src: RTTI (CombatMeleeDebugData : NiRefObject). Constructor: the NiRefObject part counts the new object, then the
// melee debug data clears its counter (+0x34) and constructs its empty array (+0x38: allocator BSTArrayHeapAllocator_ctor, base
// BSTArrayBase_ctor).

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

struct EntryArray14116a7b0
{
    EntryArray14116a7b0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Counter14116a7b0
{
    Counter14116a7b0() : value(0) {}

    uint32_t value;
};

// src: RTTI (CombatMeleeDebugData)
class CombatMeleeDebugData : public NiRefObject
{
public:
    CombatMeleeDebugData();
    virtual ~CombatMeleeDebugData();

    char unk10[0x34 - 0x10];
    Counter14116a7b0 count;       // 34
    EntryArray14116a7b0 entries;  // 38
};

CombatMeleeDebugData::CombatMeleeDebugData()
{
}
}   // namespace f4m_14116a7b0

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

// @f4 0x14116acb0
// CombatMeleeDebugData::~CombatMeleeDebugData
namespace f4m_14116acc0 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct AttackData {
    BSFixedString name;
    uint64_t other[6];
};

class AttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            if (size) {
                size_t count = size;
                AttackData* e = static_cast<AttackData*>(data);
                for (size_t i = 0; i < count; ++i) {
                    e[i].~AttackData();
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct Holder {
    uint8_t base[0x38];
    AttackDataArray entries;
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void CombatObjectBase_dtor(void*);

void CombatMeleeDebugData_dtor(Holder* self)
{
    self->entries.Clear();
    BSTArrayBase_dtor(&self->entries.size);
    BSTArrayHeapAllocator_dtor(&self->entries);
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_14116acc0

// @f4 0x14116ae80
// AutoRegisterCombatObject<CombatMeleeDebugData>::`scalar deleting destructor'
namespace f4m_14116ae90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeDebugData> : public AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116ae90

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

// @f4 0x14116b5f0
// CombatMeleeDebugData::`scalar deleting destructor'
namespace f4m_14116b600 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

void CombatMeleeDebugData_dtor(CombatMeleeDebugData* object);  // CombatMeleeDebugData's destructor

// src: RTTI (slot 0 of CombatMeleeDebugData's vtable, .?AVCombatMeleeDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMeleeDebugData* object, unsigned int flags)
{
    CombatMeleeDebugData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b600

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

// @f4 0x14116b950
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14116b960 {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::AttackData  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor_2();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void CombatMeleeDebugData_AttackDataArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSFixedString_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_14116b960

// @f4 0x14116bb10
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.inl:389
namespace f4m_14116bb20 {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void CombatBehaviorContextMelee_GatherAttackData();
};

struct StackRef;

// Growable byte stack holding context blocks.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);   // Reserve
    inline StackRef Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct StackRef {
    StackBuffer* buffer;   // 0x00
    uint32_t offset;       // 0x08

    StackRef() {}
    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->data + offset : 0; }
};

inline StackRef StackBuffer::Allocate(uint32_t bytes)
{
    uint32_t required = size + bytes;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = size;
    size = required;
    return StackRef(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct BehaviorTreeContext {
    StackBuffer stack;            // 0x000
    void* unk010;         // 0x010
    void* unk018;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t frameCount;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    StackRef frame;               // 0x128
    BehaviorTreeNode* node;       // 0x138
    BehaviorTreeNode* unk140;     // 0x140
    uint32_t state;               // 0x148
    uint32_t unk14C;              // 0x14C

    StackRef CombatBehaviorStack_Allocate_2(const CombatBehaviorExpression& expression, const int32_t& value);
    void CombatBehaviorThread_Descend(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void CombatBehaviorTreeCreateContextNode2_Enter(BehaviorTreeContext& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::CombatBehaviorTreeCreateContextNode2_Enter(BehaviorTreeContext& context)
{
    StackRef block = context.CombatBehaviorStack_Allocate_2(expression, attackType);
    StackRef slot = context.stack.Allocate(sizeof(StackRef));
    StackRef* saved = static_cast<StackRef*>(slot.Get());
    *saved = context.frame;
    BehaviorTreeNode* current = context.node;
    context.frame = StackRef(&context.stack, context.frameCount - 1);
    static_cast<ContextBlock*>(block.Get())->CombatBehaviorContextMelee_GatherAttackData();
    if (current == context.node && context.state != 1)
        context.CombatBehaviorThread_Descend(0);
}
}   // namespace f4m_14116bb20

// @f4 0x14116bcb0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14116bcc0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorAttack_Enter(void* self);

struct Cls_14116bcc0 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(Cls_14116bcc0* self, Cls_14116bcc0* other)
{
    uint32_t newCount = other->count + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    CombatBehaviorAttack_Enter(other->data + other->field120);
}
}   // namespace f4m_14116bcc0

// @f4 0x14116bd20
// CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14116bd30 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorRetargetAttack_Enter(void* self);

struct Cls_14116bcc0 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(Cls_14116bcc0* self, Cls_14116bcc0* other)
{
    uint32_t newCount = other->count + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    CombatBehaviorRetargetAttack_Enter(other->data + other->field120);
}
}   // namespace f4m_14116bd30

// @f4 0x14116bdd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_14116bde0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextMelee behaviors run in.  src: RTTI
class CombatBehaviorContextMelee {
public:
    // CombatBehaviorContextMelee::GatherAttackData(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextMelee_GatherAttackData();
    void Enter() { CombatBehaviorContextMelee_GatherAttackData(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMelee* context = object.Get<CombatBehaviorContextMelee>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_14116bde0

// @f4 0x14116c1a0
// CombatMeleeDebugData::GetClassType   combatbehaviormelee.h:242
namespace f4m_14116c1b0 {
extern uint32_t DAT_145ad9a64, DAT_145ad9a60;
extern const char DAT_142d715f8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMeleeDebugData; caches the registered type ID.
uint32_t CombatMeleeDebugData_GetClassType() {
    if (!(DAT_145ad9a64 & 1)) {
        DAT_145ad9a64 |= 1;
        return DAT_145ad9a60 = CombatObjectBase_GenerateClassType(DAT_142d715f8);
    }
    return DAT_145ad9a60;
}
}   // namespace f4m_14116c1b0

// @f4 0x14116c260
// CombatBehaviorContextChild<CombatBehaviorContextMelee,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_14116c270 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_14116c270()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_14116c270

// @f4 0x14116c2c0
// CombatMeleeDebugData::GetObjectType   combatbehaviormelee.h:241
namespace f4m_14116c2d0 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

// Lazily registered type id for CombatMeleeDebugData (bit 0 of the guard marks it initialized).
extern uint32_t DAT_145ad9a64;
extern uint32_t DAT_145ad9a60;

// Stand-in for CombatMeleeDebugData; only the virtual at slot 2 is defined here.
struct CombatMeleeDebugData14116c2d0
{
    uint32_t CombatMeleeDebugData_GetObjectType();
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the combat object type id, registered by class name on first use.
uint32_t CombatMeleeDebugData14116c2d0::CombatMeleeDebugData_GetObjectType()
{
    if (!(DAT_145ad9a64 & 1)) {
        DAT_145ad9a64 |= 1;
        DAT_145ad9a60 = CombatObjectBase_GenerateClassType("CombatMeleeDebugData");
        return DAT_145ad9a60;
    }
    return DAT_145ad9a60;
}
}   // namespace f4m_14116c2d0

// @f4 0x14116c530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14116c540 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorAttack_LoadGame(void* self, void* param);

struct Buffer_14116c540 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Buffer_14116c540* self, Buffer_14116c540* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorAttack_LoadGame(target, param);
}
}   // namespace f4m_14116c540

// @f4 0x14116c5b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14116c5c0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorAttack_LoadGame(void* self, void* param);

struct Buffer_14116c540 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Buffer_14116c540* self, Buffer_14116c540* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorAttack_LoadGame(target, param);
}
}   // namespace f4m_14116c5c0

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

// @f4 0x142abe420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abe430 {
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
}   // namespace f4m_142abe430

// @f4 0x142abe450
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abe460 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abe460

// @f4 0x142abe460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abe470 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abe470

// @f4 0x142abe470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abe480 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abe480

// @f4 0x142abe480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abe490 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abe490

// @f4 0x142abe4b0
// `dynamic initializer for 'CombatLastAnimationDrivenAttackTimeStampKey''   combatbehaviormelee.cpp:65
namespace f4m_142abe4c0 {
extern char DAT_142d71610;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatLastAnimationDrivenAttackTimeStampKey_f;
extern char DAT_142d0ce28;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatLastAnimationDrivenAttackTimeStampKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatLastAnimationDrivenAttackTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatLastAnimationDrivenAttackTimeStampKey_f, &DAT_142d71610);
    CombatLastAnimationDrivenAttackTimeStampKey_f.vtable = &DAT_142d0ce28;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &CombatLastAnimationDrivenAttackTimeStampKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatLastAnimationDrivenAttackTimeStampKey);
}
}   // namespace f4m_142abe4c0

// @f4 0x142abe5a0
// `dynamic initializer for 'MeleeTree''   combatbehaviormelee.cpp:165
namespace f4m_142abe5b0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMelee MeleeTree_f;
// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const DAT_142d716c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MeleeTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Melee": dynamic initializer of the global CombatBehaviorTreeMelee
void InitCombatBehaviorTreeMelee()
{
    CombatBehaviorTree_ctor(&MeleeTree_f, "Melee");
    MeleeTree_f.vtable = DAT_142d716c0;
    atexit_f(destroy_MeleeTree);
}
}   // namespace f4m_142abe5b0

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

// @f4 0x142abe6b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abe6c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abe6c0

// @f4 0x142abe6d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abe6e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abe6e0

// @f4 0x142abe6f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abe700 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abe700

// @f4 0x142abe710
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abe720 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abe720

// @f4 0x142abe730
// `anonymous namespace'::`dynamic initializer for 'registerCombatMeleeDebugData''   combatbehaviormelee.cpp:72
namespace f4m_142abe740 {
struct GlobalObject;
extern GlobalObject DAT_145ad9a00;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatMeleeDebugData();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMeleeDebugData()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad9a00);
    return atexit_f(destroy_registerCombatMeleeDebugData);
}
}   // namespace f4m_142abe740

// @f4 0x142abe750
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abe760 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9a54;
extern float DAT_145ad9a58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9a54 = fBS2HkScaleSC_f;
	DAT_145ad9a58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abe760

// @f4 0x142abe780
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abe790 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9a44;
extern float DAT_145ad9a48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9a44 = fHk2BSScaleSC;
	DAT_145ad9a48 = fHk2BSScaleSC;
}
}   // namespace f4m_142abe790

// @f4 0x142beca60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beca70 {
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
void DestroyNiPtrArray_142beca70() {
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
}   // namespace f4m_142beca70

// @f4 0x142becac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142becad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142becad0

// @f4 0x142becad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142becae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142becae0

// @f4 0x142becae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becaf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142becaf0

// @f4 0x142becaf0
// `dynamic atexit destructor for 'CombatLastAnimationDrivenAttackTimeStampKey''
namespace f4m_142becb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatLastAnimationDrivenAttackTimeStampKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatLastAnimationDrivenAttackTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatLastAnimationDrivenAttackTimeStampKey_f); }
}   // namespace f4m_142becb00

// @f4 0x142becb00
// `dynamic atexit destructor for 'MeleeTree''
namespace f4m_142becb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MeleeTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MeleeTree_2() { CombatBehaviorTree_dtor(&MeleeTree_f); }
}   // namespace f4m_142becb10

// @f4 0x142becb10
// `dynamic atexit destructor for 'SpecialAttackRestrictionTimer''
namespace f4m_142becb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpecialAttackRestrictionTimer_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_SpecialAttackRestrictionTimer() { CombatBlackboardMemberBase_dtor(&SpecialAttackRestrictionTimer_f); }
}   // namespace f4m_142becb20

// @f4 0x142becb20
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMeleeDebugData''
namespace f4m_142becb30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad9a00;

void destroy_registerCombatMeleeDebugData()
{
    DAT_145ad9a00 = &DAT_142d096b8;
}
}   // namespace f4m_142becb30
