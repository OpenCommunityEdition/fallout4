#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include "MemoryManager.h"
#include <stdlib.h>
#include <emmintrin.h>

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
