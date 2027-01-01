#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "Setting.h"

// @f4 0x1414a5e70
// BShkbHkxDB::hkxDBData::LoadImpl   bshkbhkxdb.cpp:221
namespace f4m_1414a5e80 {
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen() throw();
    virtual void DoClose() throw();

    void IncRef()
    {
        long count = flags;
        long previous;
        do {
            previous = count;
            count = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (count != previous);
    }

    void DecRef()
    {
        long count = flags;
        long previous;
        long next;
        do {
            previous = count;
            next = previous - 0x1000;
            count = _InterlockedCompareExchange(&flags, next, previous);
        } while (count != previous);

        if ((next & 0xfffff000) == 0) {
            delete this;
        }
    }

    void Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | 0xe, previous) != previous);
        DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~0xe, previous) != previous);
        DoClose();
    }

private:
    unsigned int totalSize;
    long flags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }

    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class hkBool;
class hkSeekableStreamReader;

class hkStreamReader : public hkReferencedObject
{
public:
    virtual ~hkStreamReader() {}
    virtual hkBool isOk() const;
    virtual int read(void* buffer, int bytes);
};

class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* stream, int bufferSize) throw(); // Q14: the constructor has no exception cleanup here.
    virtual ~hkBufferedStreamReader();

private:
    unsigned char bufferState[48];
};

class hkRootLevelContainer;
class hkTypeInfoRegistry;

class hkLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* load(hkStreamReader*) throw(); // Q14: loading does not require an exception cleanup here.
    virtual void* load(const char*, const hkClass&);
    virtual void* load(hkStreamReader*, const hkClass&);
    virtual void* load(const char*, const hkClass&, hkTypeInfoRegistry*);
    virtual void* load(hkStreamReader*, const hkClass&, hkTypeInfoRegistry*);
    virtual hkRootLevelContainer* load(const char*);
    virtual hkRootLevelContainer* load(const void*, int);

private:
    void* resources;
    int numResources;
    int resourceCapacity;
};

class BSFixedString;

class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();

protected:
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, StreamPtr&) = 0;
};

class BShkbHkxDB
{
    class StreamAdaptor : public hkStreamReader
    {
    public:
        explicit StreamAdaptor(const StreamPtr& stream) : stream(stream), position(0)
        {
            this->stream->Open();
        }

        virtual ~StreamAdaptor() { stream->Close(); }

        virtual hkBool isOk() const;
        virtual int read(void* buffer, int bytes);

    private:
        StreamPtr stream;
        uint64_t position;
    };

    class hkxDBData : public hkLoader, public BSAnimationDBData
    {
    protected:
        virtual bool LoadImpl(const char*, StreamPtr& arpStream);

        void Load(hkStreamReader& reader) { pContainer = load(&reader); }

    private:
        hkRootLevelContainer* pContainer;
    };
};

// src: PC_PDB_2019 0x1414a5e80
bool BShkbHkxDB::hkxDBData::LoadImpl(const char*, StreamPtr& arpStream)
{
    StreamAdaptor adaptor(arpStream);
    hkBufferedStreamReader reader(&adaptor, 0x400);
    Load(reader);
    return pContainer != 0;
}
}   // namespace f4m_1414a5e80

// @f4 0x1414a5fc0
// BShkbHkxDB::DBTraits::Create   bshkbhkxdb.cpp:431
namespace f4m_1414a5fd0 {
// src: PC_PDB_2019 0x1414a5fd0
// BShkbHkxDB::DBTraits::Create — create a Havok animation database from a stream.

namespace BSResource {
class Stream {
public:
    virtual ~Stream() {}
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFixedString {
    const char* pStr;
};

class BSAnimationDBData {
public:
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual bool Load(char const* apAssetName,
                      BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream) = 0;
};

class IBSTCreator {
public:
    virtual void reserved0() = 0;
    virtual BSAnimationDBData* Create() = 0;
    virtual void Destroy(BSAnimationDBData* apData) = 0;
};

extern const char* hkxDBDataName_f;   // BSFixedString hkxDBDataName
extern const char* ProjecthkxDBDataName_f;   // BSFixedString ProjecthkxDBDataName
extern __declspec(thread) uint32_t etMemContextS;
extern "C" void* BSTFactoryManager_GetFactory(void* apManager, const BSFixedString& arKey);
extern "C" void* BSTSingletonImplicit_QInstance();

struct BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           char const* apAssetName, ArgsType const& arArgs,
                           BSAnimationDBData*& arpResult, unsigned int& aruiFlags);
    };
};

void BShkbHkxDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
    char const* apAssetName, ArgsType const& arArgs,
    BSAnimationDBData*& arpResult, unsigned int& aruiFlags)
{
    const uint32_t isHkx = (arArgs.DBDataType.pStr == hkxDBDataName_f ||
                            arArgs.DBDataType.pStr == ProjecthkxDBDataName_f);

    // Scoped thread context: only the low byte of the selector is significant.
    struct ContextGuard {
        uint32_t old;
        ContextGuard(uint32_t v) : old(etMemContextS) { etMemContextS = v; }
        ~ContextGuard() { etMemContextS = old; }
    } guard((isHkx & 0xffu) ? 0x73 : 0x79);

    arpResult = NULL;

    IBSTCreator* pCreator = (IBSTCreator*)BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), arArgs.DBDataType);
    if (pCreator) {
        BSAnimationDBData* pData = pCreator->Create();
        if (pData) {
            if (pData->Load(apAssetName, arpStream)) {
                arpResult = pData;
                aruiFlags = 0;
            } else {
                IBSTCreator* pCreator2 = (IBSTCreator*)BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), arArgs.DBDataType);
                if (pCreator2) pCreator2->Destroy(pData);
            }
        }
    }

}
}   // namespace f4m_1414a5fd0

// @f4 0x1414a60e0
// BShkbHkxDB::DBTraits::Destroy   bshkbhkxdb.cpp:454
namespace f4m_1414a60f0 {
// src: PDB 1.10.155 (class BSFixedString operator==)
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (class template BSTSmartPointer and its policy argument, as LoadImpl spells them)
template <class T, template <class> class TPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class BSAnimationDBData: the constructor, the destructor, GetDBDataType,
// GetDBDataTypeImpl and LoadImpl with its parameter)
class BSAnimationDBData
{
public:
    BSAnimationDBData();

    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) = 0;

    const BSFixedString& GetDBDataType() const { return GetDBDataTypeImpl(); }
};

// src: PDB 1.10.155 (struct template IBSTCreator: the destructor and virtual slots 1 to 2, Destroy's parameter)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T* apCreatedObject) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: the instance accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class template BSTFactoryManager: the base, GetFactory and its parameter; the size, 0x328)
template <class TKey, class TCreator, int TCount, template <class> class TSingleton>
class BSTFactoryManager : public TSingleton<BSTFactoryManager<TKey, TCreator, TCount, TSingleton> >
{
public:
    const TCreator* GetFactory(const TKey& arName);

    unsigned char unknown000[0x328];
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerators the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73,
    MC_ANIMATION_TEXT_DYNAMIC = 0x79
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// hkxDBDataName and ProjecthkxDBDataName (src: PDB 1.10.155 for their names); the shared map does not name them
extern BSFixedString hkxDBDataName_f;
extern BSFixedString ProjecthkxDBDataName_f;

static inline bool IsHavokBehavior(const BSFixedString& arType)
{
    return arType == hkxDBDataName_f || arType == ProjecthkxDBDataName_f;
}

namespace BShkbHkxDB
{
    // src: PDB 1.10.155 (struct DBTraits and Destroy with its parameter arpData)
    struct DBTraits
    {
        static void Destroy(BSAnimationDBData*& arpData);
    };
}

// src: PC_PDB_2019 0x1414a60f0
void BShkbHkxDB::DBTraits::Destroy(BSAnimationDBData*& arpData)
{
    if (!arpData)
        return;

    const BSFixedString& arType = arpData->GetDBDataType();
    MEM_CONTEXT memContextValue = IsHavokBehavior(arType) ? MC_HAVOK_BEHAVIOR : MC_ANIMATION_TEXT_DYNAMIC;
    AutoMemContext memContext(memContextValue, true, __FILE__, __LINE__);

    BSAnimationDBData* pData = arpData;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryManager;
    const IBSTCreator<BSAnimationDBData>* pCreator =
        BSTSingletonImplicit<FactoryManager>::QInstance().GetFactory(arType);
    if (pCreator)
        pCreator->Destroy(pData);

    arpData = 0;
}
}   // namespace f4m_1414a60f0

// @f4 0x1414a6330
// BShkbHkxDB::ProjectDBData::~ProjectDBData   bshkbhkxdb.cpp:285
namespace f4m_1414a6340 {
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void UniqueBehaviorServer_ReturnBehaviors(void *), BSTArray_Clear(void *, bool),
    BSTArray_Clear_2(void *, bool);
extern void BSTScatterTableBase_dtor(void *), BSTScatterTableBase_dtor_2(void *), BSTScatterTableBase_dtor_3(void *);
class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~StringArray() {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~BSFixedString();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct HandleArray {
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  ~HandleArray() {
    BSTArray_Clear_2(this, true);
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&alloc);
  }
};
struct UniqueBehaviors {
  char allocator[16];
  BSTArrayBase base;
  ~UniqueBehaviors() {
    BSTArray_Clear(this, true);
    BSTArrayBase_dtor(&base);
  }
};
struct StateMap {
  char policy[8], table[40];
  ~StateMap() { BSTScatterTableBase_dtor_3(table); }
};
struct NameMap {
  char policy[8], table[40];
  ~NameMap() { BSTScatterTableBase_dtor_2(table); }
};
struct EventSet {
  char policy[8], table[40];
  ~EventSet() { BSTScatterTableBase_dtor(table); }
};
struct HkPtr {
  hkReferencedObject *ptr;
  ~HkPtr() {
    if (ptr)
      ptr->removeReference();
    ptr = 0;
  }
};
struct GlobalPtr {
  hkReferencedObject *ptr;
  ~GlobalPtr() {
    if (ptr)
      ptr->removeReference();
  }
};
class hkLoader {
public:
  virtual ~hkLoader();
  char resources[24];
};
class BSAnimationDBData {
public:
  virtual ~BSAnimationDBData() {}
  char state[8];
};
class BShkbHkxDB {
public:
  class hkxDBData : public hkLoader, public BSAnimationDBData {
  public:
    virtual ~hkxDBData() {}
  };
  class ProjectDBData : public hkxDBData {
  public:
    StateMap StateMachineTemplateMap;
    HandleArray HandleA;
    NameMap mNameToVariableID, mNameToEventID;
    StringArray EventNamesA, PossibleStatesA;
    EventSet SyncAnimEvents;
    unsigned __int64 Identifier;
    HkPtr spAnimationBindingSet, spCharacterPropertyIdMap;
    hkReferencedObject *phkbProjectData;
    volatile unsigned uiLoadedState;
    HkPtr spLockedSetup, spUnlockedSetup;
    GlobalPtr spGlobalTransitionData;
    UniqueBehaviors UniqueBehaviorA;
    bool bHasUserControlledClipGenerators;
    virtual ~ProjectDBData();
  };
};
// src: PC_PDB_2019 0x1414a6340
BShkbHkxDB::ProjectDBData::~ProjectDBData() {
  if (phkbProjectData)
    phkbProjectData->removeReference();
  UniqueBehaviorServer_ReturnBehaviors(&UniqueBehaviorA);
}
}   // namespace f4m_1414a6340

// @f4 0x1414a6d00
// BShkbHkxDB::Demand   bshkbhkxdb.cpp:615
namespace f4m_1414a6d10 {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BSAnimationDBData;

namespace BSResource {

enum ErrorCode {
    kSuccess = 0,
    kNotFound = 1
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
    ID(const char* apName);
};

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class TRAITS, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class ARGS>
class Entry;

template <class ENTRY, class DB>
class RHandleType {
public:
    RHandleType& operator=(ENTRY* apEntry);
    ENTRY* pEntry;
};

template <class DBTRAITS>
class EntryDB;

template <class TRAITS>
struct EntryDBBase {
};

}

namespace BShkbHkxDB {

struct DBTraits {
    class ArgsType {
    public:
        uint64_t uiData[2];
    };
};

typedef BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > Traits;
typedef BSResource::Entry<BSAnimationDBData*, Traits::CArgs> EntryType;
typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

}

namespace BSResource {

template <>
struct EntryDBBase<BShkbHkxDB::Traits> {
    friend class EntryDB<BShkbHkxDB::DBTraits>;
private:
    ErrorCode Demand(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    uint8_t pad[0x10];
};

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Demand(const char* apName, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    ErrorCode DemandPrepared(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs)
    {
        return Base.Demand(apName, arID, arResult, abAllowSearch, arArgs);
    }

    uint8_t pad[0x100];
    EntryDBBase<BShkbHkxDB::Traits> Base;   // 100
};

}

extern const char* DAT_143827b70;
extern BShkbHkxDB::DBType* DAT_1438ccfd0;

namespace BShkbHkxDB {

struct NameContext {
    char buffer[0x104];
    const char* pName;
};

// src: PC_PDB_2019 0x1414a6d10
BSResource::ErrorCode Demand(char const* apNameText, HandleType& arResult, bool abAllowSearch, DBTraits::ArgsType const& arArgs)
{
     MemoryContextScope scope(0x73);
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (apNameText && *apNameText) {
        NameContext ctx;
        const char* pName = ctx.pName = BSResource::PrepareName(ctx.buffer, 0x104, apNameText, DAT_143827b70);
        DBType* pDB = DAT_1438ccfd0;
        result = pDB->DemandPrepared(pName, BSResource::ID(pName), arResult, abAllowSearch, arArgs);
        if (result == BSResource::kNotFound)
            result = DAT_1438ccfd0->Demand(apNameText, arResult, abAllowSearch, arArgs);
        if (result != BSResource::kSuccess)
            arResult = 0;
    }
    return result;
 
}

}
}   // namespace f4m_1414a6d10

// @f4 0x1414a6e30
// BShkbHkxDB::Demand   bshkbhkxdb.cpp:647
namespace f4m_1414a6e40 {
class BSAnimationDBData;
namespace BShkbHkxDB
{
    struct DBTraits
    {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType
        {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

namespace BSResource
{
    // Result of a resource request. // src: PC_PDB_2019 (enum name); the values are reasoned from the callers.
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_ID = 1,
        RC_FAILED = 6
    };

    // A file name and extension, as two 32-bit keys. // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // A file and its directory. // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
}

namespace BShkbHkxDB
{
    BSResource::ErrorCode Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Demand(const ID&, HkxHandle&, bool, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Demand(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    };

    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1438ccfd0;
    }
}

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS;

enum MEM_CONTEXT
{
    MC_ANIMATION_DB = 115   // value from the game's code; name reasoned
};

// Switches the thread's memory context for its lifetime. // src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 0x1414a6e40
BSResource::ErrorCode BShkbHkxDB::Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    const DBTraits::ArgsType& arArgs)
{
    AutoMemContext kContext(MC_ANIMATION_DB, true, 0, 0);
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Demand(0, arID, arResult, abAllowSearch, arArgs);
        if (eResult != BSResource::RC_OK)
            arResult = 0;
    }
    return eResult;
}
}   // namespace f4m_1414a6e40

// @f4 0x1414a6f90
// BShkbHkxDB::QueuedHandles::~QueuedHandles   bshkbhkxdb.cpp:676
namespace f4m_1414a6fa0 {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x58];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void BSTArrayBase_dtor(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void BSTArray_Clear_3(bool abFree);

    ~HandleArray()
    {
        BSTArray_Clear_3(true);
        BSTArrayBase_dtor(base);
    }
};

namespace BShkbHkxDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x1414a6fa0
QueuedHandles::~QueuedHandles()
{
}

}
}   // namespace f4m_1414a6fa0

// @f4 0x1414ac3a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_1414ac3b0 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
  struct DBTraits {};
}

extern "C" BSFixedString hkxDBDataName_f;

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x22500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > {
    struct CArgs {
      CArgs() : pUnk00(0), strUnk08(hkxDBDataName_f), strUnk10() {}
      void* pUnk00;
      BSFixedString strUnk08;
      BSFixedString strUnk10;
    };
  };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BSAnimationDBData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BShkbHkxDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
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
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 1024> EStreamer;
    EntryBucketQueue<ThisEntry, 32> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1414ac3b0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_1414ac3b0

// @f4 0x1414acb80
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_1414acb90 {
class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void BSFixedString_ctor();

    void* data;
};

extern BSFixedString hkxDBDataName_f;

struct QueryCursor
{
    void* position;        // 00
    BSFixedString filter;  // 08
    BSFixedString name;    // 10

    QueryCursor() : position(0), filter(hkxDBDataName_f) {}
};

struct QueryEntry;

struct QueryTable
{
    QueryEntry* BSResource_Streamer_PopRequestIfSameOrBetter(uint32_t id, QueryCursor* cursor);
};

struct QueryOwner
{
    uint8_t unk000[0x100];
    QueryTable table;  // 100

    bool BSResource_EntryDBBase_LoadEntryFromQueue(QueryEntry* entry, QueryCursor* cursor, bool flag);
    bool BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag);
};

bool QueryOwner::BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag)
{
    QueryCursor cursor;
    QueryEntry* entry = table.BSResource_Streamer_PopRequestIfSameOrBetter(id, &cursor);
    bool found = entry != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue(entry, &cursor, flag)) {
        entry = table.BSResource_Streamer_PopRequestIfSameOrBetter(id, &cursor);
        while (entry) {
            if (BSResource_EntryDBBase_LoadEntryFromQueue(entry, &cursor, flag))
                break;
            entry = table.BSResource_Streamer_PopRequestIfSameOrBetter(id, &cursor);
        }
    }
    return found;
}
}   // namespace f4m_1414acb90

// @f4 0x1414ad9d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:460
namespace f4m_1414ad9e0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > HkxTraits;

    template<class Value>
    class Entry<Value, HkxTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BSAnimationDBData*, HkxTraits::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    template<>
    class __declspec(align(128)) Streamer<HkxHandle, 1024> {
    public:
        typedef StreamerTraits<HkxHandle, 1024>::StreamRequest StreamRequest;
        typedef HkxTraits::CArgs CArgs;

        bool Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1414ad9e0
bool BSResource::Streamer<BSResource::HkxHandle, 1024>::Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1414ad9e0
