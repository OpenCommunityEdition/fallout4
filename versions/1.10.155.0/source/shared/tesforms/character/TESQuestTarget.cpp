#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include "MemoryManager.h"
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405fabd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405fabe0 {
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
}   // namespace f4m_1405fabe0

// @f4 0x1405fac20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405fac30 {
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
}   // namespace f4m_1405fac30

// @f4 0x1405fad20
// TESQuestTarget::TESQuestTarget   tesquesttarget.cpp:55
namespace f4m_1405fad30 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1405fad30 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1405fad30() throw() {}
};

class BGSKeyword;

class TESCondition
{
public:
    TESCondition() throw();
    void* pHead;
};

class TESQuestTarget
{
public:
    struct REF_DATA;
    TESQuestTarget() throw();

    uint8_t cFlags;                         // 0x00
    TESCondition objConditions;             // 0x08
    uint32_t uiTargetAlias;                 // 0x10
    BGSKeyword* pKeyword;                   // 0x18
    BSTArray_1405fad30<REF_DATA*> TargetA;  // 0x20
};

// src: PC_PDB_2019 0x1405fad30
TESQuestTarget::TESQuestTarget() throw()
{
    cFlags = 0;
    pKeyword = 0;
}
}   // namespace f4m_1405fad30

// @f4 0x1405fadf0
// TESQuestTarget::Load   tesquesttarget.cpp:113
namespace f4m_1405fae00 {
// The record reader the parser reads from.  src: reasoned name
struct Reader;

// The QSTA record payload the parser fills.  src: reasoned name
// (a four-byte id, a value and a flag)
struct ParsedRecord {
    uint32_t signature;   // 0x00
    uint32_t value;       // 0x04
    uint8_t flag;         // 0x08
    uint8_t pad009[3];    // 0x09
};

// The record the caller receives.  src: reasoned name (call site)
struct Record {
    uint8_t flag;          // 0x00
    uint8_t pad001[0x0f];  // 0x01
    uint32_t value;        // 0x10
    uint32_t pad014;       // 0x14
    uint64_t signature;    // 0x18
};

// The reader's current record id.  src: traced callee
extern "C" unsigned int TESFile_GetTESChunk(Reader* reader);
// Parses the record payload.  src: traced callee
extern "C" void TESFile_GetChunkDataStructStream(Reader* reader, ParsedRecord* parsed);

// Parses a QSTA record into the caller's record structure.
// src: reasoned name (QSTA record parser; 0x41545351 is "QSTA")
void TESQuestTarget_Load(Record* out, Reader* reader)
{
    if (!reader)
        return;

    if (TESFile_GetTESChunk(reader) != 0x41545351)
        return;

    ParsedRecord parsed = {};
    TESFile_GetChunkDataStructStream(reader, &parsed);

    out->flag = parsed.flag;
    out->value = parsed.value;
    out->signature = parsed.signature;
}
}   // namespace f4m_1405fae00

// @f4 0x1405fae60
// TESQuestTarget::InitItem   tesquesttarget.cpp:68
namespace f4m_1405fae70 {
// src: PC_PDB_2019 0x1405fae70
// v3: g_ data names for RTTI (no DAT_ leftovers).

class TESFile;
class BGSKeyword;
class TESForm;

class TESCondition {
public:
	void InitItem(TESForm* apOwner);

	void* pHead;
};

class TESForm {
public:
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int aiFormID);
};

class TESQuestTarget {
public:
	unsigned char cFlags;
	char _pad01[7];
	TESCondition objConditions;
	unsigned int uiTargetAlias;
	char _pad14[4];
	BGSKeyword* pKeyword;

	void InitItem(TESForm* apOwner);
};

extern void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
extern char g_1436cb140;
extern char g_1436cdf48;

void TESQuestTarget::InitItem(TESForm* apOwner)
{
	TESCondition* pCond = &objConditions;
	if (pCond)
		pCond->InitItem(apOwner);

	unsigned int uiid = *reinterpret_cast<unsigned int*>(&pKeyword);
	if (uiid && apOwner) {
		TESFile* pFile = apOwner->GetFile(-1);
		TESForm::AddCompileIndex(uiid, pFile);
		TESForm* pForm = TESForm::GetFormByNumericID(uiid);
		pKeyword = reinterpret_cast<BGSKeyword*>(
			__RTDynamicCast(pForm, 0, &g_1436cb140, &g_1436cdf48, 0));
	}
}
}   // namespace f4m_1405fae70

// @f4 0x1405faef0
// TESQuestTarget::SetConditions   tesquesttarget.cpp:130
namespace f4m_1405faf00 {
// The temporary constructor.  src: traced callee
extern "C" void TESCondition_ctor(void* tmp);

// The temporary destructor.  src: traced callee
extern "C" void TESCondition_dtor(void* tmp);

// The setter.  src: traced callee
extern "C" void TESCondition_Copy(void* self, void* a2, void* a3);

// The temporary object.  src: reasoned name
struct Tmp {
    void* m_pValue;
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[8];
};

// Sets the object, through a temporary when no object is supplied.
// src: reasoned name
void TESQuestTarget_SetConditions(Self* self, void* a2)
{
    if (a2)
    {
        TESCondition_Copy((char*)self + 8, a2, 0);
    }
    else
    {
        Tmp tmp;
        TESCondition_ctor(&tmp);
        TESCondition_Copy((char*)self + 8, &tmp, 0);
        TESCondition_dtor(&tmp);
    }
}
}   // namespace f4m_1405faf00

// @f4 0x1405faf40
// TESQuestTarget::REF_DATA::GetReference   tesquesttarget.cpp:147
namespace f4m_1405faf50 {
class TESObjectREFR;
class HandleManager;

template <unsigned int ID_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle()
    {
        this->handle = 0;
    }

    BSPointerHandle(const BSPointerHandle& other)
    {
        this->handle = other.handle;
    }
};

class BSHandleRefObject
{
public:
    virtual void Destruct(bool freeMemory) {}
    virtual void DeleteThis() {}

    volatile long refCount;
};

inline void ReleaseRefObject(BSHandleRefObject* refObj)
{
    if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
    {
        refObj->DeleteThis();
    }
}

struct PtrHolder { TESObjectREFR* p; };

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

class TESObjectREFR
{
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject refObject;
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
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;

    bool IsDeleted() const
    {
        return (formFlags >> 5) & 1;
    }
};

template <class T>
class NiPointer
{
public:
    T* ptr;

    NiPointer() : ptr(0) {}

    void Release()
    {
        if (ptr)
        {
            BSHandleRefObject* refObj = &ptr->refObject;
            if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
            {
                refObj->DeleteThis();
            }
        }
    }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& outPtr);
};

class TESQuestTarget
{
public:
    struct REF_DATA
    {
        uint64_t teleportPath00;
        uint64_t teleportPath08;
        uint64_t teleportPath10;
        uint64_t teleportPath18;
        uint64_t teleportPath20;
        uint64_t teleportPath28;
        uint64_t teleportPath30;
        uint64_t teleportPath38;
        uint64_t teleportPath40;
        uint64_t teleportPath48;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
        void* spPathMessageQueue;
        bool ForceRebuildQueued;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;
    };
};

// src: PC_PDB_2019 0x1405faf50
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESQuestTarget::REF_DATA::GetReference(bool abAllowPickUpActor) const
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result = hReference;
    if (abAllowPickUpActor)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(result, spref);
        PtrHolder holder;
        holder.p = spref.ptr;
        if (holder.p)
        {
            if (holder.p->IsDeleted())
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hactor = holder.p->extraList->GetContainerReferenceHandle();
                NiPointer<TESObjectREFR> spActor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spActor);
                if (spActor.ptr)
                {
                    spActor.Release();
                    result = hactor;
                    holder.p = spref.ptr;
                }
            }
            ReleaseRefObject(&holder.p->refObject);
        }
    }
    return result;
}
}   // namespace f4m_1405faf50

// @f4 0x1405fb030
// TESQuestTarget::REF_DATA::GetTrackingRef   tesquesttarget.cpp:168
namespace f4m_1405fb040 {
// src: PC_PDB_2019 0x1405fb040

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    uint32_t handleBits;
};

class TESObjectREFR;

template <class T, class Untyped>
class BSPointerHandle : public Untyped {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_hNull;

template <int IndexBits, int AgeBits>
inline BSUntypedPointerHandle<IndexBits, AgeBits>::BSUntypedPointerHandle()
    : handleBits(BSUntypedPointerHandle_hNull.handleBits)
{
}

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

struct TeleportDoor {
    TESObjectREFR* door;
};

struct TeleportPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator doorsAlloc;
    BSTArrayBase doorsBase;

    uint32_t GetDoorCount() const { return doorsBase.size; }
    TeleportDoor& GetDoor(uint32_t index) const {
        return static_cast<TeleportDoor*>(doorsAlloc.data)[index];
    }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        ObjectRefHandle GetReference(bool aAllowTeleport) const;
        ObjectRefHandle GetTrackingRef() const;

        TeleportPath _TeleportPath;
    };
};

ObjectRefHandle TESQuestTarget::REF_DATA::GetTrackingRef() const
{
    ObjectRefHandle result;
    if (_TeleportPath.GetDoorCount() > 0) {
        if (_TeleportPath.GetDoor(0).door) {
            result = _TeleportPath.GetDoor(0).door->GetHandle();
        } else {
            result = BSUntypedPointerHandle_hNull;
        }
    } else {
        result = GetReference(true);
    }
    return result;
}
}   // namespace f4m_1405fb040

// @f4 0x1405fb3b0
// TESQuestTarget::UpdateTargetRef   tesquesttarget.cpp:382
namespace f4m_1405fb3c0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

template <class T, class Handle>
inline bool operator==(const BSPointerHandle<T, Handle>& arLhs, const BSPointerHandle<T, Handle>& arRhs)
{
    return arLhs.kHandle.uiBits == arRhs.kHandle.uiBits;
}

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESCondition;
class BGSKeyword;

// src: PC_PDB_2019 (TESQuestTarget, 56 bytes)
class TESQuestTarget
{
public:
    // A target reference and its path data.  src: PC_PDB_2019 (TESQuestTarget::REF_DATA: the reference handle at 0x50)
    struct REF_DATA
    {
        char cData[0x50];
        BSPointerHandle<TESObjectREFR> hRef;
    };

    void UpdateTargetRef(TESObjectREFR* apUpdateRef);

    unsigned char cFlags;
    TESCondition* objConditions;
    unsigned int uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*> TargetA;
};

void DeferredBuildPathToTarget_f(TESQuestTarget::REF_DATA* apData, bool abFlag1, bool abFlag4);   // `anonymous namespace'::DeferredBuildPathToTarget

// Rebuilds the path to the target data of the updated reference.
struct UpdateTargetRefFunctor
{
    UpdateTargetRefFunctor(const BSPointerHandle<TESObjectREFR>& arHandle, TESQuestTarget* apTarget) : rHandle(arHandle), pTarget(apTarget) {}
    __forceinline bool operator()(TESQuestTarget::REF_DATA* apData) const
    {
        if (apData->hRef == rHandle)
        {
            DeferredBuildPathToTarget_f(apData, (pTarget->cFlags & 1) > 0, (pTarget->cFlags & 4) > 0);
            return false;
        }
        return true;
    }
    const BSPointerHandle<TESObjectREFR>& rHandle;
    TESQuestTarget* pTarget;
};

// src: PC_PDB_2019 0x1405fb3c0
void TESQuestTarget::UpdateTargetRef(TESObjectREFR* apUpdateRef)
{
    if (apUpdateRef)
    {
        const BSPointerHandle<TESObjectREFR> hupdate = apUpdateRef->GetHandle();
        UpdateTargetRefFunctor kFunctor(hupdate, this);
        TargetA.ForEach(kFunctor);
    }
}
}   // namespace f4m_1405fb3c0

// @f4 0x1405fb430
// <lambda_e9195cdc81b2c658b0385fac3a4e0f27>::operator()   bgsbasealias.h:166
namespace f4m_1405fb440 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_e9195cdc_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405fb440

// @f4 0x1405fb460
// <lambda_e9195cdc81b2c658b0385fac3a4e0f27>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405fb470 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_e9195cdc(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405fb470

// @f4 0x1405fbb60
// `anonymous namespace'::ProcessActiveTargetHelper   tesquesttarget.cpp:276
namespace f4m_1405fbb70 {
void CheckForDeferredBuildResults(void* object, uint8_t flag, uint8_t first, uint8_t second);
void DeferredBuildPathToTarget_f(void* object, uint8_t first, uint8_t second);

struct ObjectState_1405fbb70
{
    char unk00[0x58];    
    void* unk58;         
    uint8_t unk60;       
};

void ProcessActiveTargetHelper_f(ObjectState_1405fbb70* object, uint8_t flag, uint8_t first, uint8_t second)
{
    if (!object)
        return;

    CheckForDeferredBuildResults(object, flag, first, second);

    if (!flag && object->unk60 == flag)
        return;

    if (object->unk58 != 0)
        return;

    object->unk60 = 0;
    DeferredBuildPathToTarget_f(object, first, second);
}
}   // namespace f4m_1405fbb70

// @f4 0x1405fbfa0
// <lambda_4145e4e0aeebb12719a1ee739466d5da>::operator()   tesquesttarget.cpp:388
namespace f4m_1405fbfb0 {
// The bit-flag callback.  src: reasoned name
extern "C" void DeferredBuildPathToTarget_f(void* a1, bool a2, bool a3);

// The owner.  src: reasoned name
struct Self
{
    int* m_p0;            // 0x00
    unsigned char* m_p8;  // 0x08
};

// The compared record.  src: reasoned name
struct Other
{
    char pad000[0x50];
    int m_u50;  // 0x50
};

// Compares the record id and runs the flag callback.
// src: reasoned name
int lambda_4145e4e0_op_call(Self* self, Other* a2)
{
    if (a2->m_u50 == *self->m_p0)
    {
        DeferredBuildPathToTarget_f(a2, (unsigned)(*self->m_p8 & 1) > 0, (unsigned)(*self->m_p8 & 4) > 0);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1405fbfb0

// @f4 0x1405fc000
// <lambda_9b048329b72cbdff9a9876d61b96525d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405fc010 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9b048329_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405fc010

// @f4 0x1405fc080
// <lambda_4dbb7d2d22b56c00768e334dece352ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405fc090 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4dbb7d2d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405fc090

// @f4 0x1405fc110
// <lambda_f0c59f94dd21a118f1f8ddfb7a5ad812>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405fc120 {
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

bool lambda_f0c59f94_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405fc120

// @f4 0x1405fc160
// <lambda_f0c59f94dd21a118f1f8ddfb7a5ad812>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405fc170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f0c59f94(ManagedObject* const& object)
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
}   // namespace f4m_1405fc170

// @f4 0x1405fc1e0
// <lambda_ed9cf08c0cfdc914528285df4955f741>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405fc1f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ed9cf08c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405fc1f0

// @f4 0x1405fc200
// <lambda_ed9cf08c0cfdc914528285df4955f741>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405fc210 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ed9cf08c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405fc210

// @f4 0x1405fc2d0
// ClearArray<TESQuestTarget::REF_DATA,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1405fc2e0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_1405fc2e0 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach(RecordArray* array, DestroyFunctor_1405fc2e0* functor);

void ClearArray_f(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_1405fc2e0 functor;
    BSTArray_ForEach(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1405fc2e0

// @f4 0x1405fc4b0
// Find<TESQuestTarget::REF_DATA *,<lambda_626aef6787b3516652b6649afecaae58>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_1405fc4c0 {
// An object handle: the four-byte index-and-age pair the engine compares by value.
struct BSPointerHandle
{
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    unsigned int uiHandle;   // 0x0
};

// The engine's dynamic array: the allocator's block first, the element count at 0x10.
template <class T>
class BSTArray
{
public:
    T* pData;                // 0x00
    unsigned int uiCapacity; // 0x08
    unsigned int uiPad;      // 0x0c
    unsigned int uiSize;     // 0x10
};

// One target a quest can point at, with the reference handle it resolves to.
struct RefData
{
    unsigned char ucUnknown[0x50];   // 0x00
    BSPointerHandle Handle;          // 0x50
};

// The search predicate: the stored handle of an entry against the wanted one.
struct CompareTarget
{
    bool operator()(const RefData* pData, BSPointerHandle aValue) const
    {
        return pData && pData->Handle == aValue;
    }
};

// src: PC_PDB_2019 0x1405fc4c0
unsigned int Find(const BSTArray<RefData*>& arArray, const BSPointerHandle& arValue,
                  unsigned int aiStartIndex, const CompareTarget& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    for (unsigned int i = aiStartIndex; i < arArray.uiSize && uiResult == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray.pData[i], arValue))
        {
            uiResult = i;
        }
    }
    return uiResult;
}
}   // namespace f4m_1405fc4c0

// @f4 0x1405fc5d0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::ForEach<<lambda_23e7121131fd6e61b66b63143557556d> >   bstarray.h:712
namespace f4m_1405fc5e0 {
// BSTArray_ForEach_2: hands each 32-bit value of a small array to lambda_23e71211_op_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t lambda_23e71211_op_call(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t BSTArray_ForEach_2(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::BSTArray_ForEach_2(IdVisitor& visitor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = lambda_23e71211_op_call(visitor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405fc5e0

// @f4 0x1405fc670
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::ForEach<<lambda_4145e4e0aeebb12719a1ee739466d5da> >   bstarray.h:700
namespace f4m_1405fc680 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct TESQuestTarget
{
    struct REF_DATA
    {
        uint64_t uiField00;
        uint64_t uiField08;
        uint64_t uiField10;
        uint64_t uiField18;
        uint64_t uiField20;
        uint64_t uiField28;
        uint64_t uiField30;
        uint64_t uiField38;
        uint64_t uiField40;
        uint64_t uiField48;
        uint32_t hReferenceBits;
    };
};

struct TargetHandle
{
    uint32_t iBits;
};

struct TargetFlagsOwner
{
    uint8_t cFlags;
};

struct UpdateTargetRefFunctor
{
    TargetHandle* pHandle;
    TargetFlagsOwner* pOwner;

    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData) const;
};

void DeferredBuildPathToTarget_f(TESQuestTarget::REF_DATA* apRefData, bool abFlag1, bool abFlag4);

inline BSContainer::ForEachResult UpdateTargetRefFunctor::operator()(TESQuestTarget::REF_DATA* apData) const
{
    if (apData->hReferenceBits == pHandle->iBits)
    {
        DeferredBuildPathToTarget_f(
            apData,
            (static_cast<uint32_t>(pOwner->cFlags) & 1u) > 0u,
            (static_cast<uint32_t>(pOwner->cFlags) & 4u) > 0u);
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return !this->size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !this->size ? 0 : static_cast<T*>(this->data) + this->size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x1405fc680
template <>
template <>
BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>::ForEach<UpdateTargetRefFunctor>(const UpdateTargetRefFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (TESQuestTarget::REF_DATA** pIt = begin(), **pEnd = end(); pIt != pEnd; ++pIt)
    {
        eResult = arFunctor(*pIt);
        if (eResult == BSContainer::kStop)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405fc680

// @f4 0x1405fc6e0
// TESQuest::ForEachRefInAlias<<lambda_23e7121131fd6e61b66b63143557556d> >   tesquest.h:887
namespace f4m_1405fc6f0 {
struct Element_1405fc6f0
{
    char pad[24];
    void BSTArray_ForEach_2(void* arg);
};

struct Owner_1405fc6f0
{
    char pad00[0xb8];
    Element_1405fc6f0* elements;    // 0xb8

    uint32_t TESQuest_GetAliasIndex(uint32_t key);
    void TESQuest_ForEachRefInAlias(void* arg, uint32_t key);
};

void Owner_1405fc6f0::TESQuest_ForEachRefInAlias(void* arg, uint32_t key)
{
    uint32_t index = TESQuest_GetAliasIndex(key);
    if (index != 0xffffffff)
        elements[index].BSTArray_ForEach_2(arg);
}
}   // namespace f4m_1405fc6f0

// @f4 0x1405fc730
// TESFile::GetChunkDataStructStream<QUEST_TARGET_FILEDATA>   tesfile.h:638
namespace f4m_1405fc740 {
// Reads a record's raw data: the locked buffer plus a cursor and the form version.
struct RecordReader {
    uint8_t ReadByte() { return *cursor++; }

    const uint8_t* data;
    uint32_t size;
    uint32_t unk0c;
    const uint8_t* cursor;
    uint16_t version;
};

void BSStreamer_ScrapAllocator_Allocate(RecordReader* reader);
void BSStreamer_ScrapAllocator_Free(RecordReader* reader);

struct ColorRecord {
    uint8_t first[4];
    uint8_t second[4];
    uint8_t flags;
};

struct LoadedForm {
    uint8_t unk00[0x2b0];
    uint16_t version;
    uint8_t unk2b2[6];
    uint32_t dataSize;

    bool TESFile_GetChunkDataStructStream(ColorRecord* record);
};

bool TESFile_GetChunkData(LoadedForm* form, const uint8_t* data, uint32_t size);

// Loads the colour record; files before version 0x52 have no first colour.
bool LoadedForm::TESFile_GetChunkDataStructStream(ColorRecord* record) {
    RecordReader reader;
    reader.size = dataSize;
    BSStreamer_ScrapAllocator_Allocate(&reader);
    reader.cursor = reader.data;
    reader.version = version;
    bool loaded = TESFile_GetChunkData(this, reader.data, reader.size);
    if (loaded) {
        record->second[0] = reader.ReadByte();
        record->second[1] = reader.ReadByte();
        record->second[2] = reader.ReadByte();
        record->second[3] = reader.ReadByte();
        record->flags = *reader.cursor;
        reader.cursor += 4;
        if (reader.version >= 0x52) {
            record->first[0] = reader.ReadByte();
            record->first[1] = reader.ReadByte();
            record->first[2] = reader.ReadByte();
            record->first[3] = reader.ReadByte();
        }
    }
    BSStreamer_ScrapAllocator_Free(&reader);
    return loaded;
}
}   // namespace f4m_1405fc740

// @f4 0x1405fc840
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405fc850 {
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
}   // namespace f4m_1405fc850

// @f4 0x1405fc8c0
// TESQuestTarget::REF_DATA::REF_DATA   tesquesttarget.h:89
namespace f4m_1405fc8d0 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned char u60;
};

extern unsigned int BSUntypedPointerHandle_hNull;
void TeleportPath_ctor();

Object* TESQuestTarget_REF_DATA_ctor(Object* apThis)
{
	TeleportPath_ctor();
	apThis->u50 = BSUntypedPointerHandle_hNull;
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace f4m_1405fc8d0

// @f4 0x1405fc8f0
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::~BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405fc900 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTarget_REF_DATAPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405fc900

// @f4 0x1405fc980
// TESQuestTarget::REF_DATA::~REF_DATA
namespace f4m_1405fc990 {
uint64_t TeleportPath_dtor(uint64_t);
uint64_t BSActorPathingMessageQueue_scalar_deleting_destructor(uint64_t, uint32_t);

uint64_t TESQuestTarget_REF_DATA_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value1 == 0) {
        return TeleportPath_dtor(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return TeleportPath_dtor(arg1);
    }
    BSActorPathingMessageQueue_scalar_deleting_destructor(value1, 1);
    return TeleportPath_dtor(arg1);
}
}   // namespace f4m_1405fc990

// @f4 0x1405fc9c0
// BSTSmartPointer<QuestPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1405fc9d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1405fc9d0

// @f4 0x1405fca80
// BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>::operator()   bstarrayalg.h:114
namespace f4m_1405fca90 {
struct Arg1;
struct Type1_58;

struct Arg1
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSActorPathingMessageQueue_scalar_deleting_destructor(Type1_58*, unsigned int);
void TeleportPath_dtor(Arg1*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_ArrayElementDeleter_op_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_58* v0 = apArg1->p58;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_destructor(v0, 1);
	}
	}
	TeleportPath_dtor(apArg1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace f4m_1405fca90

// @f4 0x1405fcaf0
// TESQuestTarget::REF_DATA::`scalar deleting destructor'
namespace f4m_1405fcb00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSActorPathingMessageQueue_scalar_deleting_destructor(void*, int);
void* TeleportPath_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESQuestTarget_REF_DATA_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m58 != 0)
    {
        void* value = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_destructor(value, 1);
        }
    }
    TeleportPath_dtor(apArg1);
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
}   // namespace f4m_1405fcb00

// @f4 0x1405fcb80
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405fcb90 {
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
}   // namespace f4m_1405fcb90

// @f4 0x1405fcbe0
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405fcbf0 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTarget_REF_DATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace f4m_1405fcbf0

// @f4 0x1405fcc20
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405fcc30 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestTarget_REF_DATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405fcc30

// @f4 0x1405fcc80
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405fcc90 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestTarget_REF_DATAPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace f4m_1405fcc90

// @f4 0x1405fcd00
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405fcd10 {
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
}   // namespace f4m_1405fcd10

// @f4 0x1405fcd60
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1405fcd70 {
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
}   // namespace f4m_1405fcd70

// @f4 0x1405fce00
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1405fce10 {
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
}   // namespace f4m_1405fce10

// @f4 0x1405fce90
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405fcea0 {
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
}   // namespace f4m_1405fcea0

// @f4 0x1405fcef0
// BSPathingRequest::SetDestination   bspathingrequest.h:134
namespace f4m_1405fcf00 {
struct Object;

struct Member58_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned char u83;
};

unsigned __int64 BSPathingLocation_op_assign(void*);

void BSPathingRequest_SetDestination(Object* apThis)
{
	unsigned char v0 = apThis->u83;
	unsigned __int64 r0 = BSPathingLocation_op_assign(&apThis->k58);
	unsigned __int64 v1 = r0;
	apThis->u83 = (unsigned char)v0;
}
}   // namespace f4m_1405fcf00

// @f4 0x1405fcf40
// BSPathingGoal::SetLocation   bspathinggoal.h:129
namespace f4m_1405fcf50 {
struct Object;

struct Member10_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned char u3b;
};

unsigned __int64 BSPathingLocation_op_assign(void*);

void BSPathingGoal_SetLocation(Object* apThis)
{
	unsigned char v0 = apThis->u3b;
	unsigned __int64 r0 = BSPathingLocation_op_assign(&apThis->k10);
	unsigned __int64 v1 = r0;
	apThis->u3b = (unsigned char)v0;
}
}   // namespace f4m_1405fcf50

// @f4 0x1429d7770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d7780 {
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
}   // namespace f4m_1429d7780

// @f4 0x1429d77a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d77b0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d77b0

// @f4 0x1429d77b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d77c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d77c0

// @f4 0x1429d77c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d77d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d77d0

// @f4 0x1429d77d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d77e0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d77e0

// @f4 0x1429d77e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d77f0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d77f0

// @f4 0x1429d77f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d7800 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d7800

// @f4 0x1429d7800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d7810 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d7810

// @f4 0x1429d7810
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d7820 {
// init_DEG_15: static initialiser: DEG_15_f = DEG_1_f * 15.

extern float DEG_15_f;
extern float DEG_1_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429d7820

// @f4 0x1429d7830
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d7840 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d7840

// @f4 0x1429d7850
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d7860 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d7860

// @f4 0x1429d7860
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d7870 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d7870

// @f4 0x1429d7880
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d7890 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d7890

// @f4 0x1429d78a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d78b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d78b0

// @f4 0x1429d78c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d78d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d78d0

// @f4 0x1429d78e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d78f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db254;
extern float DAT_1459db258;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db254 = fBS2HkScaleSC_f;
	DAT_1459db258 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d78f0

// @f4 0x1429d7910
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d7920 {
struct Point3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC;
extern Point3 vHk2BSScaleSC_f;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float component = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = component;
    vHk2BSScaleSC_f.y = component;
    vHk2BSScaleSC_f.z = component;
}
}   // namespace f4m_1429d7920

// @f4 0x142b6f360
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6f370 {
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
void DestroyNiPtrArray_142b6f370() {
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
}   // namespace f4m_142b6f370

// @f4 0x142b6f3c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6f3d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6f3d0

// @f4 0x142b6f3d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6f3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6f3e0

// @f4 0x142b6f3e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6f3f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6f3f0

// @f4 0x142b6f3f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6f400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6f400

// @f4 0x142b6f400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6f410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6f410

// @f4 0x142b6f410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6f420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6f420
