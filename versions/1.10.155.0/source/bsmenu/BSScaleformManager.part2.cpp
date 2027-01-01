#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x142110420
// BSScaleformManager::BSScaleformManager   bsscaleformmanager.cpp:237
namespace f4m_142110430 {
// src: PC_PDB_2019 0x142110430 (function name and the locals translationFile, spfileOpenerBase and parser)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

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
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class BSScaleformManager;
namespace
{
    class BSScaleformAllocatorPaged;
}

// Function-local statics the shared map does not name (src: PDB 1.10.155 for their names)
extern BSScaleformManager* DAT_1458de410;   // QInstancePtr's pinstanceS, BSScaleformManager's singleton
extern BSScaleformAllocatorPaged* DAT_146577f10;   // QInstancePtr's pinstanceS, BSScaleformAllocatorPaged's singleton
extern char DAT_146577f20[];                // QBuffer's cBuffer, BSScaleformAllocatorPaged's singleton storage
extern unsigned char DAT_143866c68[];       // BSTScatterTableKernel<...>::QTerminatorAddr's deadbeef

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the singleton's static storage, QBuffer and Create)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void* QBuffer() { return DAT_146577f20; }   // BSScaleformAllocatorPaged's cBuffer (no map name)
    static T* Create() { return new (QBuffer()) T; }
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base, the
// constructor and QInstance). QInstancePtr's function-local static pinstanceS has no map name for either instance this
// text uses: each member below reads the one instance's static through its address (the human form's failed test is
// kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    // BSScaleformManager's pinstanceS
    BSTSingletonSDMBase() { DAT_1458de410 = static_cast<ObjectType*>(this); }

    // BSScaleformAllocatorPaged's pinstanceS: the instance is created when the pointer is empty
    static void InitSDM()
    {
        if (!DAT_146577f10)
            DAT_146577f10 = TTraits::OperationsType::Create();
    }

    // BSScaleformAllocatorPaged's pinstanceS: the instance is only read
    static ObjectType& QInstance() { return *DAT_146577f10; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
    template <class TOwner>
    struct ListNode
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class MemoryHeap: base, its slots up to Free, HeapDesc with its constructor and the root heap's
    // description)
    class MemoryHeap : public ListNode<MemoryHeap>
    {
    public:
        struct HeapDesc
        {
            HeapDesc(unsigned int auiFlags = 0, unsigned __int64 auiMinAlign = 16, unsigned __int64 auiGranularity = 0x2000,
                     unsigned __int64 auiReserve = 0x2000, unsigned __int64 auiThreshold = ~0ui64, unsigned __int64 auiLimit = 0,
                     unsigned __int64 auiHeapId = 0, unsigned __int64 auiArena = 0)
                : Flags(auiFlags), MinAlign(auiMinAlign), Granularity(auiGranularity), Reserve(auiReserve),
                  Threshold(auiThreshold), Limit(auiLimit), HeapId(auiHeapId), Arena(auiArena)
            {
            }

            unsigned int Flags;
            unsigned __int64 MinAlign;
            unsigned __int64 Granularity;
            unsigned __int64 Reserve;
            unsigned __int64 Threshold;
            unsigned __int64 Limit;
            unsigned __int64 HeapId;
            unsigned __int64 Arena;
        };

        // the root heap: 16-byte alignment, 16 KB granularity and reserve, a 256 KB threshold, no limit, the global
        // heap's id 1
        struct RootHeapDesc : public HeapDesc
        {
            RootHeapDesc() : HeapDesc(0, 16, 0x4000, 0x4000, 0x40000, 0, 1) {}
        };

        struct LimitHandler;

    protected:
        virtual ~MemoryHeap();

    public:
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

    // src: PDB 1.10.155 (Alloc and Free in the global heap)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 auiSize) { return Scaleform_Memory_pGlobalHeap->Alloc(auiSize); }
        static void Free(void* apBlock) { Scaleform_Memory_pGlobalHeap->Free(apBlock); }
    };

    // src: PDB 1.10.155 (class SysAllocBase: the system allocator interface)
    class SysAllocBase
    {
    protected:
        virtual ~SysAllocBase();
    };

    // src: PDB 1.10.155 (class SysAllocPaged: base)
    class SysAllocPaged : public SysAllocBase
    {
    };

    // src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor; the constructor starts at
    // one and is force-inlined because the library marks it so)
    class RefCountImplCore
    {
    public:
        __forceinline RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base, the new and delete operators in the global heap)
    template <class TParent, int STAT>
    class RefCountBaseStatImpl : public TParent
    {
    public:
        static void* operator new(size_t auiSize) { return Memory::Alloc(auiSize); }
        static void operator delete(void* apBlock) { Memory::Free(apBlock); }
    };

    // src: PDB 1.10.155 (class template, bases)
    template <class TCounted, int STAT>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, STAT>
    {
    };

    // src: PDB 1.10.155 (class RefCountNTSImplCore: the count and the virtual destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountNTSImpl: base, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (class template RefCountBaseNTS: bases)
    template <class TCounted, int STAT>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, STAT>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the member, the constructors, the destructor and the conversion); the
    // library declares these members forced inline
    template <class TObject>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline Ptr(TObject& arObject) : pObject(&arObject) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        __forceinline TObject* operator->() const { return pObject; }
        __forceinline operator TObject*() const { return pObject; }

    protected:
        TObject* pObject;
    };

    class LogMessageId;

    // src: PDB 1.10.155 (class Log: base, the destructor and the message slot)
    class Log : public RefCountBase<Log, 2>
    {
    public:
        virtual ~Log();
        virtual void LogMessageVarg(LogMessageId, const char*, char*);
    };

    // src: PDB 1.10.155 (class System)
    class System
    {
    };

    class File;

    namespace GFx
    {
        class Stream;

        // src: PDB 1.10.155 (class System: base, the static Init with the root heap's description)
        class System : public Scaleform::System
        {
        public:
            static void Init(const MemoryHeap::HeapDesc&, SysAllocBase*);
            static void Init(SysAllocBase* apAllocator) { Init(MemoryHeap::RootHeapDesc(), apAllocator); }
        };

        // src: PDB 1.10.155 (class State: base, the state types the code sets, the constructor and SType)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None = 0,
                State_Translator = 1,
                State_FontLib = 0x14,
                State_FontMap = 0x17,
                State_ZlibSupport = 0x1d,
                State_AS3Support = 0x27
            };

        protected:
            StateType SType;

        public:
            State(StateType aeType = State_None) : SType(aeType) {}
            virtual ~State() {}
        };

        // src: PDB 1.10.155 (class Translator: base, the virtual members, WWMode and the default constructor)
        class Translator : public State
        {
        public:
            struct TranslateInfo;
            struct LineFormatDesc;

            Translator() : State(State_Translator), WWMode(0) {}   // the default word wrapping, 0

            virtual unsigned int GetCaps() const;
            virtual void Translate(TranslateInfo*);
            virtual bool OnWordWrapping(LineFormatDesc*);
            virtual bool OnBidirectionalText(const wchar_t*, unsigned __int64, wchar_t*, unsigned int*, bool*);

            unsigned int WWMode;
        };

        // src: PDB 1.10.155 (class FileOpenerBase: base)
        class FileOpenerBase : public State
        {
        };

        // src: PDB 1.10.155 (class FileOpener: base)
        class FileOpener : public FileOpenerBase
        {
        };

        // src: PDB 1.10.155 (class ZlibSupportBase: base and its constructor)
        class ZlibSupportBase : public State
        {
        public:
            ZlibSupportBase() : State(State_ZlibSupport) {}

            virtual File* CreateZlibFile(File*) = 0;
            virtual void InflateWrapper(Stream*, void*, int) = 0;
        };

        // src: PDB 1.10.155 (class ZlibSupport: base, the virtual members)
        class ZlibSupport : public ZlibSupportBase
        {
        public:
            virtual File* CreateZlibFile(File*);
            virtual void InflateWrapper(Stream*, void*, int);
        };

        // src: PDB 1.10.155 (class ASSupport: base)
        class ASSupport : public State
        {
        };

        // src: PC_PDB_2019 (class AS3Support: the constructor 0x1422ed8f0); src: PDB 1.10.155 (base)
        class AS3Support : public ASSupport
        {
        public:
            AS3Support();
        };

        // src: PC_PDB_2019 (class FontLib: the constructor 0x1422e8540); src: PDB 1.10.155 (base, member)
        class FontLib : public State
        {
            class FontLibImpl* pImpl;

        public:
            FontLib();
        };

        // src: PC_PDB_2019 (class FontMap: the constructor 0x1422e4910); src: PDB 1.10.155 (base, member)
        class FontMap : public State
        {
            class FontMapImpl* pImpl;

        public:
            FontMap();
        };

        // src: PDB 1.10.155 (class FileTypeConstants)
        class FileTypeConstants
        {
        };

        // src: PC_PDB_2019 (class StateBag: SetLog 0x14212a0e0); src: PDB 1.10.155 (base, the virtual members and the
        // inline setters the code uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType, State*);
            virtual State* GetStateAddRef(State::StateType) const;
            virtual void GetStatesAddRef(State**, const State::StateType*, unsigned int) const;

            void SetTranslator(Translator* apTranslator) { SetState(State::State_Translator, apTranslator); }
            void SetLog(Log*);
            inline void SetFontLib(FontLib* apFontLib);
            void SetFontMap(FontMap* apFontMap) { SetState(State::State_FontMap, apFontMap); }
            void SetAS3Support(ASSupport* apSupport) { SetState(State::State_AS3Support, apSupport); }
        };

        // src: PDB 1.10.155 (StateBag::SetFontLib, defined after the font library's class)
        inline void StateBag::SetFontLib(FontLib* apFontLib)
        {
            SetState(State::State_FontLib, apFontLib);
        }

        // src: PDB 1.10.155 (class DrawTextManager: bases)
        class DrawTextManager : public RefCountBaseNTS<DrawTextManager, 2>, public StateBag
        {
        };

        // src: PDB 1.10.155 (class ImageCreator: base)
        class ImageCreator : public State
        {
        };

        // src: PC_PDB_2019 (class Loader: the constructor 0x142040b00); src: PDB 1.10.155 (base, the members and the
        // constructor's default zlib support)
        class Loader : public StateBag
        {
            class LoaderImpl* pImpl;
            class ResourceLib* pStrongResourceLib;
            unsigned int DefLoadFlags;

        public:
            Loader(const Ptr<FileOpenerBase>&, const Ptr<ZlibSupportBase>& = *new ZlibSupport);
        };
    }
}

namespace
{
    // src: PC_PDB_2019 (class BSScaleformAllocatorPaged: the constructor 0x1421120c0); src: PDB 1.10.155 (the bases, the
    // two members as one gap)
    class BSScaleformAllocatorPaged : public Scaleform::SysAllocPaged, public BSTSingletonSDM<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        BSScaleformAllocatorPaged();

        unsigned char unknown010[0x10];
    };

    // src: PDB 1.10.155 (class LoggingDisabler: base, the message slot)
    class LoggingDisabler : public Scaleform::Log
    {
    public:
        virtual void LogMessageVarg(Scaleform::LogMessageId, const char*, char*);
    };
}

// src: PC_PDB_2019 (class BSScaleformFileOpener: the constructor 0x142114650); src: PDB 1.10.155 (base)
class BSScaleformFileOpener : public Scaleform::GFx::FileOpener
{
public:
    BSScaleformFileOpener();
};

namespace BSResource
{
    class Location;
    class Stream;

    // src: PDB 1.10.155 (enum ErrorCode: the resource error)
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer: the member)
template <class T, class TRefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (class NiBinaryStream: the virtual members, the member and the buffer description)
class NiBinaryStream
{
public:
    struct BufferInfo
    {
        BufferInfo() : pvBuffer(0), uiTotalSize(0), uiBufferAllocSize(0), uiBufferReadSize(0), uiBufferPos(0), uiStreamPos(0) {}
        ~BufferInfo() {}

        void* pvBuffer;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiBufferAllocSize;
        unsigned __int64 uiBufferReadSize;
        unsigned __int64 uiBufferPos;
        unsigned __int64 uiStreamPos;
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo&);

protected:
    virtual unsigned __int64 DoRead(void*, unsigned __int64) = 0;
    virtual unsigned __int64 DoWrite(const void*, unsigned __int64) = 0;

public:
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (class BSResourceNiBinaryStream: the constructor 0x141b93740 and the virtual members); src: PDB 1.10.155
// (the members)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    struct BufferType;

    BSResourceNiBinaryStream(const char*, bool, BSResource::Location*, bool);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo&);

private:
    virtual unsigned __int64 DoRead(void*, unsigned __int64);
    virtual unsigned __int64 DoWrite(const void*, unsigned __int64);

public:
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BufferType* pBuffer;
    unsigned __int64 uiStreamPos;
    BSResource::ErrorCode eLastError;
};

// src: PDB 1.10.155 (class BSStreamParserData: the parser's data source)
class BSStreamParserData
{
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual NiBinaryStream* GetStream() const = 0;
};

// src: PC_PDB_2019 (class BSResourceStreamParser: the vtables); src: PDB 1.10.155 (the bases, the constructor and the
// virtual members)
class BSResourceStreamParser : protected BSResourceNiBinaryStream, public BSStreamParserData
{
public:
    BSResourceStreamParser(const char* apFileName) : BSResourceNiBinaryStream(apFileName, false, 0, false) {}
    virtual ~BSResourceStreamParser();
    virtual bool Begin();
    virtual void End();
    virtual NiBinaryStream* GetStream() const;
};

// src: PDB 1.10.155 (class template BSStreamParser: the members, the constructor and the destructor)
template <class T>
class BSStreamParser
{
public:
    BSStreamParser(BSStreamParserData* apParserData) : pReadPosition(0), pData(apParserData), StreamSizeInBytes(0)
    {
        pReadBufferA[0] = 0;
        NiBinaryStream* pStream = pData->GetStream();
        if (pStream)
        {
            NiBinaryStream::BufferInfo info;
            pStream->GetBufferInfo(info);
            StreamSizeInBytes = info.uiTotalSize;
        }
    }

    ~BSStreamParser()
    {
        delete pData;
        pData = 0;
    }

    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

// src: PDB 1.10.155 (class template DynamicMemoryManagementPol: the string's memory policy)
template <class T, int CAPACITY>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template BSStringT: base, the members, the constructor and Init)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() { Init(); }

protected:
    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }

public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class BSFixedStringWCS;
struct BSTScatterTableDefaultKVStorage;

// src: PDB 1.10.155 (struct template BSTScatterTableEntry)
template <class TLookup, class TStored, class TStorage>
struct BSTScatterTableEntry;

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor and QTerminatorAddr)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        // the function-local static deadbeef (0xde 0xad 0xbe 0xef) has no map name: read through its address
        return reinterpret_cast<EntryType*>(DAT_143866c68);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and the constructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base and the constructor)
template <class TLookup, class TStored, class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
public:
    BSTScatterTable() {}
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base and the constructor)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
    BSTDefaultScatterTable() {}
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and the constructor)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (class template BSTHashMap: base and the constructor)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
public:
    BSTHashMap() {}
};

// src: PDB 1.10.155 (class BSTranslator: the member)
class BSTranslator
{
public:
    BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable> TranslationMap;
};

// src: PC_PDB_2019 (class BSScaleformTranslator: AddTranslations 0x1422e7340); src: PDB 1.10.155 (base, the virtual
// members and the member)
class BSScaleformTranslator : public Scaleform::GFx::Translator
{
public:
    virtual ~BSScaleformTranslator();
    virtual void Translate(TranslateInfo*);

    void AddTranslations(BSStreamParser<wchar_t>&);

    BSTranslator Translator;
};

enum BSEventNotifyControl : int;
template <class TEvent>
class BSTEventSource;

// src: PDB 1.10.155 (struct)
struct SFRendererInitializedEvent
{
};

// src: PDB 1.10.155 (class template BSTEventSink: the event handler base)
template <class TEvent>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const TEvent&, BSTEventSource<TEvent>*) = 0;
};

// src: PC_PDB_2019 (class template BSTEventSource: RegisterSink 0x142113680); src: PDB 1.10.155 (the lock, the three
// sink arrays named by offset, and the notifying flag)
template <class TEvent>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<TEvent>*);

    BSSpinLock mLock;
    unsigned char unknown008[0x48];
    unsigned char cNotifying;
};

namespace Scaleform
{
    namespace Render
    {
        class Renderer2D;
        class HAL;
        class TextureManager;
        class RenderTarget;
    }
}

// src: PC_PDB_2019 (class BSScaleformRenderer: the constructor 0x14204d440); src: PDB 1.10.155 (base, the members)
class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent>
{
public:
    BSScaleformRenderer();

    Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;
    Scaleform::Ptr<Scaleform::Render::HAL> spRenderConfig;
    Scaleform::Ptr<Scaleform::Render::TextureManager> spTextureManager;
    Scaleform::Render::RenderTarget* pRenderTargets[100];
    bool bInitialized;
};

// src: PDB 1.10.155 (class BSScaleformImageLoader: base)
class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
};

// The INI setting naming the game's language (the shared map's name).
extern SettingT<INISettingCollection> sLanguage;

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char*, unsigned __int64, const char*, ...);

// src: PDB 1.10.155 (class BSScaleformManager: the bases, the members, the constructor and the destructor)
class BSScaleformManager : public BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<SFRendererInitializedEvent>
{
public:
    BSScaleformManager();
    virtual ~BSScaleformManager();
    virtual BSEventNotifyControl ProcessEvent(const SFRendererInitializedEvent&, BSTEventSource<SFRendererInitializedEvent>*);

protected:
    void ParseFontConfig();

public:
    Scaleform::GFx::Loader* pLoader;
    BSScaleformRenderer* pRenderer;
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> spTextManager;
    Scaleform::Ptr<BSScaleformImageLoader> spImageLoader;
    BSStringT<char, -1, DynamicMemoryManagementPol> ValidNameChars;
};

// src: PC_PDB_2019 0x142110430
BSScaleformManager::BSScaleformManager()
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    BSScaleformAllocatorPaged::InitSDM();
    Scaleform::GFx::System::Init(&BSScaleformAllocatorPaged::QInstance());

    Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> spfileOpenerBase = *new BSScaleformFileOpener;
    pLoader = new Scaleform::GFx::Loader(spfileOpenerBase);

    pRenderer = new BSScaleformRenderer;
    pRenderer->RegisterSink(this);

    Scaleform::Ptr<Scaleform::GFx::ASSupport> spAS3Support = *new Scaleform::GFx::AS3Support;
    pLoader->SetAS3Support(spAS3Support);

    Scaleform::Ptr<LoggingDisabler> spLog = *new LoggingDisabler;
    pLoader->SetLog(spLog);

    Scaleform::Ptr<Scaleform::GFx::FontLib> spFontLib = *new Scaleform::GFx::FontLib;
    Scaleform::Ptr<Scaleform::GFx::FontMap> spFontMap = *new Scaleform::GFx::FontMap;
    pLoader->SetFontLib(spFontLib);
    pLoader->SetFontMap(spFontMap);
    ParseFontConfig();

    Scaleform::Ptr<BSScaleformTranslator> spTranslator = *new BSScaleformTranslator;
    char translationFile[64];
    BSsprintf(translationFile, sizeof(translationFile), "Interface\\Translate_%s.txt", sLanguage.uValue.str);
    BSStreamParser<wchar_t> parser(new BSResourceStreamParser(translationFile));
    spTranslator->AddTranslations(parser);
    pLoader->SetTranslator(spTranslator);
}
}   // namespace f4m_142110430

// @f4 0x142110ff0
// BSScaleformManager::ProcessEvent   bsscaleformmanager.cpp:301
namespace f4m_142111000 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent once the Scaleform renderer exists.  src: PC_PDB_2019 (SFRendererInitializedEvent)
struct SFRendererInitializedEvent;

// The global Scaleform heap; the class is not identified yet.
class Unknown142111000Heap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void* Alloc(size_t size, const void* info);
};

extern Unknown142111000Heap* Scaleform_Memory_pGlobalHeap;

// The reference-counted base of Scaleform objects; the class is not identified yet.
class Unknown142111000RefCounted {
public:
    void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
    void operator delete(void* memory);

    // Drops one reference.
    void Scaleform_RefCountImpl_Release();

    void* vtable;
    uint32_t refCount;
};

namespace Scaleform {
namespace Render {
class TextureManager;
}
}

// The renderer of the Scaleform menus.  src: PC_PDB_2019 (BSScaleformRenderer)
class BSScaleformRenderer {
public:
    Scaleform::Render::TextureManager* GetTextureManager() const;
};

// The Scaleform image loader of the game.  src: PC_PDB_2019 (BSScaleformImageLoader, 80 bytes)
class BSScaleformImageLoader : public Unknown142111000RefCounted {
public:
    explicit BSScaleformImageLoader(Scaleform::Render::TextureManager* apTextureManager);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The Scaleform movie loader; the class is not identified yet.
class Unknown142111000Loader {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void SetState(uint32_t aeState, Unknown142111000RefCounted* apState);
};

// A Scaleform smart pointer that takes over the reference it is given.  src: PC_PDB_2019 (Scaleform::Ptr)
template <class T>
class Unknown142111000Ptr {
public:
    void Attach(T* apObject)
    {
        if (pObject) {
            pObject->Scaleform_RefCountImpl_Release();
        }
        pObject = apObject;
    }

    T* pObject;
};

// Owns the Scaleform loader and renderer of the game.  src: PC_PDB_2019 (BSScaleformManager, 64 bytes)
class BSScaleformManager : public BSTEventSink<SFRendererInitializedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const SFRendererInitializedEvent& arEvent, BSTEventSource<SFRendererInitializedEvent>*);

    uint64_t unk08;
    Unknown142111000Loader* pLoader;
    BSScaleformRenderer* pRenderer;
    void* spTextManager;
    Unknown142111000Ptr<BSScaleformImageLoader> spImageLoader;
    uint64_t ValidNameChars;
    uint64_t unk38;
};

// src: PC_PDB_2019 0x142111000
BSEventNotifyControl BSScaleformManager::ProcessEvent(const SFRendererInitializedEvent&, BSTEventSource<SFRendererInitializedEvent>*)
{
    BSScaleformImageLoader* pImageLoader = new BSScaleformImageLoader(pRenderer->GetTextureManager());
    spImageLoader.Attach(pImageLoader);
    pLoader->SetState(14, pImageLoader);
    return BSEventNotify_Continue;
}
}   // namespace f4m_142111000

// @f4 0x1421113d0
// BSScaleformManager::ParseFontConfig   bsscaleformmanager.cpp:316
namespace f4m_1421113e0 {
// src: PC_PDB_2019 0x1421113e0

// Reads the font configuration: font libraries to load, font name mappings
// with their style, and the characters allowed in names.

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString) {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);
    BSStringT& operator+=(const T* apString);
    uint64_t QLength() const;
    operator const T*() const { return pString ? pString : ""; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSResource
{
    class Location;

    struct Info
    {
        Info() : modifyTime(0), fileSize(0), unk10(0), unk18(0), unk20(0), unk28(0) {}

        uint64_t modifyTime;
        uint64_t fileSize;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
    };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void Unk08();
        virtual void Unk10();
        virtual void Unk18();
        virtual void DoGetInfo(Info& arInfo);
    };
}

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abOptional);
    virtual ~BSResourceNiBinaryStream();

    uint64_t unk08[5];
};

class BSStreamParserData
{
public:
    virtual ~BSStreamParserData() {}
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual BSResource::Stream* GetStream() = 0;
};

class BSResourceStreamParser : public BSResourceNiBinaryStream, public BSStreamParserData
{
public:
    BSResourceStreamParser(const char* apName) : BSResourceNiBinaryStream(apName, false, 0, false) {}
    virtual ~BSResourceStreamParser();
    virtual bool Begin();
    virtual void End();
    virtual BSResource::Stream* GetStream();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <class T>
class BSStreamParser
{
public:
    BSStreamParser(BSStreamParserData* apData) : pCurrent(0), pData(apData), uiSize(0)
    {
        buffer[0] = 0;
        BSResource::Stream* pstream = pData->GetStream();
        if (pstream) {
            BSResource::Info info;
            pstream->DoGetInfo(info);
            uiSize = info.fileSize;
        }
    }
    ~BSStreamParser()
    {
        if (pData)
            delete pData;
    }

    bool BeginParse()
    {
        pCurrent = buffer;
        return pData->Begin();
    }
    void EndParse()
    {
        pData->End();
        pCurrent = 0;
    }
    bool BufferStream();
    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

    T buffer[256];
    T* pCurrent;
    BSStreamParserData* pData;
    uint64_t uiSize;
};

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        long refCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        Ptr(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        };

        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        };

        class FontLib : public State
        {
        public:
            void AddFontsFrom(MovieDef* md, bool pin);
        };

        class FontMap : public State
        {
        public:
            enum MapFontFlags
            {
                MFF_Normal = 0,
                MFF_Italic = 1,
                MFF_Bold = 2,
                MFF_BoldItalic = 3,
                MFF_Original = 0x10
            };
            bool MapFont(const char* pfontName, const char* pnewFontName, MapFontFlags mff, float scaleFactor = 1.0f);
        };

        class Loader
        {
        public:
            virtual ~Loader();
            virtual void Unk08();
            virtual void Unk10();
            virtual State* GetStateAddRef(int state) const;

            Ptr<FontLib> GetFontLib() const { return *(FontLib*)GetStateAddRef(0x14); }
            Ptr<FontMap> GetFontMap() const { return *(FontMap*)GetStateAddRef(0x17); }

            MovieDef* CreateMovie(const char* pfilename, unsigned loadConstants, uint64_t memoryArena);
        };
    }
}

// BSStringT members and the tokenizer: header templates, so their bodies are part of this unit.
// Q14: the match needs them visible (token pointers stay in registers across calls). They are not matched
// functions themselves.
template <class T, int N, class Pol>
uint64_t BSStringT<T, N, Pol>::QLength() const
{
    if (!pString)
        return 0;
    return sLen != 0xFFFF ? sLen : strlen(pString);
}

template <class T, int N, class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLength = apString ? strlen(apString) : 0;
    uint64_t uiSize = auiLength > uiLength + 1 ? auiLength : uiLength + 1;
    if (uiSize > sMaxLen) {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
        sMaxLen = static_cast<uint16_t>(uiSize);
        pString = static_cast<T*>(MemoryManager::Instance().Allocate(sMaxLen, 0, false));
    }
    sLen = static_cast<uint16_t>(uiLength);
    if (pString)
        memcpy(pString, apString ? apString : "", uiLength + 1);
    return pString != 0;
}

template <class T, int N, class Pol>
BSStringT<T, N, Pol>& BSStringT<T, N, Pol>::operator+=(const T* apString)
{
    uint64_t uiOld = QLength();
    uint64_t uiLength = uiOld + (apString ? strlen(apString) : 0);
    T* pnew = static_cast<T*>(MemoryManager::Instance().Allocate(uiLength + 1, 0, false));
    memcpy(pnew, pString ? pString : "", uiOld);
    memcpy(pnew + uiOld, apString ? apString : "", uiLength - uiOld + 1);
    if (pString)
        MemoryManager::Instance().Deallocate(pString, false);
    pString = pnew;
    sLen = static_cast<uint16_t>(uiLength);
    sMaxLen = static_cast<uint16_t>(uiLength + 1);
    return *this;
}

// Skips leading delimiters, then returns the text up to the next delimiter, refilling the buffer as needed.
template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    static __declspec(thread) uint32_t uiDelimiters[8];

    bool bfound = false;
    if (pCurrent) {
        for (const T* pc = apDelimiters; pc && *pc; ++pc)
            uiDelimiters[(*pc >> 5) & 7] |= 1 << (*pc & 31);

        while (*pCurrent || BufferStream()) {
            while (!bfound && *pCurrent && (uiDelimiters[(*pCurrent >> 5) & 7] & (1 << (*pCurrent & 31))))
                ++pCurrent;
            if (*pCurrent) {
                T* pstart = pCurrent;
                while (*pCurrent && !(uiDelimiters[(*pCurrent >> 5) & 7] & (1 << (*pCurrent & 31))))
                    ++pCurrent;
                if (*pCurrent) {
                    *pCurrent = 0;
                    ++pCurrent;
                    if (!bfound)
                        arToken.Set(pstart, 0);
                    else
                        arToken += pstart;
                    bfound = true;
                    break;
                }
                if (!bfound)
                    arToken.Set(pstart, 0);
                else
                    arToken += pstart;
                bfound = arToken.QLength() != 0;
            }
        }

        for (const T* pc = apDelimiters; pc && *pc; ++pc)
            uiDelimiters[(*pc >> 5) & 7] &= ~(1 << (*pc & 31));
    }
    return bfound;
}

extern const char* DAT_143866b80;

class BSScaleformManager
{
public:
    uint64_t unk00[2];
    Scaleform::GFx::Loader* pLoader;
    void* pRenderer;
    void* spTextManager;
    void* spImageLoader;
    BSString ValidNameChars;

protected:
    void SetupTextManager(Scaleform::GFx::MovieDef* apMovieDef);
    void ParseFontConfig();
};

void BSScaleformManager::ParseFontConfig()
{
    BSStreamParser<char> parser(new BSResourceStreamParser(DAT_143866b80));
    if (parser.BeginParse()) {
        BSString token;
        Scaleform::Ptr<Scaleform::GFx::FontLib> spfontLib = pLoader->GetFontLib();
        Scaleform::Ptr<Scaleform::GFx::FontMap> spfontMap = pLoader->GetFontMap();
        while (parser.GetToken(token, " \n\r")) {
            if (*(const char*)token == '[')
                break;
            if (!_stricmp("fontlib", token)) {
                parser.GetToken(token, "\"");
                const char* pname = token.pString ? token.pString : "";  // Q14: spelled out; the conversion operator drops the empty-string load
                if (pname && *pname) {
                    Scaleform::GFx::MovieDef* pmovieDef = pLoader->CreateMovie(pname, 0x82, 0);
                    if (pmovieDef) {
                        Scaleform::Ptr<Scaleform::GFx::MovieDef> spmovieDef = pmovieDef;
                        pmovieDef->Release();
                        spfontLib->AddFontsFrom(spmovieDef, true);
                        SetupTextManager(spmovieDef);
                    }
                }
            } else if (!_stricmp("map", token)) {
                BSString fontName;
                BSString fontSymbol;
                if (parser.GetToken(fontName, "\"") && parser.GetToken(token, "\"") && parser.GetToken(fontSymbol, "\"") && parser.GetToken(token, " \n\r")) {
                    // Q14: one MapFont call per style; a shared flags variable gives different code
                    if (!_stricmp("Normal", token))
                        spfontMap->MapFont(fontName, fontSymbol, Scaleform::GFx::FontMap::MFF_Normal);
                    else if (!_stricmp("Bold", token))
                        spfontMap->MapFont(fontName, fontSymbol, Scaleform::GFx::FontMap::MFF_Bold);
                    else if (!_stricmp("Italic", token))
                        spfontMap->MapFont(fontName, fontSymbol, Scaleform::GFx::FontMap::MFF_Italic);
                    else if (!_stricmp("BoldItalic", token))
                        spfontMap->MapFont(fontName, fontSymbol, Scaleform::GFx::FontMap::MFF_BoldItalic);
                    else
                        spfontMap->MapFont(fontName, fontSymbol, Scaleform::GFx::FontMap::MFF_Original);
                }
            } else if (!_stricmp("validNameChars", token)) {
                parser.GetToken(ValidNameChars, "\n\r");
            }
        }
    }
    parser.EndParse();
}
}   // namespace f4m_1421113e0

// @f4 0x142111950
// BSScaleformManager::SetupTextManager   bsscaleformmanager.cpp:568
namespace f4m_142111960 {
namespace Scaleform {
class MemoryHeap
{
    struct AllocInfo;
    struct VirtualMethods
    {
        void* precedingAlloc[10];
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
        void* precedingFree;
        void (*Free)(MemoryHeap*, void*);
    };

    const VirtualMethods* methods;

public:
    void* Alloc(size_t size) { return methods->Alloc(this, size, nullptr); }
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
    };
    uintptr_t HeapTypeBits;

public:
    void operator=(const char* text);
    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class T> class Ptr
{
public:
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

namespace GFx {
class MovieDef;

class DrawTextManager : public RefCountNTSImpl
{
public:
    enum Align { Align_Left };
    enum VAlign { VAlign_Top };
    enum FontStyleType { Normal };

    struct TextParams
    {
        TextParams();
        unsigned TextColor;
        Align HAlignment;
        VAlign VAlignment;
        FontStyleType FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    explicit DrawTextManager(MovieDef* movieDef);
    void SetDefaultTextParams(const TextParams& params);

private:
    unsigned char ManagerState[0x28];
};
}
}

extern "C" const float DAT_143866b98;
extern "C" const char* DAT_143866bb0;
enum MEM_CONTEXT { kScaleformTextContext = 0x42 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSScaleformManager
{
protected:
    void SetupTextManager(Scaleform::GFx::MovieDef* movieDef);

private:
    unsigned char ManagerState[0x20];
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> pTextManager;
};

// src: PC_PDB_2019 0x142111960
void BSScaleformManager::SetupTextManager(Scaleform::GFx::MovieDef* movieDef)
{
    using Scaleform::GFx::DrawTextManager;
    const AutoMemContext context(kScaleformTextContext);
    if (!pTextManager.GetPtr())
    {
        void* storage = Scaleform::Scaleform_Memory_pGlobalHeap->Alloc(sizeof(DrawTextManager));
        pTextManager.Pick(storage ? new (storage) DrawTextManager(movieDef) : nullptr);

        DrawTextManager::TextParams params;
        params.FontName = DAT_143866bb0;
        params.TextColor |= 0x00ffffff;
        params.FontSize = DAT_143866b98;
        params.FontStyle = DrawTextManager::Normal;
        params.HAlignment = DrawTextManager::Align_Left;
        params.Multiline = false;
        pTextManager->SetDefaultTextParams(params);
    }
}
}   // namespace f4m_142111960

// @f4 0x142111c30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_142111c40 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class BSFixedStringWCS {
public:
    // src: PC_PDB_2019 0x141b42c00
    ~BSFixedStringWCS();

    const char* data;
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x142111c40
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedStringWCS const&, BSFixedStringWCS const&), bool freeEntries);
}   // namespace f4m_142111c40

// @f4 0x142b15530
// `dynamic initializer for 'bFileUncacheOnMenuOpen''   bsscaleformmanager.cpp:51
namespace f4m_142b15540 {
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);
}   // namespace f4m_142b15540

// @f4 0x142b158a0
// `dynamic initializer for 'sDebugTextFont''   bsscaleformmanager.cpp:43
namespace f4m_142b158b0 {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace f4m_142b158b0

// @f4 0x142b15900
// `dynamic initializer for 'sFontConfigFile''   bsscaleformmanager.cpp:41
namespace f4m_142b15910 {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace f4m_142b15910

// @f4 0x142c01210
// `dynamic atexit destructor for 'bFileUncacheOnMenuOpen''
namespace f4m_142c01220 {
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);
}   // namespace f4m_142c01220

// @f4 0x142c01250
// `dynamic atexit destructor for 'fDebugFontSize''
namespace f4m_142c01260 {
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
}   // namespace f4m_142c01260

// @f4 0x142c01410
// `dynamic atexit destructor for 'sDebugTextFont''
namespace f4m_142c01420 {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace f4m_142c01420

// @f4 0x142c01450
// `dynamic atexit destructor for 'sFontConfigFile''
namespace f4m_142c01460 {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace f4m_142c01460
