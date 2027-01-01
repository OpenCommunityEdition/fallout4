#include "f4_common.h"
#include <vector>
#include <string.h>
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x14066b430
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14066b440 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14066b440

// @f4 0x14066b440
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14066b450 {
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
}   // namespace f4m_14066b450

// @f4 0x14066b490
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14066b4a0 {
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
}   // namespace f4m_14066b4a0

// @f4 0x14066b4f0
// BSFaceGenDB::BaseData::BaseData   bsfacegendb.cpp:28
namespace f4m_14066b500 {
class BSFixedString {
public:
  BSFixedString(const char *text);
  const char *data;
};
struct TextSource {
  uint64_t context;
  std::string text;
};
struct KeyedFixedString {
  KeyedFixedString(const TextSource &source);
  uint32_t identifier;
  BSFixedString text;
};
// src: reasoned conversion from a standard string into a keyed fixed string.
KeyedFixedString::KeyedFixedString(const TextSource &source)
    : identifier(0), text(source.text.c_str()) {}
}   // namespace f4m_14066b500

// @f4 0x14066b640
// BSFaceGenDB::TRI::DBTraits::Destroy   bsfacegendb.cpp:110
namespace f4m_14066b650 {
extern "C" void TRI_TriData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14066b650 {
    volatile long refCount;
};

extern "C" void TRI_DBTraits_Destroy(RefCounted_14066b650** self)
{
    RefCounted_14066b650* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    TRI_TriData_dtor(obj);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14066b650

// @f4 0x14066b6b0
// BSFaceGenDB::TRI::DBTraits::IsReleasable   bsfacegendb.cpp:115
namespace f4m_14066b6c0 {
bool TRI_DBTraits_IsReleasable(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x8);
            return value3 == 1;
        }
        return static_cast<bool>(1);
    }
    return static_cast<bool>(1);
}
}   // namespace f4m_14066b6c0

// @f4 0x14066b6e0
// BSFaceGenDB::TRI::ExistsIn   bsfacegendb.cpp:122
namespace f4m_14066b6f0 {
struct ModelCache;
extern ModelCache* DAT_1458d08a0;

struct ModelPathKey
{
    uint64_t directory;
    uint64_t name;
};

struct RelativeModelPath
{
    char buffer[260];
    const char* relativePath;
};

const char* BSResource_PrepareName(char* buffer, size_t capacity, const char* path, const char* prefix);
ModelPathKey* BSResource_ID_ctor(ModelPathKey* key, const char* relativePath);
bool BSResource_IEntryDB_ExistsIn(ModelCache* cache, const ModelPathKey* key);

bool BSFaceGenDB_TRI_ExistsIn(const char* path)
{
    RelativeModelPath modelPath;
    modelPath.relativePath = BSResource_PrepareName(modelPath.buffer, sizeof(modelPath.buffer), path, "meshes\\");
    ModelCache* cache = DAT_1458d08a0;
    ModelPathKey key;
    return BSResource_IEntryDB_ExistsIn(cache, BSResource_ID_ctor(&key, modelPath.relativePath));
}
}   // namespace f4m_14066b6f0

// @f4 0x14066b740
// BSFaceGenDB::TRI::Request   bsfacegendb.cpp:137
namespace f4m_14066b750 {
struct Entry_14066b750;
struct RHandle_14066b750 { Entry_14066b750* pEntry; };

struct ArgsType_14066b750;
struct EntryDB_14066b750;

const char* BSResource_PrepareName(char* buffer, unsigned int size, const char* name, const char* prefix);
int BSResource_EntryDB_Request(EntryDB_14066b750* db, const char* name, RHandle_14066b750& result, bool a, unsigned int priority, const ArgsType_14066b750& args);
RHandle_14066b750& BSResource_RHandleType_op_assign(RHandle_14066b750& handle, Entry_14066b750* entry);

extern EntryDB_14066b750* DAT_1458d08a0;

// src: PC_PDB_2019 0x14066b750
int BSFaceGenDB_TRI_Request(const char* apNameText, RHandle_14066b750& arResult, const ArgsType_14066b750& arArgs, unsigned int auiPriority)
{
    if (!apNameText || !*apNameText)
        return 1;
    struct { char buffer[0x104]; const char* name; } ctx;
    ctx.name = BSResource_PrepareName(ctx.buffer, 0x104, apNameText, "meshes\\");
    int result = BSResource_EntryDB_Request(DAT_1458d08a0, ctx.name, arResult, true, auiPriority, arArgs);
    if (result != 0 && result != 6)
    {
        BSResource_RHandleType_op_assign(arResult, 0);
        return result;
    }
    return result;
}
}   // namespace f4m_14066b750

// @f4 0x14066b7e0
// BSFaceGenDB::TRI::Demand   bsfacegendb.cpp:165
namespace f4m_14066b7f0 {
struct Handle_14066b7f0 { void* unk00; };

struct IdLocal_14066b7f0 { unsigned char data[0x10]; };
struct ResultVal_14066b7f0 { unsigned int value; };
struct PtrPair_14066b7f0 { void* first; void* second; };

struct CallLocals_14066b7f0
{
    char buffer[0x104];
    uint32_t unk104;
    char const* prepared;
};

struct EntryDBGlobal_14066b7f0
{
    char pad000[0x100];
    uint64_t unk100[0x10];
    uint64_t unk180[0x20];
};

extern "C" unsigned char DAT_1458d0890[0x40];
extern "C" unsigned char DAT_142c57bc8[0x40];
extern "C" unsigned char BSResource_REntryCache_NoOpFunctor[0x40];

void BSResource_RHandleType_op_assign(void* handle, uint32_t flag);
char const* BSResource_PrepareName(char* buffer, uint32_t size, char const* name, char const* suffix);
bool BSResource_IEntryDB_QCanRequestWait();
uint32_t BSResource_EntryDB_Request(EntryDBGlobal_14066b7f0* db, char const* name, void* handle, uint8_t flag, uint32_t count, void* context);
uint32_t BSResource_EntryDB_WaitFor(EntryDBGlobal_14066b7f0* db, void* handle, uint32_t arg2, uint32_t arg3);
void* BSResource_ID_ctor(void* id, char const* name);
void* BSResource_REntryCache_Acquire(void* cache, void* id, void* callback);
uint32_t BSResource_EntryDBBase_DemandEntry(void* base, char const* name, void* entry, void* handle, void* context, uint8_t flag);

int BSFaceGenDB_TRI_Demand(char const* name, Handle_14066b7f0* handle, void* context)
{
    ResultVal_14066b7f0 result = { 1 };
    BSResource_RHandleType_op_assign(handle, 0);

    if (name == 0 || *name == 0)
        return (int)result.value;

    IdLocal_14066b7f0 idStorage;
    CallLocals_14066b7f0 locals;
    locals.prepared = BSResource_PrepareName(locals.buffer, 0x104, name, "meshes\\");

    PtrPair_14066b7f0 scratch = { 0, 0 };

    if (BSResource_IEntryDB_QCanRequestWait())
    {
        uint32_t status = BSResource_EntryDB_Request((*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10)), locals.prepared, handle, (uint8_t)result.value, result.value, context);
        if (status != 6)
            return (int)status;
        return (int)BSResource_EntryDB_WaitFor((*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10)), handle, 0, result.value + 6);
    }

    char const* idName = locals.prepared;
    scratch.first = (*(void**)(DAT_1458d0890 + 0x10));
    void* id = BSResource_ID_ctor(&idStorage, idName);
    EntryDBGlobal_14066b7f0* db = (*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10));
    void* entry = BSResource_REntryCache_Acquire(&((EntryDBGlobal_14066b7f0*)scratch.first)->unk180, id, (void*)(BSResource_REntryCache_NoOpFunctor + 0x10));
    scratch.second = (void*)idName;
    if (entry != 0)
    {
        if (handle->unk00 == entry)
            BSResource_RHandleType_op_assign(handle, 0);
        result.value = BSResource_EntryDBBase_DemandEntry(&((EntryDBGlobal_14066b7f0*)scratch.first)->unk100, (char const*)scratch.second, entry, handle, context, (uint8_t)result.value);
    }
    return (int)result.value;
}
}   // namespace f4m_14066b7f0

// @f4 0x14066b930
// BSFaceGenDB::TRI::Demand   bsfacegendb.cpp:201
namespace f4m_14066b940 {
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
    }

    T* pPtr;
};

namespace BSFaceGenDB
{
    namespace TRI
    {
        class TriData
        {
        public:
            ~TriData();

            volatile long uiRefCount;
        };

        struct DBTraits
        {
            struct ArgsType
            {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVertexCount;
                bool bHair;
                bool bOverrideBaseVertexCount;
                bool bHasWrinkleData;
            };
        };
    }
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;
typedef BSResource::Entry<
    TriDataPtr,
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs
> TriEntry;
typedef BSResource::RHandleType<TriEntry, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > TriHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSFaceGenDB::TRI::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad32K p00000;
        Pad32K p08000;
        Pad4K p10000;
        Pad512 p11000;
        Pad512 p11200;
        Pad512 p11400;
        Pad64 p11600;
        Pad64 p11640;
        Pad64 p11680;
        Pad64 p116c0;
        struct QueueRing
        {
            EntryQueue<TriEntry> aQueues[32];
            unsigned int uiQueueIndex;
            void PushPrev(TriEntry* apEntry)
            {
                const unsigned long long& uiPrev = uiQueueIndex + 31;  // Q14: preserves add ecx, 0x1f instead of dec eax
                aQueues[uiPrev & 31].Push(apEntry);
            }
        } ring;

        void QueueRelease(TriEntry* apEntry)
        {
            ring.PushPrev(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSFaceGenDB
{
    namespace TRI
    {
        BSResource::ErrorCode Demand(const char* apNameText, TriHandle& arHandle, const DBTraits::ArgsType& arArgs);

        // src: PC_PDB_2019 0x14066b940
        BSResource::ErrorCode Demand(const char* apNameText, TriDataPtr& arResult, const DBTraits::ArgsType& arArgs)
        {
            TriHandle handle;
            handle.pEntry = 0;
            BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
            TriEntry* pEntry;
            if (eResult == BSResource::EC_NONE)
            {
                pEntry = handle.pEntry;
                arResult = pEntry->Result;
            }
            else
            {
                arResult.Reset();
                pEntry = handle.pEntry;
            }
            if (pEntry)
            {
                BSResource::EntryDB<DBTraits>* pDB = DAT_1458d08a0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->QueueRelease(handle.pEntry);
                }
            }
            return eResult;
        }
    }
}
}   // namespace f4m_14066b940

// @f4 0x14066ba20
// BSFaceGenDB::TRI::TriData::TriData   bsfacegendb.cpp:220
namespace f4m_14066ba30 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    const char* QString() const throw();
    void* pData;
};

struct BSTArrayAllocation : BSTArrayHeapAllocator {
    BSTArrayAllocation() throw() { BSTArrayHeapAllocator_ctor(this); }
};
struct BSTArrayCount : BSTArrayBase {
    BSTArrayCount() throw() { BSTArrayBase_ctor(this); }
};
template<class T> class BSTArray : public BSTArrayAllocation, public BSTArrayCount {
};

struct FffTriFileDataS {
    BSTArray<NiPoint3> Verts;
    BSTArray<unsigned int> Tris;
    BSTArray<NiPoint3> Morphs;
};

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer& operator=(T* pObject) throw() {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
};

class BSFaceGenMorphData : public NiRefObject {
public:
    static void* operator new(size_t aSize) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980.Allocate(aSize, 0, false);
    }
    static void operator delete(void*) throw();
};
class BSFaceGenMorphDataHead : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS& arData) throw();
    void LoadMorphWrinkleData(const char* apPath, const char* apWrinkleMapPath) throw();
    char headData[0x98];
};
class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHair(const FffTriFileDataS& arData) throw();
    char hairData[0x10];
};

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    std::string m_name;
};
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned int auiBaseVerts) throw();

class BSResourceFaceGenBinaryFile : public FutBinaryFileC {};

namespace BSFaceGenDB {
    struct BaseData {
        unsigned int uiRefCount;
        BSFixedString Name;
        BaseData(const std::string& arName) throw() : uiRefCount(0), Name(arName.c_str()) {}
    };
    namespace TRI {
        struct DBTraits {
            struct ArgsType {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVerts;
                bool bHair;
                bool bNoBaseVerts;
                bool bLoadWrinkleData;
            };
        };
        class TriData : public BaseData {
        public:
            TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs);
            FffTriFileDataS Data;
            NiPointer<BSFaceGenMorphData> spMorphData;
        };
    }
}

// src: PC_PDB_2019 0x14066ba30
BSFaceGenDB::TRI::TriData::TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs)
    : BaseData(arFile.m_name)
{
    fffReadTriFile(arFile, Data, arArgs.bNoBaseVerts ? 0 : arArgs.uiBaseVerts);
    if (arArgs.bHair) {
        spMorphData = new BSFaceGenMorphDataHair(Data);
    } else {
        spMorphData = new BSFaceGenMorphDataHead(Data);
        if (arArgs.bLoadWrinkleData)
            static_cast<BSFaceGenMorphDataHead*>(static_cast<BSFaceGenMorphData*>(spMorphData))->LoadMorphWrinkleData(apNameText, arArgs.WrinkleMapPath.QString());
    }
}
}   // namespace f4m_14066ba30

// @f4 0x14066bbf0
// BSFaceGenDB::TRI::TriData::~TriData   bsfacegendb.cpp:280
namespace f4m_14066bc00 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_14066bc00 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_14066bc00() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class Table_FUN_14066fe60
{
public:
    ~Table_FUN_14066fe60() throw();

    void* storage[3];
};

class Table_FUN_14066ff10
{
public:
    ~Table_FUN_14066ff10() throw();

    void* storage[3];
};

// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_14066bc00
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (AtomicDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

template <class T>
class SmartPointer_14066bc00
{
public:
    ~SmartPointer_14066bc00() throw()
    {
        if (pointer)
            pointer->DecRef();
    }

    void reset()
    {
        T* old = pointer;
        if (old)
        {
            pointer = 0;
            old->DecRef();
        }
    }

    T* pointer;
};

// The tables and item array; clearing it on destruction is FffTriFileDataS_clearAll.
class Contents_14066bc00
{
public:
    ~Contents_14066bc00() throw() { FffTriFileDataS_clearAll(); }
    void FffTriFileDataS_clearAll() throw();       // clear

    Table_FUN_14066fe60 first;                          // 0x00
    Table_FUN_14066ff10 second;                         // 0x18
    BSTArray_14066bc00<void*> items;                    // 0x30
};

class Owner_FUN_14066bc00
{
public:
    ~Owner_FUN_14066bc00() throw();

    void* unknown00;                                    // 0x00
    BSFixedString_FUN_141b41e60 name;                   // 0x08
    Contents_14066bc00 contents;                        // 0x10
    SmartPointer_14066bc00<RefCounted_14066bc00> object;    // 0x58
};

Owner_FUN_14066bc00::~Owner_FUN_14066bc00() throw()
{
    object.reset();
}
}   // namespace f4m_14066bc00

// @f4 0x14066bca0
// BSFaceGenDB::TRI::QueuedHandles::AddRequest   bsfacegendb.cpp:287
namespace f4m_14066bcb0 {
namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned file, extension, directory;
  ID(const char *name) throw();
};
struct EntryBase;
} // namespace BSResource
using namespace BSResource;
extern BSFixedString *BSFixedString_ctor(BSFixedString *, const char *) throw();
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *, BSFixedString &&) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class InternedName : public BSFixedString {
public:
  InternedName(BSFixedString &&rhs) throw() {
    BSFixedString_ctor_2(this, static_cast<BSFixedString &&>(rhs));
  }
  ~InternedName() throw() { BSFixedString_dtor(this); }
};
struct EntryQueue {
  unsigned long long lock;
  EntryBase *head;
  EntryBase **tail;
};
extern void BSResource_EntryQueue_Push(EntryQueue *, EntryBase *) throw();

struct Cache {
  char table[24];
};
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x11700 - 0x180 - sizeof(Cache)];
  struct {
    EntryQueue queues[32];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 31;
      BSResource_EntryQueue_Push(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *DAT_1458d08a0;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *) throw();
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) throw() : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = DAT_1458d08a0;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 31);
    }
  }
  ~Handle() throw() { Release(entry); }
  void reset(EntryBase *value) {
    if (value != entry) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  InternedName name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n) throw()
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
};

struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};

class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
};
class TESModelTri : public TESModel {};
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits {
  struct ArgsType;
};
extern EntryBase *BSResource_REntryCache_Acquire(Cache *, const ID &,
                                void (*)(const EntryBase &)) throw();
extern void BSResource_REntryCache_NoOpFunctor_2(const EntryBase &);
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(EntryDBBase *, EntryBase *, int &,
                               unsigned) throw();
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &) throw();
extern unsigned BSTArray_Add(HandleArray *, HandleEntry &&) throw();
extern void (*DAT_1436d8c38)();
extern const char *BSResource_PrepareName(char *, unsigned, const char *,
                                 const char *) throw();
extern const char DAT_142c57bd8[]; // Mesh resource path prefix.
struct NameContext {
  char cBuff[260];
  const char *pName;
  explicit NameContext(const char *model)
      : pName(BSResource_PrepareName(cBuff, sizeof(cBuff), model, DAT_142c57bd8)) {}
};
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode Request(const ID &id, const char *requestName,
                                         EntryDB *db, Handle &h,
                                         unsigned requestPriority,
                                         const DBTraits::ArgsType &arArgs) {
    EntryBase *entry = BSResource_REntryCache_Acquire(&db->base.cache, id, BSResource_REntryCache_NoOpFunctor_2);
    if (!entry)
      return NotFound;
    h.reset(entry);
    int action = 0;
    ErrorCode result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db->base, entry, action, requestPriority);
    if (action == 1)
      result =
          BSResource_EntryDBBase_QueueToStreamer(&db->base, requestName, entry, requestPriority, arArgs);
    if (result == Busy)
      DAT_1436d8c38();
    return result;
  }
  __forceinline unsigned AddHandle(Handle &&h, BSFixedString &&name) {
    return BSTArray_Add(&HandlesA,
                         HandleEntry(static_cast<Handle &&>(h),
                                     static_cast<BSFixedString &&>(name)));
  }

public:
  void AddRequest(TESModelTri *apTESModelTri,
                  const DBTraits::ArgsType &arArgs) throw();
};
// src: PC_PDB_2019 0x14066bcb0
void QueuedHandles::AddRequest(TESModelTri *apTESModelTri,
                               const DBTraits::ArgsType &arArgs) throw() {
  const char *model = apTESModelTri->GetModel();
  if (!model || !*model)
    return;
  NameContext ctx(model);
  Handle h;
  ErrorCode result =
      Request(ID(ctx.pName), ctx.pName, DAT_1458d08a0, h, priority, arArgs);
  if (result == Success || result == Busy) {
    if (result == Success) {
      BSFixedString storage;
      BSFixedString &name = *BSFixedString_ctor(&storage, ctx.pName);
      AddHandle(static_cast<Handle &&>(h), static_cast<BSFixedString &&>(name));
      BSFixedString_dtor(&storage);
    } else {
      BSFixedString storage;
      BSFixedString &name = *BSFixedString_ctor(&storage, ctx.pName);
      unsigned index = AddHandle(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
      BSFixedString_dtor(&storage);
    }
  }
}
} // namespace TRI
} // namespace BSFaceGenDB
}   // namespace f4m_14066bcb0

// @f4 0x14066bf80
// BSFaceGenDB::TRI::QueuedHandles::OnErrorImpl   bsfacegendb.cpp:316
namespace f4m_14066bf90 {
// Does nothing (an empty override or callback).
void TRI_QueuedHandles_OnErrorImpl()
{
}
}   // namespace f4m_14066bf90

// @f4 0x14066c080
// BSFaceGenDB::FG::DBTraits::Destroy   bsfacegendb.cpp:336
namespace f4m_14066c090 {
extern "C" void FanFgFileDataS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14066c090 {
    void* ptr;
};

struct RefObj_14066c090 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[0x10];
};

extern "C" void FG_DBTraits_Destroy(Cls_14066c090* self)
{
    RefObj_14066c090* obj = static_cast<RefObj_14066c090*>(self->ptr);
    if (obj != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FanFgFileDataS_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 8);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14066c090

// @f4 0x14066c0f0
// BSFaceGenDB::FG::DBTraits::IsReleasable   bsfacegendb.cpp:341
namespace f4m_14066c100 {
// Always true (a trivial override).
bool FG_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_14066c100

// @f4 0x14066c3f0
// BSFaceGenDB::FG::ExistsIn   bsfacegendb.cpp:419
namespace f4m_14066c400 {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* BSResource_ID_ctor(BSResourceID* apID, const char* apName);

// BSResource::IEntryDB::ExistsIn // src: PDB 1.10.155
extern "C" bool BSResource_IEntryDB_ExistsIn(unsigned __int64 aEntryDB, const BSResourceID* apID);

extern "C" const char DAT_142c57bd8[];      // "meshes\\"
extern "C" unsigned __int64 DAT_1459de828;  // the face gen entry database instance

// BSResource::NameContext: a path buffer and the resolved name inside it. // src: PDB 1.10.155
struct BSResourceNameContext
{
    char cBuff[260];
    const char* pName;
};

// BSFaceGenDB::FG::ExistsIn // src: PDB 1.10.155
bool BSFaceGenDB_FG_ExistsIn(const char* apNameText)
{
    BSResourceID id;
    BSResourceNameContext ctx;
    const char* pName = BSResource_PrepareName(ctx.cBuff, 260, apNameText, DAT_142c57bd8);
    unsigned __int64 database = DAT_1459de828;
    ctx.pName = pName;
    return BSResource_IEntryDB_ExistsIn(database, BSResource_ID_ctor(&id, pName));
}
}   // namespace f4m_14066c400

// @f4 0x14066c450
// BSFaceGenDB::FG::GetCached   bsfacegendb.cpp:428
namespace f4m_14066c460 {
struct Str_14066c460 { const char* p; void* q; };
struct Cache_14066c460 { char pad[0x180]; char sub[1]; };
struct Globals_14066c460 { char pad[0x180]; char sub[8]; };

extern Globals_14066c460* DAT_1459de828;

const char* BSResource_PrepareName(char* buf, uint64_t size, const char* src, const char* prefix);
Str_14066c460* BSResource_ID_ctor(Str_14066c460* out, const char* s);
void* BSResource_REntryCache_AcquireIfAvail(void* table, Str_14066c460* key);
void BSResource_RHandleType_op_assign_2(void** slot, void* value);

bool BSFaceGenDB_FG_GetCached(const char* name, void** out)
{
    if (name && *name) {
        struct PB { char buf[0x104]; const char* path; } pb;
        pb.path = BSResource_PrepareName(pb.buf, 0x104, name, "meshes\\");
        Globals_14066c460* g = DAT_1459de828;
        Str_14066c460 tmp;
        void* found = BSResource_REntryCache_AcquireIfAvail(&g->sub, BSResource_ID_ctor(&tmp, pb.path));
        bool ok = found != 0;
        if (*out == found)
            BSResource_RHandleType_op_assign_2(out, 0);
        BSResource_RHandleType_op_assign_2(out, found);
        return ok;
    }
    return false;
}
}   // namespace f4m_14066c460

// @f4 0x14066c510
// BSFaceGenDB::FG::CoordData::CoordData   bsfacegendb.cpp:442
namespace f4m_14066c520 {
extern "C" void BSFixedString_ctor(void* self, const char* str);
extern "C" void FanFgFileDataS_ctor(void* self);
extern "C" void fanReadFgFile(void* self, void* out);

struct Cls_14066c520 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[8];
    uint8_t unk10[0x10];
};

extern "C" Cls_14066c520* FG_CoordData_ctor(Cls_14066c520* self, void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(src);
    uint8_t* q = p + 8;
    self->unk00 = 0;
    if (*reinterpret_cast<uint64_t*>(q + 0x18) >= 0x10) {
        q = *reinterpret_cast<uint8_t**>(q);
    }
    BSFixedString_ctor(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<const char*>(q));
    FanFgFileDataS_ctor(reinterpret_cast<uint8_t*>(self) + 0x10);
    fanReadFgFile(src, reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace f4m_14066c520

// @f4 0x14066c570
// BSFaceGenDB::FG::CoordData::~CoordData   bsfacegendb.cpp:447
namespace f4m_14066c580 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x7];
    Second second;

    void FG_CoordData_dtor();
};

void FanFgFileDataS_dtor(Second* second);
void BSFixedString_dtor(First* first);

// Tears the members down, last first.
void Owner::FG_CoordData_dtor()
{
    FanFgFileDataS_dtor(&second);
    BSFixedString_dtor(&first);
}
}   // namespace f4m_14066c580

// @f4 0x14066c5a0
// BSFaceGenDB::InitSDM   bsfacegendb.cpp:452
namespace f4m_14066c5b0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14066c5b0
{
    explicit ScopedMemoryContext_14066c5b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14066c5b0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace BSFaceGenDB
{
    namespace FG  { struct DBTraits; }
    namespace TRI { struct DBTraits; }

    void InitSDM();
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;
extern char DAT_1459de830[0x108];
extern unsigned int DAT_1459de80c;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;
extern char DAT_1459f0330[0x108];
extern unsigned int DAT_1459de81c;

// src: PC_PDB_2019 0x14066c5b0
void BSFaceGenDB::InitSDM()
{
    ScopedMemoryContext_14066c5b0 memoryContext(0x4d);
    BSResource::Location* proot;
    BSResource::GetLocationRoot(proot, false);
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = new (DAT_1459de830) BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>();
    DAT_1458d08a0->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_1459de80c, DAT_1458d08a0);
    if (!DAT_1459de828)
        DAT_1459de828 = new (DAT_1459f0330) BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>();
    DAT_1459de828->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_1459de81c, DAT_1459de828);
}
}   // namespace f4m_14066c5b0

// @f4 0x14066c670
// BSFaceGenDB::KillSDM   bsfacegendb.cpp:468
namespace f4m_14066c680 {
class Pool_14066c680 {
public:
    virtual void unk00(int mode) = 0;
};

extern "C" uint32_t DAT_1459de80c;
extern "C" uint32_t DAT_1459de81c;
extern "C" uintptr_t DAT_1458d08a0;
extern "C" uintptr_t DAT_1459de828;

void BSResource_UnregisterDBExtension(uint32_t id, uint64_t* out);
void BSResource_EntryBucketQueue_Process(uint8_t* items, uint8_t** cursor);
void BSResource_EntryBucketQueue_Process_2(uint8_t* items, uint8_t** cursor);

void BSFaceGenDB_KillSDM()
{
    uint64_t context;
    BSResource_UnregisterDBExtension(DAT_1459de80c, &context);

    uint8_t* temp = (uint8_t*)(DAT_1458d08a0 + 0x100);
    uint8_t* items = temp + 0x11600;
    uint8_t* cursor = temp;
    for (uint64_t i = 0x20; i != 0; --i)
        BSResource_EntryBucketQueue_Process(items, &cursor);

    Pool_14066c680* pool = (Pool_14066c680*)DAT_1458d08a0;
    if (pool != 0) {
        pool->unk00(0);
        DAT_1458d08a0 = 0;
    }

    BSResource_UnregisterDBExtension(DAT_1459de81c, &context);

    cursor = (uint8_t*)(DAT_1459de828 + 0x100);
    uint8_t* items2 = cursor + 0x10600;
    for (uint64_t i = 0x20; i != 0; --i)
        BSResource_EntryBucketQueue_Process_2(items2, &cursor);

    Pool_14066c680* pool2 = (Pool_14066c680*)DAT_1459de828;
    if (pool2 != 0) {
        pool2->unk00(0);
        DAT_1459de828 = 0;
    }
}
}   // namespace f4m_14066c680

// @f4 0x14066c760
// BSFaceGenDB::FlushReleases   bsfacegendb.cpp:481
namespace f4m_14066c770 {
// The first global sink.  src: reasoned name
extern "C" void* DAT_1458d08a0;

// The second global sink.  src: reasoned name
extern "C" void* DAT_1459de828;

// Applies the first update.  src: reasoned name
extern "C" void BSResource_EntryDB_FlushReleases(void* aSink, unsigned char aFlag);

// Applies the second update.  src: reasoned name
extern "C" void BSResource_EntryDB_FlushReleases_2(void* aSink, unsigned char aFlag);

// Applies both updates.
// src: reasoned name
void BSFaceGenDB_FlushReleases(unsigned char a1)
{
    BSResource_EntryDB_FlushReleases(DAT_1458d08a0, a1);
    BSResource_EntryDB_FlushReleases_2(DAT_1459de828, a1);
}
}   // namespace f4m_14066c770

// @f4 0x14066c7a0
// BSFaceGenDB::OutputCaches   bsfacegendb.cpp:529
namespace f4m_14066c7b0 {
class NiBinaryStream;

namespace BSFaceGenDB {
struct ReleaseQueue;
struct TriDatabase;
struct CoordDatabase;
}

extern "C" {
void BSResource_REntryCache_ForEach(void* aLock, void* aFunctor);
void BSResource_REntryCache_ForEach_2(void* aLock, void* aFunctor);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);
void BSResource_EntryQueue_Push(void* apBucket, void* apEntry);
void BSResource_EntryQueue_Push_2(void* apBucket, void* apEntry);
extern BSFaceGenDB::TriDatabase* DAT_1458d08a0;
extern BSFaceGenDB::CoordDatabase* DAT_1459de828;
}

namespace BSFaceGenDB {

// Output buffer and destination stream used while enumerating cached entries.
struct OutputDataInfoFunctor {
  char cOutputBuffer[520];
  NiBinaryStream* pStream;
};

struct CoordHandle {
  void* pEntry;
};
struct TriHandle {
  void* pEntry;
};

struct CoordFunctor {
  OutputDataInfoFunctor* aFunctor;
  CoordHandle* h;
};
struct TriFunctor {
  OutputDataInfoFunctor* aFunctor;
  TriHandle* h;
};

struct EntryBucket {
  void* pSlots[3];
};

struct ReleaseQueue {
  EntryBucket Buckets[32];
  volatile unsigned int uiStep;
};

// Layout of the two entry databases: the cache and the release queue.
struct TriDatabase {
  char pad0[0x180];
  char ECache[0x11580];
  ReleaseQueue ReleaseQueue;
};
struct CoordDatabase {
  char pad0[0x180];
  char ECache[0x10580];
  ReleaseQueue ReleaseQueue;
};

using f4m_14066c7b0::DAT_1458d08a0;
using f4m_14066c7b0::DAT_1459de828;

// src: PC_PDB_2019 0x14066c7b0
void OutputCaches(NiBinaryStream* apStream)
{
  CoordFunctor coordFunctor;
  TriFunctor triFunctor;
  OutputDataInfoFunctor functor;
  TriHandle triEntry;
  CoordHandle coordEntry;

  functor.pStream = apStream;
  triFunctor.aFunctor = &functor;
  triEntry.pEntry = nullptr;
  triFunctor.h = &triEntry;
  BSResource_REntryCache_ForEach(&DAT_1458d08a0->ECache, &triFunctor);

  void* pTriEntry = triEntry.pEntry;
  if (pTriEntry != nullptr)
  {
    TriDatabase* triDb = DAT_1458d08a0;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pTriEntry))
    {
      unsigned int bucketIndex = triDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      unsigned __int64 n = (unsigned __int64)bucketIndex * 3;
      unsigned __int64* pq = &n;
      BSResource_EntryQueue_Push(&((void**)triDb)[*pq + 0x22e0], pTriEntry);
    }
  }

  coordFunctor.aFunctor = &functor;
  coordFunctor.h = &coordEntry;
  coordEntry.pEntry = nullptr;
  BSResource_REntryCache_ForEach_2(&DAT_1459de828->ECache, &coordFunctor);

  void* pCoordEntry = coordEntry.pEntry;
  if (pCoordEntry != nullptr)
  {
    CoordDatabase* coordDb = DAT_1459de828;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pCoordEntry))
    {
      unsigned int bucketIndex = coordDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      BSResource_EntryQueue_Push_2(&coordDb->ReleaseQueue.Buckets[bucketIndex], pCoordEntry);
    }
  }
}

}  // namespace BSFaceGenDB
}   // namespace f4m_14066c7b0

// @f4 0x14066c8c0
// BSFaceGenDB::FG::Request   bsfacegendb.cpp:354
namespace f4m_14066c8d0 {
namespace BSResource {
enum ErrorCode {};
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName);
};
struct EntryBase {
  ID NameID;
};
template <class Storage, class Args> class Entry : public EntryBase {};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
class EntryDBBaseUtil {
public:
  enum RequestAction {};
  ErrorCode RequestEntryAction(EntryBase *apEntry, RequestAction &arResult, unsigned int aPriority) const;
};
template <class Entry, class DB> class RHandleType {
public:
  Entry *pEntry;
  RHandleType &operator=(Entry *apRhs);
};
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix);
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB {
namespace FG {
class CoordData;
struct DBTraits {};
} // namespace FG
} // namespace BSFaceGenDB

namespace BSResource {
typedef EntryDB<BSFaceGenDB::FG::DBTraits> FGDB;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, FGDB> FGDBTraits;
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGDBTraits::CArgs>
    FGEntry;
template <class T> class EntryDBBase : public EntryDBBaseUtil {
public:
  ErrorCode QueueToStreamer(const char *apNameText, FGEntry *apEntry, unsigned int aPriority,
                            const bool &arUserArgs);
};
} // namespace BSResource

struct FGCache {
  char cacheData[0x20];
};
template <> class BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> {
public:
  char databaseState[0x100];
  BSResource::EntryDBBase<BSResource::FGDBTraits> kBase;
  char entryState[0x7f];
  FGCache kCache;
};
extern BSResource::FGDB *DAT_1459de828;
extern void (*DAT_1436d8c38)();
// The cache passes this folded no-op callback an FG entry.
extern void BSResource_REntryCache_NoOpFunctor_3(const BSResource::FGEntry &arEntry);
extern BSResource::FGEntry *BSResource_REntryCache_Acquire_2(FGCache *self, const BSResource::ID &arID,
                                          void (&arFunctor)(const BSResource::FGEntry &));

namespace BSFaceGenDB {
namespace FG {
// src: PC_PDB_2019 0x14066c8d0
BSResource::ErrorCode Request(const char *apNameText,
                              BSResource::RHandleType<BSResource::FGEntry, BSResource::FGDB> &arResult,
                              bool abStreamable, unsigned int auiPriority) {
  BSResource::ErrorCode result = static_cast<BSResource::ErrorCode>(1);
  if (apNameText && *apNameText) {
    struct NameContext {
      char name[260];
      const char *preparedName;
    } ctx;
    const char *pName = ctx.preparedName =
        BSResource::PrepareName(ctx.name, sizeof(ctx.name), apNameText, "meshes\\");
    BSResource::FGDB *pdb = DAT_1459de828;
    BSResource::ErrorCode requestResult = static_cast<BSResource::ErrorCode>(1);
    BSResource::FGEntry *pentry = BSResource_REntryCache_Acquire_2(&pdb->kCache, BSResource::ID(pName), BSResource_REntryCache_NoOpFunctor_3);
    if (pentry) {
      if (arResult.pEntry == pentry)
        arResult = 0;
      BSResource::EntryDBBaseUtil::RequestAction action =
          static_cast<BSResource::EntryDBBaseUtil::RequestAction>(0);
      requestResult = pdb->kBase.RequestEntryAction(pentry, action, auiPriority);
      arResult = pentry;
      if (action == 1)
        requestResult = pdb->kBase.QueueToStreamer(pName, pentry, auiPriority, abStreamable);
    }
    if (requestResult == 6)
      DAT_1436d8c38();

    result = requestResult;
    if (result != 0 && result != 6)
      arResult = 0;
  }
  return result;
}
} // namespace FG
} // namespace BSFaceGenDB
}   // namespace f4m_14066c8d0

// @f4 0x14066ca20
// <lambda_d885973eadb53240d5f9521996f22d59>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14066ca30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d885973e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14066ca30

// @f4 0x14066cab0
// <lambda_587e565552e74a48a5d61854ebb48392>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14066cac0 {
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

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_587e5655_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14066cac0

// @f4 0x14066cb00
// <lambda_587e565552e74a48a5d61854ebb48392>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14066cb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_587e5655(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14066cb10

// @f4 0x14066cc00
// <lambda_15d0be1809f60f1b360f930e9d5a034f>::operator()   bsresourceentrydb.h:1160
namespace f4m_14066cc10 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void BSResource_RHandleType_op_assign(void* object, void* value);
void BSFaceGenDB_OutputDataInfoFunctor_op_call(void* object, void* source, void* target);

void lambda_15d0be18_op_call(Object* object, void* source, void* target)
{
    BSResource_RHandleType_op_assign(object->unknown008, target);
    BSFaceGenDB_OutputDataInfoFunctor_op_call(object->unknown000, source, object->unknown008);
}
}   // namespace f4m_14066cc10

// @f4 0x14066cc60
// <lambda_ce704fb67fa44907bf60b0bad3affba8>::operator()   bsresourceentrydb.h:1160
namespace f4m_14066cc70 {
void BSResource_RHandleType_op_assign_2(void* apA, void* apB);
void BSFaceGenDB_OutputDataInfoFunctor_op_call_2(void* apA, void* apB, void* apC);

void lambda_ce704fb6_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign_2(apThis[1], apB);
	BSFaceGenDB_OutputDataInfoFunctor_op_call_2(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_14066cc70

// @f4 0x14066cce0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14066ccf0 {
namespace BSResource {

struct FileID_14066ccf0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14066ccf0 : public FileID_14066ccf0 {
    uint32_t uiDir;
};

struct Entry_14066ccf0 {
    ID_14066ccf0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_14066ccf0 {
    volatile long v;
    explicit VolInt_14066ccf0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4350;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14066ccf0* BSResource_REntryCache_Create(void* self, const BSResource::ID_14066ccf0& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_14066ccf0** BSResource_REntryCache_Search(void* self, const BSResource::ID_14066ccf0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_14066ccf0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_14066ccf0 {
    volatile long lock;
    uint32_t pad04;
    Entry_14066ccf0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14066ccf0 expected(cur);
        VolInt_14066ccf0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14066ccf0 exp2(cur);
            VolInt_14066ccf0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14066ccf0 desired((long)0x80000000);
        VolInt_14066ccf0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14066ccf0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14066ccf0** table, uint32_t cap, Entry_14066ccf0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14066ccf0* Acquire(const ID_14066ccf0& arID, void (&arFunctor)(const Entry_14066ccf0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066ccf0
Entry_14066ccf0* REntryCache_14066ccf0::Acquire(const ID_14066ccf0& arID, void (&arFunctor)(const Entry_14066ccf0&)) {
    Entry_14066ccf0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14066ccf0** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4350);
        if (ppSlot) {
            Entry_14066ccf0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14066ccf0*)&DAT_1436d4350);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14066ccf0** newTable = (Entry_14066ccf0**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14066ccf0* e = pTable[i];
                if (e && e != (Entry_14066ccf0*)&DAT_1436d4350) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14066ccf0* e = (Entry_14066ccf0*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_14066ccf0), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14066ccf0

// @f4 0x14066d070
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14066d080 {
namespace BSResource {

struct FileID_14066d080 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14066d080 : public FileID_14066d080 {
    uint32_t uiDir;
};

struct Entry_14066d080 {
    ID_14066d080 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_14066d080 {
    volatile long v;
    explicit VolInt_14066d080(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d434c;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14066d080* BSResource_REntryCache_Create_2(void* self, const BSResource::ID_14066d080& arID);
extern void BSResource_REntryCache_RemoveTombstones_2(void* self);
extern BSResource::Entry_14066d080** BSResource_REntryCache_Search_2(void* self, const BSResource::ID_14066d080& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_14066d080& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_14066d080 {
    volatile long lock;
    uint32_t pad04;
    Entry_14066d080** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14066d080 expected(cur);
        VolInt_14066d080 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14066d080 exp2(cur);
            VolInt_14066d080 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14066d080 desired((long)0x80000000);
        VolInt_14066d080 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14066d080 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14066d080** table, uint32_t cap, Entry_14066d080* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14066d080* Acquire(const ID_14066d080& arID, void (&arFunctor)(const Entry_14066d080&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066d080
Entry_14066d080* REntryCache_14066d080::Acquire(const ID_14066d080& arID, void (&arFunctor)(const Entry_14066d080&)) {
    Entry_14066d080* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14066d080** ppSlot = BSResource_REntryCache_Search_2(this, arID, &DAT_1436d434c);
        if (ppSlot) {
            Entry_14066d080* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14066d080*)&DAT_1436d434c);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_2(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_2(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14066d080** newTable = (Entry_14066d080**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14066d080* e = pTable[i];
                if (e && e != (Entry_14066d080*)&DAT_1436d434c) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14066d080* e = (Entry_14066d080*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_14066d080), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14066d080

// @f4 0x14066d400
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14066d410 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits;
class TriData;
} // namespace TRI
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::TRI::TriData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::TRI::DBTraits,
                  EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d434c;
ResourceEntry **BSResource_REntryCache_Search_2(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_2(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_2(Cache *);

// src: PC_PDB_2019 0x14066d410
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_2(this, arID, &DAT_1436d434c);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d434c;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_2(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_2(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d434c)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14066d410

// @f4 0x14066d7b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14066d7c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace FG {
struct DBTraits;
class CoordData;
} // namespace FG
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::FG::CoordData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                  EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4350;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x14066d7c0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4350);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4350;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4350)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14066d7c0

// @f4 0x14066db70
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::CachedForEach<BSFaceGenDB::`anonymous namespace'::OutputDataInfoFunctor>   bsresourceentrydb.h:1156
namespace f4m_14066db80 {
struct EntryNode_14066db80 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_14066db80* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_14066db80* apEntry);

struct QueueSlot_14066db80 {
    EntryNode_14066db80* pHead;
    EntryNode_14066db80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14066db80* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_14066db80 {
    QueueSlot_14066db80 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14066db80* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14066db80 {
    uint64_t aHeader[8416];
    BucketQueue_14066db80 ReleaseQueue;

    void Release(EntryNode_14066db80* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_14066db80* DAT_1459de828;

struct LockCtx_14066db80 {
    void* pArg;
    EntryNode_14066db80** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_2(void* apLock, LockCtx_14066db80* apCtx);

struct CacheOwner_14066db80 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066db80
void CacheOwner_14066db80::CachedForEach(void* apArg) {
    EntryNode_14066db80* pEntry = 0;
    LockCtx_14066db80 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach_2(&uiLock, &ctx);
    if (pEntry) {
        DAT_1459de828->Release(pEntry);
    }
}
}   // namespace f4m_14066db80

// @f4 0x14066dbf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::CachedForEach<BSFaceGenDB::`anonymous namespace'::OutputDataInfoFuncto   bsresourceentrydb.h:1156
namespace f4m_14066dc00 {
struct EntryNode_14066dc00 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_14066dc00* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_14066dc00* apEntry);

struct QueueSlot_14066dc00 {
    EntryNode_14066dc00* pHead;
    EntryNode_14066dc00** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14066dc00* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_14066dc00 {
    QueueSlot_14066dc00 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14066dc00* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14066dc00 {
    uint64_t aHeader[8928];
    BucketQueue_14066dc00 ReleaseQueue;

    void Release(EntryNode_14066dc00* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_14066dc00* DAT_1458d08a0;

struct LockCtx_14066dc00 {
    void* pArg;
    EntryNode_14066dc00** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach(void* apLock, LockCtx_14066dc00* apCtx);

struct CacheOwner_14066dc00 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066dc00
void CacheOwner_14066dc00::CachedForEach(void* apArg) {
    EntryNode_14066dc00* pEntry = 0;
    LockCtx_14066dc00 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach(&uiLock, &ctx);
    if (pEntry) {
        DAT_1458d08a0->Release(pEntry);
    }
}
}   // namespace f4m_14066dc00

// @f4 0x14066de10
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:388
namespace f4m_14066de20 {
struct _14066de20_VolInt {
    volatile long v;
    _14066de20_VolInt() {}
    explicit _14066de20_VolInt(long x) : v(x) {}
};

static __forceinline long _14066de20_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _14066de20_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl(_14066de20_Lock* self, void* arg);
}


struct _14066de20_Lock {
    _14066de20_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _14066de20_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _14066de20_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_14066de20(void* arg);
};


void _14066de20_Lock::WithReadLock_14066de20(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_14066de20

// @f4 0x14066dec0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:388
namespace f4m_14066ded0 {
struct _14066ded0_VolInt {
    volatile long v;
    _14066ded0_VolInt() {}
    explicit _14066ded0_VolInt(long x) : v(x) {}
};

static __forceinline long _14066ded0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _14066ded0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_2(_14066ded0_Lock* self, void* arg);
}


struct _14066ded0_Lock {
    _14066ded0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _14066ded0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _14066ded0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_14066ded0(void* arg);
};


void _14066ded0_Lock::WithReadLock_14066ded0(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_14066ded0

// @f4 0x14066df70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:218
namespace f4m_14066df80 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign_2(void* extra, StatefulObject* object);
uint32_t BSFaceGenDB_OutputDataInfoFunctor_op_call_2(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4350;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4350 && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign_2(context->extra, current);
            result = BSFaceGenDB_OutputDataInfoFunctor_op_call_2(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_14066df80

// @f4 0x14066e060
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:218
namespace f4m_14066e070 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_14066e070(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_14066e070(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_14066e070(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign(void* extra, StatefulObject* object);
uint32_t BSFaceGenDB_OutputDataInfoFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d434c;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_14066e070(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d434c && TryAcquire_14066e070(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign(context->extra, current);
            result = BSFaceGenDB_OutputDataInfoFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_14066e070

// @f4 0x14066e150
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:45
namespace f4m_14066e160 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_14066e160(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_14066e160

// @f4 0x14066e1c0
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFa   bsresourceentryqueue.h:275
namespace f4m_14066e1d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_2(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_14066e1d0

// @f4 0x14066e2b0
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFa   bsresourceentryqueue.h:275
namespace f4m_14066e2c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_2(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_2(sink->target, node, index);
    }
}
}   // namespace f4m_14066e2c0

// @f4 0x14066e3a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:547
namespace f4m_14066e3b0 {
// A red-black tree node: the parent pointer and the colour share one word (bit 0 set = black).
struct TreeNode {
    void* unk00;
    void* unk08;
    TreeNode* left;         // 10
    TreeNode* right;        // 18
    void* unk20;
    uintptr_t parentColor;  // 28

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentColor & ~static_cast<uintptr_t>(1)); }
    void SetParent(TreeNode* parent)
    {
        parentColor &= 1;
        parentColor |= reinterpret_cast<uintptr_t>(parent);
    }
    bool IsBlack() const { return (parentColor & 1) != 0; }
    bool IsRed() const { return !IsBlack(); }
    void SetBlack() { parentColor |= 1; }
    void SetRed() { parentColor &= ~static_cast<uintptr_t>(1); }
    void SetColor(bool black) { parentColor = black ? (parentColor | 1) : (parentColor & ~static_cast<uintptr_t>(1)); }
};

struct RBTree {
    TreeNode* root;

    void RotateLeft(TreeNode* node)
    {
        TreeNode* pivot = node->right;
        TreeNode* parent = node->GetParent();
        TreeNode* inner = pivot->left;
        pivot->left = node;
        node->SetParent(pivot);
        node->right = inner;
        if (inner)
            inner->SetParent(node);
        if (!parent)
            root = pivot;
        else if (parent->left == node)
            parent->left = pivot;
        else
            parent->right = pivot;
        pivot->SetParent(parent);
    }

    void BSTIntrusiveRBTree_Rotate(TreeNode* node);  // rotate left
    void BSTIntrusiveRBTree_Rotate_2(TreeNode* node);  // rotate right
    bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** node, TreeNode** parent);
};

// One step of the delete fixup when the node is its parent's left child; returns true once balanced.
bool RBTree::BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** node, TreeNode** parent)
{
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(*parent);
        sibling = (*parent)->right;
    }
    TreeNode* nearChild = sibling->left;
    TreeNode* farChild = sibling->right;
    bool done = false;
    if ((!nearChild || nearChild->IsBlack()) && (!farChild || farChild->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!farChild || farChild->IsBlack()) {
            nearChild->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate(*parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14066e3b0

// @f4 0x14066e4e0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:547
namespace f4m_14066e4f0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14066e4f0

// @f4 0x14066e620
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:491
namespace f4m_14066e630 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_14066e630

// @f4 0x14066e770
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:491
namespace f4m_14066e780 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_14066e780

// @f4 0x14066e8c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:436
namespace f4m_14066e8d0 {
struct TaggedTreeNode14066e8d0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode14066e8d0* left;
    TaggedTreeNode14066e8d0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_14066e8d0(TaggedTreeNode14066e8d0*& root, TaggedTreeNode14066e8d0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode14066e8d0* pivot = node->right;
    TaggedTreeNode14066e8d0* parent = reinterpret_cast<TaggedTreeNode14066e8d0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode14066e8d0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_14066e8d0

// @f4 0x14066e930
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:436
namespace f4m_14066e940 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_14066e940(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_14066e940

// @f4 0x14066e9a0
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::Ent   bsresourcestreamer.h:24
namespace f4m_14066e9b0 {
struct Resource;
struct ResourceData;

struct ResourceDispatch
{
    std::aligned_storage<0x18, 8>::type resourceMethods;
    ResourceData* (*getData)(Resource* resource);
};

struct Resource
{
    const ResourceDispatch* dispatch;
};

struct ResourceView
{
    const void* dispatch;
    void* context;
    Resource* resource;
};

ResourceData* BSResource_StreamRequestGetStreamKey(const ResourceView* view)
{
    Resource* resource = view->resource;
    if (resource)
        return resource->dispatch->getData(resource);
    return 0;
}
}   // namespace f4m_14066e9b0

// @f4 0x14066e9c0
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::Ent   bsresourcestreamer.h:24
namespace f4m_14066e9d0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* BSResource_StreamRequestGetStreamKey_2();
};

// The part's value, or null when there is no part.
void* Owner::BSResource_StreamRequestGetStreamKey_2()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_14066e9d0

// @f4 0x14066e9e0
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<unsigned char> > >   xmemory0:79
namespace f4m_14066e9f0 {
// Does nothing (an empty override or callback).
void std_Destroy_range()
{
}
}   // namespace f4m_14066e9f0

// @f4 0x14066e9f0
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<unsigned char> > >   xmemory0:96
namespace f4m_14066ea00 {
// Does nothing (an empty override or callback).
void std_Destroy_range_2()
{
}
}   // namespace f4m_14066ea00

// @f4 0x14066ea00
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<float> > >   xmemory0:79
namespace f4m_14066ea10 {
// Does nothing (an empty override or callback).
void std_Destroy_range_3()
{
}
}   // namespace f4m_14066ea10

// @f4 0x14066ea10
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<float> > >   xmemory0:96
namespace f4m_14066ea20 {
// Does nothing (an empty override or callback).
void std_Destroy_range_4()
{
}
}   // namespace f4m_14066ea20

// @f4 0x14066ea20
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<FanFgResidualS> > >   xmemory0:79
namespace f4m_14066ea30 {
extern "C" void FanFgResidualS_dtor(void* element);

// src: reasoned name — destroys the elements of a [begin, end) range of 0x88-byte objects.
void std_Destroy_range_5(void* begin, void* end)
{
    if (begin == end)
        return;

    do
    {
        FanFgResidualS_dtor(begin);
        begin = (uint8_t*)begin + 0x88;
    } while (begin != end);
}
}   // namespace f4m_14066ea30

// @f4 0x14066ea60
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<FanFgResidualS> > >   xmemory0:87
namespace f4m_14066ea70 {
extern "C" void FanFgResidualS_dtor(void* self);

extern "C" void std_Destroy_range_6(void* first, void* last)
{
    if (first == last) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(first);
    do {
        FanFgResidualS_dtor(p);
        p += 0x88;
    } while (p != last);
}
}   // namespace f4m_14066ea70

// @f4 0x14066eb30
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14066eb40 {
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
}   // namespace f4m_14066eb40

// @f4 0x14066eb50
// BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>::BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14066eb60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14066eb60

// @f4 0x14066eb70
// BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>::BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14066eb80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14066eb80

// @f4 0x14066eb90
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:145
namespace f4m_14066eba0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14066eba0

// @f4 0x14066ebd0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:145
namespace f4m_14066ebe0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14066ebe0

// @f4 0x14066ed10
// CSArray<FffTriDiffMorphS>::CSArray<FffTriDiffMorphS>
namespace f4m_14066ed20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14066ed20

// @f4 0x14066ed30
// CSArray<FffTriStatMorphS>::CSArray<FffTriStatMorphS>
namespace f4m_14066ed40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14066ed40

// @f4 0x14066ed50
// CSArray<FR2Vect3TC<float> >::CSArray<FR2Vect3TC<float> >
namespace f4m_14066ed60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14066ed60

// @f4 0x14066ed70
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:140
namespace f4m_14066ed80 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066ed80

// @f4 0x14066eda0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA   bsresourceentry.h:140
namespace f4m_14066edb0 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_2(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066edb0

// @f4 0x14066ee30
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::EntryDB<BSFaceGenDB::FG::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_14066ee40 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142cea5f8[];

struct _14066ee40_Derived;
extern "C" _14066ee40_Derived* DAT_1459de828;

struct _14066ee40_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _14066ee40_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _14066ee40_Base1 {
    uint8_t pad[0x10980];
    _14066ee40_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _14066ee40_Base2 {
    uint64_t val;
};

struct _14066ee40_Derived : public _14066ee40_Base0, public _14066ee40_Base1, public _14066ee40_Base2 {
    // src: reasoned name
    _14066ee40_Derived();
};

_14066ee40_Derived::_14066ee40_Derived() {
    _14066ee40_Base2* b = (_14066ee40_Base2*)((char*)this + 0x10a80);
    DAT_1459de828 = b ? (_14066ee40_Derived*)((char*)b - 0x10a80) : 0;
    vtbl = DAT_142cea5f8;
}
}   // namespace f4m_14066ee40

// @f4 0x14066eea0
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::EntryDB<BSFaceGenDB::TRI::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_14066eeb0 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_2(void* p);
extern "C" uint8_t DAT_142cea5c0[];

struct _14066eeb0_Derived;
extern "C" _14066eeb0_Derived* DAT_1458d08a0;

struct _14066eeb0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _14066eeb0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _14066eeb0_Base1 {
    uint8_t pad[0x11980];
    _14066eeb0_Base1() { BSResource_EntryDBBase_ctor_2(this); }
};

struct _14066eeb0_Base2 {
    uint64_t val;
};

struct _14066eeb0_Derived : public _14066eeb0_Base0, public _14066eeb0_Base1, public _14066eeb0_Base2 {
    // src: reasoned name
    _14066eeb0_Derived();
};

_14066eeb0_Derived::_14066eeb0_Derived() {
    _14066eeb0_Base2* b = (_14066eeb0_Base2*)((char*)this + 0x11a80);
    DAT_1458d08a0 = b ? (_14066eeb0_Derived*)((char*)b - 0x11a80) : 0;
    vtbl = DAT_142cea5c0;
}
}   // namespace f4m_14066eeb0

// @f4 0x14066ef10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourceentrydb.h:486
namespace f4m_14066ef20 {
// addr: 0x14066ef20
// src: PC_PDB_2019 0x14066ef20
// src: public symbol name, PC_PDB_2019 0x14066ef20

void* BSResource_DAP_Allocate(uint32_t size);

// BSTAtomicValue
struct AtomicValue_14066ef20
{
    AtomicValue_14066ef20(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066ef20& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache_14066ef20
{
    void Init()
    {
        lock = AtomicValue_14066ef20(0);
        void* mem = BSResource_DAP_Allocate(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue_14066ef20 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct Streamer_14066ef20
{
    Streamer_14066ef20* BSResource_Streamer_ctor();
    uint8_t pad[0x10500];
};

// BSResource::EntryQueue
struct EntryQueue_14066ef20
{
    void Init() { uiLock = 0; pHead = 0; ppTail = &pHead; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct EntryDBBase_14066ef20
{
    EntryDBBase_14066ef20* BSResource_EntryDBBase_ctor();

    void* pHead;                    // 0x00
    uint32_t uiSize;                // 0x08
    bool bFlag;                     // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache_14066ef20 cache;     // 0x80
    uint8_t pada8[0x100 - 0xa8];
    Streamer_14066ef20 streamer;    // 0x100
    EntryQueue_14066ef20 queues[32]; // 0x10600
    uint32_t uiQueueIndex;          // 0x10900
};

EntryDBBase_14066ef20* EntryDBBase_14066ef20::BSResource_EntryDBBase_ctor()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.BSResource_Streamer_ctor();
    for (int i = 31, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace f4m_14066ef20

// @f4 0x14066efd0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSRes   bsresourceentrydb.h:486
namespace f4m_14066efe0 {
struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct QueueNode;

struct NodeList
{
    uint32_t count;
    uint32_t unk04;
    QueueNode* head;
    QueueNode** tail;

    void Init()
    {
        count = 0;
        head = 0;
        tail = &head;
    }
};

void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_Streamer_ctor_2(void* tables);

struct TaskQueue
{
    void* unk00;
    uint32_t unk08;
    bool unk0C;
    uint8_t unk0D;
    uint16_t unk0E;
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
    AtomicValue lock;
    uint32_t unk84;
    void** slots;
    uint32_t capacity;
    uint32_t unk94;
    uint32_t used;
    uint32_t growBy;
    uint32_t unkA0;

    TaskQueue* BSResource_EntryDBBase_ctor_2();
};

TaskQueue* TaskQueue::BSResource_EntryDBBase_ctor_2()
{
    unk00 = 0;
    unk08 = 8;
    unk0C = false;
    lock = AtomicValue(0);
    void** memory = static_cast<void**>(BSResource_DAP_Allocate(0x200));
    capacity = 0x40;
    unk94 = 0;
    used = 0;
    slots = memory;
    growBy = 0x10;
    unkA0 = 0;
    memset(memory, 0, 0x200);
    BSResource_Streamer_ctor_2(reinterpret_cast<uint8_t*>(this) + 0x100);
    NodeList* lists = reinterpret_cast<NodeList*>(reinterpret_cast<uint8_t*>(this) + 0x11600);
    int remaining = 31;
    int i = 0;
    do
    {
        lists[i].Init();
        ++i;
    } while (--remaining >= 0);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x11900) = 0;
    return this;
}
}   // namespace f4m_14066efe0

// @f4 0x14066f110
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDB
namespace f4m_14066f120 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14066f120

// @f4 0x14066f130
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBT
namespace f4m_14066f140 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14066f140

// @f4 0x14066f150
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusi   bstlocklessqueue.h:386
namespace f4m_14066f160 {
struct _14066f160_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _14066f160_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _14066f160_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _14066f160_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_14066f160_Ring* r, _14066f160_Entry* e);

struct LockFreeEntryMap_14066f160 {
    _14066f160_Entry entries[512];
    _14066f160_Ring ring1;
    _14066f160_Ring ring2;

    LockFreeEntryMap_14066f160();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_14066f160::LockFreeEntryMap_14066f160() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_14066f160

// @f4 0x14066f330
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiv   bstlocklessqueue.h:386
namespace f4m_14066f340 {
struct _14066f340_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _14066f340_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _14066f340_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _14066f340_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(_14066f340_Ring* r, _14066f340_Entry* e);

struct LockFreeEntryMap_14066f340 {
    _14066f340_Entry entries[512];
    _14066f340_Ring ring1;
    _14066f340_Ring ring2;

    LockFreeEntryMap_14066f340();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_14066f340::LockFreeEntryMap_14066f340() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&ring2, &entries[i]);
    }
}
}   // namespace f4m_14066f340

// @f4 0x14066f510
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDB   bstlocklessqueue.h:193
namespace f4m_14066f520 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_14066f520

// @f4 0x14066f550
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBT   bstlocklessqueue.h:193
namespace f4m_14066f560 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_2()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_14066f560

// @f4 0x14066f590
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:341
namespace f4m_14066f5a0 {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* BSResource_DAP_Allocate(uint32_t size);

// src: reasoned name
struct AtomicValue_14066f5a0
{
    AtomicValue_14066f5a0(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066f5a0& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache_14066f5a0
{
    EntryCache_14066f5a0* BSResource_REntryCache_ctor();

    AtomicValue_14066f5a0 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache_14066f5a0* EntryCache_14066f5a0::BSResource_REntryCache_ctor()
{
    lock = AtomicValue_14066f5a0(0);
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_14066f5a0

// @f4 0x14066f5f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:341
namespace f4m_14066f600 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable14066f600 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable14066f600();
};

SlotTable14066f600::SlotTable14066f600()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_14066f600

// @f4 0x14066f6a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:441
namespace f4m_14066f6b0 {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObj; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits { struct ArgsType { uint8_t unk00; __forceinline ArgsType() : unk00(0) {} }; }; } }
class LockFreeEntryMap_14066f160 { public: uint8_t unk00[0xc400]; LockFreeEntryMap_14066f160(); };

extern "C" uint8_t DAT_1437335a0[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::FG::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};



template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];

    LockFreeEntryMap_14066f160 Queue;
    TargetArgs CArgsA[N];

    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x14066f6b0
template <>
BSResource::Streamer<BSResource::TargetHandle, 512>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(DAT_1437335a0))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace f4m_14066f6b0

// @f4 0x14066f790
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:441
namespace f4m_14066f7a0 {
// addr: 0x14066f7a0
// src: PC_PDB_2019 0x14066f7a0
// src: public symbol name, PC_PDB_2019 0x14066f7a0

extern "C" void BSFixedString_ctor_3(void* p);
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_2(void* p);

// BSFixedString
struct FixedString_14066f7a0
{
    FixedString_14066f7a0() { BSFixedString_ctor_3(this); }

    void* data;
};

// BSTLocklessQueue::ObjMultiProdCons
struct RequestQueue_14066f7a0
{
    RequestQueue_14066f7a0() { BSTLocklessQueue_ObjQueueBase_ctor_2(this); }

    uint8_t storage[0xc400];
};

extern uint32_t DAT_14373359c;

// BSResource::ID plus location
struct StreamerEntry_14066f7a0
{
    StreamerEntry_14066f7a0() : uiFile(0), usExt(0), ucFlags(0) {}

    FixedString_14066f7a0 strDir;    // 0x00
    uint32_t uiFile;         // 0x08
    uint16_t usExt;          // 0x0c
    uint8_t ucFlags;         // 0x0e
    FixedString_14066f7a0 strName;   // 0x10
};

struct SpinLock_14066f7a0
{
    SpinLock_14066f7a0() : uiLock(0) {}

    uint32_t uiLock;
    uint8_t pad[0x3c];
};

struct StreamerNode_14066f7a0
{
    StreamerNode_14066f7a0() : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0), ui30(0) {}

    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    uint32_t ui30;
};

// BSResource::Streamer
struct Streamer_14066f7a0
{
    Streamer_14066f7a0();

    uint8_t aBuffer[0x2000];                 // 0x00000
    RequestQueue_14066f7a0 queue;            // 0x02000
    StreamerEntry_14066f7a0 aEntries[512];   // 0x0e400
    SpinLock_14066f7a0 schedLock;            // 0x11400
    int64_t iHead;                           // 0x11440
    int64_t iTail;                           // 0x11448
    StreamerNode_14066f7a0 node;             // 0x11450
    void* volatile pFirst;                   // 0x11488
    void* pLast;                             // 0x11490
    uint32_t* pName;                         // 0x11498
    uint32_t uiCount;                        // 0x114a0
};

Streamer_14066f7a0::Streamer_14066f7a0() : iHead(-1), iTail(-1), pFirst(0), pLast(0), pName(&DAT_14373359c), uiCount(0)
{
    iHead = 0;
    iTail = 0;
    memset(aBuffer, 0, sizeof(aBuffer));
}
}   // namespace f4m_14066f7a0

// @f4 0x14066fa10
// BSFaceGenDB::TRI::DBTraits::ArgsType::ArgsType   bsfacegendb.h:63
namespace f4m_14066fa20 {
extern "C" void BSFixedString_ctor_4(void* self, void* other);

struct Cls_14066fa20 {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
};

extern "C" Cls_14066fa20* DBTraits_ArgsType_ctor(Cls_14066fa20* self, Cls_14066fa20* other)
{
    BSFixedString_ctor_4(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    return self;
}
}   // namespace f4m_14066fa20

// @f4 0x14066fa50
// BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_14066fa60 {
uint64_t BSFixedString_ctor_4(uint64_t);

uint64_t EntryDBTraits_CArgs_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3);
    *reinterpret_cast<uint8_t*>((arg1 + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    BSFixedString_ctor_4((arg1 + 8));
    return arg1;
}
}   // namespace f4m_14066fa60

// @f4 0x14066fa80
// BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_14066fa90 {
struct RefPtr {
    void* pointee;
};

void BSFixedString_ctor_4(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* EntryDBTraits_CArgs_ctor_2(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    BSFixedString_ctor_4(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_14066fa90

// @f4 0x14066fab0
// BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_14066fac0 {
extern "C" {
    void BSFixedString_ctor_3(void* param);
}

void* EntryDBTraits_CArgs_ctor_3(void* self) {
    ((uint8_t*)self)[0] = 0;
    BSFixedString_ctor_3((uint8_t*)self + 8);
    return self;
}
}   // namespace f4m_14066fac0

// @f4 0x14066fad0
// BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_14066fae0 {
extern "C" void BSFixedString_ctor_4(void* dst, void* src);

struct Cls_14066fae0 {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t f0c;
    uint8_t f0d;
    uint8_t f0e;
    uint8_t unk0f;
    uint8_t unk10[8];
};

extern "C" Cls_14066fae0* EntryDBTraits_CArgs_ctor_4(Cls_14066fae0* self, void* src, Cls_14066fae0* other)
{
    BSFixedString_ctor_4(self, other);
    self->f08 = other->f08;
    self->f0c = other->f0c;
    self->f0d = other->f0d;
    self->f0e = other->f0e;
    BSFixedString_ctor_4(&self->unk10, src);
    return self;
}
}   // namespace f4m_14066fae0

// @f4 0x14066fb30
// BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_14066fb40 {
extern "C" void BSFixedString_ctor_4(void* self, void* other);

struct Cls_14066fb40 {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint64_t unk10;
};

extern "C" Cls_14066fb40* EntryDBTraits_CArgs_ctor_5(Cls_14066fb40* self, Cls_14066fb40* other)
{
    BSFixedString_ctor_4(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    BSFixedString_ctor_4(&self->unk10, &other->unk10);
    return self;
}
}   // namespace f4m_14066fb40

// @f4 0x14066fb80
// FanFgFileDataS::FanFgFileDataS
namespace f4m_14066fb90 {
// addr: 0x14066fb90
// src: public symbols, FanFgFileDataS::FanFgFileDataS

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct FanFgVecF_14066fb90 : public std::_Container_base0 {
    float* _Myfirst;
    float* _Mylast;
    float* _Myend;
    FanFgVecF_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear()
    {
        _Orphan_all();
        _Mylast = _Myfirst;
    }
};

struct FR2MatrixVTCFloat_14066fb90 {
    FanFgVecF_14066fb90 data;
    unsigned int rows;
    unsigned int cols;
    FR2MatrixVTCFloat_14066fb90() : rows(0), cols(0) { data.clear(); }
};

struct FanFgVecR_14066fb90 : public std::_Container_base0 {
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    FanFgVecR_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct FanFgVecB_14066fb90 : public std::_Container_base0 {
    unsigned char* _Myfirst;
    unsigned char* _Mylast;
    unsigned char* _Myend;
    FanFgVecB_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct FanFgFileDataS_14066fb90 {
    unsigned int egmKey;
    unsigned int egtKey;
    FR2MatrixVTCFloat_14066fb90 coord[4];
    FanFgVecR_14066fb90 residualCtrls;
    FanFgVecB_14066fb90 detailTexJpeg;

    FanFgFileDataS_14066fb90();
};

FanFgFileDataS_14066fb90::FanFgFileDataS_14066fb90()
{
}
}   // namespace f4m_14066fb90

// @f4 0x14066fc30
// FffTriFileDataS::FffTriFileDataS   trifileio.hpp:314
namespace f4m_14066fc40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data of a face TRI file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class FffTriFileDataS {
public:
    FffTriFileDataS();

    BSTArray vertices;
    BSTArray triangles;
    BSTArray morphs;
};

// src: modding community (Buffout 4 PDB)
FffTriFileDataS::FffTriFileDataS()
{
}
}   // namespace f4m_14066fc40

// @f4 0x14066fc80
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:109
namespace f4m_14066fc90 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_2(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    BSFixedString_ctor_2(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_14066fc90

// @f4 0x14066fcd0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:104
namespace f4m_14066fce0 {
void* BSFixedString_ctor_2(void** dst, void** src);

struct Holder {
    void*  p0;
    void*  p1;
    int    f10;
};

Holder* BSQueuedResourceCollection_HandleEntry_ctor_2(Holder* self, void** a, void** b) {
    self->p0 = *a;
    *a = 0;
    BSFixedString_ctor_2(&self->p1, b);
    self->f10 = -1;
    return self;
}
}   // namespace f4m_14066fce0

// @f4 0x14066fd70
// BSFaceGenDB::`anonymous namespace'::NameContext::NameContext   bsfacegendb.cpp:53
namespace f4m_14066fd80 {
struct MeshPath
{
    char buffer[260];
    const char* relativePath;
};

const char* BSResource_PrepareName(char* destination, uint32_t capacity, const char* path, const char* prefix);

MeshPath* BSFaceGenDB_NameContext_ctor(MeshPath* mesh, const char* path)
{
    mesh->relativePath = BSResource_PrepareName(mesh->buffer, sizeof(mesh->buffer), path, "meshes\\");
    return mesh;
}
}   // namespace f4m_14066fd80

// @f4 0x14066fe10
// BSTArray<short,BSTArrayHeapAllocator>::~BSTArray<short,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14066fe20 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ShortArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14066fe20

// @f4 0x14066fe50
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::~BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14066fe60 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSTArray_dtor_2(int64_t *argument1)
{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = *argument1;
  if (value3 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14066fe60

// @f4 0x14066ff00
// BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>::~BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14066ff10 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct Entry_FUN_14066ff10 {
    BSFixedString name;
    uint8_t unk08[0x10];
    BSTArrayHeapAllocator allocator;    // +0x18
    BSTArrayBase count;                 // +0x28
    uint8_t unk2C[4];
};

struct EntryArray_FUN_14066ff10 {
    BSTArrayHeapAllocator allocator;    // +0x00
    BSTArrayBase count;                 // +0x10
};

void BSTArray_dtor_3(EntryArray_FUN_14066ff10* array)
{
    Entry_FUN_14066ff10* e = static_cast<Entry_FUN_14066ff10*>(array->allocator.data);
    if (e) {
        uint32_t size = array->count.size;
        if (size) {
            size_t n = size;
            do {
                if (e->allocator.data) {
                    e->allocator.Deallocate();
                    e->count.size = 0;
                }
                BSTArrayBase_dtor(&e->count);
                BSTArrayHeapAllocator_dtor(&e->allocator);
                e->name.~BSFixedString();
                ++e;
                --n;
            } while (n);
        }
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_14066ff10

// @f4 0x14066ffb0
// BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>::~BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14066ffc0 {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FR2Vect3TCFloatArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14066ffc0

// @f4 0x14066fff0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:149
namespace f4m_140670000 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140670000

// @f4 0x140670110
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:149
namespace f4m_140670120 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_2(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140670120

// @f4 0x140670290
// CSArray<short>::~CSArray<short>
namespace f4m_1406702a0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406702a0

// @f4 0x1406702d0
// CSArray<unsigned int>::~CSArray<unsigned int>
namespace f4m_1406702e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_dtor_2(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1406702e0

// @f4 0x140670330
// CSArray<FR2Vect3TC<float> >::~CSArray<FR2Vect3TC<float> >
namespace f4m_140670340 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_dtor_3(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140670340

// @f4 0x140670390
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::~EntryDB<BSFaceGenDB::FG::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1406703a0 {
// Family reference: matched local task-0993; this target has 32 drains, 512 strings, stride 16 and distinct FaceGen bindings.
// src: RTTI identifies BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void BSResource_EntryBucketQueue_Process_2(Pool**);};
struct Embedded {void* field0;void BSResource_REntryCache_Clear();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void BSResource_EntryDBBase_EmptyLoadQueue();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x10600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x10508);}
};
void BSResource_DAP_Deallocate(void*);void BSResource_IEntryDB_dtor(void*);
extern void* DAT_1459de828;
extern const unsigned char DAT_142cea5f8[];
namespace BSFaceGenDB {namespace FG {struct DBTraits;}}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::~EntryDB(){vtable=DAT_142cea5f8;{Pool* current=&pool;current->BSResource_EntryDBBase_EmptyLoadQueue();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().BSResource_EntryBucketQueue_Process_2(&context);DAT_1459de828=0;StringEntry* end=current->StringEnd();for(int i=511;i>=0;--i)(--end)->name.~BSFixedString();current->field80.BSResource_REntryCache_Clear();BSResource_DAP_Deallocate(current->allocation);}BSResource_IEntryDB_dtor(this);}
}   // namespace f4m_1406703a0

// @f4 0x140670450
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::~EntryDB<BSFaceGenDB::TRI::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_140670460 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x11470];
    unsigned char m11500;
    uint8_t pad11501[0xff];
    unsigned char m11600;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern void* DAT_1458d08a0;
extern uint8_t DAT_142cea5c0[];
void BSResource_EntryBucketQueue_Process(void*, void*);
void BSResource_REntryCache_Clear_2(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_2(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142cea5c0;
    Object2* sub2 = (Object2*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_2(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            BSResource_EntryBucketQueue_Process(&sub2->m11600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458d08a0 = (void*)cur;
    uintptr_t cur2 = (uintptr_t)&sub2->m11500;
    int cur3 = 0x1ff;
    do
    {
        cur2 -= 0x18;
        Object4* sub3 = (Object4*)cur2;
        BSFixedString_dtor(&sub3->m10);
        BSFixedString_dtor(sub3);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_2(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_140670460

// @f4 0x140670510
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResou   bsresourceentrydb.h:488
namespace f4m_140670520 {
struct ResourcePool;
struct FixedString
{
    const void* entry;
};

struct StringRecord
{
    FixedString name;
    uintptr_t recordState;
};

struct PoolLock
{
    uint32_t state;
    uint32_t waiters;
};

struct StringCache
{
    uint8_t cacheHeader[0x80];
    PoolLock lock;
    ResourcePool* pool;
    uint8_t cacheStorage[0xe478];
    StringRecord records[512];
};

void BSFixedString_dtor(FixedString* name);
void BSResource_REntryCache_Clear(PoolLock* lock);
void BSResource_DAP_Deallocate(ResourcePool* pool);

void BSResource_EntryDBBase_dtor(StringCache* cache)
{
    int remaining = (sizeof(cache->records) / sizeof(cache->records[0])) - 1;
    StringRecord* end = cache->records + (sizeof(cache->records) / sizeof(cache->records[0]));
    do
    {
        --end;
        BSFixedString_dtor(&end->name);
    } while (--remaining >= 0);

    BSResource_REntryCache_Clear(&cache->lock);
    BSResource_DAP_Deallocate(cache->pool);
}
}   // namespace f4m_140670520

// @f4 0x140670570
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSRe   bsresourceentrydb.h:488
namespace f4m_140670580 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_2(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls_140670580 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x8];
    void* ptr88;
};

extern "C" void BSResource_EntryDBBase_dtor_2(Cls_140670580* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x11500;
    int edi = 0x1FF;
    do {
        rbx -= 0x18;
        BSFixedString_dtor(rbx + 0x10);
        BSFixedString_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear_2(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* p = self->ptr88;
    BSResource_DAP_Deallocate(p);
}
}   // namespace f4m_140670580

// @f4 0x1406705f0
// FR2MatrixVTC<float>::~FR2MatrixVTC<float>   matrixvt.hpp:91
namespace f4m_140670600 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FR2MatrixVTC_dtor(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670600

// @f4 0x1406706c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:346
namespace f4m_1406706d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1406706d0

// @f4 0x1406706e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:346
namespace f4m_1406706f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_2(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_2(NiAVObject* object)
{
    BSResource_REntryCache_Clear_2(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1406706f0

// @f4 0x140670700
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGen   bsresourceentrydb.h:351
namespace f4m_140670710 {
struct EntryNode_140670710 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_140670710* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_140670710* apEntry);

struct QueueSlot_140670710 {
    EntryNode_140670710* pHead;
    EntryNode_140670710** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140670710* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_140670710 {
    QueueSlot_140670710 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140670710* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140670710 {
    uint64_t aHeader[8416];
    BucketQueue_140670710 ReleaseQueue;
};

extern "C" EntryDBMgr_140670710* DAT_1459de828;

struct RHandle_140670710 {
    EntryNode_140670710* pEntry;
    ~RHandle_140670710();
};

// src: PC_PDB_2019 0x140670710
RHandle_140670710::~RHandle_140670710() {
    EntryNode_140670710* entry = pEntry;
    if (entry) {
        EntryDBMgr_140670710* db = DAT_1459de828;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140670710

// @f4 0x140670760
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:449
namespace f4m_140670770 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSResource_Streamer_dtor(void* self)
{
    int count = 0x1FF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x10408;
    do {
        p -= 0x10;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_140670770

// @f4 0x1406707a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:449
namespace f4m_1406707b0 {
extern "C" void BSFixedString_dtor(void* self);

struct Element_1406707b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSResource_Streamer_dtor_2(uint8_t* self)
{
    uint8_t* p = self + 0x11400;
    int32_t count = 0x1ff;
    do {
        p -= 0x18;
        BSFixedString_dtor(p + 0x10);
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1406707b0

// @f4 0x1406707f0
// std::vector<unsigned char,std::allocator<unsigned char> >::~vector<unsigned char,std::allocator<unsigned char> >   vector:899
namespace f4m_140670800 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_dtor(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670800

// @f4 0x140670860
// std::vector<float,std::allocator<float> >::~vector<float,std::allocator<float> >   vector:899
namespace f4m_140670870 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_dtor_2(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140670870

// @f4 0x1406709e0
// FanFgResidualS::~FanFgResidualS
namespace f4m_1406709f0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void (*DAT_142c176f8)(void* self);

struct Cls_1406709f0 {
    uint8_t unk00[0x68];
};

extern "C" void FanFgResidualS_dtor(Cls_1406709f0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    int edi = 3;
    do {
        rbx -= 0x20;
        if (*reinterpret_cast<void**>(rbx) != nullptr) {
            (DAT_142c176f8)(rbx);
            void* rsi = *reinterpret_cast<void**>(rbx);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
            *reinterpret_cast<void**>(rbx) = nullptr;
            *reinterpret_cast<void**>(rbx + 8) = nullptr;
            *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
        }
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_1406709f0

// @f4 0x140670a70
// FffTriDiffMorphS::~FffTriDiffMorphS
namespace f4m_140670a80 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x10.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x10];
    HeapArray array;

    void FffTriDiffMorphS_dtor();
};

void BSFixedString_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FffTriDiffMorphS_dtor()
{
    array.Destroy();
    BSFixedString_dtor(this);
}
}   // namespace f4m_140670a80

// @f4 0x140670b20
// FffTriMorphS::~FffTriMorphS
namespace f4m_140670b30 {
void BSFixedString_dtor();

void FffTriMorphS_dtor(void)
{
    BSFixedString_dtor();
    return;
}
}   // namespace f4m_140670b30

// @f4 0x140670b30
// FffTriStatMorphS::~FffTriStatMorphS
namespace f4m_140670b40 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void FffTriStatMorphS_dtor();
};

void BSFixedString_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FffTriStatMorphS_dtor()
{
    array.Destroy();
    BSFixedString_dtor(this);
}
}   // namespace f4m_140670b40

// @f4 0x140670c00
// BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140670c10 {
// BSStringPool::Entry: a string pool node; only its address is used here. // src: PDB 1.10.155
namespace BSStringPool {
    struct Entry;
}

// Facegen coordinate file payload; its destructor is FanFgFileDataS_dtor. // src: PDB 1.10.155
struct FanFgFileDataS {
    unsigned int egmKey;
    unsigned int egtKey;
};

// Object with an intrusive reference count. // src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

namespace BSFaceGenDB {
    // Common header of the facegen database entries. // src: PDB 1.10.155
    struct BaseData : BSIntrusiveRefCounted {
        BSFixedString Name;
    };

    namespace FG {
        // Coordinate-morph entry of the facegen database. // src: PDB 1.10.155
        struct CoordData : BaseData {
            FanFgFileDataS Data;
        };
    }
}

// BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>. // src: PDB 1.10.155
struct BSTSmartPointer {
    BSFaceGenDB::FG::CoordData* pPtr;
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};

// ~FanFgFileDataS. // src: PDB 1.10.155
void FanFgFileDataS_dtor(FanFgFileDataS* aThis);

// ~BSFixedString. // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* aThis);

// MemoryManager::UpdateInitState. // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* aCbuffer, unsigned int* aFence);

// MemoryManager::Deallocate. // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* aCbuffer, void* aMemory, bool aFree);

// MemoryManager::Instance's static buffer (cbuffer) and init fence (uiinitFence). // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

BSTSmartPointer& BSTSmartPointer::operator=(const BSTSmartPointer& aRhs)
{
    BSFaceGenDB::FG::CoordData* pPtr = aRhs.pPtr;
    BSFaceGenDB::FG::CoordData* pOld = this->pPtr;

    if (pPtr != pOld) {
        if (pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        this->pPtr = pPtr;
        if (pOld != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
            // Last reference released: destroy the payload, the name, then free the object.
            FanFgFileDataS_dtor(&pOld->Data);
            BSFixedString_dtor(&pOld->Name);
            if (DAT_1438cce00 != 2u)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pOld, false);
        }
    }
    return *this;
}
}   // namespace f4m_140670c10

// @f4 0x140670c80
// BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140670c90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FanFgFileDataS_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            FanFgFileDataS_dtor(p + 16);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140670c90

// @f4 0x140670d00
// BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140670d10 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void TRI_TriData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_2(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            TRI_TriData_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140670d10

// @f4 0x140670d80
// BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140670d90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void TRI_TriData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_3(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            TRI_TriData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140670d90

// @f4 0x140670df0
// NiPointer<BSFaceGenMorphData>::operator=   nismartpointer.h:155
namespace f4m_140670e00 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140670e00

// @f4 0x140670e30
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGen   bsresourceentrydb.h:353
namespace f4m_140670e40 {
// src: PC_PDB_2019 0x140670e40

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4192];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::FG::DBTraits>* db = DAT_1459de828;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140670e40

// @f4 0x140670eb0
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGen   bsresourceentrydb.h:353
namespace f4m_140670ec0 {
// src: PC_PDB_2019 0x140670ec0

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4448];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::TRI::DBTraits>* db = DAT_1458d08a0;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140670ec0

// @f4 0x140670f30
// BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_140670f40 {
struct RefPtr {
    void* pointee;
};

void BSFixedString_op_assign(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* EntryDBTraits_CArgs_op_assign(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    BSFixedString_op_assign(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_140670f40

// @f4 0x1406712a0
// BSFaceGenDB::`anonymous namespace'::OutputDataInfoFunctor::operator()   bsfacegendb.cpp:510
namespace f4m_1406712b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSsprintf(void*, int, const char*, int, void*);
void* FanFgFileDataS_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiBinaryStream_PutS(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*, void*, Object*);

int BSFaceGenDB_OutputDataInfoFunctor_op_call_2(Object4* apArg1, void* apArg2, Object* apArg3)
{
    Object3* value3 = apArg3->m0->m20;
    if (apArg3->m0->m20 != 0)
    {
        void* value2 = apArg3->m0->m20;
        _InterlockedIncrement((long*)&apArg3->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = BSFixedString_QString(&value3->m8, apArg2, apArg3);
    BSsprintf(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    NiBinaryStream_PutS(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        FanFgFileDataS_dtor(&value3->m10);
        BSFixedString_dtor(&value3->m8);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
    }
    return 1;
}
}   // namespace f4m_1406712b0

// @f4 0x140671360
// BSFaceGenDB::`anonymous namespace'::OutputDataInfoFunctor::operator()   bsfacegendb.cpp:503
namespace f4m_140671370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSsprintf(void*, int, const char*, int, void*);
void* TRI_TriData_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiBinaryStream_PutS(void*, void*);
void* BSFixedString_QString(void*, void*, Object*);

int BSFaceGenDB_OutputDataInfoFunctor_op_call(Object4* apArg1, void* apArg2, Object* apArg3)
{
    Object3* value3 = apArg3->m0->m20;
    if (apArg3->m0->m20 != 0)
    {
        void* value2 = apArg3->m0->m20;
        _InterlockedIncrement((long*)&apArg3->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = BSFixedString_QString(&value3->m8, apArg2, apArg3);
    BSsprintf(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    NiBinaryStream_PutS(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        TRI_TriData_dtor(value3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
    }
    return 1;
}
}   // namespace f4m_140671370

// @f4 0x140671400
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::`scalar deleting destructor'
namespace f4m_140671410 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671410

// @f4 0x140671460
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::`scalar deleting destructor'
namespace f4m_140671470 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor_2(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671470

// @f4 0x1406714c0
// BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1406714d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1406714d0

// @f4 0x140671520
// FanFgResidualS::`scalar deleting destructor'
namespace f4m_140671530 {
struct MemoryManager;
struct RenderResource;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
void FanFgResidualS_dtor(RenderResource* resource);

struct RenderResource
{
    RenderResource* FanFgResidualS_scalar_deleting_destructor(uint32_t deletionFlags);
};

RenderResource* RenderResource::FanFgResidualS_scalar_deleting_destructor(uint32_t deletionFlags)
{
    FanFgResidualS_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140671530

// @f4 0x140671580
// FffTriDiffMorphS::`scalar deleting destructor'
namespace f4m_140671590 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(Object*);

Object* FffTriDiffMorphS_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_140671590

// @f4 0x140671610
// FffTriStatMorphS::`scalar deleting destructor'
namespace f4m_140671620 {
struct FUN_140671620_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct FUN_140671620_Object {
    void* name;
    uint8_t base[0x10];
    FUN_140671620_Array array;
};

void BSTArrayHeapAllocator_Deallocate(FUN_140671620_Array* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(FUN_140671620_Array* array);
void BSFixedString_dtor(void* name);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: frees the array storage, tears down its members and the name, and releases the object on request.
FUN_140671620_Object* FffTriStatMorphS_scalar_deleting_destructor(FUN_140671620_Object* object, uint32_t flags)
{
    if (object->array.data) {
        BSTArrayHeapAllocator_Deallocate(&object->array);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array.size);
    BSTArrayHeapAllocator_dtor(&object->array);
    BSFixedString_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140671620

// @f4 0x140671700
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:365
namespace f4m_140671710 {
void BSFixedString_op_assign(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry(int64_t argument1,int64_t argument2,uint8_t *argument3)

{
  uint64_t value1;
  int64_t value2;
  
  value1 = *(uint64_t *)(argument2 + 0x38);
  value2 = (((((argument2 - argument1) + -0x2000) >> 6) & 0xffffffffU) + 0xe40) * 0x10;
  *argument3 = *(uint8_t *)(value2 + argument1);
  BSFixedString_op_assign((uint64_t)(argument3 + 8),(uint64_t)(value2 + argument1 + 8));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace f4m_140671710

// @f4 0x140671760
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:534
namespace f4m_140671770 {
struct _140671770_VolInt {
    volatile long v;
    _140671770_VolInt() {}
    explicit _140671770_VolInt(long x) : v(x) {}
};

static __forceinline long _140671770_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671770_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailImpl(_140671770_Lock* self, void* arg);
}


struct _140671770_Lock {
    _140671770_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671770_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140671770_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671770(void* arg);
};


void _140671770_Lock::WithReadLock_140671770(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671770

// @f4 0x140671810
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:254
namespace f4m_140671820 {
struct _140671820_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140671820_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4350[];
_140671820_Key** BSResource_REntryCache_Search(void* self, const _140671820_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailable(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140671820(void* self, const _140671820_Key* key) {
    _140671820_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4350);
    if (p && *p && *p != (_140671820_Key*)DAT_1436d4350) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140671820

// @f4 0x140671890
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:548
namespace f4m_1406718a0 {
struct _1406718a0_VolInt {
    volatile long v;
    _1406718a0_VolInt() {}
    explicit _1406718a0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406718a0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406718a0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl(_1406718a0_Lock* self, void* arg);
}


struct _1406718a0_Lock {
    _1406718a0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406718a0(void* arg);
};


void _1406718a0_Lock::WithReadLock_1406718a0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406718a0

// @f4 0x140671940
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:275
namespace f4m_140671950 {
struct _140671950_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140671950_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4350[];
_140671950_Key** BSResource_REntryCache_Search(void* self, const _140671950_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140671950(void* self, const _140671950_Key* key) {
    _140671950_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4350);
    if (p && *p && *p != (_140671950_Key*)DAT_1436d4350) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140671950

// @f4 0x1406719c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:562
namespace f4m_1406719d0 {
struct _1406719d0_VolInt {
    volatile long v;
    _1406719d0_VolInt() {}
    explicit _1406719d0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406719d0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406719d0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1406719d0_Lock* self, void* arg);
}


struct _1406719d0_Lock {
    _1406719d0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406719d0(void* arg);
};


void _1406719d0_Lock::WithReadLock_1406719d0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406719d0

// @f4 0x140671a70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:562
namespace f4m_140671a80 {
struct _140671a80_VolInt {
    volatile long v;
    _140671a80_VolInt() {}
    explicit _140671a80_VolInt(long x) : v(x) {}
};

static __forceinline long _140671a80_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671a80_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_2(_140671a80_Lock* self, void* arg);
}


struct _140671a80_Lock {
    _140671a80_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671a80_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140671a80_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671a80(void* arg);
};


void _140671a80_Lock::WithReadLock_140671a80(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671a80

// @f4 0x140671b20
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:296
namespace f4m_140671b30 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4350;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4350);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4350 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140671b30

// @f4 0x140671ba0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:296
namespace f4m_140671bb0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d434c;

Entry** BSResource_REntryCache_Search_2(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_2(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_2(a_map, a_key, &DAT_1436d434c);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d434c && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140671bb0

// @f4 0x140671c20
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:92
namespace f4m_140671c30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140671c30

// @f4 0x140671cb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:92
namespace f4m_140671cc0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140671cc0

// @f4 0x140671d40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:167
namespace f4m_140671d50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671d50

// @f4 0x140671dc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:167
namespace f4m_140671dd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671dd0

// @f4 0x140671f40
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:602
namespace f4m_140671f50 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown140671f50Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown140671f50Functor {
    const void* const* vtable;
    Unknown140671f50Allocator* allocator;
};

struct Unknown140671f50Field {
    void* unk00;
};

void BSFixedString_ctor_2(Unknown140671f50Field* field, Unknown140671f50Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown140671f50Item {
    Unknown140671f50Item(Unknown140671f50Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_2(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown140671f50Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown140671f50 {
public:
    Unknown140671f50Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown140671f50Item*>(items);
    }

    uint32_t BSTArray_Add(Unknown140671f50Item& item);

    Unknown140671f50Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown140671f50::BSTArray_Add(Unknown140671f50Item& item)
{
    Unknown140671f50Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown140671f50Item(static_cast<Unknown140671f50Item&&>(item));
    return index;
}
}   // namespace f4m_140671f50

// @f4 0x140671ff0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:176
namespace f4m_140672000 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140672000

// @f4 0x140672020
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:176
namespace f4m_140672030 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140672030

// @f4 0x140672050
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDB   bstlocklessqueue.h:218
namespace f4m_140672060 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem;

// Lock-free ring of 1024 item pointers: writers reserve a slot, fill it, then advance the commit index
// over every filled slot.
struct ItemRing
{
    QueueItem* slots[0x400];
    uint8_t pad2000[0x80];
    volatile long readIndex;     // 0x2080
    uint8_t pad2084[0x7c];
    volatile long commitIndex;   // 0x2100
    uint8_t pad2104[0x7c];
    volatile long reserveIndex;  // 0x2180
};

// Adds an item, waiting while the ring is full.
void BSTLocklessQueue_PtrMultiProdCons_Add(ItemRing* ring, QueueItem* item)
{
    long reserved = ring->reserveIndex;
    for (;;)
    {
        long next = reserved + 1;
        if (((ring->readIndex ^ next) & 0x3ff) == 0)
        {
            Sleep(0);
            reserved = ring->reserveIndex;
        }
        else if (_InterlockedCompareExchange(&ring->reserveIndex, next, reserved) == reserved)
        {
            break;
        }
        else
        {
            reserved = ring->reserveIndex;
        }
    }
    ring->slots[reserved & 0x3ff] = item;

    long committed = ring->commitIndex;
    while (ring->slots[committed & 0x3ff] && ring->commitIndex != ring->reserveIndex &&
           _InterlockedCompareExchange(&ring->commitIndex, committed + 1, committed) == committed)
        committed = ring->commitIndex;
}
}   // namespace f4m_140672060

// @f4 0x1406721a0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_1406721b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1406721b0

// @f4 0x140672200
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:554
namespace f4m_140672210 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140672210

// @f4 0x140672270
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:554
namespace f4m_140672280 {
// A pair of pointers handed back by the query.  src: reasoned name
struct PointerPair
{
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08

    PointerPair() {}
    PointerPair(const PointerPair& aOther)
        : m_pFirst(aOther.m_pFirst), m_pSecond(aOther.m_pSecond) {}
};

// The structure the query walks: a payload pointer, a block, a limit and an
// end pointer.  src: reasoned name
struct PointerStore
{
    void* m_unknown00;  // +0x00
    void* m_pValue;     // +0x08
    void* m_unknown10;  // +0x10
    void* m_pBlock;     // +0x18
    void* m_unknown20;  // +0x20
    void* m_pLimit;     // +0x28
    void* m_pEnd;       // +0x30

    PointerPair GetPair() const;
};

// Builds the pair for the exhausted end of the block chain.  src: reasoned name
inline PointerPair MakeEmptyPair(void* apLimit, void* apBlock)
{
    PointerPair result;
    if (apBlock)
    {
        void* pNext = (char*)apBlock + 0x400;
        if (apLimit >= pNext)
        {
            void* pValue = *(void**)pNext;
            if (pValue)
                apLimit = pValue;
        }
    }
    result.m_pFirst = apLimit;
    result.m_pSecond = 0;
    return result;
}

// Builds the pair for a populated store.  src: reasoned name
inline PointerPair MakeEntryPair(void* apValue, void* apEnd)
{
    PointerPair result;
    result.m_pSecond = apValue;
    result.m_pFirst = apValue ? apEnd : 0;
    return result;
}

// Picks the pair that describes the store's current position.  src: reasoned name
PointerPair PointerStore::GetPair() const
{
    return m_pEnd == m_pLimit
               ? MakeEmptyPair(m_pLimit, m_pBlock)
               : MakeEntryPair(m_pValue, m_pEnd);
}
}   // namespace f4m_140672280

// @f4 0x1406722e0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::CachedGetAt   bsresourceentrydb.h:1664
namespace f4m_1406722f0 {
// BSResource_EntryDB_CachedGetAt: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail) and hands it to the given holder (BSResource_RHandleType_op_assign_2); when the holder already holds that object it is
// cleared first. Returns whether an object was found. The owner, its table, the holder and the object are private
// stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail(void* key);

    uint8_t unknown000[0x8];
};

struct ObjectHolder
{
    void BSResource_RHandleType_op_assign_2(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct TableOwner
{
    bool BSResource_EntryDB_CachedGetAt(void* key, ObjectHolder& holder, bool second);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDB_CachedGetAt(void* key, ObjectHolder& holder, bool second)
{
    FoundObject* found = second ? table.BSResource_REntryCache_AcquireIfAvailOrBusy(key) : table.BSResource_REntryCache_AcquireIfAvail(key);
    bool result = found != 0;
    if (holder.object == found)
        holder.BSResource_RHandleType_op_assign_2(0);
    holder.BSResource_RHandleType_op_assign_2(found);
    return result;
}
}   // namespace f4m_1406722f0

// @f4 0x140672350
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::CachedGetAt   bsresourceentrydb.h:830
namespace f4m_140672360 {
struct LookupEntry;

// Owner of the lookup table, which sits at 0x80.
struct LookupOwner
{
    uint8_t headerData[0x80];
    uint8_t table[0x10];  // 0x80
};

LookupEntry* BSResource_REntryCache_AcquireIfAvailOrBusy(void* table, uint32_t key);
LookupEntry* BSResource_REntryCache_AcquireIfAvail(void* table, uint32_t key);

// Looks key up in one of the two tables and reports whether an entry was found.
bool BSResource_EntryDBBase_CachedGetAt(LookupOwner* owner, uint32_t key, LookupEntry** entry, bool secondary)
{
    LookupEntry* found = secondary ? BSResource_REntryCache_AcquireIfAvailOrBusy(owner->table, key) : BSResource_REntryCache_AcquireIfAvail(owner->table, key);
    *entry = found;
    return found != 0;
}
}   // namespace f4m_140672360

// @f4 0x140672390
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1406723a0 {
struct Tag {};

void FG_DBTraits_Create(void*, void*, uint8_t, void*);

void BSResource_EntryDBBase_CallFactoryCreate(void* owner, void* first, void* second, uint8_t* flagSource, void* entry, Tag)
{
    FG_DBTraits_Create(first, second, *flagSource, (uint8_t*)entry + 0x20);
}
}   // namespace f4m_1406723a0

// @f4 0x1406723e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:635
namespace f4m_1406723f0 {
// An 8-byte record passed by value.
struct Extra_1406723f0
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler_1406723f0
{
	void BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler_1406723f0::BSResource_EntryDBBase_CallWaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_1406723f0

// @f4 0x140672410
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:635
namespace f4m_140672420 {
// An 8-byte record passed by value.
struct Extra_1406723f0
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler_140672420
{
	void BSResource_EntryDBBase_CallWaitForEntry_2(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler_140672420::BSResource_EntryDBBase_CallWaitForEntry_2(void* a_target, bool a_flag, unsigned int a_value, Extra_1406723f0 a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace f4m_140672420

// @f4 0x140672440
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_140672450 {
struct EntryNode_140672450 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_140672450* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_140672450* apEntry);

struct QueueSlot_140672450 {
    EntryNode_140672450* pHead;
    EntryNode_140672450** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140672450* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_140672450 {
    QueueSlot_140672450 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140672450* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_140672450 {
    uint64_t aHeader[8384];
    BucketQueue_140672450 CancelQueue;

    void CancelEntry(EntryNode_140672450* apEntry);
};

// src: PC_PDB_2019 0x140672450
void EntryDBBase_140672450::CancelEntry(EntryNode_140672450* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_140672450

// @f4 0x140672490
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1406724a0 {
struct EntryNode_1406724a0 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1406724a0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1406724a0* apEntry);

struct QueueSlot_1406724a0 {
    EntryNode_1406724a0* pHead;
    EntryNode_1406724a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1406724a0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1406724a0 {
    QueueSlot_1406724a0 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1406724a0* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1406724a0 {
    uint64_t aHeader[8896];
    BucketQueue_1406724a0 CancelQueue;

    void CancelEntry(EntryNode_1406724a0* apEntry);
};

// src: PC_PDB_2019 0x1406724a0
void EntryDBBase_1406724a0::CancelEntry(EntryNode_1406724a0* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1406724a0

// @f4 0x1406724e0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1406724f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_1406724f0

// @f4 0x1406724f0
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_140672500 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_2(void*);

void BSResource_EntryDB_CancelLoads_2(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_2(&apArg1->m100);
}
}   // namespace f4m_140672500

// @f4 0x140672500
// BSTArray<short,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140672510 {
// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ShortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140672510

// @f4 0x140672530
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140672540 {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void BSFixedString_dtor(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;
  
  value3 = *argument1;
  if (value3 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140672540

// @f4 0x140672670
// BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140672680 {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FR2Vect3TCFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140672680

// @f4 0x1406726a0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:367
namespace f4m_1406726b0 {
struct ChunkSlot {
    ChunkSlot* link;
};

struct ChunkQueue {
    uint64_t field_00;
    ChunkSlot* head;
    ChunkSlot** headLink;
    ChunkSlot* current;
    ChunkSlot* freeList;
    uint64_t field_28;
    ChunkSlot* cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(ChunkQueue* queue, ChunkSlot* block);

void BSTObjectArena_Clear(ChunkQueue* queue, bool release)
{
    if (queue->count != 0) {
        do {
            ChunkSlot* block = queue->head;
            queue->cursor += 1;
            ChunkSlot* end = block + 128;
            if (queue->cursor >= end) {
                ChunkSlot* next = end->link;
                if (block == queue->current) {
                    queue->field_28 = 0;
                    queue->cursor = 0;
                    queue->headLink = &queue->head;
                    queue->current = 0;
                } else {
                    queue->cursor = next;
                }
                if (release) {
                    BSTObjectArenaScrapAlloc_Deallocate(queue, block);
                } else {
                    end->link = queue->freeList;
                    queue->freeList = queue->head;
                }
                queue->head = next;
            }
            --queue->count;
        } while (queue->count != 0);
    }
    if (queue->head) {
        do {
            ChunkSlot* next = queue->head[128].link;
            if (queue->head == queue->current) {
                queue->field_28 = 0;
                queue->cursor = 0;
                queue->headLink = &queue->head;
                queue->current = 0;
            } else {
                queue->cursor = next;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
            } else {
                queue->head[128].link = queue->freeList;
                queue->freeList = queue->head;
            }
            queue->head = next;
        } while (queue->head);
    }
    queue->current = 0;
    queue->field_28 = 0;
    queue->cursor = 0;
    queue->headLink = &queue->head;
    if (release && queue->freeList) {
        do {
            ChunkSlot* next = queue->freeList[128].link;
            BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
            queue->freeList = next;
        } while (queue->freeList);
    }
}
}   // namespace f4m_1406726b0

// @f4 0x1406727f0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:367
namespace f4m_140672800 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140672800

// @f4 0x140672940
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDB   bstlocklessqueue.h:202
namespace f4m_140672950 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140672950 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140672950 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x400];  // 0
    Bucket_140672950 buckets[4];    // 2000
};

void Object_140672950::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140672950

// @f4 0x140672980
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBT   bstlocklessqueue.h:202
namespace f4m_140672990 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_2: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140672990 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140672990 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_2();

    uint64_t       table[0x400];  // 0
    Bucket_140672990 buckets[4];    // 2000
};

void Object_140672990::BSTLocklessQueue_PtrMultiProdCons_Clear_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140672990

// @f4 0x1406729c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:756
namespace f4m_1406729d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1406729d0

// @f4 0x140672a80
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:756
namespace f4m_140672a90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_2(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140672a90

// @f4 0x140672b40
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:346
namespace f4m_140672b50 {
struct QueueBlock
{
    void* items[128];
    QueueBlock* next;
};

struct QueueAllocator
{
    uint64_t unk00;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
};

// Block-linked queue of pointers: items are read from the head block and
// written to the tail block; emptied blocks are freed or kept for reuse.
struct BlockPointerQueue
{
    QueueAllocator allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    void** writePos;
    void** readPos;
    int32_t count;

    void BSTObjectArena_ClearFront(bool release);
};

// Drops the front item, retiring the head block once it has been read out.
void BlockPointerQueue::BSTObjectArena_ClearFront(bool release)
{
    ++readPos;
    if (readPos >= head->items + 128)
    {
        QueueBlock* next = head->next;
        if (head == tail)
        {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        }
        else
            readPos = next->items;
        if (release)
            allocator.BSTObjectArenaScrapAlloc_Deallocate(head);
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140672b50

// @f4 0x140672bd0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:346
namespace f4m_140672be0 {
// BSTObjectArena_ClearFront_2: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_2(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_2(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140672be0

// @f4 0x140672e00
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:770
namespace f4m_140672e10 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e10

// @f4 0x140672e80
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:770
namespace f4m_140672e90 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_2(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e90

// @f4 0x140673090
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_1406730a0 {
struct Local {
    uint8_t unknown000[0x10];
};

struct Object {
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Demand(void* field, void* source, Local* local, void* context, bool flag, uint64_t extra);

void BSResource_EntryDB_Demand(Object* object, void* source, void* context, bool flag, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Demand(&object->unknown100, source, BSResource_ID_ctor(&local), context, flag, extra);
}
}   // namespace f4m_1406730a0

// @f4 0x140673100
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_140673110 {
extern "C" void* BSResource_ID_ctor(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_2(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to BSResource_EntryDBBase_Demand_2 on the sub-object at offset 0x100, after a
// helper call resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_140673110(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_140673110[2];
    return BSResource_EntryDBBase_Demand_2(static_cast<char*>(a0) + 0x100, a1,
                         BSResource_ID_ctor(&resolved_140673110[0]), a2, a3, a4);
}
}   // namespace f4m_140673110

// @f4 0x140673170
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_140673180 {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry_140673180;

void BSResource_REntryCache_NoOpFunctor_3();
Entry_140673180* BSResource_REntryCache_Acquire_2(void* map, void* key, void (*create)());
Entry_140673180* BSResource_REntryCache_AcquireIfExist(void* map, void* key);
Entry_140673180* BSResource_REntryCache_Acquire_3(void* map, void* key, void** handle);
void BSResource_SDirectory2_GetReader(void** handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
void BSResource_RHandleType_op_assign_2(Entry_140673180** slot, int flags);

class Owner_140673180
{
public:
    int BSResource_EntryDBBase_Demand(void* arg, void* key, Entry_140673180** slot, bool create, void* extra);
    int BSResource_EntryDBBase_DemandEntry_2(void* arg, Entry_140673180* entry, Entry_140673180** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner_140673180::BSResource_EntryDBBase_Demand(void* arg, void* key, Entry_140673180** slot, bool create, void* extra)
{
    Entry_140673180* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_2(&map, key, BSResource_REntryCache_NoOpFunctor_3);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&map, key);
        if (!entry) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void* ref = &handle;
                entry = BSResource_REntryCache_Acquire_3(&map, key, &ref);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!entry)
        return 1;
    if (*slot == entry)
        BSResource_RHandleType_op_assign_2(slot, 0);
    return BSResource_EntryDBBase_DemandEntry_2(arg, entry, slot, extra, create);
}
}   // namespace f4m_140673180

// @f4 0x140673280
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_140673290 {
// Forwards to BSResource_EntryDBBase_Demand with a 16-byte temporary, set up by BSResource_ID_ctor, inserted as the third argument.
struct Setup
{
	void* unk00;
	void* unk08;
};

Setup* BSResource_ID_ctor(Setup* a_setup);
void BSResource_EntryDBBase_Demand(void* a_first, void* a_second, Setup* a_setup, void* a_third, bool a_flag, void* a_fourth);

void BSResource_EntryDBBase_Demand_3(void* a_first, void* a_second, void* a_third, bool a_flag, void* a_fourth)
{
	Setup setup;
	BSResource_EntryDBBase_Demand(a_first, a_second, BSResource_ID_ctor(&setup), a_third, a_flag, a_fourth);
}
}   // namespace f4m_140673290

// @f4 0x1406732e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1406732f0 {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry_1406732f0;

void BSResource_REntryCache_NoOpFunctor_4();
Entry_1406732f0* BSResource_REntryCache_Acquire(void* map, void* key, void (*create)());
Entry_1406732f0* BSResource_REntryCache_AcquireIfExist_2(void* map, void* key);
Entry_1406732f0* BSResource_REntryCache_Acquire_4(void* map, void* key, void** handle);
void BSResource_SDirectory2_GetReader(void** handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
void BSResource_RHandleType_op_assign(Entry_1406732f0** slot, int flags);

class Owner_1406732f0
{
public:
    int BSResource_EntryDBBase_Demand_2(void* arg, void* key, Entry_1406732f0** slot, bool create, void* extra);
    int BSResource_EntryDBBase_DemandEntry(void* arg, Entry_1406732f0* entry, Entry_1406732f0** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner_1406732f0::BSResource_EntryDBBase_Demand_2(void* arg, void* key, Entry_1406732f0** slot, bool create, void* extra)
{
    Entry_1406732f0* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&map, key, BSResource_REntryCache_NoOpFunctor_4);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_2(&map, key);
        if (!entry) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void* ref = &handle;
                entry = BSResource_REntryCache_Acquire_4(&map, key, &ref);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!entry)
        return 1;
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(arg, entry, slot, extra, create);
}
}   // namespace f4m_1406732f0

// @f4 0x1406733f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_140673400 {
extern "C" unsigned int* BSResource_ID_ctor(unsigned int* apID, const char* apName);
extern "C" int BSResource_EntryDBBase_Demand_2(void* apThis, const char* apNameNext, unsigned int* apID, void* arResult, bool abCreateIfNotExist, const void* arUserArgs);

int BSResource_EntryDBBase_Demand_4(void* apThis, const char* apNameNext, void* arResult, bool abCreateIfNotExist, const void* arUserArgs)
{
    unsigned int id[3];  // file, extension and directory hashes of the requested resource
    return BSResource_EntryDBBase_Demand_2(apThis, apNameNext, BSResource_ID_ctor(id, apNameNext), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace f4m_140673400

// @f4 0x140673450
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_140673460 {
struct LocalString_140673460
{
    const char* text;
};

struct SmartPtr_140673460
{
    void* p;
};

struct QueryContext_140673460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SmartPtr_140673460 data;
    unsigned int userFlags;
};

struct EntryObject_140673460
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual bool unk78(const LocalString_140673460* str) = 0;

    uint32_t unk08Data;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* context, const char* name, QueryContext_140673460* query,
                       EntryObject_140673460** entry, int* state, bool flag);
void BSResource_RHandleType_op_assign_2(void* arg4, QueryContext_140673460* query);
void BSFixedString_ctor_3(LocalString_140673460* str);
const char* BSFixedString_QString(LocalString_140673460* str);
void FG_DBTraits_Create(EntryObject_140673460** entry, const char* name, bool arg5,
                   SmartPtr_140673460& first);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(QueryContext_140673460* query);
void BSFixedString_dtor(LocalString_140673460* str);

uint32_t BSResource_EntryDBBase_DemandEntry_2(void* context, const char* name, QueryContext_140673460* query,
                       void* arg4, const bool* arg5, bool flag)
{
    EntryObject_140673460* entry = 0;
    int state = 0;

    uint32_t result = BSResource_EntryDBBaseUtil_DemandEntryAction(context, name, query, &entry, &state, flag);
    BSResource_RHandleType_op_assign_2(arg4, query);

    if (state == 1)
    {
        const char* pName = name;
        LocalString_140673460 text;
        BSFixedString_ctor_3(&text);

        if (name == 0 || *name == 0)
        {
            if (entry->unk78(&text))
                pName = BSFixedString_QString(&text);
        }

        FG_DBTraits_Create(&entry, pName, *arg5, query->data);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(query);
        BSFixedString_dtor(&text);
    }

    if (entry != 0)
        entry->DecRef();

    return result;
}
}   // namespace f4m_140673460

// @f4 0x140673560
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_140673570 {
// Handle string used as a local; its constructor and destructor are engine functions.
struct BSFixedString {
    uint64_t handle;
};

// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign(void* owner, Context* second);
void BSFixedString_ctor_3(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void TRI_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor_3(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        TRI_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_140673570

// @f4 0x1406736a0
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406736b0 {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*) throw();

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void BSFixedString_dtor() throw();
public:
    ~BSFixedString() { BSFixedString_dtor(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FffTriDiffMorphS {
    BSFixedString name;
    unsigned char morphParameters[8];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
    float scale;
    unsigned vertexCount;
    unsigned runOffset, runCount;
};

template <>
// src: PC_PDB_2019 0x1406736b0
void BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriDiffMorphS* next = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriDiffMorphS();
}
}   // namespace f4m_1406736b0

// @f4 0x140673720
// BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140673730 {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*) throw();

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void BSFixedString_dtor() throw();
public:
    ~BSFixedString() { BSFixedString_dtor(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FffTriStatMorphS {
    BSFixedString name;
    unsigned char morphParameters[16];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
};

template <>
// src: PC_PDB_2019 0x140673730
void BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriStatMorphS* next = static_cast<FffTriStatMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriStatMorphS();
}
}   // namespace f4m_140673730

// @f4 0x1406737b0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1406737c0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_1406737c0

// @f4 0x1406737c0
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1406737d0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_2(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter_2(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter_2(self + 0x100, a, 1); }
}   // namespace f4m_1406737d0

// @f4 0x1406737d0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1406737e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_1406737e0

// @f4 0x1406737e0
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1406737f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_2(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo_2(Object* apArg1)
{
    BSResource_Streamer_Reschedule_2(&apArg1->m200);
}
}   // namespace f4m_1406737f0

// @f4 0x1406739f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_140673a00 {
extern "C" void BSResource_EntryBucketQueue_Process_2(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_2((uint8_t*)self + 0x10600, &ptr);
}
}   // namespace f4m_140673a00

// @f4 0x140673a10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_140673a20 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_2(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x11600, &ptr);
}
}   // namespace f4m_140673a20

// @f4 0x140673a30
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_140673a40 {
extern "C" void BSResource_EntryBucketQueue_Process_2(void* target, void** pptr);

struct _140673a40_Inner {
    uint8_t arr[0x10600];
    uint64_t target;
};

struct _140673a40_Obj {
    uint8_t pad00[0x100];
    _140673a40_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140673a40(_140673a40_Obj* self, bool all) {
    if (all) {
        _140673a40_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process_2(&p->target, &ptr);
        }
    } else {
        _140673a40_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_2(&p->target, &ptr);
    }
}
}   // namespace f4m_140673a40

// @f4 0x140673ab0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_140673ac0 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process_2(char* container, Visitor* visitor);

// BSResource_EntryDB_FlushReleases_3: visits the container at offset 0x10700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_FlushReleases_3(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process_2(visitor.target + 0x10600, &visitor);
}
}   // namespace f4m_140673ac0

// @f4 0x140673ae0
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_140673af0 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _140673af0_Inner {
    uint8_t arr[0x11600];
    uint64_t target;
};

struct _140673af0_Obj {
    uint8_t pad00[0x100];
    _140673af0_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140673af0(_140673af0_Obj* self, bool all) {
    if (all) {
        _140673af0_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _140673af0_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_140673af0

// @f4 0x140673b60
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_140673b70 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process(char* container, Visitor* visitor);

// BSResource_EntryDB_FlushReleases_4: visits the container at offset 0x11700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_FlushReleases_4(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process(visitor.target + 0x11600, &visitor);
}
}   // namespace f4m_140673b70

// @f4 0x140673c40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:768
namespace f4m_140673c50 {
// BSResource::EntryDBBase<BSFaceGenDB::TRI traits>::ForceLoadEntry  // src: PDB 1.10.155

struct FixedString
{
    void* data;
};

struct FaceGenTriUserArgs
{
    FixedString WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

struct FaceGenTriCArgs
{
    FaceGenTriUserArgs UserArgs;
    FixedString NameText;
};

struct FaceGenTriBucket
{
    void* slots[3];
};

struct FaceGenReleaseQueue
{
    FaceGenTriBucket Buckets[32];
    volatile unsigned int uiStep;
};

struct FaceGenStreamer
{
    char unused;
};

struct FaceGenTriEntryDB
{
    char pad0[0x100];
    FaceGenStreamer EStreamer;
    char pad1[0x114ff];
    FaceGenReleaseQueue ReleaseQueue;
};

extern "C" void BSFixedString_ctor_3(FixedString* pString);
extern "C" void BSFixedString_dtor(FixedString* pString);
extern "C" void* BSResource_Streamer_PopMatchingEntry(FaceGenStreamer* pStreamer, void* apEntry, FaceGenTriCArgs* pArgs);
extern "C" void BSResource_EntryDBBase_LoadEntryFromQueue(FaceGenTriEntryDB* pDB, void* apEntry, FaceGenTriCArgs* pArgs, bool bImmediate);
extern "C" int BSResource_EntryDBBaseUtil_ForceWaitAction(void* apEntry, void* pIEntryDB);
extern "C" void BSResource_EntryQueue_Push(FaceGenTriBucket* pBucket, void* apEntry);

void BSResource_EntryDBBase_ForceLoadEntry_3(FaceGenTriEntryDB* pDB, void* apEntry, void* pIEntryDB)
{
    FaceGenTriCArgs args;
    BSFixedString_ctor_3(&args.UserArgs.WrinkleMapPath);
    args.UserArgs.uiBaseVertexCount = 0;
    args.UserArgs.bHair = false;
    args.UserArgs.bOverrideBaseVertexCount = false;
    args.UserArgs.bHasWrinkleData = false;
    BSFixedString_ctor_3(&args.NameText);

    if (BSResource_Streamer_PopMatchingEntry(&pDB->EStreamer, apEntry, &args) != nullptr)
    {
        BSResource_EntryDBBase_LoadEntryFromQueue(pDB, apEntry, &args, false);
    }
    else if (BSResource_EntryDBBaseUtil_ForceWaitAction(apEntry, pIEntryDB) == 1)
    {
        unsigned int bucketIndex = pDB->ReleaseQueue.uiStep + 31;
        bucketIndex &= 0x1F;
        BSResource_EntryQueue_Push(&pDB->ReleaseQueue.Buckets[bucketIndex], apEntry);
    }

    BSFixedString_dtor(&args.NameText);
    BSFixedString_dtor(&args.UserArgs.WrinkleMapPath);
}
}   // namespace f4m_140673c50

// @f4 0x140673d20
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_140673d30 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_3();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_3(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, BSResource_REntryCache_NoOpFunctor_3);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_3(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140673d30

// @f4 0x140673dd0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_140673de0 {
struct Resource;
struct ResourceId;
struct ResourceCache;
struct ResourceRegistry;

struct RegistryReadLock
{
    ResourceRegistry* registry;
};

struct CacheReadContext
{
    RegistryReadLock* lock;
};

typedef void (*LoadCallback)();

Resource* BSResource_REntryCache_Acquire(ResourceCache* cache, const ResourceId& id, LoadCallback callback);
Resource* BSResource_REntryCache_AcquireIfExist_2(ResourceCache* cache, const ResourceId& id);
Resource* BSResource_REntryCache_Acquire_4(ResourceCache* cache, const ResourceId& id, CacheReadContext* context);
void BSResource_REntryCache_NoOpFunctor_4();
void BSResource_SDirectory2_GetReader(RegistryReadLock* lock);
bool BSResource_SDirectory2_Exists(ResourceRegistry* registry, const ResourceId& id);
void SDirectory2_HandlePolicy_ReleaseReader(ResourceRegistry* registry);

struct ResourceLoader
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<uint8_t*>(this) + 0x80);
    }

    bool BSResource_EntryDBBase_GetEntry_2(const ResourceId& id, Resource*& result, bool queueLoad);
};

bool ResourceLoader::BSResource_EntryDBBase_GetEntry_2(const ResourceId& id, Resource*& result, bool queueLoad)
{
    Resource* resource;
    if (queueLoad)
    {
        resource = BSResource_REntryCache_Acquire(Cache(), id, BSResource_REntryCache_NoOpFunctor_4);
    }
    else
    {
        ResourceCache* cache = Cache();
        resource = BSResource_REntryCache_AcquireIfExist_2(cache, id);
        if (!resource)
        {
            RegistryReadLock lock;
            BSResource_SDirectory2_GetReader(&lock);
            if (BSResource_SDirectory2_Exists(lock.registry, id))
            {
                CacheReadContext context = { &lock };
                resource = BSResource_REntryCache_Acquire_4(cache, id, &context);
            }
            SDirectory2_HandlePolicy_ReleaseReader(lock.registry);
        }
    }
    result = resource;
    return resource != 0;
}
}   // namespace f4m_140673de0

// @f4 0x140673ea0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140673eb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1459de828)
        DAT_1459de828 = BSResource_EntryDB_ctor(&DAT_1459f0330);
}
}   // namespace f4m_140673eb0

// @f4 0x140673ed0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140673ee0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* BSResource_EntryDB_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = BSResource_EntryDB_ctor_2(&DAT_1459de830);
}
}   // namespace f4m_140673ee0

// @f4 0x140673f00
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_140673f10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1459de828)
        DAT_1459de828 = BSResource_EntryDB_ctor(&DAT_1459f0330);
}
}   // namespace f4m_140673f10

// @f4 0x140673f30
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_140673f40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* BSResource_EntryDB_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = BSResource_EntryDB_ctor_2(&DAT_1459de830);
}
}   // namespace f4m_140673f40

// @f4 0x140673f60
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:94
namespace f4m_140673f70 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >,
    512> Traits_140673f70;

extern "C" const Traits_140673f70::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_140673f70::StreamRequestKey Traits_140673f70::RBTNodeAccess::GetKey(const Traits_140673f70::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x140673f70
template <>
void BSTIntrusiveRBTree<
    Traits_140673f70::StreamRequest,
    Traits_140673f70::StreamRequestKey,
    Traits_140673f70::RBTNodeAccess>::Insert(
    Traits_140673f70::StreamRequest*& arpTreeRoot,
    Traits_140673f70::StreamRequest* apInsertNode,
    Traits_140673f70::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_140673f70::StreamRequest* pparent;
    Traits_140673f70::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_140673f70::StreamRequestKey& insertKey = Traits_140673f70::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_140673f70::StreamRequestKey& curKey = Traits_140673f70::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_140673f70::StreamRequest* cur = apInsertNode;
        Traits_140673f70::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_140673f70::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_140673f70::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_140673f70::StreamRequest* grandParent = Traits_140673f70::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_140673f70

// @f4 0x140674170
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140674180 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_140674180

// @f4 0x1406741a0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1406741b0 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_1406741b0

// @f4 0x1406741d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1406741e0 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_1406741e0

// @f4 0x140674200
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140674210 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_140674210

// @f4 0x1406743e0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDB   bstlocklessqueue.h:289
namespace f4m_1406743f0 {
// Fixed-size lock-free ring of 1024 pointer slots with read, write and reclaim cursors.
struct Ring1406743f0
{
    void* slots[0x400];
    volatile long readIndex;      // 2000
    uint8_t pad2004[0x2080 - 0x2004];
    volatile long reclaimIndex;   // 2080
    uint8_t pad2084[0x2100 - 0x2084];
    volatile long writeIndex;     // 2100

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// src: reasoned name unknown; kept as the placeholder.
// Takes the next item out of the ring, then advances the reclaim cursor over emptied slots.
void* Ring1406743f0::BSTLocklessQueue_PtrMultiProdCons_Next()
{
    long idx;
    for (;;)
    {
        idx = readIndex;
        if (idx == writeIndex)
            return 0;
        if (_InterlockedCompareExchange(&readIndex, idx + 1, idx) == idx)
            break;
    }
    void* item = slots[(uint32_t)idx & 0x3ff];
    slots[(uint32_t)idx & 0x3ff] = 0;

    long cur = reclaimIndex;
    while (slots[(uint32_t)reclaimIndex & 0x3ff] == 0 && reclaimIndex != readIndex)
    {
        if (_InterlockedCompareExchange(&reclaimIndex, cur + 1, cur) != cur)
            break;
        cur = reclaimIndex;
    }
    return item;
}
}   // namespace f4m_1406743f0

// @f4 0x1406744a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:69
namespace f4m_1406744b0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_3()
{
}
}   // namespace f4m_1406744b0

// @f4 0x1406744b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:69
namespace f4m_1406744c0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_4()
{
}
}   // namespace f4m_1406744c0

// @f4 0x1406744c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_1406744d0 {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_4(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(arg2, arg3, arg4, arg5)) {
        BSResource_EntryDBBase_ForceLoadEntry_4(self, arg2, arg5);
    }
}
}   // namespace f4m_1406744d0

// @f4 0x140674510
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_140674520 {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_3(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_2(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(arg2, arg3, arg4, arg5)) {
        BSResource_EntryDBBase_ForceLoadEntry_3(self, arg2, arg5);
    }
}
}   // namespace f4m_140674520

// @f4 0x140674560
// BSFaceGenDB::`anonymous namespace'::OutputDataInfoFunctor::OutputName   bsfacegendb.cpp:495
namespace f4m_140674570 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);
extern "C" void NiBinaryStream_PutS(void* self, void* a);
extern "C" char DAT_142c9e550[];

struct Cls_140674570 {
    uint8_t unk00[0x208];
    void* ptr208;
};

extern "C" void BSFaceGenDB_OutputDataInfoFunctor_OutputName(Cls_140674570* self, void* arg)
{
    void* r = BSFixedString_QString(reinterpret_cast<uint8_t*>(arg) + 8);
    uint32_t n = *reinterpret_cast<uint32_t*>(arg);
    BSsprintf(reinterpret_cast<char*>(self), 0x208, DAT_142c9e550, n - 1, r);
    void* p = self->ptr208;
    NiBinaryStream_PutS(p, self);
}
}   // namespace f4m_140674570

// @f4 0x140674600
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:71
namespace f4m_140674610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_140674610

// @f4 0x1406746a0
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:71
namespace f4m_1406746b0 {
extern "C" __declspec(dllimport) void Sleep(unsigned long dwMilliseconds);

struct WaitNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    WaitNode* next;
};

struct SpinQueue {
    volatile long lock;
    uint32_t unk04;
    WaitNode* head;
    WaitNode** tail;
};

// Pop the first queued node while holding the queue's spin lock.
bool BSResource_EntryQueue_Pop_2(SpinQueue* q, WaitNode** out) {
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&q->lock, 1, 0) != 0) {
        if (spins < 10000u) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    WaitNode* node = q->head;
    bool got;
    if (node != nullptr) {
        *out = node;
        q->head = node->next;
        node->next = nullptr;
        got = true;
        if (q->head == nullptr)
            q->tail = &q->head;
    } else {
        got = false;
    }
    _mm_mfence();
    _InterlockedExchange(&q->lock, 0);
    return got;
}
}   // namespace f4m_1406746b0

// @f4 0x140674c70
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:653
namespace f4m_140674c80 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674c80 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674c80 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140674c80* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140674c80** ppSlot;
    Entry_140674c80* pEntry;
};

struct LightLock_140674c80 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140674c80 {
    LightLock_140674c80* pLock;
    explicit AutoLightLock_140674c80(LightLock_140674c80& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674c80() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674c80 {
    const char* pData;
    BSFixedString_140674c80& operator=(const BSFixedString_140674c80& rhs);
};

struct CArgs_140674c80 {
    uint8_t bFlag;
    BSFixedString_140674c80 str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_140674c80** appDeadHead);
BSResource::StreamRequest_140674c80* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_140674c80* entry);
void* __fastcall BSFixedString_op_assign(void* dst, const void* src);
BSResource::StreamRequest_140674c80* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_140674c80* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_140674c80* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_140674c80*& arpDeadHead);
}

inline BSResource::BSFixedString_140674c80& BSResource::BSFixedString_140674c80::operator=(const BSResource::BSFixedString_140674c80& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674c80 {
    uint8_t pad00[0x2000];
    StreamRequest_140674c80 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674c80 aArgs[512];
    LightLock_140674c80 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674c80* pBestNode;
    StreamRequest_140674c80* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674c80* PopMatchingEntry(const Entry_140674c80* apEntry, CArgs_140674c80& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x140674c80
Entry_140674c80* Streamer_140674c80::PopMatchingEntry(const Entry_140674c80* apEntry, CArgs_140674c80& arArgs) {
    Entry_140674c80* pResult = 0;
    StreamRequest_140674c80* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_140674c80 guard(kLock);
        StreamRequest_140674c80* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgs = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_140674c80** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_140674c80* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674c80

// @f4 0x140675170
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:273
namespace f4m_140675180 {
struct TrackedTreeObj_140675180 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_140675180 {
    uint64_t fields0[2];
    TaggedRBNode_140675180* left;
    TaggedRBNode_140675180* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_140675180* obj;

    TaggedRBNode_140675180* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140675180*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_140675180 {
    uint8_t headerData[0x10490];
    TaggedRBNode_140675180* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_140675180* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_140675180* PruneExpiredTreeNodes_140675180(RBTreeOwner_140675180* owner, TaggedRBNode_140675180** freeList) {
    TaggedRBNode_140675180* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_140675180* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_140675180* child = cur;
        TaggedRBNode_140675180* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_140675180* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_140675180

// @f4 0x1406752a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:273
namespace f4m_1406752b0 {
struct TrackedTreeObj_1406752b0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1406752b0 {
    uint64_t fields0[2];
    TaggedRBNode_1406752b0* left;
    TaggedRBNode_1406752b0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1406752b0* obj;

    TaggedRBNode_1406752b0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1406752b0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1406752b0 {
    uint8_t headerData[0x11490];
    TaggedRBNode_1406752b0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_2(TaggedRBNode_1406752b0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1406752b0* PruneExpiredTreeNodes_1406752b0(RBTreeOwner_1406752b0* owner, TaggedRBNode_1406752b0** freeList) {
    TaggedRBNode_1406752b0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1406752b0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1406752b0* child = cur;
        TaggedRBNode_1406752b0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1406752b0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_2(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1406752b0

// @f4 0x140675650
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_140675660 {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, only named here)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSFaceGenDB {
namespace FG {
class CoordData;
}
}

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 512> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BSFaceGenDB::FG::DBTraits)
namespace BSFaceGenDB {
namespace FG {

struct DBTraits
{
    typedef BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount> T;
    typedef bool ArgsType;
};

}   // namespace FG
}   // namespace BSFaceGenDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                  BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > FaceGenEntryDBTraits;

// src: PC_PDB_2019 0x140675660
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<FaceGenEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const bool& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140675660

// @f4 0x140675750
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_140675760 {
namespace BSResource {

struct Entry_140675760 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_140675760 {
    const char* pData;
};

struct CArgs_140675760 {
    BSFixedString_140675760 str0;
    uint32_t f8;
    uint8_t bC;
    uint8_t bD;
    uint8_t bE;
    uint8_t padF;
    BSFixedString_140675760 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_140675760* BSFixedString_ctor(BSResource::BSFixedString_140675760* dst, const char* src);
BSResource::BSFixedString_140675760* BSFixedString_ctor_4(BSResource::BSFixedString_140675760* dst, const BSResource::BSFixedString_140675760* src);
void BSFixedString_dtor(BSResource::BSFixedString_140675760* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_140675760* entry, uint32_t prio, const BSResource::CArgs_140675760* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_2(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_140675760* entry, const BSResource::CArgs_140675760* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_140675760 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_140675760* apEntry, uint32_t auiPriority, const CArgs_140675760& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x140675760
uint32_t EntryDBBase_140675760::QueueToStreamer(const char* apPath, Entry_140675760* apEntry, uint32_t auiPriority, const CArgs_140675760& arArgs) {
    BSFixedString_140675760 tmp;
    BSFixedString_140675760* pTmp = BSFixedString_ctor(&tmp, apPath);

    CArgs_140675760 local;
    BSFixedString_ctor_4(&local.str0, &arArgs.str0);
    local.f8 = arArgs.f8;
    local.bC = arArgs.bC;
    local.bD = arArgs.bD;
    local.bE = arArgs.bE;
    BSFixedString_ctor_4(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_2(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    BSFixedString_dtor(&local.str0);
    return res;
}

} // namespace BSResource
}   // namespace f4m_140675760

// @f4 0x140675890
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1406758a0 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, ...> >::BSResource_EntryDBBase_Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[32];         // +0x0000
    unsigned int m_uiCount;             // +0x0300
};

struct EntryDBBase
{
    char             m_pad00[0x10600];
    EntryBucketQueue ReleaseQueue;      // +0x10600

    void BSResource_EntryDBBase_Release(Entry *apEntry);
};

void EntryDBBase::BSResource_EntryDBBase_Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 31;

    Bucket *bucket = &queue.m_Buckets[a[0] & 31];
    BSResource_EntryQueue_Push_2(bucket, apEntry);
}
}   // namespace f4m_1406758a0

// @f4 0x140675900
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGen   bsresourceentrydb.h:315
namespace f4m_140675910 {
struct EntryNode_140675910 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_140675910* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_140675910* apEntry);

struct QueueSlot_140675910 {
    EntryNode_140675910* pHead;
    EntryNode_140675910** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140675910* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_140675910 {
    QueueSlot_140675910 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140675910* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140675910 {
    uint64_t aHeader[8416];
    BucketQueue_140675910 ReleaseQueue;
};

extern "C" EntryDBMgr_140675910* DAT_1459de828;

// src: PC_PDB_2019 0x140675910
void ReleaseHandle_140675910(EntryNode_140675910* apEntry) {
    if (apEntry) {
        EntryDBMgr_140675910* db = DAT_1459de828;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_140675910

// @f4 0x140675b20
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:204
namespace f4m_140675b30 {
struct TaggedRBNode_140675b30 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_140675b30* left;
    TaggedRBNode_140675b30* right;
    TaggedRBNode_140675b30** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_140675b30* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140675b30*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_140675b30* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_140675b30** rootPtr, TaggedRBNode_140675b30*& x, TaggedRBNode_140675b30*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_140675b30** rootPtr, TaggedRBNode_140675b30*& x, TaggedRBNode_140675b30*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_140675b30(TaggedRBNode_140675b30* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_140675b30** rootPtr = node->rootPtr;
    TaggedRBNode_140675b30* x;
    TaggedRBNode_140675b30* xParent;
    TaggedRBNode_140675b30* y = node;
    TaggedRBNode_140675b30* cx;
    TaggedRBNode_140675b30* cp;

    TaggedRBNode_140675b30* left = node->left;
    TaggedRBNode_140675b30* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_140675b30* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_140675b30

// @f4 0x140675cc0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:105
namespace f4m_140675cd0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140675cd0

// @f4 0x140675d40
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:105
namespace f4m_140675d50 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_2(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140675d50

// @f4 0x140675dc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:881
namespace f4m_140675dd0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4350;

struct _140675dd0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140675dd0 {
    uint64_t f00;
    _140675dd0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140675dd0_Page {
    _140675dd0_Entry* items[128];
    _140675dd0_Page* next;
};

struct _140675dd0_Iter {
    _140675dd0_Entry** cur;
    _140675dd0_Page* page;

    _140675dd0_Iter(_140675dd0_Entry** c, _140675dd0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140675dd0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140675dd0_Alloc {
    uint64_t unk00;
    _140675dd0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _140675dd0_ChunkQueue {
    _140675dd0_Alloc alloc;
    _140675dd0_Page* head;
    _140675dd0_Page** tailNext;
    _140675dd0_Page* tail;
    _140675dd0_Page* freeList;
    _140675dd0_Entry** tailEnd;
    _140675dd0_Entry** headPtr;
    uint32_t count;

    _140675dd0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140675dd0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _140675dd0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140675dd0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140675dd0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_140675dd0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140675dd0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140675dd0_Entry** EndPtr() const {
        _140675dd0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140675dd0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140675dd0_Iter(EndPtr(), NULL)
            : _140675dd0_Iter(head ? headPtr : NULL, head);
    }

    _140675dd0_Iter End() const {
        return _140675dd0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140675dd0::RehashClearTombstones() {
    if (count != 0) {
        _140675dd0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140675dd0_Entry* const* slot = &buckets[i];
            _140675dd0_Entry* e = *slot;
            if (e && e != (_140675dd0_Entry*)&DAT_1436d4350) {
                _140675dd0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140675dd0_Iter it = queue.Begin();
        _140675dd0_Iter end = queue.End();
        while (it != end) {
            _140675dd0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140675dd0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140675dd0

// @f4 0x140676030
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:881
namespace f4m_140676040 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_2(void* q);
extern "C" uint8_t DAT_1436d434c;

struct _140676040_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140676040 {
    uint64_t f00;
    _140676040_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140676040_Page {
    _140676040_Entry* items[128];
    _140676040_Page* next;
};

struct _140676040_Iter {
    _140676040_Entry** cur;
    _140676040_Page* page;

    _140676040_Iter(_140676040_Entry** c, _140676040_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140676040_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140676040_Alloc {
    uint64_t unk00;
    _140676040_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _140676040_ChunkQueue {
    _140676040_Alloc alloc;
    _140676040_Page* head;
    _140676040_Page** tailNext;
    _140676040_Page* tail;
    _140676040_Page* freeList;
    _140676040_Entry** tailEnd;
    _140676040_Entry** headPtr;
    uint32_t count;

    _140676040_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140676040_ChunkQueue() {
        BSTObjectArena_dtor_2(this);
    }

    _140676040_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140676040_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140676040_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_140676040_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140676040_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140676040_Entry** EndPtr() const {
        _140676040_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140676040_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140676040_Iter(EndPtr(), NULL)
            : _140676040_Iter(head ? headPtr : NULL, head);
    }

    _140676040_Iter End() const {
        return _140676040_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140676040::RehashClearTombstones() {
    if (count != 0) {
        _140676040_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140676040_Entry* const* slot = &buckets[i];
            _140676040_Entry* e = *slot;
            if (e && e != (_140676040_Entry*)&DAT_1436d434c) {
                _140676040_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140676040_Iter it = queue.Begin();
        _140676040_Iter end = queue.End();
        while (it != end) {
            _140676040_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140676040_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140676040

// @f4 0x1406762c0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:207
namespace f4m_1406762d0 {
class NiTexture_1406762d0;

template <class T>
struct BSTAtomicValue_1406762d0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_1406762d0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_1406762d0* BSResource_Entry_ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_1406762d0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x1406762d0
EntryTexture_1406762d0* EntryTexture_1406762d0::BSResource_Entry_ReplicateIfAvailable()
{
    EntryTexture_1406762d0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_1406762d0

// @f4 0x140676310
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA   bsresourceentry.h:207
namespace f4m_140676320 {
class NiTexture_140676320;

template <class T>
struct BSTAtomicValue_140676320
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_140676320
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_140676320* BSResource_Entry_ReplicateIfAvailable_2();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_140676320<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x140676320
EntryTexture_140676320* EntryTexture_140676320::BSResource_Entry_ReplicateIfAvailable_2()
{
    EntryTexture_140676320* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_140676320

// @f4 0x140676360
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:223
namespace f4m_140676370 {
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits; } }
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x140676370
template <>
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>*
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_140676370

// @f4 0x1406763b0
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1406763c0 {
struct Token_1406763c0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1406763c0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1406763c0* BSResource_ID_ctor(Token_1406763c0* output);
int BSResource_EntryDBBase_Request(void* inner, void* first, Token_1406763c0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_Request_2(Owner_1406763c0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1406763c0 token;
    int result = BSResource_EntryDBBase_Request(owner->inner, first, BSResource_ID_ctor(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1406763c0

// @f4 0x140676440
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_140676450 {
// BSResource_EntryDB_Request: forwards a request to BSResource_EntryDBBase_Request_2 on the owner's member, adding a value that BSResource_ID_ctor builds in
// a local buffer; when the answer is 6, also calls the function the global DAT_1436d8c38 points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* BSResource_ID_ctor(Buffer* buffer);
uint32_t BSResource_EntryDBBase_Request_2(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*DAT_1436d8c38)();

uint32_t BSResource_EntryDB_Request(Owner* owner, void* first, void* second, bool flag, uint32_t number, void* third)
{
    Buffer buffer;
    uint32_t result = BSResource_EntryDBBase_Request_2(&owner->member, first, BSResource_ID_ctor(&buffer), second, flag, number, third);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_140676450

// @f4 0x1406764d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1406764e0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_3(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign_2(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_3();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor_3);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_3(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign_2(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1406764e0

// @f4 0x1406765d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1406765e0 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Request(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_3(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Request(object, source, BSResource_ID_ctor(&local), context, flag, value, extra);
}
}   // namespace f4m_1406765e0

// @f4 0x140676640
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_140676650 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_4(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_2(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_2(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_4();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_2(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor_4);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_2(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_4(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry_2(container, arg, item, slot, number, extra);
}
}   // namespace f4m_140676650

// @f4 0x140676740
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_140676750 {
struct ResourceManager;
struct ResourceHandle;
struct LoadContext;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
uint32_t BSResource_EntryDBBase_Request_2(ResourceManager* manager, const char* path, const ResourceId* id,
                       ResourceHandle* result, bool loadIfMissing, uint32_t flags, LoadContext* context);

uint32_t BSResource_EntryDBBase_Request_4(ResourceManager* manager, const char* path, ResourceHandle* result,
                       bool loadIfMissing, uint32_t flags, LoadContext* context)
{
    ResourceId id;
    return BSResource_EntryDBBase_Request_2(manager, path, BSResource_ID_ctor(&id, path), result,
                         loadIfMissing, flags, context);
}
}   // namespace f4m_140676750

// @f4 0x1406767b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:460
namespace f4m_1406767c0 {
extern "C" void BSFixedString_ctor_4(void* dst, const void* src);

namespace sr_1406767c0 {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint8_t f00; uint64_t f08; };
struct Slot {
    uint8_t f00;
    uint64_t f08;
    Slot(const NameArg& n) : f00(n.f00) { BSFixedString_ctor_4(&f08, &n.f08); }
};

} // namespace sr_1406767c0

extern "C" sr_1406767c0::Req* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* q, sr_1406767c0::Req* req);

namespace sr_1406767c0 {

struct Streamer {
    uint64_t fHead[1024];
    Req reqs[512];
    uint64_t fSched[1088];
    uint64_t fAlloc[1088];
    Slot slots[512];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add(fSched, r); }
};

} // namespace sr_1406767c0

extern "C" bool BSResource_Streamer_Request_2(sr_1406767c0::Streamer* self, sr_1406767c0::Entry* entry, uint32_t priority, const sr_1406767c0::NameArg* name) {
    using namespace sr_1406767c0;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*name);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = entry->f10 ? entry->f10->vtbl->GetHash(entry->f10) : 0;
    req->f38 = entry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(priority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace f4m_1406767c0

// @f4 0x1406769d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1406769e0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign_2(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_2(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign_2(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_2(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1406769e0

// @f4 0x140676a60
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_140676a70 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_2(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_140676a70

// @f4 0x140676af0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:478
namespace f4m_140676b00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenGeometryStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSFaceGenDB::FG entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace FaceGenGeometryStreaming
}   // namespace f4m_140676b00

// @f4 0x140676ee0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:478
namespace f4m_140676ef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenTriStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_2;
extern StreamRequest* BSTIntrusiveRBTree_Search_2(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_2(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_2(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_2(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_2(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_2);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_2(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSFaceGenDB::TRI entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_2(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_2(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_2(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_2(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_2(queue, &discard.head);
}

} // namespace FaceGenTriStreaming
}   // namespace f4m_140676ef0

// @f4 0x1406772d0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:72
namespace f4m_1406772e0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1406772e0

// @f4 0x140677360
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:72
namespace f4m_140677370 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_2(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140677370

// @f4 0x1406773f0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:325
namespace f4m_140677400 {
// addr: 0x140677400
// src: public symbol name, PC_PDB_2019 0x140677400
// BSResource::Streamer<FaceGen coord data handle, 512>::ScheduleRequest(apReq)

struct StreamRequest_140677400
{
    unsigned __int64 KeyHigh;
    unsigned __int64 KeyLow;
    StreamRequest_140677400* pLeft;
    StreamRequest_140677400* pRight;
    StreamRequest_140677400** ppRoot;
    unsigned __int64 ParentAndBlack;
};

extern StreamRequest_140677400 BSResource_StreamerTraits_MaxKeyValue;

// Tree insert; the third argument receives the node the walk ended on.
void BSTIntrusiveRBTree_Insert(StreamRequest_140677400*& arRoot, StreamRequest_140677400* apNode, StreamRequest_140677400*& arCurr);

// Key view of a request; a null request reads as the shared empty request.
struct StreamRequestKey_140677400
{
    const StreamRequest_140677400* pReq;

    StreamRequestKey_140677400() : pReq(&BSResource_StreamerTraits_MaxKeyValue) {}
    StreamRequestKey_140677400(const StreamRequest_140677400* apReq) : pReq(apReq) {}

    static const StreamRequest_140677400* Get(const StreamRequest_140677400* apReq)
    {
        StreamRequestKey_140677400 key = apReq ? StreamRequestKey_140677400(apReq) : StreamRequestKey_140677400();
        return key.pReq;
    }

    static bool KeyLess_140677400(const StreamRequest_140677400* apLhs, const StreamRequest_140677400* apRhs);
};

inline bool StreamRequestKey_140677400::KeyLess_140677400(const StreamRequest_140677400* apLhs, const StreamRequest_140677400* apRhs)
{
    return ((apLhs->KeyLow < apRhs->KeyLow) & (apLhs->KeyHigh == apRhs->KeyHigh)) | (apLhs->KeyHigh < apRhs->KeyHigh);
}

struct Streamer_140677400
{
    char pad0[0x10488];
    StreamRequest_140677400* pRoot;     // 0x10488
    StreamRequest_140677400* pLowest;   // 0x10490
};

void BSResource_Streamer_ScheduleRequest(Streamer_140677400* apThis, StreamRequest_140677400* apReq)
{
    StreamRequest_140677400* pcurr;
    if (StreamRequestKey_140677400::KeyLess_140677400(StreamRequestKey_140677400::Get(apReq), StreamRequestKey_140677400::Get(apThis->pLowest)))
        apThis->pLowest = apReq;
    BSTIntrusiveRBTree_Insert(apThis->pRoot, apReq, pcurr);
}
}   // namespace f4m_140677400

// @f4 0x140677480
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:311
namespace f4m_140677490 {
struct TreeNode_140677490 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140677490* next;
};

struct NodePtr_140677490 {
    TreeNode_140677490* p;
    NodePtr_140677490(TreeNode_140677490* x) : p(x) {}
    NodePtr_140677490(const NodePtr_140677490& o) : p(o.p) {}
};

extern TreeNode_140677490 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_140677490* node, TreeNode_140677490** outInserted);

struct Owner_140677490 {
    uint8_t headerBlock[0x10488];
    void* treeRoot;
    TreeNode_140677490* minNode;
};

static inline bool KeyLess_140677490(const TreeNode_140677490* a, const TreeNode_140677490* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x10488)
void SpliceListToTree_140677490(Owner_140677490* owner, TreeNode_140677490** listHead) {
    TreeNode_140677490* node = *listHead;
    while (node != 0) {
        TreeNode_140677490* next = node->next;
        NodePtr_140677490 curMin = owner->minNode ? NodePtr_140677490(owner->minNode) : NodePtr_140677490(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_140677490(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140677490* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140677490

// @f4 0x140677540
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:311
namespace f4m_140677550 {
struct TreeNode_140677550 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140677550* next;
};

struct NodePtr_140677550 {
    TreeNode_140677550* p;
    NodePtr_140677550(TreeNode_140677550* x) : p(x) {}
    NodePtr_140677550(const NodePtr_140677550& o) : p(o.p) {}
};

extern TreeNode_140677550 BSResource_StreamerTraits_MaxKeyValue_2;
extern "C" void BSTIntrusiveRBTree_Insert_2(void* tree, TreeNode_140677550* node, TreeNode_140677550** outInserted);

struct Owner_140677550 {
    uint8_t headerBlock[0x11488];
    void* treeRoot;
    TreeNode_140677550* minNode;
};

static inline bool KeyLess_140677550(const TreeNode_140677550* a, const TreeNode_140677550* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x11488)
void SpliceListToTree_140677550(Owner_140677550* owner, TreeNode_140677550** listHead) {
    TreeNode_140677550* node = *listHead;
    while (node != 0) {
        TreeNode_140677550* next = node->next;
        NodePtr_140677550 curMin = owner->minNode ? NodePtr_140677550(owner->minNode) : NodePtr_140677550(&BSResource_StreamerTraits_MaxKeyValue_2);
        if (KeyLess_140677550(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140677550* inserted;
        BSTIntrusiveRBTree_Insert_2(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140677550

// @f4 0x140677600
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGen   bstintrusiverbtree.h:349
namespace f4m_140677610 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140677610

// @f4 0x140677730
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:349
namespace f4m_140677740 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_2;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_2(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_2);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_2);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140677740

// @f4 0x140677860
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:814
namespace f4m_140677870 {
struct HashKey_140677870
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140677870** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140677870* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140677870** BSResource_REntryCache_Search(HashTable* table, const HashKey_140677870* key, HashKey_140677870* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140677870** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140677870** slot = &table->entries[index];
        HashKey_140677870* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140677870

// @f4 0x140677920
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:814
namespace f4m_140677930 {
struct HashKey_140677930
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140677930** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140677930* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140677930** BSResource_REntryCache_Search_2(HashTable* table, const HashKey_140677930* key, HashKey_140677930* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140677930** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140677930** slot = &table->entries[index];
        HashKey_140677930* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140677930

// @f4 0x140677b30
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:222
namespace f4m_140677b40 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* BSResource_Streamer_TableFind(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x104a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x10498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace f4m_140677b40

// @f4 0x140677c40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:156
namespace f4m_140677c50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677c50 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_140677c50* lockVal, uint32_t* spinCount) {
    LockVal_140677c50 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677c50 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677c50

// @f4 0x140677ce0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:156
namespace f4m_140677cf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677cf0 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_2(LockVal_140677cf0* lockVal, uint32_t* spinCount) {
    LockVal_140677cf0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677cf0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677cf0

// @f4 0x140677da0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResour   bsresourcestreamer.h:352
namespace f4m_140677db0 {
// A large manager with a cached object pointer.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x10490];
    void* m_cached;  // +0x10490
};

// Resolves the replacement object for the cached slot.  src: traced callee
extern "C" void* BSTIntrusiveRBTree_Iterate(void* object);
// Forwards the object to the manager's worker.  src: traced callee
extern "C" void BSTIntrusiveRBTree_Remove(void* object);

// Refreshes the cached object when it matches, then processes the object.
// src: reasoned name
void SetCurrent(Manager* self, void* object)
{
    if (object == self->m_cached)
        self->m_cached = BSTIntrusiveRBTree_Iterate(object);

    BSTIntrusiveRBTree_Remove(object);
}
}   // namespace f4m_140677db0

// @f4 0x140677e60
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_140677e70 {
int BSResource_EntryDB_UserFlush(void* self)
{
    return 0;
}
}   // namespace f4m_140677e70

// @f4 0x140677e70
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_140677e80 {
// Returns zero.
int BSResource_EntryDB_UserFlush_2() { return 0; }
}   // namespace f4m_140677e80

// @f4 0x140677e80
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_140677e90 {
// A record whose dword at +0x0C carries a 3-bit state tag in bits 28-30.
struct Rec_140677e90 {
    int unk00;
    int unk04;
    int unk08;
    unsigned int state0c;
};

// The owning object; its database sub-object starts at +0x100.
struct Owner_140677e90 {
    int unk00;
};

bool BSResource_EntryDBBaseUtil_WaitForEntry(Rec_140677e90* rec, bool flag, int arg4, Owner_140677e90* self);
void BSResource_EntryDBBase_ForceLoadEntry_4(void* database, Rec_140677e90* rec, Owner_140677e90* self);

// Settles the record behind the pointer, lets the database take it over when
// the settling call did not, and returns 0 when the record is left in one of
// the two transient states; a null record returns 1.
int BSResource_EntryDB_WaitFor_2(Owner_140677e90* self, Rec_140677e90** pp, bool flag, int arg4)
{
    Rec_140677e90* rec = *pp;
    int ok = 1;
    if (rec != 0) {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(rec, flag, arg4, self))
            BSResource_EntryDBBase_ForceLoadEntry_4((char*)self + 0x100, rec, self);
        unsigned int state = rec->state0c & 0x70000000u;
        if (state == 0x30000000u || state == 0x40000000u)
            ok = 0;
    }
    return ok;
}
}   // namespace f4m_140677e90

// @f4 0x140677f00
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_140677f10 {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_WaitFor(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, flag, type, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_3(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140677f10

// @f4 0x140677fa0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Destroy   vector:1478
namespace f4m_140677fb0 {
extern "C" void FanFgResidualS_dtor(void* self);

extern "C" void std_vector_Destroy(void* self, uint8_t* begin, uint8_t* end)
{
    if (begin == end) {
        return;
    }
    do {
        FanFgResidualS_dtor(begin);
        begin += 0x88;
    } while (begin != end);
}
}   // namespace f4m_140677fb0

// @f4 0x140678010
// std::vector<unsigned char,std::allocator<unsigned char> >::_Tidy   vector:1535
namespace f4m_140678020 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_Tidy(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140678020

// @f4 0x140678080
// std::vector<float,std::allocator<float> >::_Tidy   vector:1535
namespace f4m_140678090 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_Tidy_2(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140678090

// @f4 0x1406780f0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Tidy   vector:1535
namespace f4m_140678100 {
extern "C" void FanFgResidualS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_140678100 {
    void* begin;
    void* end;
    void* cap;
};

extern "C" void std_vector_Tidy_3(Cls_140678100* self)
{
    if (self->begin == nullptr) {
        return;
    }
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    void* rsi = self->end;
    void* rbx = self->begin;
    while (rbx != rsi) {
        FanFgResidualS_dtor(rbx);
        rbx = reinterpret_cast<uint8_t*>(rbx) + 0x88;
    }
    rbx = self->begin;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, rbx, false);
    self->begin = nullptr;
    self->end = nullptr;
    self->cap = nullptr;
}
}   // namespace f4m_140678100

// @f4 0x140678190
// std::vector<float,std::allocator<float> >::clear   vector:1413
namespace f4m_1406781a0 {
// std_vector_clear
//
// Empties a range of elements.  Everything the range has handed out is cut loose
// from it first, so no iterator is left pointing into storage that is about to be
// reused; then the end of the range is moved back onto its start, which is all it
// takes to make the range hold nothing.  No element is destroyed and no storage is
// released here, so what the elements are does not show in this: the two ends are
// addresses, and only their addresses matter.

namespace std
{

// The runtime's iterator bookkeeping for a container built without iterator
// debugging.  It carries no data of its own; the work of detaching the iterators
// lives in the runtime rather than in each container that uses it.
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

}

// A range of elements, given by its first element and by one past its last.
struct ElementRange : std::_Container_base0
{
    uintptr_t first;
    uintptr_t last;
};

void std_vector_clear(ElementRange* range)
{
    range->_Orphan_all();
    range->last = range->first;
}
}   // namespace f4m_1406781a0

// @f4 0x1406781b0
// FffTriFileDataS::clearAll   trifileio.hpp:318
namespace f4m_1406781c0 {
void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor
void BSFixedString_dtor(void* string) throw();      // destroys a string

// A heap array as the three cleared lists hold it: data, capacity and size.
struct ClearedListArray {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~ClearedListArray()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// A string as the entries hold it.
struct ClearedListString {
    void* data;   // 00

    ~ClearedListString()
    {
        BSFixedString_dtor(this);
    }
};

// An entry of the first list (0x38 bytes): its name and an array.
struct ClearedListEntry38 {
    ClearedListString name;    // 00
    char unk08[0x08];          // 08
    ClearedListArray items;    // 10
    char unk28[0x10];          // 28
};

// An entry of the second list (0x30 bytes): its name and an array.
struct ClearedListEntry30 {
    ClearedListString name;    // 00
    char unk08[0x10];          // 08
    ClearedListArray items;    // 18
};

// A list header: data, capacity and size.
template <class T>
struct ClearedListOf {
    T* data;              // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    // Destroys every element, frees the buffer and resets the size.
    __forceinline void Clear()
    {
        T* element = data;
        if (element) {
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                element->~T();
                ++element;
            }
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
    }
};

// The owner of the three lists.
struct ClearedListsOwner {
    ClearedListOf<ClearedListEntry38> first;    // 00
    ClearedListOf<ClearedListEntry30> second;   // 18
    ClearedListOf<uint32_t> third;              // 30
};

// src: reasoned name (clears three lists; the real name is not known yet).
// Clears the owner's three lists: the entries of the first two are destroyed (name and array), then every list's
// buffer is freed and its size reset.
void FffTriFileDataS_clearAll(ClearedListsOwner* owner)
{
    owner->first.Clear();
    owner->second.Clear();
    owner->third.Clear();
}
}   // namespace f4m_1406781c0

// @f4 0x1406782c0
// std::_Wrap_alloc<std::allocator<unsigned char> >::deallocate   xmemory0:886
namespace f4m_1406782d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406782d0

// @f4 0x140678300
// std::_Wrap_alloc<std::allocator<float> >::deallocate   xmemory0:886
namespace f4m_140678310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678310

// @f4 0x140678340
// std::_Wrap_alloc<std::allocator<FanFgResidualS> >::deallocate   xmemory0:886
namespace f4m_140678350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678350

// @f4 0x140678380
// std::allocator<unsigned char>::deallocate   xmemory0:585
namespace f4m_140678390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678390

// @f4 0x1406783c0
// std::allocator<float>::deallocate   xmemory0:585
namespace f4m_1406783d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406783d0

// @f4 0x140678400
// std::allocator<FanFgResidualS>::deallocate   xmemory0:585
namespace f4m_140678410 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678410

// @f4 0x142a53240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_142a53250 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a53250

// @f4 0x142a53250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a53260 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a53260

// @f4 0x142a53260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a53270 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a53270

// @f4 0x142a53270
// BSFaceGenDB::`anonymous namespace'::`dynamic initializer for 'FgID''   bsfacegendb.cpp:42
namespace f4m_142a53280 {
// src: reasoned name

extern unsigned char DAT_1459de818[];
void* BSResource_ID_ctor(void*, void*);

void* BSFaceGenDB_init_FgID()
{
    return BSResource_ID_ctor(DAT_1459de818, ".fg");
}
}   // namespace f4m_142a53280

// @f4 0x142a53290
// BSFaceGenDB::`anonymous namespace'::`dynamic initializer for 'TriID''   bsfacegendb.cpp:41
namespace f4m_142a532a0 {
extern unsigned char DAT_1459de808[];
void BSResource_ID_ctor(void*, const char*);

void BSFaceGenDB_init_TriID()
{
    BSResource_ID_ctor(DAT_1459de808, ".tri");
}
}   // namespace f4m_142a532a0

// @f4 0x142bb6f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142bb6f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb6f40

// @f4 0x142bb6f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bb6f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb6f50

// @f4 0x142bb6f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb6f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb6f60
