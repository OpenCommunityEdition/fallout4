#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include "NiPointer.h"

// @f4 0x140f588d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f588e0 {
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
}   // namespace f4m_140f588e0

// @f4 0x140f588f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f58900 {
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
}   // namespace f4m_140f58900

// @f4 0x140f58930
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f58940 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f58940

// @f4 0x140f58940
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f58950 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f58950

// @f4 0x140f58990
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f589a0 {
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
}   // namespace f4m_140f589a0

// @f4 0x140f589e0
// SpectatorThreatInfo::~SpectatorThreatInfo   spectatorpackage.cpp:82
namespace f4m_140f589f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x1c];
    Object3* m28; // +0x28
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};



void SpectatorThreatInfo_dtor(Object* apArg1)
{
    if (apArg1->m38 != 0)
    {
        if (apArg1->m38->m28 != 0)
        {
            apArg1->m38->m28->vf61(apArg1->m38);
        }
        if (apArg1->m38 != 0)
        {
            Object2* value = apArg1->m38;
            apArg1->m38 = 0;
            long count0 = _InterlockedDecrement((long*)&value->m8);
            if (count0 == 0)
            {
                value->vf1();
            }
        }
    }
    if (apArg1->m38 != 0)
    {
        Object2* value2 = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m8) == 0)
        {
            value2->vf1();
        }
    }
}
}   // namespace f4m_140f589f0

// @f4 0x140f58a50
// SpectatorThreatInfo::SetupThreatFromActorToCombatTarget   spectatorpackage.cpp:62
namespace f4m_140f58a60 {
struct Object;
struct SpectatorThreatInfo;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    int m28;
    uint8_t pad2c[0x354];
    int m380;
};

struct SpectatorThreatInfo
{
    int m0;
    int m4;
    uint8_t pad8[0x2c];
    unsigned char m34;
    unsigned char m35;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int BSUntypedPointerHandle_hNull;
void* BSPointerHandleManagerInterface_CreateHandle(void*, Object*);
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectREFR_SetTargeted(void*, unsigned char);
void* SpectatorThreatInfo_Update(void*);

void SpectatorThreatInfo_SetupThreatFromActorToCombatTarget(SpectatorThreatInfo* apThis, Object* aSource)
{
    int tmp;
    void* tmp2;
    void* tmp3;
    int value2;
    if (aSource != 0 && (aSource->m28 & 0x3ff) == 0)
    {
        tmp = BSUntypedPointerHandle_hNull;
        value2 = BSUntypedPointerHandle_hNull;
    }
    else
    {
        BSPointerHandleManagerInterface_CreateHandle(&tmp, aSource);
        value2 = tmp;
    }
    apThis->m0 = value2;
    apThis->m4 = aSource->m380;
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apThis, &tmp2);
    tmp3 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apThis->m4, &tmp3);
    apThis->m34 = (tmp2 != 0);
    apThis->m35 = (tmp3 != 0);
    Object3* value9 = (Object3*)tmp3;
    void* value10 = tmp2;
    if (tmp2 != 0)
    {
        void* value6 = tmp3;
        void* value7 = tmp2;
        TESObjectREFR_SetTargeted(tmp2, 1);
        value9 = (Object3*)value6;
        value10 = value7;
    }
    if (value9 != 0)
    {
        TESObjectREFR_SetTargeted(value9, 1);
    }
    SpectatorThreatInfo_Update(apThis);
    Object5* value16 = (Object5*)value10;
    if (value9 != 0)
    {
        Object4* sub = (Object4*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value16 = (Object5*)tmp2;
    }
    int value20 = -1;
    if (value16 != 0)
    {
        Object6* sub2 = (Object6*)&value16->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1;
        if ((result9 & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value20 = result9;
    }
}
}   // namespace f4m_140f58a60

// @f4 0x140f58b50
// SpectatorThreatInfo::Update   spectatorpackage.cpp:94
namespace f4m_140f58b60 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64() throw(); // Q14: nonthrowing call during reference cleanup.
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 1023)) DeleteThis();
    }
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw(); // Q14: nonthrowing call during reference cleanup.
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *pInstanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *) throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstance &operator=(const BGSObjectInstance &) throw(); // Q14: nonthrowing call during reference cleanup.
    ~BGSObjectInstance() {
        TBO_InstanceData *data = pInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0,0) {}
};
enum COMBAT_WEAPON_TYPE : int;
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : TBO_InstanceData {};
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData *) const throw(); // Q14: nonthrowing call during reference cleanup.
};
class BGSEquipIndex { public: unsigned index; BGSEquipIndex(); };
class Actor : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>&) const throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const throw(); // Q14: nonthrowing call during reference cleanup.
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long*>(&ptr->m_uiRefCount));
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long*>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value=0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern float DAT_14371b3f0, DAT_14371b3d8, DAT_14371b408, DAT_14371b420;
class SpectatorThreatInfo {
public:
    enum THREAT_LEVEL { None, Low, Medium, High };
    ActorHandle hSource, hTarget;
    THREAT_LEVEL eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource,bHasTarget;
    NiPointer<class NiAVObject> spDebugGeometry;
    void Update() throw(); // Q14: nonthrowing call during reference cleanup.
};
// src: PC_PDB_2019 0x140f58b60
void SpectatorThreatInfo::Update() throw() {
    NiPointer<Actor> spsource;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hSource,spsource);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hTarget,sptarget);
    BGSObjectInstanceT<TESObjectWEAP> weapon;
    if (spsource.ptr) {
        iLastPerceivedTime=GetTickCount64();
        LastKnownPosSource=spsource.ptr->location;
        weapon=spsource.ptr->GetCurrentWeapon(spsource.ptr->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()));
    }
    if (sptarget.ptr) LastKnownPosTarget=sptarget.ptr->location;
    THREAT_LEVEL threat=None;
    if (weapon.pObject) {
        switch (static_cast<TESObjectWEAP*>(weapon.pObject)->GetCombatWeaponType(static_cast<TESObjectWEAP::InstanceData*>(weapon.pInstanceData))) {
        case 1: case 2: case 4: case 5: threat=Medium; fRadius=DAT_14371b3f0; break;
        case 0: threat=Low; fRadius=DAT_14371b3d8; break;
        case 3: threat=High; fRadius=DAT_14371b408; break;
        case 6: threat=High; fRadius=DAT_14371b420; break;
        }
    }
    eThreatLevel=eThreatLevel > threat ? eThreatLevel : threat;
}
}   // namespace f4m_140f58b60

// @f4 0x140f58d70
// SpectatorThreatInfo::SaveGame   spectatorpackage.cpp:244
namespace f4m_140f58d80 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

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

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class NiAVObject;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    enum THREAT_LEVEL
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefCount();
    }

    ActorHandle hSource;                    // 00
    ActorHandle hTarget;                    // 04
    THREAT_LEVEL eThreatLevel;              // 08
    uint64_t iLastPerceivedTime;            // 10
    float fRadius;                          // 18
    NiPoint3 LastKnownPosSource;            // 1c
    NiPoint3 LastKnownPosTarget;            // 28
    bool bHasSource;                        // 34
    bool bHasTarget;                        // 35
    NiPointer<NiAVObject> spDebugGeometry;  // 38
};

// src: PC_PDB_2019 0x140f58d80
void SpectatorThreatInfo::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveDataEndian(&eThreatLevel, 4, 4, 0);
    const uint64_t elapsed = GetTickCount64() - iLastPerceivedTime;
    apSaveGameBuffer->Write(elapsed);
    apSaveGameBuffer->Write(fRadius);
    apSaveGameBuffer->Write(LastKnownPosSource);
    apSaveGameBuffer->Write(LastKnownPosTarget);
    apSaveGameBuffer->Write(bHasSource);
    apSaveGameBuffer->Write(bHasTarget);
    SaveActor(apSaveGameBuffer, hSource);
    SaveActor(apSaveGameBuffer, hTarget);
}
}   // namespace f4m_140f58d80

// @f4 0x140f58fe0
// SpectatorThreatInfo::LoadGame   spectatorpackage.cpp:262
namespace f4m_140f58ff0 {
struct Object;
struct Local8;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0xc];
};

struct Member28_Object
{
	char data[0xc];
};

struct Member34_Object
{
	char data[0x1];
};

struct Member35_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member1c_Object k1c;
	Member28_Object k28;
	Member34_Object k34;
	Member35_Object k35;
};

struct Local8
{
	unsigned __int64 u0;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);

void SpectatorThreatInfo_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	kLocal8.u0 = 0;
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &kLocal8, 8, 8);
	unsigned __int64 r2 = GetTickCount64();
	apThis->u10 = r2 - kLocal8.u0;
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k18, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k1c, 0xc, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k28, 0xc, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k34, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k35, 1, 1);
	BGSLoadGameBuffer_LoadFormID(auiArg1, apThis);
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k4);
}
}   // namespace f4m_140f58ff0

// @f4 0x140f591b0
// SpectatorPackage::SpectatorPackage   spectatorpackage.cpp:285
namespace f4m_140f591c0 {
// src: PC_PDB_2019 0x140f591c0
// SpectatorPackage::SpectatorPackage (Game/Ai/CustomPackages/SpectatorPackage.cpp)

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class NiAVObject;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject) {}

    T* pObject;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void BSTArrayHeapAllocator_ctor(void* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount,
                   uint32_t auiItemSize);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }

    bool InitialReserve(const IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize)
    {
        return BSTArrayBase_InitialReserve(this, arAllocator, auiCount, auiItemSize);
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    BSTArray(uint32_t auiReserve)
    {
        size = 0;
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
};

// src: PC_PDB_2019 (SpectatorThreatInfo, reduced to its size)
struct SpectatorThreatInfo
{
    char data[0x40];
};

// src: PC_PDB_2019 (PTYPE)
enum PTYPE
{
    PTYPE_SPECTATOR = 0x18
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    virtual ~TESPackage();

    void SetPackType(PTYPE aeType);

protected:
    TESPackage();

public:
    char unk08[0xc0 - 0x08];
    int iPackageType;           // c0
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    SpectatorPackage() throw();
    virtual ~SpectatorPackage();

    unsigned __int64 iLastPathRequestTime;                          // c8
    float fTimer;                                                   // d0
    float fConversationTimer;                                       // d4
    float fEventRadius;                                             // d8
    bool bFlagCompleted;                                            // dc
    NiPoint3 EventCenter;                                           // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;   // f0
    NiPointer<NiAVObject> spDebugGeometry;                          // 108
};

SpectatorPackage::SpectatorPackage() throw() :
    EventCenter(NiPoint3_ZERO),
    ThreatInfoList(32),
    spDebugGeometry(0)
{
    SetPackType(PTYPE_SPECTATOR);
    iLastPathRequestTime = 0;
    fConversationTimer = 0.0f;
    fEventRadius = 0.0f;
    bFlagCompleted = false;
    iPackageType = 14;
}
}   // namespace f4m_140f591c0

// @f4 0x140f592a0
// SpectatorPackage::~SpectatorPackage   spectatorpackage.cpp:299
namespace f4m_140f592b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0xe8];
    unsigned char mf0;
    uint8_t padf1[0xf];
    unsigned char m100;
    uint8_t pad101[0x7];
    Object2* m108;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
    uint8_t padc[0x1c];
    Object3* m28;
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(Object2*);
};

extern unsigned char DAT_142d4aef8[];
void TESPackage_dtor(Object*);
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void SpectatorPackage_dtor(Object* apArg1)
{
    Object2* spDebugGeometry = apArg1->m108;
    apArg1->m0 = DAT_142d4aef8;
    if (spDebugGeometry != 0)
    {
        if (spDebugGeometry->m28 != 0)
        {
            spDebugGeometry->m28->vf61(spDebugGeometry);
        }
        if (apArg1->m108 != 0)
        {
            Object2* value = apArg1->m108;
            apArg1->m108 = 0;
            long count0 = _InterlockedDecrement((long*)&value->m8);
            if (count0 == 0)
            {
                value->vf1();
            }
        }
    }
    if (apArg1->m108 != 0)
    {
        Object2* value = apArg1->m108;
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf1();
        }
    }
    BSTArray_Clear(&apArg1->mf0, 1);
    BSTArrayBase_dtor(&apArg1->m100);
    BSTArrayHeapAllocator_dtor(&apArg1->mf0);
    TESPackage_dtor(apArg1);
}
}   // namespace f4m_140f592b0

// @f4 0x140f59350
// SpectatorPackage::Copy   spectatorpackage.cpp:314
namespace f4m_140f59360 {
// src: PC_PDB_2019 0x140f59360

class TESForm {
public:
    virtual ~TESForm();
    virtual void Copy(TESForm* apCopy);
};

class TESPackage : public TESForm {
public:
    uint8_t unk08[0xC8 - 0x08];
};

class SpectatorThreatInfo {
public:
    uint8_t data[0x40];
    SpectatorThreatInfo& operator=(const SpectatorThreatInfo& rhs);
};

class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    bool SetSize(uint32_t auiSize);
    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pData[auiIndex]; }
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
};

class SpectatorPackage : public TESPackage {
public:
    virtual void Copy(TESForm* apCopy);

    uint64_t iLastPathRequestTime; // +0xC8
    float fTimer; // +0xD0
    float fConversationTimer; // +0xD4
    float fEventRadius; // +0xD8
    bool bFlagCompleted; // +0xDC
    NiPoint3 EventCenter; // +0xE0
    uint32_t padEC;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // +0xF0
    void* spDebugGeometry; // +0x108
};

// src: PC_PDB_2019 0x140f59360
void SpectatorPackage::Copy(TESForm* apCopy)
{
    TESForm::Copy(apCopy);
    SpectatorPackage* pOther = dynamic_cast<SpectatorPackage*>(apCopy);
    if (pOther) {
        iLastPathRequestTime = pOther->iLastPathRequestTime;
        fTimer = pOther->fTimer;
        fConversationTimer = pOther->fConversationTimer;
        fEventRadius = pOther->fEventRadius;
        EventCenter = pOther->EventCenter;
        bFlagCompleted = pOther->bFlagCompleted;
        int count = pOther->ThreatInfoList.uiSize;
        ThreatInfoList.SetSize(count);
        for (int i = 0; i < count; ++i) {
            ThreatInfoList[i] = (*pOther).ThreatInfoList[i];
        }
    }
}
}   // namespace f4m_140f59360

// @f4 0x140f59460
// SpectatorPackage::IsComplete   spectatorpackage.cpp:537
namespace f4m_140f59470 {
struct FUN_140f59470_Struct
{
    uint8_t unk00[0xdc];
    uint8_t flag;
    uint8_t unkdd[0x23];
    uint32_t unk100;
};

extern "C" bool SpectatorPackage_IsComplete(FUN_140f59470_Struct* self)
{
    if (self->unk100 != 0)
    {
        if (self->flag == 0)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_140f59470

// @f4 0x140f59d50
// SpectatorPackage::IsActorWithinThreatArea   spectatorpackage.cpp:528
namespace f4m_140f59d60 {
class TESObjectREFR;

struct PositionedObject
{
    uint8_t unknown000[0xe0];
    float x;
    float y;
    float z;
};

float TESObjectREFR_GetDistanceSqFromPoint(TESObjectREFR* refr, const NiPoint3& point);

extern float DAT_14371aaf0;
extern float DAT_142c4b1b4;

bool SpectatorPackage_IsActorWithinThreatArea(PositionedObject* object, TESObjectREFR* refr)
{
    NiPoint3 point;
    point.x = object->x;
    point.y = object->y;
    point.z = object->z;

    float radius = DAT_14371aaf0;
    float distanceSq = TESObjectREFR_GetDistanceSqFromPoint(refr, point);
    return radius * radius * DAT_142c4b1b4 > distanceSq;
}
}   // namespace f4m_140f59d60

// @f4 0x140f59fd0
// SpectatorPackage::AddThreatFromObject   spectatorpackage.cpp:756
namespace f4m_140f59fe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    int m100; // +0x100
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    float m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t m34;
    uint8_t m34_hi; // +0x34
};

struct Object3
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
};

extern float DAT_14371b408;
extern int BSUntypedPointerHandle_hNull;
void SpectatorPackage_ComputeCenterPoint(Object*);
void BSTArray_SetSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetTickCount64();

void SpectatorPackage_AddThreatFromObject(Object* apArg1, Object3* apArg2)
{
    int value = apArg1->m100;
    BSTArray_SetSize(&apArg1->mf0, apArg1->m100 + 1);
    Object2* sub = (Object2*)((uint8_t*)apArg1->mf0 + (((unsigned __int64)(unsigned int)value) << 6));
    sub->m0 = BSUntypedPointerHandle_hNull;
    (&sub->m4)[0] = BSUntypedPointerHandle_hNull;
    sub->m34 = 0x0; sub->m34_hi = 0x1;
    (&sub->m10)[0] = GetTickCount64();
    sub->m28 = apArg2->md0;
    sub->m2c = apArg2->md4;
    sub->m30 = apArg2->md8;
    sub->m1c = apArg2->md0;
    sub->m20 = apArg2->md4;
    sub->m24 = apArg2->md8;
    (&sub->m8)[0] = 3;
    sub->m18 = DAT_14371b408;
    SpectatorPackage_ComputeCenterPoint(apArg1);
}
}   // namespace f4m_140f59fe0

// @f4 0x140f5a270
// SpectatorPackage::RemoveAllThreats   spectatorpackage.cpp:798
namespace f4m_140f5a280 {
// Runs BSTArray_Clear(true) on the part at +0xf0 inside the thread's memory context 0x70, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope140f5a280
{
    MemoryContextScope140f5a280(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope140f5a280() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part140f5a280
{
    void BSTArray_Clear(bool enable) throw();
};

struct Owner140f5a280
{
    void Run();

    char unk00[0xf0];
    Part140f5a280 part;   // f0
};

void Owner140f5a280::Run()
{
    MemoryContextScope140f5a280 scope(0x70);
    part.BSTArray_Clear(true);
}
}   // namespace f4m_140f5a280

// @f4 0x140f5a2c0
// SpectatorPackage::CreateAvoidNodeArray   spectatorpackage.cpp:807
namespace f4m_140f5a2d0 {
enum MEM_CONTEXT {
    MEM_CONTEXT_PATHING = 0x70  // src: reasoned name for pathing node allocation
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;  // Thread-local allocation context.

class AutoMemContext {  // src: PC_PDB_2019 0x1400078e0
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {  // src: PC_PDB_2019 0x141b0efd0
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize) throw();
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t frontCount,
                   uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    bool SetSize(uint32_t count) {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            const bool allocated = capacity == 0
                                       ? BSTArrayHeapAllocator_Allocate(this, count, sizeof(T))
                                       : BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    uint32_t AddUninitialized() {
        const uint32_t index = size;
        SetSize(index + 1);
        return index;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() throw() : refCount(0) {}

private:
    uint32_t refCount;
};

class BSPathingAvoidNode {
    uint32_t unk00;
    NiPoint3 unk04;
    NiPoint3 unk10;
    float unk1C;
    float unk20;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    BSPathingAvoidNodeArray() throw() {}

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class SpectatorPackage;
class SpectatorThreatInfo {
    friend class SpectatorPackage;

    void GetAvoidNode(BSPathingAvoidNode& node) const throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class TESPackage {
    uint64_t unk00;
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
};

class NiAVObject;
template <class T>
class NiPointer {
    T* object;
};

class SpectatorPackage : public TESPackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray() const;

private:
    uint64_t iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f5a2d0
BSPathingAvoidNodeArray* SpectatorPackage::CreateAvoidNodeArray() const {
    AutoMemContext context(MEM_CONTEXT_PATHING);
    BSPathingAvoidNodeArray* nodes = new BSPathingAvoidNodeArray;

    const int threatCount = static_cast<int>(ThreatInfoList.size);
    for (int index = 0; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = ThreatInfoList[index];
        const uint32_t nodeIndex = nodes->AddUninitialized();
        threat.GetAvoidNode((*nodes)[nodeIndex]);
    }
    return nodes;
}
}   // namespace f4m_140f5a2d0

// @f4 0x140f5a450
// SpectatorPackage::CreateThreatArray   spectatorpackage.cpp:826
namespace f4m_140f5a460 {
class Actor {
public:
    struct RefCountedBase {
        virtual ~RefCountedBase();
        virtual void DeleteThis();

        void DecRef() {
            if (((_InterlockedDecrement(&refCount)) & 0x3FF) == 0) {
                DeleteThis();
            }
        }

        volatile long refCount;
    };

    uint8_t pad00[0x20];
    RefCountedBase refBase;
};

struct NiPtr {
    Actor* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct SpectatorThreatInfo {
    uint32_t handle;
    uint8_t pad04[0x3C];
};

extern "C" {
    bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, NiPtr* out);
    uint32_t BSTArray_Add(BSScrapArray<Actor*>* arr, Actor** actor);
}

inline NiPtr GetSmartPtr(uint32_t handle) {
    NiPtr out;
    out.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &out);
    return out;
}

class SpectatorPackage {
public:
    uint8_t pad00[0xF0];
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    uint8_t pad108[0x08];

    void CreateThreatArray(BSScrapArray<Actor*>& aArray);
};

// src: PC_PDB_2019 0x140f5a460
void SpectatorPackage::CreateThreatArray(BSScrapArray<Actor*>& aArray) {
    if (aArray.data != 0) {
        aArray.size = 0;
    }

    uint32_t count = ThreatInfoList.size;
    uint32_t cap = aArray.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&aArray);
    BSTArrayBase_SetAllocSize(&aArray, functor, cap, count > cap ? count : cap, sizeof(Actor*));

    for (uint32_t i = 0; i < count; ++i) {
        NiPtr spsource = GetSmartPtr(static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[i].handle);
        if (spsource.m_pObject != 0) {
            _InterlockedIncrement(&spsource.m_pObject->refBase.refCount);
            Actor* cur = spsource.m_pObject;
            Actor* arg = cur;
            BSTArray_Add(&aArray, &arg);
            cur->refBase.DecRef();
        }
    }
}
}   // namespace f4m_140f5a460

// @f4 0x140f5a560
// SpectatorPackage::GetEventCenter   spectatorpackage.cpp:706
namespace f4m_140f5a570 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordE0To0AndE4To4AndE8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[56];
    dest[1] = src[57];
    dest[2] = src[58];
    return dest;
}
}   // namespace f4m_140f5a570

// @f4 0x140f5a590
// SpectatorPackage::GetEventRadius   spectatorpackage.cpp:713
namespace f4m_140f5a5a0 {
struct Self140f5a5a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0;
    float value;
};

// src: reasoned - field accessor at offset 0xd8
float SpectatorPackage_GetEventRadius(Self140f5a5a0* self)
{
    return self->value;
}
}   // namespace f4m_140f5a5a0

// @f4 0x140f5a5a0
// SpectatorPackage::SaveGame   spectatorpackage.cpp:844
namespace f4m_140f5a5b0 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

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
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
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


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint64_t iLastPathRequestTime;                  // c8
    float fTimer;                                   // d0
    float fConversationTimer;                       // d4
    float fEventRadius;                             // d8
    bool bFlagCompleted;                            // dc
    NiPoint3 EventCenter;                           // e0
    BSTArray<SpectatorThreatInfo> ThreatInfoList;   // f0
    void* spDebugGeometry;                          // 108
};

// the game clock that iLastPathRequestTime is taken from (real name unknown)
extern uint64_t DAT_145b5b6d8;

// src: PC_PDB_2019 0x140f5a5b0
void SpectatorPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint64_t elapsed = DAT_145b5b6d8 - iLastPathRequestTime;
    apSaveGameBuffer->Write(elapsed);
    apSaveGameBuffer->Write(fTimer);
    apSaveGameBuffer->Write(fConversationTimer);
    apSaveGameBuffer->Write(fEventRadius);
    apSaveGameBuffer->Write(bFlagCompleted);
    apSaveGameBuffer->Write(EventCenter);
    const BSTArray<SpectatorThreatInfo>* threats = &ThreatInfoList;
    const uint32_t count = threats ? ThreatInfoList.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*threats)[i].SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f5a5b0

// @f4 0x140f5a760
// SpectatorPackage::LoadGame   spectatorpackage.cpp:863
namespace f4m_140f5a770 {
// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern uint64_t DAT_145b5b6d8;      // the current game time in ticks

class NiAVObject;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019
class SpectatorThreatInfo
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class SpectatorPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t iLastPathRequestTime;                                      // c8
    float fTimer;                                                       // d0
    float fConversationTimer;                                           // d4
    float fEventRadius;                                                 // d8
    bool bFlagCompleted;                                                // dc
    NiPoint3 EventCenter;                                               // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // f0
    NiPointer<NiAVObject> spDebugGeometry;                              // 108
};

// src: PC_PDB_2019 0x140f5a770
void SpectatorPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    uint64_t ipathTimeDelta = 0;
    apLoadGameBuffer->LoadDataEndian(&ipathTimeDelta, sizeof(ipathTimeDelta), sizeof(ipathTimeDelta));
    iLastPathRequestTime = DAT_145b5b6d8 - ipathTimeDelta;
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&fConversationTimer, sizeof(fConversationTimer), sizeof(fConversationTimer));
    apLoadGameBuffer->LoadDataEndian(&fEventRadius, sizeof(fEventRadius), sizeof(fEventRadius));
    apLoadGameBuffer->LoadDataEndian(&bFlagCompleted, sizeof(bFlagCompleted), sizeof(bFlagCompleted));
    apLoadGameBuffer->LoadDataEndian(&EventCenter, sizeof(EventCenter), sizeof(float));
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>& threats = ThreatInfoList;
    threats.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        threats[i].LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140f5a770

// @f4 0x140f5aed0
// <lambda_eca431858e64a07de48fbf184d9ecfd4>::operator()   aiprocess.h:1380
namespace f4m_140f5aee0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_eca43185_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f5aee0

// @f4 0x140f5af00
// <lambda_229cad4f175998012d459f10f2e704f2>::operator()   aiprocess.h:1395
namespace f4m_140f5af10 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_229cad4f_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140f5af10

// @f4 0x140f5af30
// <lambda_8d400b936eb1128ae5f46b92a4dd2095>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5af40 {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool lambda_8d400b93_op_call(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::lambda_8d400b93_op_call(ObjectReference* const& entry) const
{
    if (entry)
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->registry, entry, group);
    return false;
}
}   // namespace f4m_140f5af40

// @f4 0x140f5afb0
// <lambda_614ed734bb5fac32845998c1b395fe16>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5afc0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_614ed734_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5afc0

// @f4 0x140f5b040
// <lambda_77a797ea2ab82d3e26d844c5b722fd5d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5b050 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_77a797ea_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f5b050

// @f4 0x140f5b060
// <lambda_77a797ea2ab82d3e26d844c5b722fd5d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5b070 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_77a797ea(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f5b070

// @f4 0x140f5b0b0
// <lambda_a10e5c3e4c3ac548587524504b64d5f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5b0c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f5b0c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f5b0c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f5b0c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140f5b0c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a10e5c3e_op_call(void* context, Entry140f5b0c0** item)
{
    EntryManager140f5b0c0* manager = DAT_1438ccfd0;
    Entry140f5b0c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f5b0c0

// @f4 0x140f5b100
// <lambda_a10e5c3e4c3ac548587524504b64d5f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5b110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a10e5c3e(ManagedObject* const& object)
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
}   // namespace f4m_140f5b110

// @f4 0x140f5b1e0
// <lambda_fc80deaa070918721c12393cf7019e2e>::operator()   aiprocess.h:1441
namespace f4m_140f5b1f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fc80deaa_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f5b1f0

// @f4 0x140f5b220
// <lambda_d313f739d3d5d4d250b50aea3e7ae694>::operator()   aiprocess.h:1453
namespace f4m_140f5b230 {
void BSTArray_Add_3(void* apArg1);

int lambda_d313f739_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140f5b230

// @f4 0x140f5b260
// <lambda_2397d674d044ceb6f8fccb88e8df1754>::operator()   aiprocess.h:1441
namespace f4m_140f5b270 {
struct Form_140f5b270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f5b270
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140f5b270** form);

struct Functor_140f5b270
{
    const uint8_t* formType;
    Collector_140f5b270** collector;

    uint32_t operator()(Form_140f5b270** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_2397d674_op_call(Functor_140f5b270* self, Form_140f5b270** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f5b270

// @f4 0x140f5b290
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_140f5b2a0 {
void BSTArray_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_ctor(void* apArg1, int apArg2, int apArg3)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_InitialSetup(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_140f5b2a0

// @f4 0x140f5b390
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::~BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f5b3a0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140f5b3a0

// @f4 0x140f5b3c0
// SpectatorThreatInfo::operator=
namespace f4m_140f5b3d0 {
struct FUN_140f5b3d0_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_140f5b3d0_Record {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad;
    uint64_t d;
    uint32_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint8_t l;
    uint8_t m;
    uint8_t pad2[2];
    FUN_140f5b3d0_RefObject* object;
};

// Copy assignment: copies every field and replaces the held reference, releasing the previous object.
FUN_140f5b3d0_Record* SpectatorThreatInfo_op_assign(FUN_140f5b3d0_Record* record, const FUN_140f5b3d0_Record* other)
{
    record->a = other->a;
    record->b = other->b;
    record->c = other->c;
    record->d = other->d;
    record->e = other->e;
    record->f = other->f;
    record->g = other->g;
    record->h = other->h;
    record->i = other->i;
    record->j = other->j;
    record->k = other->k;
    record->l = other->l;
    record->m = other->m;
    FUN_140f5b3d0_RefObject* previous = record->object;
    FUN_140f5b3d0_RefObject* incoming = other->object;
    if (previous != incoming) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        record->object = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->Destroy();
        }
    }
    return record;
}
}   // namespace f4m_140f5b3d0

// @f4 0x140f5b480
// SpectatorPackage::`scalar deleting destructor'
namespace f4m_140f5b490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SpectatorPackage;

void SpectatorPackage_dtor(SpectatorPackage* object);  // SpectatorPackage's destructor

// src: RTTI (slot 0 of SpectatorPackage's vtable, .?AVSpectatorPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpectatorPackage* object, unsigned int flags)
{
    SpectatorPackage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f5b490

// @f4 0x140f5b4e0
// SpectatorThreatInfo::`scalar deleting destructor'
namespace f4m_140f5b4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SpectatorThreatInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SpectatorThreatInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SpectatorThreatInfo_dtor(apArg1, apArg2);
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
}   // namespace f4m_140f5b4f0

// @f4 0x140f5b540
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f5b550 {
// src: PC_PDB_2019 0x140f5b550
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::Clear(bool abFreeMemory)

extern "C" void BSTArrayHeapAllocator_Deallocate(void*) throw();

typedef void (*VFn1)(void*, void*) throw();
typedef void (*VFn0)(void*) throw();

struct NestedObj { void** vft; };

struct CountedObj
{
    void** vft;              // +0x00
    volatile long ref;       // +0x08
    char pad0[0x1c];         // +0x0c .. +0x27
    NestedObj* nested;       // +0x28
};

class SpectatorThreatInfo
{
public:
    char pad[0x38];          // +0x00 .. +0x37
    CountedObj* ptr;         // +0x38

    void release()
    {
        CountedObj* p1 = ptr;
        if (p1)
        {
            NestedObj* n = p1->nested;
            if (n)
            {
                void** vft = n->vft;
                ((VFn1)vft[0x1e8 / 8])(n, p1);
            }
            CountedObj* p2 = ptr;
            if (p2)
            {
                ptr = 0;
                if (_InterlockedDecrement(&p2->ref) == 0)
                {
                    void** vft = p2->vft;
                    ((VFn0)vft[1])(p2);
                }
            }
        }
        CountedObj* p3 = ptr;
        if (p3)
        {
            long r = _InterlockedDecrement(&p3->ref);
            if (r == 0)
            {
                void** vft = p3->vft;
                ((VFn0)vft[1])(p3);
            }
        }
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    SpectatorThreatInfo* data = (SpectatorThreatInfo*)this->data;
    if (data)
    {
        unsigned int count = this->size;
        if (count)
        {
            SpectatorThreatInfo* p = data;
            size_t i = count;
            do {
                p->release();
                ++p;
            } while (--i);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        this->size = 0;
    }
}
}   // namespace f4m_140f5b550

// @f4 0x140f5b5f0
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140f5b600 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern NiPoint3 NiPoint3_ZERO;
class NiAVObject;
class SpectatorThreatInfo {
    unsigned hSource, hTarget, eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiAVObject* spDebugGeometry;
public:
    SpectatorThreatInfo()
        : hSource(0), hTarget(0), eThreatLevel(0), iLastPerceivedTime(0), fRadius(1.0f),
          LastKnownPosSource(NiPoint3_ZERO), LastKnownPosTarget(NiPoint3_ZERO),
          bHasSource(false), bHasTarget(false), spDebugGeometry(0) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x140f5b600
void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpectatorThreatInfo* next = static_cast<SpectatorThreatInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SpectatorThreatInfo;
}
}   // namespace f4m_140f5b600

// @f4 0x140f5b7a0
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f5b7b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 64);
}
}   // namespace f4m_140f5b7b0

// @f4 0x140f5b7e0
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140f5b7f0 {
extern "C" void* DAT_142c4a948;
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems(void* self, uint32_t index, uint32_t count);

struct Array_140f5b7f0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" bool BSTArray_InitialSetup(Array_140f5b7f0* self, uint32_t newSize, uint32_t fillCount)
{
    uint32_t maxCount = (newSize > fillCount) ? newSize : fillCount;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, maxCount, 0x40);
    if (ok && fillCount != 0) {
        BSTArray_ConstructDefaultItems(self, 0, fillCount);
        self->size = fillCount;
    }
    return ok;
}
}   // namespace f4m_140f5b7f0

// @f4 0x140f5b870
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f5b880 {
struct SpectatorThreatInfo;  // SpectatorThreatInfo

// BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>
struct SpectatorThreatInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpectatorThreatInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(SpectatorThreatInfo) */);
}
}   // namespace f4m_140f5b880

// @f4 0x140f5b8b0
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f5b8c0 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x40);
    base->size -= count;
}
}   // namespace f4m_140f5b8c0

// @f4 0x140f5b930
// BSTArray<Actor *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140f5b940 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140f5b940

// @f4 0x140f5b990
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f5b9a0 {
inline bool Release(volatile long* v)
{
    long count = _InterlockedExchangeAdd(v, -1) - 1;
    return count == 0;
}

class Attachment_140f5b9a0
{
public:
    void Detach();      // vtable slot 61 (+0x1e8) - declared as virtual below
};

class Handle_140f5b9a0;

class Attachable_140f5b9a0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Detach(Handle_140f5b9a0* handle);      // 0x1e8
};

class Handle_140f5b9a0;

class Handle_140f5b9a0
{
public:
    virtual ~Handle_140f5b9a0();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
    char pad0c[0x28 - 0xc];
    Attachable_140f5b9a0* target;   // 0x28
};

struct HandlePtr_140f5b9a0
{
    Handle_140f5b9a0* handle;

    ~HandlePtr_140f5b9a0() throw()
    {
        Handle_140f5b9a0* p = handle;
        if (p && Release(&p->refCount))
            p->DeleteThis();
    }
    HandlePtr_140f5b9a0& operator=(Handle_140f5b9a0* rhs) throw()
    {
        if (handle != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            Handle_140f5b9a0* old = handle;
            handle = rhs;
            if (old && Release(&old->refCount))
                old->DeleteThis();
        }
        return *this;
    }
    void Reset() throw()
    {
        Handle_140f5b9a0* old = handle;
        if (old)
        {
            handle = 0;
            if (Release(&old->refCount))
                old->DeleteThis();
        }
    }
};

struct Slot_140f5b9a0
{
    char pad00[0x38];
    HandlePtr_140f5b9a0 handle;     // 0x38

    ~Slot_140f5b9a0() throw()
    {
        if (handle.handle)
        {
            if (handle.handle->target)
                handle.handle->target->Detach(handle.handle);
            handle = 0;
        }
    }
};

bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

class SlotArray_140f5b9a0
{
public:
    bool BSTArray_SetSize(uint32_t newSize);
    void BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count);     // ConstructItems
    void BSTArray_DestructItems(uint32_t index, uint32_t count);     // DestructItems

    Slot_140f5b9a0* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

bool SlotArray_140f5b9a0::BSTArray_SetSize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            Slot_140f5b9a0* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    item->~Slot_140f5b9a0();
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (newSize == cur)
        {
            ok = true;
        }
        else if (newSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(Slot_140f5b9a0));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, cur, 0, 0, sizeof(Slot_140f5b9a0));
            if (ok)
                BSTArray_ConstructDefaultItems(size, newSize - size);
        }
        else if (newSize < cur)
        {
            BSTArray_DestructItems(newSize, cur - newSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems(cur, newSize - cur);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140f5b9a0

// @f4 0x142ab2250
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab2260 {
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
}   // namespace f4m_142ab2260

// @f4 0x142ab2280
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab2290 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab2290

// @f4 0x142ab2290
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab22a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab22a0

// @f4 0x142ab22a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab22b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab22b0

// @f4 0x142ab22b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab22c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab22c0

// @f4 0x142ab22c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab22d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab22d0

// @f4 0x142ab22d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab22e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab22e0

// @f4 0x142ab22e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab22f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab22f0

// @f4 0x142ab22f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab2300 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab2300

// @f4 0x142ab2310
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab2320 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab2320

// @f4 0x142ab2330
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab2340 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab2340

// @f4 0x142ab23a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab23b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab23b0

// @f4 0x142ab23c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab23d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab23d0

// @f4 0x142ab23e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab23f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab23f0

// @f4 0x142ab2400
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab2410 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab2410

// @f4 0x142ab2420
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab2430 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab2430

// @f4 0x142ab2440
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab2450 {
// Static initializer: fills the global point at vBS2HkScaleSC_f with the scalar at fBS2HkScaleSC_f in all three components.

extern float fBS2HkScaleSC_f;
extern NiPoint3 vBS2HkScaleSC_f;

void bhkConvert_init_vBS2HkScaleSC()
{
	float value = fBS2HkScaleSC_f;
	vBS2HkScaleSC_f.x = value;
	vBS2HkScaleSC_f.y = value;
	vBS2HkScaleSC_f.z = value;
}
}   // namespace f4m_142ab2450

// @f4 0x142ab2470
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab2480 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad47f4;
extern float DAT_145ad47f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad47f4 = fHk2BSScaleSC;
    DAT_145ad47f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab2480

// @f4 0x142be6980
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6990 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be6990

// @f4 0x142be69e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be69f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be69f0

// @f4 0x142be69f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be6a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6a00

// @f4 0x142be6a00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6a10

// @f4 0x142be6a10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be6a20

// @f4 0x142be6a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be6a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be6a30

// @f4 0x142be6a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be6a40
