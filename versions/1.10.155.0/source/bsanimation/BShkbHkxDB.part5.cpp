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

// @f4 0x1414aa3a0
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::~EntryDB<BShkbHkxDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1414aa3b0 {
// Vtable of the BShkbHkxDB entry database.  src: RTTI (class key)
extern "C" char DAT_142db9868[];

// Global database lock word.  src: reasoned name
extern "C" uint64_t DAT_1438ccfd0;

// Base constructor of the database body.  src: reasoned name
void BSResource_EntryDBBase_EmptyLoadQueue(void* body);

// Destroys one bucket of the fixed entry table.  src: reasoned name
void BSResource_EntryBucketQueue_Process(void* bucket, void** context);

// Destroys the resource collection at +0x80.  src: reasoned name
void BSResource_REntryCache_Clear(void* collection);

// Releases the handle stored at +0x88.  src: reasoned name
void BSResource_DAP_Deallocate(void* handle);

// Base class of the database; its destructor is the remaining teardown.  src: reasoned name
class _FUN_141b6d1a0 {
public:
    ~_FUN_141b6d1a0() throw();
};

// Fixed string member.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString() throw();

    void* data;
};

// One entry of the fixed chunk table: two fixed strings and a link.  src: reasoned name
struct ChunkEntry {
    BSFixedString name;     // +0
    BSFixedString path;     // +8
    void* link;             // +0x10
};

// Database object torn down here.  src: reasoned name
class HkxDatabase : public _FUN_141b6d1a0 {
public:
    ~HkxDatabase();

    void** vtable;          // +0
    char pad008[0xf8];
    char body[1];           // +0x100
};

// Destroys the BShkbHkxDB entry database.  src: reasoned name
HkxDatabase::~HkxDatabase()
{
    char* data = (char*)this + 0x100;
    vtable = (void**)DAT_142db9868;
    BSResource_EntryDBBase_EmptyLoadQueue(data);

    void* context = data;
    uint64_t buckets = 0x20;
    do {
        BSResource_EntryBucketQueue_Process(data + 0x22600, &context);
    } while (--buckets);

    DAT_1438ccfd0 = buckets;

    ChunkEntry* entry = (ChunkEntry*)(data + 0x22508);
    int32_t remaining = 0x3ff;
    do {
        --entry;
        entry->~ChunkEntry();
    } while (--remaining >= 0);

    BSResource_REntryCache_Clear(data + 0x80);
    BSResource_DAP_Deallocate(*(void**)(data + 0x88));
}
}   // namespace f4m_1414aa3b0

// @f4 0x1414ab4f0
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::Add   bsqueuedresourcecollection.h:150
namespace f4m_1414ab500 {
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& amOther);
    ~BSFixedString();

    struct BSStringPoolEntry* pData;
};

class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<HkxEntry, EntryDB> HandleType;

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

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x1414ab500
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2> HkxCollection;
template void HkxCollection::Add(HkxCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace f4m_1414ab500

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

// @f4 0x1414ac9a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:598
namespace f4m_1414ac9b0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1414ac9b0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1414ac9b0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1414ac9b0* pLeft;
    StreamRequest_1414ac9b0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1414ac9b0** ppSlot;
    Entry_1414ac9b0* pEntry;
};

struct LightLock_1414ac9b0 {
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

struct AutoLightLock_1414ac9b0 {
    LightLock_1414ac9b0* pLock;
    explicit AutoLightLock_1414ac9b0(LightLock_1414ac9b0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1414ac9b0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1414ac9b0 {
    const char* pData;
    BSFixedString_1414ac9b0& operator=(const BSFixedString_1414ac9b0& rhs);
};

struct CArgs_1414ac9b0 {
    uint64_t f0;
    BSFixedString_1414ac9b0 str1;
    BSFixedString_1414ac9b0 str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1414ac9b0** appDeadHead);
extern BSResource::StreamRequest_1414ac9b0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1414ac9b0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1414ac9b0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1414ac9b0*& arpDeadHead);

inline BSResource::BSFixedString_1414ac9b0& BSResource::BSFixedString_1414ac9b0::operator=(const BSResource::BSFixedString_1414ac9b0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1414ac9b0 {
    uint8_t pad00[0x4000];
    StreamRequest_1414ac9b0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1414ac9b0 aArgs[1024];
    LightLock_1414ac9b0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1414ac9b0* pBestNode;
    StreamRequest_1414ac9b0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1414ac9b0* PopBestRequest(CArgs_1414ac9b0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1414ac9b0
Entry_1414ac9b0* Streamer_1414ac9b0::PopBestRequest(CArgs_1414ac9b0* apArgs) {
    Entry_1414ac9b0* pResult = 0;
    StreamRequest_1414ac9b0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1414ac9b0 guard(kLock);
            StreamRequest_1414ac9b0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1414ac9b0* right = pReq->pRight;
                    StreamRequest_1414ac9b0* cur = pReq;
                    StreamRequest_1414ac9b0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1414ac9b0* parent = (StreamRequest_1414ac9b0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1414ac9b0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1414ac9b0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1414ac9b0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1414ac9b0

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

// @f4 0x1414acc90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:626
namespace f4m_1414acca0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1414acca0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1414acca0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1414acca0* pLeft;
    StreamRequest_1414acca0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1414acca0** ppSlot;
    Entry_1414acca0* pEntry;
};

struct LightLock_1414acca0 {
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

struct AutoLightLock_1414acca0 {
    LightLock_1414acca0* pLock;
    explicit AutoLightLock_1414acca0(LightLock_1414acca0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1414acca0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1414acca0 {
    const char* pData;
    BSFixedString_1414acca0& operator=(const BSFixedString_1414acca0& rhs);
};

struct CArgs_1414acca0 {
    uint64_t f0;
    BSFixedString_1414acca0 str1;
    BSFixedString_1414acca0 str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1414acca0** appDeadHead);
extern BSResource::StreamRequest_1414acca0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1414acca0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1414acca0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1414acca0*& arpDeadHead);

inline BSResource::BSFixedString_1414acca0& BSResource::BSFixedString_1414acca0::operator=(const BSResource::BSFixedString_1414acca0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1414acca0 {
    uint8_t pad00[0x4000];
    StreamRequest_1414acca0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1414acca0 aArgs[1024];
    LightLock_1414acca0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1414acca0* pBestNode;
    StreamRequest_1414acca0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1414acca0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1414acca0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1414acca0
Entry_1414acca0* Streamer_1414acca0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1414acca0* apArgs) {
    Entry_1414acca0* pResult = 0;
    StreamRequest_1414acca0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1414acca0 guard(kLock);
            StreamRequest_1414acca0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1414acca0* right = pReq->pRight;
                    StreamRequest_1414acca0* cur = pReq;
                    StreamRequest_1414acca0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1414acca0* parent = (StreamRequest_1414acca0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1414acca0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1414acca0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1414acca0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1414acca0

// @f4 0x1414ad1d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1414ad1e0 {
// src: PC_PDB_2019 0x1414ad1e0

class BSFixedString {
public:
    BSFixedString(char const* text);
    BSFixedString(BSFixedString const& other);
    ~BSFixedString();

    void* value;
};

extern "C" bool BSResource_Streamer_Request(void* self, void* entry, unsigned int priority, void const* args);
extern "C" bool BSResource_EntryDBBase_PopIfSameOrBetter(void* self, unsigned int priority, bool exact);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue(void* self, void* entry, void* args, bool flag);

namespace BShkbHkxDB {

struct DBTraits {
    struct ArgsType {
        bool* pLoadedToken;
        BSFixedString DBDataType;
    };
};

} // namespace BShkbHkxDB

namespace BSResource {

enum ErrorCode : int {
    kNone = 0,
    kLoad = 1,
    kStreamed = 6,
};

struct Entry {
    unsigned char gap[0xc];
    unsigned int flags;
};

struct Streamer {};

struct CArgs {
    bool* pLoadedToken;
    BSFixedString DBDataType;
    BSFixedString Name;

    CArgs(BShkbHkxDB::DBTraits::ArgsType const& args, BSFixedString const& name)
        : pLoadedToken(args.pLoadedToken), DBDataType(args.DBDataType), Name(name) {}
};

struct EntryDBBase {
    unsigned char gap[0x100];
    Streamer EStreamer;

    ErrorCode QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                              BShkbHkxDB::DBTraits::ArgsType const& arUserArgs);
};

ErrorCode EntryDBBase::QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                                       BShkbHkxDB::DBTraits::ArgsType const& arUserArgs)
{
    Streamer& streamer = EStreamer;
    CArgs cargs(arUserArgs, BSFixedString(apNameText));
    const unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = kStreamed;

    if (!BSResource_Streamer_Request(&streamer, apEntry, aPriority, &cargs)) {
        for (;;) {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter(this, lowerPriority, true)) {
                BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &cargs, false);
                result = (apEntry->flags & 0x70000000) != 0x30000000 ? kLoad : kNone;
                break;
            }
            if (!BSResource_Streamer_Request(&streamer, apEntry, aPriority, &cargs))
                continue;
            break;
        }
    }
    return result;
}

} // namespace BSResource
}   // namespace f4m_1414ad1e0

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

// @f4 0x142adfa80
// `dynamic initializer for 'sHkxDBNameContextPrefixS''   bshkbhkxdb.cpp:37
namespace f4m_142adfa90 {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace f4m_142adfa90

// @f4 0x142bfbf60
// `dynamic atexit destructor for 'sHkxDBNameContextPrefixS''
namespace f4m_142bfbf70 {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace f4m_142bfbf70
