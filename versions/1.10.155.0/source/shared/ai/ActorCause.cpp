#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140699810
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140699820 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140699820

// @f4 0x140699860
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140699870 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140699870

// @f4 0x1406998b0
// ActorCause::ActorCause   actorcause.cpp:37
namespace f4m_1406998c0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_145a01360;
extern uint32_t DAT_145a01384;
extern uint32_t DAT_145a01390;
extern BSTArrayHeapAllocator DAT_145a01388;
extern BSTArrayBase DAT_145a01398;

struct Effect_1406998c0
{
    uint32_t unk00;
    float x;
    float y;
    float z;
    uint32_t index;
    uint32_t unk14;
};

Effect_1406998c0* ActorCause_ctor(Effect_1406998c0* effect)
{
    effect->unk00 = 0;
    effect->x = NiPoint3_ZERO;
    effect->y = DAT_145c08da4;
    (&effect->z)[0] = DAT_145c08da8;
    effect->unk14 = 0;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&DAT_145a01384, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    effect->index = DAT_145a01360++;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a01388);
    uint32_t slotIndex = DAT_145a01398.AddUninitialized(functor, DAT_145a01390, 8);
    if (slotIndex != (uint32_t)-1) {
        Effect_1406998c0** elements = (Effect_1406998c0**)DAT_145a01388.data;
        Effect_1406998c0** slot = &elements[slotIndex];
        if (slot != 0) {
            *slot = effect;
        }
    }
    _mm_mfence();
    _InterlockedExchange((long*)&DAT_145a01384, 0);
    return effect;
}
}   // namespace f4m_1406998c0

// @f4 0x1406999c0
// ActorCause::~ActorCause   actorcause.cpp:46
namespace f4m_1406999d0 {
struct TrackedProcedure
{
    void* dispatch;
    void* registration;
    int32_t registrationIndex;
};

struct ProcedureSettings
{
    uint8_t settingsHeader[0x360];
    uint32_t flags;

    bool ExcludeUnregistered() const
    {
        return (flags >> 1) & 1;
    }
};

extern ProcedureSettings* pSaveLoadGame;
extern volatile long DAT_145a01384;
extern TrackedProcedure** DAT_145a01388;
extern uint32_t DAT_145a01398;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
void BSTArrayBase_MoveItems(uint32_t* count, void* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ActorCause_dtor(TrackedProcedure* procedure)
{
    if (pSaveLoadGame->ExcludeUnregistered() && procedure->registrationIndex == -1)
        return;

    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&DAT_145a01384, 1, 0))
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t found = uint32_t(-1);
    const uint32_t count = DAT_145a01398;
    uint32_t index = 0;
    if (count)
    {
        TrackedProcedure** entries = DAT_145a01388;
        TrackedProcedure** cursor = entries;
        do
        {
            if (found != uint32_t(-1))
                break;
            if (*cursor == procedure)
                found = index;
            ++cursor;
            ++index;
        } while (index < count);

        if (found != uint32_t(-1))
        {
            const uint32_t available = count - found - 1;
            const uint32_t moveCount = available < 1 ? available : 1;
            BSTArrayBase_MoveItems(&DAT_145a01398, entries, found, count - moveCount,
                          moveCount, sizeof(*entries));
            --DAT_145a01398;
        }
    }

    _mm_mfence();
    _InterlockedExchange(&DAT_145a01384, 0);
}
}   // namespace f4m_1406999d0

// @f4 0x140699ad0
// ActorCause::ActorCause   actorcause.cpp:68
namespace f4m_140699ae0 {
union Bits_140699ae0 {
    uint32_t integer;   
    float number;       
};

struct Result_140699ae0 {
    uint32_t state;             
    Bits_140699ae0 first;       
    Bits_140699ae0 second;      
    Bits_140699ae0 third;       
    uint32_t token;             
    uint32_t count;             
};

struct Source_140699ae0 {
    uint8_t unk00[0xd0];        
    uint32_t first;             
    uint32_t second;            
    uint32_t third;             
};

extern uint32_t DAT_145a01384;
extern BSTArrayHeapAllocator DAT_145a01388;
extern uint32_t DAT_145a01390;
extern BSTArrayBase DAT_145a01398;
extern uint32_t DAT_145a01360;
extern uint32_t BSUntypedPointerHandle_hNull;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint32_t* Actor_GetActorHandle(Source_140699ae0* source, uint32_t* out);

Result_140699ae0* ActorCause_ctor_2(Result_140699ae0* output, Source_140699ae0* source)
{
    uint32_t zero = 0;
    output->state = zero;
    uint32_t scratch;

    if (source != 0) {
        output->first.integer = source->first;
        output->second.integer = source->second;
        output->third.integer = source->third;
        output->state = *Actor_GetActorHandle(source, &scratch);
    } else {
        output->first.number = NiPoint3_ZERO;
        output->second.number = DAT_145c08da4;
        output->third.number = DAT_145c08da8;
        output->state = BSUntypedPointerHandle_hNull;
    }

    output->count = zero;

    uint32_t spins = zero;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_145a01384), 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t token = DAT_145a01360;
    output->token = token;
    uint32_t capacity = DAT_145a01390;
    ++DAT_145a01360;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a01388);
    uint32_t index = DAT_145a01398.AddUninitialized(functor, capacity, 8);

    if (index != 0xFFFFFFFF) {
        void** items = static_cast<void**>(DAT_145a01388.data);
        void** slot = &items[index];
        if (slot != 0)
            *slot = output;
    }

    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&DAT_145a01384), zero);
    return output;
}
}   // namespace f4m_140699ae0

// @f4 0x140699c20
// ActorCause::IsValid   actorcause.cpp:90
namespace f4m_140699c30 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;

class Actor;
template <class T, class Handle> class BSPointerHandle : public Handle {};

struct HandleEntry
{
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T, UntypedHandle>& handle)
    {
        bool valid = false;
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class ActorCause
{
public:
    bool IsValid();
private:
    BSPointerHandle<Actor, UntypedHandle> actorHandle;
};

// src: PC_PDB_2019 0x140699c30
bool ActorCause::IsValid()
{
    return BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(actorHandle);
}
}   // namespace f4m_140699c30

// @f4 0x140699c70
// ActorCause::Invalidate   actorcause.cpp:116
namespace f4m_140699c80 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
};

extern unsigned int BSUntypedPointerHandle_hNull;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void ActorCause_Invalidate(Object* apThis)
{
	unsigned int v0 = BSUntypedPointerHandle_hNull;
	apThis->u0 = v0;
	apThis->f4 = NiPoint3_ZERO;
	apThis->f8 = DAT_145c08da4;
	float v1 = DAT_145c08da8;
	apThis->fc = v1;
}
}   // namespace f4m_140699c80

// @f4 0x140699cb0
// ActorCause::DecRefCount   actorcause.cpp:135
namespace f4m_140699cc0 {
extern "C" void ActorCause_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140699cc0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void ActorCause_DecRefCount(Cls_140699cc0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        ActorCause_dtor(self);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140699cc0

// @f4 0x140699e10
// ActorCause::ClearActor   actorcause.cpp:97
namespace f4m_140699e20 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    uint32_t iBits;
};

// src: PC_PDB_2019
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (only the member this function calls)
class Actor {
public:
    ActorHandle GetActorHandle();
};

// The object a handle entry points to; the upper bits of its reference count hold its handle index.
// Field name is a guess (BSHandleRefObject).
struct HandleRefObject {
    void* vtable;
    uint32_t uiRefCount;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry {
    uint32_t uiBits;
    HandleRefObject* pObject;
};

// src: PC_PDB_2019 (class ActorCause, 24 bytes)
class ActorCause {
public:
    static void ClearActor(Actor* apActor);

    ActorHandle hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>, the array's iterator, returned by value)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

// The engine's array template (only what this function uses).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Guess (not the original form, see the give-up note): begin() written so the iterator stays in memory.
    BSTArrayIterator<T> begin() { BSTArrayIterator<T> kIter(0); kIter = BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); return kIter; }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes)
struct BSNonReentrantSpinLock {
    void Lock() {
        uint32_t uiSpins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
};

extern BSNonReentrantSpinLock DAT_145a01384;   // ActorCause kCauseLock
extern BSTArray<ActorCause*, BSTArrayHeapAllocator> DAT_145a01388;     // ActorCause kCauseList
extern HandleEntry BSPointerHandleManager_HandleEntries[];            // handle manager entries
extern ActorHandle BSUntypedPointerHandle_hNull;              // the invalid handle
extern NiPoint3 NiPoint3_ZERO;                 // NiPoint3 zero

// The handle manager's inline check that a handle still names a live object (name is a guess; the bool it
// returns shows as sete/test in the target).
static inline bool IsHandleValid(const ActorHandle& ahHandle)
{
    const uint32_t uiIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& kEntry = BSPointerHandleManager_HandleEntries[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((ahHandle.iBits ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (kEntry.pObject->uiRefCount >> 11) == uiIndex;
}

// src: PC_PDB_2019 0x140699e20
void ActorCause::ClearActor(Actor* apActor)
{
    ActorHandle ahActor = apActor->GetActorHandle();
    DAT_145a01384.Lock();
    for (ActorCause* pCause : DAT_145a01388) {
        if (IsHandleValid(pCause->hActor) && pCause->hActor.iBits == ahActor.iBits) {
            pCause->hActor = BSUntypedPointerHandle_hNull;
            pCause->kOrigin.x = NiPoint3_ZERO.x;
            pCause->kOrigin.y = NiPoint3_ZERO.y;
            pCause->kOrigin.z = NiPoint3_ZERO.z;
        }
    }
    DAT_145a01384.Unlock();
}
}   // namespace f4m_140699e20

// @f4 0x140699f50
// ActorCause::SaveGame   actorcause.cpp:160
namespace f4m_140699f60 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ActorHandle hActor;         // 00
    NiPoint3 kOrigin;           // 04
    int32_t iActorCauseID;      // 10
    int32_t iRefCount;          // 14
};

// src: PC_PDB_2019 0x140699f60
void ActorCause::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(kOrigin);
    apSaveGameBuffer->Write(iActorCauseID);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
}
}   // namespace f4m_140699f60

// @f4 0x14069a070
// ActorCause::LoadGame   actorcause.cpp:170
namespace f4m_14069a080 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* src);

extern "C" void ActorCause_LoadGame(void* self, void* src)
{
    BGSLoadGameBuffer_LoadDataEndian(src, reinterpret_cast<uint8_t*>(self) + 4, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(src, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
    BGSLoadGameBuffer_LoadFormID(src, self);
}
}   // namespace f4m_14069a080

// @f4 0x14069a0d0
// ActorCause::SaveActorCausesList   actorcause.cpp:180
namespace f4m_14069a0e0 {
// src: PC_PDB_2019 0x14069a0e0
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpin = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
    long lLock;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    template <class T> void SaveData(T aValue)
    {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize)
            ExpandBuffer(uiNewPos);
        *(T*)(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
    void SaveVariableSizedValue(unsigned int auiValue);
protected:
    void ExpandBuffer(unsigned int auiNewSize);
public:
    char* pBuffer;              // +0x08
    unsigned int uiBufferSize;  // +0x10
    unsigned int uiPosition;    // +0x14
};

class ActorCause;
struct CauseList_14069a0e0
{
    ActorCause** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

extern unsigned int DAT_145a01360;            // ActorCause::iActorCauseIDCounter
extern BSNonReentrantSpinLock DAT_145a01384;  // ActorCause::kCauseLock
extern CauseList_14069a0e0 DAT_145a01388;     // ActorCause::kCauseList

class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    static void SaveActorCausesList(BGSSaveGameBuffer* apSaveGameBuffer);
};

void ActorCause::SaveActorCausesList(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(DAT_145a01360);
    DAT_145a01384.Lock();
    unsigned int uiCount = DAT_145a01388.uiSize;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        DAT_145a01388.pData[i]->SaveGame(apSaveGameBuffer);
    DAT_145a01384.Unlock();
}
}   // namespace f4m_14069a0e0

// @f4 0x14069a1a0
// ActorCause::LoadActorCausesList   actorcause.cpp:191
namespace f4m_14069a1b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_14069a1b0;

struct Object_14069a1b0
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0xb];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a01360[];
void* BGSLoadGameBuffer_LoadFormID(void*, Object_14069a1b0*);
Object_14069a1b0* ActorCause_ctor(void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

class ActorCause
{
public:
    static void LoadActorCausesList(void* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14069a1b0
void ActorCause::LoadActorCausesList(void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, DAT_145a01360, 4, 4);
    int result2 = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (result2 != 0)
    {
        unsigned __int64 cur = (unsigned int)result2;
        do
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0);
            Object_14069a1b0* value8;
            if (result4 != 0)
            {
                Object_14069a1b0* result5 = (Object_14069a1b0*)ActorCause_ctor(result4);
                value8 = result5;
            }
            else
            {
                value8 = 0;
            }
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value8->m4, 4 + 8, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value8->m10, 4, 4);
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, value8);
            cur = cur - 1;
        } while ((cur) != 0);
    }
}
}   // namespace f4m_14069a1b0

// @f4 0x14069a280
// ActorCause::InitLoadActorCausesList   actorcause.cpp:202
namespace f4m_14069a290 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class MemoryManager;
class BGSLoadGameBuffer;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

class ActorCause {
public:
  ~ActorCause() throw();
  static void operator delete(void *apMem) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), apMem, false);
  }
  static void InitLoadActorCausesList(BGSLoadGameBuffer *);

  unsigned int hActor;
  float kOrigin[3];
  int iActorCauseID;
  int iRefCount;
};

struct CauseIterator {
  ActorCause **current;
  explicit CauseIterator(unsigned index);
  CauseIterator(const CauseIterator &rhs) : current(rhs.current) {}
  ~CauseIterator() {}
  CauseIterator &operator=(const CauseIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const CauseIterator &rhs) const { return current != rhs.current; }
};
extern long DAT_145a01384;
struct CauseArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ActorCause **data() const { return static_cast<ActorCause **>(allocator.data); }
};
extern CauseArray DAT_145a01388;
inline CauseIterator::CauseIterator(unsigned index) {
  current = !DAT_145a01388.count.size ? 0 : DAT_145a01388.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct RemoveUnused {
  VisitAction operator()(ActorCause *&apCause, bool &remove) const {
    ActorCause *pCause = apCause;
    if (pCause->iRefCount <= 0) {
      pCause->iActorCauseID = -1;
      delete pCause;
      remove = true;
    } else {
      remove = false;
    }
    return ContinueVisit;
  }
};

// src: PC_PDB_2019 0x14069a290
void ActorCause::InitLoadActorCausesList(BGSLoadGameBuffer *) {
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&DAT_145a01384, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  RemoveUnused visit;
  VisitAction action = ContinueVisit;
  CauseIterator it(0);
  while (it != CauseIterator(DAT_145a01388.count.size) && action == ContinueVisit) {
    bool remove;
    action = visit(*it.current, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(it.current - DAT_145a01388.data());
      unsigned remaining = DAT_145a01388.count.size - index - 1;
      unsigned moved = remaining < 1 ? remaining : 1;
      DAT_145a01388.count.MoveItems(DAT_145a01388.data(), index, DAT_145a01388.count.size - moved, moved,
                                    sizeof(ActorCause *));
      --DAT_145a01388.count.size;
      it = CauseIterator(index);
    } else {
      ++it.current;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&DAT_145a01384, 0);
}
}   // namespace f4m_14069a290

// @f4 0x14069a410
// ActorCause::RevertActorCausesList   actorcause.cpp:225
namespace f4m_14069a420 {
extern "C" {
    void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
}

extern "C" {
    extern BSTArrayHeapAllocator DAT_145a01388;
    extern uint32_t DAT_145a01398;
}

void ActorCause_RevertActorCausesList()
{
    if (DAT_145a01388.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&DAT_145a01388);
        DAT_145a01398 = 0;
    }
}
}   // namespace f4m_14069a420

// @f4 0x14069a440
// <lambda_f3fb1d81a7ef141fc13b5eaf545e9b31>::operator()   actorcause.cpp:204
namespace f4m_14069a450 {
struct Arg1;
struct Arg2;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned char u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void ActorCause_dtor(Arg1*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int lambda_f3fb1d81_op_call(void*, Arg1* apArg1, Arg2* apArg2)
{
	if ((int)apArg1->u14 <= 0)
	{
	apArg1->u10 = 0xffffffff;
	ActorCause_dtor(apArg1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	apArg2->u0 = 1;
	return 1;
	}
	apArg2->u0 = 0;
	return 1;
}
}   // namespace f4m_14069a450

// @f4 0x14069a500
// <lambda_24b066c4b2b1da7f0131f6cdc0ca13da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14069a510 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_24b066c4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14069a510

// @f4 0x14069a580
// <lambda_d476b42e025754c044794cdeacc89db0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14069a590 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d476b42e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14069a590

// @f4 0x14069a610
// <lambda_3136a55ae59cc14f5253e68fc629ea37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14069a620 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_3136a55a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14069a620

// @f4 0x14069a630
// <lambda_3136a55ae59cc14f5253e68fc629ea37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14069a640 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3136a55a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14069a640

// @f4 0x14069a680
// <lambda_e748ae030ee8db09c0823333ee9f37a3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14069a690 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_e748ae03_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14069a690

// @f4 0x14069a6d0
// <lambda_e748ae030ee8db09c0823333ee9f37a3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14069a6e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e748ae03(ManagedObject* const& object)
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
}   // namespace f4m_14069a6e0

// @f4 0x14069a730
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_f3fb1d81a7ef141fc13b5eaf545e9b31> >   bstarray.h:648
namespace f4m_14069a740 {
extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void ActorCause_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct ActorCause_14069a740 {
    uint8_t pad00[0x10];
    int32_t iField10;
    int32_t iRefCount;
};

struct Array_14069a740 : public BSTArrayHeapAllocator, public BSTArrayBase {
    ActorCause_14069a740** Data() const { return static_cast<ActorCause_14069a740**>(data); }

    ActorCause_14069a740** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(ActorCause_14069a740*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    ActorCause_14069a740** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(ActorCause_14069a740*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_14069a740 {
    ActorCause_14069a740** ptr;
    EndIter_14069a740(const Array_14069a740* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_14069a740() {}
};

// Iterates actor causes and destroys and removes unreferenced entries.
// src: PC_PDB_2019 0x14069a740
void Array_14069a740::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    ActorCause_14069a740** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_14069a740(this).ptr && result == 1) {
        ActorCause_14069a740* p = *it;
        if (p->iRefCount <= 0) {
            p->iField10 = -1;
            ActorCause_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14069a740

// @f4 0x14069a8e0
// Find<ActorCause *,ArrayEqualFunctor<ActorCause *,ActorCause *>,BSTArrayHeapAllocator,ActorCause *>   bstarrayalg.h:197
namespace f4m_14069a8f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14069a8f0

// @f4 0x14069a930
// Find<ActorCause *,BSTArrayHeapAllocator,ActorCause *>   bstarrayalg.h:220
namespace f4m_14069a940 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14069a940

// @f4 0x14069a980
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::BSTArray<ActorCause *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14069a990 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14069a990

// @f4 0x14069a9e0
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::~BSTArray<ActorCause *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14069a9f0 {
struct ActorCause;  // ActorCause
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ActorCausePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14069a9f0

// @f4 0x14069aab0
// ActorCause::`scalar deleting destructor'
namespace f4m_14069aac0 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

void ActorCause_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, void* state);
void MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);

// Notifies the object, then optionally registers it with the guarded pool;
// hands back the same pointer.
void* ActorCause_scalar_deleting_destructor(void* self, unsigned int flags)
{
    ActorCause_dtor(self);

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14069aac0

// @f4 0x14069ab10
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14069ab20 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14069ab20

// @f4 0x14069ab70
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14069ab80 {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorCausePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActorCause*));
}
}   // namespace f4m_14069ab80

// @f4 0x14069abf0
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14069ac00 {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ActorCausePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14069ac00

// @f4 0x14069ac20
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14069ac30 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14069ac30

// @f4 0x14069ac30
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14069ac40 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14069ac40

// @f4 0x14069ac40
// ActorCause::GetRefCount   actorcause.h:55
namespace f4m_14069ac50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14069ac50 {
    uint8_t unknown0[20];
    int value;
};

// Reads the value through argument 1.
int ActorCause_GetRefCount(Owner_14069ac50* p) { return p->value; }
}   // namespace f4m_14069ac50

// @f4 0x14069ac50
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14069ac60 {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ActorCausePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(ActorCause*));
}
}   // namespace f4m_14069ac60

// @f4 0x14069ac80
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14069ac90 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14069ac90

// @f4 0x14069ace0
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14069acf0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14069acf0

// @f4 0x14069ad80
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14069ad90 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14069ad90

// @f4 0x14069ae10
// BSTArray<ActorCause *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14069ae20 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14069ae20

// @f4 0x142a553e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a553f0 {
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
}   // namespace f4m_142a553f0

// @f4 0x142a55410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a55420 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a55420

// @f4 0x142a55420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a55430 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a55430

// @f4 0x142a55430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a55440 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a55440

// @f4 0x142a55440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a55450 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a55450

// @f4 0x142a55450
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a55460 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a55460

// @f4 0x142a55470
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a55480 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a55480

// @f4 0x142a55490
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a554a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a554a0

// @f4 0x142a554a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a554b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a554b0

// @f4 0x142a554c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a554d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a554d0

// @f4 0x142a554e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a554f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a554f0

// @f4 0x142a55500
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a55510 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a55510

// @f4 0x142a55520
// `anonymous namespace'::`dynamic initializer for 'kCauseList''   actorcause.cpp:32
namespace f4m_142a55530 {
extern unsigned char DAT_145a01388[];
extern unsigned char DAT_145a01398[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_kCauseList();

void init_kCauseList()
{
    BSTArrayHeapAllocator_ctor(DAT_145a01388);
    BSTArrayBase_ctor(DAT_145a01398);
    atexit_f(destroy_kCauseList);
}
}   // namespace f4m_142a55530

// @f4 0x142a55550
// `anonymous namespace'::`dynamic initializer for 'kCauseLock''   actorcause.cpp:31
namespace f4m_142a55560 {
extern uint8_t destroy_kCauseLock;
void* atexit_f(void*);

void* init_kCauseLock(void) {
    return atexit_f(&destroy_kCauseLock);
}
}   // namespace f4m_142a55560

// @f4 0x142a55560
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a55570 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a013b4;
extern float DAT_145a013b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a013b4 = fBS2HkScaleSC_f;
	DAT_145a013b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a55570

// @f4 0x142a55590
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a555a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a013a4;
extern float DAT_145a013a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a013a4 = fHk2BSScaleSC;
	DAT_145a013a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a555a0

// @f4 0x142bb7ed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb7ee0 {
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
void DestroyNiPtrArray_142bb7ee0() {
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
}   // namespace f4m_142bb7ee0

// @f4 0x142bb7f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb7f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb7f40

// @f4 0x142bb7f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb7f50

// @f4 0x142bb7f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb7f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb7f60

// @f4 0x142bb7f60
// `anonymous namespace'::`dynamic atexit destructor for 'kCauseList''
namespace f4m_142bb7f70 {
// A global BSTArray: the shared heap block followed by the element count.
struct GlobalArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern GlobalArray DAT_145a01388;

void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit-time destructor of the global array: destroys the elements, frees the block, then runs the base destructors.
void destroy_kCauseList()
{
    if (DAT_145a01388.data)
    {
        BSTArray_DestructItems(&DAT_145a01388, 0, DAT_145a01388.size);
        DAT_145a01388.Deallocate();
        DAT_145a01388.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a01388);
    BSTArrayHeapAllocator_dtor(&DAT_145a01388);
}
}   // namespace f4m_142bb7f70

// @f4 0x142bb7fc0
// `anonymous namespace'::`dynamic atexit destructor for 'kCauseLock''
namespace f4m_142bb7fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_kCauseLock_2()
{
}
}   // namespace f4m_142bb7fd0
