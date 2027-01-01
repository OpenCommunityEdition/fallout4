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

// @f4 0x142bb6f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb6f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb6f60
