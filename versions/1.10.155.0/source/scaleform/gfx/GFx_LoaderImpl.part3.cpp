#include "f4_common.h"
#include <intrin.h>

// @f4 0x14212ca20
// Scaleform::GFx::LoaderImpl::CreateMovie_LoadState   gfx_loaderimpl.cpp:994
namespace f4m_14212ca30 {
// src: PC_PDB_2019 0x14212ca30 (function name, parameter names pls, bytes, loadConstants, ploadStack and memoryArena, local names fileName, pbp, bh, fileDataKey and s)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free, AllocInHeap)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the new operators in the global heap and in a given heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem*& GetRawRef() { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator; its members are left out)
template <int StatTag>
class AllocatorBaseGH
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements; its members are left out)
template <class Elem>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy); Item is our own name for the element type
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    typedef Elem Item;
    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, GetSize, GetDataPtr)
template <class DataType>
class ArrayBase
{
public:
    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item* GetDataPtr() const { return Data.Data; }
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<Elem, AllocatorGH_POD<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor; the constructor starts at one and is force-inlined because the library marks it so)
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

// src: PDB 1.10.155 (class template, base, the constructor, the new and delete operators in the global heap)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    RefCountBaseStatImpl() {}
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release; the constructors are out of line)
class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    String(const char*);
    String(const char*, const char*, const char*);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
    const char* ToCStr() const { return GetData()->Data; }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

size_t SFsprintf(char*, size_t, const char*, ...);

// src: PDB 1.10.155 (class, the profile clock)
class Timer
{
public:
    static unsigned __int64 GetProfileTicks();
};

// src: PDB 1.10.155 (class template, the atomic value)
template <class Elem>
class AtomicValueBase
{
public:
    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

// src: PDB 1.10.155 (class, base, members FilePath, FileData, FileSize, FileIndex and Valid, the constructor from a name, its parameter names)
class MemoryFile : public File
{
public:
    MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        FileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }

private:
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

namespace GFx
{
class MovieDefImpl;
class MovieBindProcess;
class FileOpener;
class ImageCreator;
class ImagePackParamsBase;
class ImageResource;
class TempBindData;
class ResourceWeakLib;

// src: PDB 1.10.155 (class template, the virtual destructor and the error log)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants, the file formats)
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened = 0,
        File_Unknown = 1,
        File_SWF = 2,
        File_GFX = 3,
        File_JPEG = 10,
        File_PNG = 11,
        File_GIF = 12,
        File_TGA = 13,
        File_DDS = 14,
        File_HDR = 15,
        File_BMP = 0x10,
        File_DIB = 0x11,
        File_PFM = 0x12,
        File_TIFF = 0x13,
        File_WAVE = 0x14,
        File_PVR = 0x15,
        File_ETC = 0x16,
        File_SIF = 0x17,
        File_GXT = 0x18
    };
};

// src: PDB 1.10.155 (class, base, the first virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, the log member as one gap)
class LogState : public State, public LogBase<LogState>
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class, base, the members before the image packer as one gap, pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    unsigned char unknown010[0x38];
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the key of a resource, its key interface with the first three slots, members pKeyInterface and hKeyData, the destructor)
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };

    ResourceKey(const ResourceKey&);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }

protected:
    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, the virtual destructor, AddRef and Release)
class Resource : public NewOverrideBase<2>
{
public:
    virtual ~Resource();
    void AddRef();
    void Release();
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases)
class MovieDef : public Resource, public StateBag
{
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData, its load data, the constructor, Create, CreateMovieFileKey, GetFileURL)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, member FileURL with a gap, GetFileURL)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        const char* GetFileURL() const { return FileURL.ToCStr(); }
        unsigned char unknown038[0x10];
        String FileURL;
    };

    MovieDataDef(const ResourceKey&, MovieDataType, const char*, MemoryHeap*, bool, unsigned __int64);

    // a new data definition goes in the given heap, or in the global heap without one
    static MovieDataDef* Create(const ResourceKey& key, MovieDataType kind, const char* url, MemoryHeap* parentHeap = 0,
                                bool useDebugHeap = 0, size_t arena = 0)
    {
        MovieDataDef* created = new (parentHeap ? parentHeap : Memory::GetGlobalHeap())
            MovieDataDef(key, kind, url, parentHeap, useDebugHeap, arena);
        return created;
    }

    static ResourceKey CreateMovieFileKey(const char*, __int64, FileOpener*, ImageCreator*);
    const char* GetFileURL() const { return pData->GetFileURL(); }

    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

class LoaderImpl;
class StateBagImpl;

// src: PDB 1.10.155 (class, base, the constructor, CreateMovieKey; its members as one gap)
class MovieDefImpl : public MovieDef
{
public:
    MovieDefImpl(MovieDataDef*, MovieDefBindStates*, LoaderImpl*, unsigned int, StateBagImpl*, MemoryHeap*, bool, size_t);
    static ResourceKey CreateMovieKey(MovieDataDef*, MovieDefBindStates*);

    unsigned char unknown020[0x20];
};

// src: PDB 1.10.155 (class, base)
class ResourceLibBase : public RefCountBase<ResourceLibBase, 2>
{
};

// src: PDB 1.10.155 (class, base, the resolve states, the resource slot, the bind handle)
class ResourceLib : public RefCountBase<ResourceLib, 2>
{
public:
    enum ResolveState
    {
        RS_Unbound = 0,
        RS_Available = 1,
        RS_WaitingResolve = 2,
        RS_NeedsResolve = 3,
        RS_Error = 4
    };

    // src: PDB 1.10.155 (class, base, GetError, Resolve and CancelResolve)
    class ResourceSlot : public RefCountBase<ResourceSlot, 2>
    {
    public:
        const char* GetError() const;
        void Resolve(Resource*);
        void CancelResolve(const char*);
    };

    // src: PDB 1.10.155 (class, members State and pResource / pSlot, the constructor, the destructor, WaitForResolve, GetResolveError, ResolveResource, CancelResolve)
    class BindHandle
    {
    public:
        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };

        BindHandle()
        {
            State = RS_Unbound;
            pResource = 0;
        }

        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        Resource* WaitForResolve();

        // the slot's error, or an empty text while nothing waits
        const char* GetResolveError() const
        {
            return (State >= RS_WaitingResolve) ? pSlot->GetError() : "";
        }

        // the slot of a handle that needs resolving gets the resource
        void ResolveResource(Resource* found)
        {
            pSlot->Resolve(found);
        }

        // the slot of a handle that needs resolving gets the error
        void CancelResolve(const char* message)
        {
            pSlot->CancelResolve(message);
        }
    };

    ResourceWeakLib* pWeakLib;
};

// src: PDB 1.10.155 (class, base, BindResourceKey)
class ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceLib::ResolveState BindResourceKey(ResourceLib::BindHandle*, const ResourceKey&);
};

class LoaderTask;

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pWeakResourceLib and pLoaderImpl with gaps, GetLib, GetBindStates, SetRelativePathForDataDef, SubmitBackgroundTask)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }
    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    void SetRelativePathForDataDef(MovieDataDef*);
    bool SubmitBackgroundTask(LoaderTask*);

    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x38];
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
    unsigned char unknown068[0x28];
};

// src: PDB 1.10.155 (class, bases, the load stack item, the loading entry points, member pStateBag)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;

private:
    static MovieDefImpl* CreateMovieDefImpl(LoadStates*, MovieDataDef*, unsigned int, MovieBindProcess**, bool, LoadStackItem*, size_t);

public:
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>&, unsigned int,
                                               LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* BindMovieAndWait(MovieDefImpl*, MovieBindProcess*, LoadStates*, unsigned int, LoadStackItem*);
    static FileTypeConstants::FileFormatType DetectFileFormat(File*);

    Ptr<StateBagImpl> pStateBag;
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, bases, members pBindProcess and pTempBindData with gaps, the constructor, BeginSWFLoading, SetBindProcess, Execute, SetTempBindData)
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    LoadProcess(MovieDataDef*, LoadStates*, unsigned int);
    bool BeginSWFLoading(File*);
    void SetBindProcess(MovieBindProcess*);
    virtual void Execute();
    void SetTempBindData(TempBindData* data) { pTempBindData = data; }

private:
    unsigned char unknown028[0x8];
    Ptr<MovieBindProcess> pBindProcess;
    unsigned char unknown038[0x338];
    TempBindData* pTempBindData;
    unsigned char unknown378[0xa8];
};

// src: PDB 1.10.155 (class, base, member pTempBindData with a gap, the constructor, Execute, GetTempBindData)
class MovieBindProcess : public LoaderTask
{
public:
    MovieBindProcess(LoadStates*, MovieDefImpl*, LoaderImpl::LoadStackItem*);
    virtual void Execute();
    TempBindData* GetTempBindData() const { return pTempBindData; }

private:
    unsigned char unknown020[0x38];
    TempBindData* pTempBindData;
};


// src: PDB 1.10.155 (class, base, members pDef, pDefImpl, pImageFile, ImageFormat and pImageRes, the constructor, Execute, LoadingSucceeded)
class MovieImageLoadTask : public LoaderTask
{
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;

public:
    MovieImageLoadTask(MovieDataDef*, MovieDefImpl*, File*, FileTypeConstants::FileFormatType, LoadStates*);
    virtual void Execute();
    bool LoadingSucceeded() const { return pImageRes.GetPtr() != 0; }
};

MovieDefImpl* LoaderImpl::CreateMovie_LoadState(LoadStates* pls, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& bytes,
                                                unsigned int loadConstants, LoadStackItem* ploadStack, size_t memoryArena)
{
    // the data in memory gets a made-up name from the clock
    char fileName[128];
    unsigned __int64 stamp = Timer::GetProfileTicks();
    SFsprintf(fileName, sizeof(fileName), "*Bytes@%p*", static_cast<size_t>(stamp));

    // look the name up in the library and start the load

    ResourceLib::BindHandle bh;
    Ptr<MovieDataDef> dataDef;
    MovieDefImpl* defImpl = 0;
    LogState* logState = pls->pLog;
    MovieDataDef::MovieDataType dataType = MovieDataDef::MT_Empty;
    Ptr<MovieBindProcess> pbp;
    Ptr<LoadProcess> process;
    Ptr<File> input;
    FileTypeConstants::FileFormatType fileFormat = Loader::File_Unopened;

    ImagePackParamsBase* packParams = pls->GetBindStates()->pImagePackParams;
    if (packParams)
        loadConstants |= Loader::LoadOrdered | Loader::LoadWaitCompletion;

    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName, stamp, 0, 0);

    pls->GetLib()->BindResourceKey(&bh, fileDataKey);

    input = *new MemoryFile(fileName, bytes.GetDataPtr(), int(bytes.GetSize()));

    // the format decides whether the data may be loaded and how: images go into the movie data their own way
    fileFormat = DetectFileFormat(input);

    switch (fileFormat)
    {
    case Loader::File_SWF:
        if (loadConstants & Loader::LoadDisableSWF)
        {
            String s("Failed loading SWF file \"", fileName, "\" - GFX file format expected");
            if (logState)
                logState->LogError("%s", s.ToCStr());
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
        // an allowed SWF file is loaded as a Flash file
    case Loader::File_GFX:
        dataType = MovieDataDef::MT_Flash;
        break;

        // the image formats
    case Loader::File_JPEG:
    case Loader::File_PNG:
    case Loader::File_GIF:
    case Loader::File_TGA:
    case Loader::File_DDS:
    case Loader::File_HDR:
    case Loader::File_BMP:
    case Loader::File_DIB:
    case Loader::File_PFM:
    case Loader::File_TIFF:
    case Loader::File_PVR:
    case Loader::File_ETC:
    case Loader::File_SIF:
    case Loader::File_GXT:
        // only when image loading is switched on
        if (loadConstants & Loader::LoadImageFiles)
        {
            dataType = MovieDataDef::MT_Image;
            break;
        }

    case Loader::File_Unopened:
        // cannot happen: the file was opened above
    case Loader::File_Unknown:
    default:
        {
            String s("Unknown file format at URL \"", fileName, "\"");
            if (logState)
                logState->LogError("%s", s.ToCStr());
            bh.CancelResolve(s.ToCStr());
        }
        return 0;
    }

    // the movie data of the format's kind
    dataDef = *MovieDataDef::Create(fileDataKey, dataType, fileName, 0, (loadConstants & Loader::LoadDebugHeap) ? true : false,
                                    memoryArena);

    if (dataDef)
    {
        // the states keep the data's path
        pls->SetRelativePathForDataDef(dataDef);

        // a Flash file gets its load process and its header checked now; an image does that later
        if (dataType == MovieDataDef::MT_Flash)
        {
            process = *new LoadProcess(dataDef, pls, loadConstants);

            // reading the header also reads the export tags
            if (!process || !process->BeginSWFLoading(input))
            {
                // without the data the error below is reported
                process = 0;
                dataDef = 0;
            }
        }
    }

    if (dataDef)
    {
        // the bound movie is made before the resource is resolved, so no other thread starts binding first
        defImpl = CreateMovieDefImpl(pls, dataDef, loadConstants,
                                     (dataType == MovieDataDef::MT_Flash) ? &pbp.GetRawRef() : 0, true, ploadStack, memoryArena);

        bh.ResolveResource(dataDef.GetPtr());
    }
    else
    {
        String s("Failed to load SWF file \"", fileName, "\"\n");
        bh.CancelResolve(s.ToCStr());
        return 0;
    }

    if (!defImpl)
        return 0;

    // the loading itself
    if (dataType == MovieDataDef::MT_Flash)
    {
        // binding runs along with loading unless the load is ordered
        MovieBindProcess* bindForLoad = (loadConstants & Loader::LoadOrdered) ? 0 : pbp.GetPtr();
        if (bindForLoad)
            process->SetBindProcess(bindForLoad);

        // the bind process supplies the temporary data
        if (pbp)
            process->SetTempBindData(pbp->GetTempBindData());

        // a task manager takes the load; otherwise it runs here
        if (loadConstants & Loader::LoadWaitCompletion || !pls->SubmitBackgroundTask(process))
            process->Execute();

        if (bindForLoad)
        {
            // the load task did the binding
            pbp = 0;
        }

        process = 0;
        input = 0;
    }
    else
    {
        Ptr<MovieImageLoadTask> imageTask = *new MovieImageLoadTask(dataDef, defImpl, input, fileFormat, pls);

        if ((loadConstants & (Loader::LoadWaitCompletion | Loader::LoadOrdered)) || !pls->SubmitBackgroundTask(imageTask))
        {
            imageTask->Execute();

            if (!imageTask->LoadingSucceeded())
            {
                if (defImpl)
                    defImpl->Release();
                return 0;
            }
        }
    }

    // the bind task runs and is waited for as the flags say
    return BindMovieAndWait(defImpl, pbp, pls, loadConstants, ploadStack);
}
// @f4-second-body 0x14212c0f0
// written after the Scaleform GFx 4.3 source (the loader's source, after this function): the bound movie of a data
// definition, created and bound here when the library has none, else waited for
// src: PC_PDB_2019 0x14212c0f0 (function name, parameter names, local names movieImplKey, bh and s)
MovieDefImpl* LoaderImpl::CreateMovieDefImpl(LoadStates* pls, MovieDataDef* pmd, unsigned int loadConstants,
                                             MovieBindProcess** ppbindProcess, bool, LoadStackItem* ploadStack,
                                             size_t memoryArena)
{
    ResourceLib::BindHandle bh;
    MovieDefImpl* bound = 0;

    // the key of the bound movie, then the library's answer for it
    MovieDefBindStates* bindStates = pls->GetBindStates();
    ResourceKey movieImplKey = MovieDefImpl::CreateMovieKey(pmd, bindStates);
    ResourceLib::ResolveState answer;

    if ((answer = pls->GetLib()->BindResourceKey(&bh, movieImplKey)) == ResourceLib::RS_NeedsResolve)
    {
        // a new bound movie; the loader's state bag serves the states binding does not hold
        bound = new MovieDefImpl(pmd, bindStates, pls->pLoaderImpl, loadConstants, pls->pLoaderImpl->pStateBag,
                                 Scaleform_Memory_pGlobalHeap, 0, memoryArena);

        if (ppbindProcess)
        {
            // a bind process only for a Flash movie, not for an image
            *ppbindProcess = new MovieBindProcess(pls, bound, ploadStack);
            if (!*ppbindProcess && bound)
            {
                bound->Release();
                bound = 0;
            }
        }

        // the header is read first
        if (bound)
            bh.ResolveResource(bound);
        else
        {
            String s("Failed to bind SWF file \"", pmd->GetFileURL(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
    }
    else
    {
        // another thread binds it, or it is bound: wait; the result comes with a reference for us
        if ((bound = static_cast<MovieDefImpl*>(bh.WaitForResolve())) == 0)
        {
            // the load failed
            if (pls->pLog)
                pls->pLog->LogError("%s", bh.GetResolveError());
            return 0;
        }
    }

    return bound;
}
}
}
}   // namespace f4m_14212ca30

// @f4 0x14212d760
// Scaleform::GFx::LoaderImpl::GetMovieInfo   gfx_loaderimpl.cpp:371
namespace f4m_14212d770 {
// src: PC_PDB_2019 0x14212d770 (function name, parameter names pfilename, pinfo, getTagCount and loadConstants, local names fileName, loc, fileDataKey and pi)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;
class Log;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment from a reference, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data)
template <class DataType>
class ArrayBase
{
public:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class Policy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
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
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release; the constructors are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String();
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// src: PDB 1.10.155 (class template, the atomic value)
template <class Elem>
class AtomicValueBase
{
public:
    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, members x1, y1, x2 and y2)
template <class Coord>
class RectData
{
public:
    Coord x1;
    Coord y1;
    Coord x2;
    Coord y2;
};

// src: PDB 1.10.155 (class, the float data, its first member aligned to 16 bytes)
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1;
    float x2;
    float y2;
};

// src: PDB 1.10.155 (class template, base)
template <class Coord>
class Rect : public RectData<Coord>
{
};
}

namespace GFx
{
class ImageCreator;
class ParseControl;
class ZlibSupportBase;

// src: PDB 1.10.155 (class template, the virtual destructor)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration, the first tag)
enum TagType
{
    Tag_End = 0
};

// src: PDB 1.10.155 (class, the empty base of the file type constants, the first file format)
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened = 0
    };
};

// src: PDB 1.10.155 (class, base, the first virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, the log member as one gap)
class LogState : public State, public LogBase<LogState>
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class, base, OpenFile and GetFileModifyTime, its first virtual slots after the destructor)
class FileOpenerBase : public State
{
public:
    virtual File* OpenFile(const char*, int, int) = 0;
    virtual __int64 GetFileModifyTime(const char*) = 0;
};

// src: PDB 1.10.155 (class, base)
class FileOpener : public FileOpenerBase
{
};

// src: PDB 1.10.155 (class, base, member pFileOpener)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
};

// src: PDB 1.10.155 (class, base, the loader's first constant)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file, IsProtocol)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1,
        File_ImageImport = 2,
        File_LoadMovie = 3,
        File_LoadVars = 4,
        File_LoadXML = 5,
        File_LoadCSS = 6,
        File_Sound = 7
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };

    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (struct, the movie's header facts, Clear)
struct MovieInfo
{
    unsigned int Version;
    unsigned int Flags;
    int Width;
    int Height;
    float FPS;
    unsigned int FrameCount;
    unsigned int TagCount;
    unsigned short ExporterVersion;
    unsigned long ExporterFlags;

    void Clear()
    {
        Version = 0;
        Flags = 0;
        Width = Height = 0;
        FrameCount = TagCount = 0;
        FPS = 0.0f;
        ExporterVersion = 0;
        ExporterFlags = 0;
    }
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the key of a resource, its key interface with the first three slots, members pKeyInterface and hKeyData, the destructor)
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };

    ResourceKey(const ResourceKey&);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }

protected:
    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, base, members RefCount and pLib, the virtual destructor, AddRef and Release)
class Resource : public NewOverrideBase<2>
{
public:
    virtual ~Resource();
    void AddRef();
    void Release();
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, the exporter's facts)
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    unsigned short Version;
    unsigned int ExportFlags;
};

// src: PDB 1.10.155 (class, members SI, Prefix, SWFName and CodeOffsets, the constructors and the assignment)
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;

public:
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;

    ExporterInfoImpl();
    ExporterInfoImpl(const ExporterInfoImpl&);
    const ExporterInfoImpl& operator=(const ExporterInfoImpl&);
};

// src: PDB 1.10.155 (struct, the header of a movie file, the constructor)
struct MovieHeaderData
{
    unsigned long FileLength;
    int Version;
    Render::Rect<float> FrameRect;
    float FPS;
    unsigned int FrameCount;
    unsigned int SWFFlags;
    ExporterInfoImpl mExporterInfo;

    MovieHeaderData();
    // MovieHeaderData::GetMovieInfo (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind
    // name, not the function's own.
    void GFx_MovieHeaderData_GetMovieInfo(MovieInfo*) const;
};

// src: PDB 1.10.155 (class, bases, member pData, its load data with the header and the tag count, GetMovieInfo, GetTagCount, CreateMovieFileKey)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members Header and TagCount with gaps, its friend MovieDataDef)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;

        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned char unknown0d0[0x20];
        unsigned int TagCount;
    };

    unsigned int GetTagCount() const { return pData->TagCount; }
    void GetMovieInfo(MovieInfo* info) const { pData->Header.GFx_MovieHeaderData_GetMovieInfo(info); }
    static ResourceKey CreateMovieFileKey(const char*, __int64, FileOpener*, ImageCreator*);

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base)
class ResourceLibBase : public RefCountBase<ResourceLibBase, 2>
{
};

// src: PDB 1.10.155 (class, base, GetResource)
class ResourceWeakLib : public ResourceLibBase
{
public:
    Resource* GetResource(const ResourceKey&);
};

class LoaderImpl;

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pParseControl, pZlibSupport, pWeakResourceLib and pLoaderImpl with gaps, the constructor, the destructor, GetLib, GetLogState, GetZlibSupport, GetFileOpener, GetLoadTimeImageCreator, OpenFile, BuildURL)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    unsigned char unknown028[0x18];
    Ptr<ZlibSupportBase> pZlibSupport;
    unsigned char unknown048[0x10];
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
    unsigned char unknown068[0x28];

    ~LoadStates();
    LoadStates(LoaderImpl*, StateBag* = 0, MovieDefBindStates* = 0);

    ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    ZlibSupportBase* GetZlibSupport() const { return pZlibSupport; }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    ImageCreator* GetLoadTimeImageCreator(unsigned int) const;
    File* OpenFile(const char*, unsigned int = Loader::LoadAll);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
};

// src: PDB 1.10.155 (class, base, members Pos, DataSize and FilePos with gaps, the constructor, the destructor, Tell, OpenTag, CloseTag)
class Stream : public LogBase<Stream>
{
public:
    Stream(File*, MemoryHeap*, Log*, ParseControl*);
    ~Stream();

    __forceinline int Tell();
    TagType OpenTag();
    void CloseTag();

private:
    unsigned char unknown008[0x44];
    unsigned int Pos;
    unsigned int DataSize;
    unsigned int FilePos;
    unsigned char unknown058[0x218];
};

// the stream's position in the file
int Stream::Tell()
{
    return FilePos - DataSize + Pos;
}

// src: PDB 1.10.155 (struct, members Stream, FileStartPos, FileEndPos, NextActionBlock, Header and FileAttributes, the constructor, Initialize)
struct SWFProcessInfo
{
    GFx::Stream Stream;
    unsigned long FileStartPos;
    unsigned long FileEndPos;
    unsigned long NextActionBlock;
    MovieHeaderData Header;
    unsigned short FileAttributes;

    SWFProcessInfo(MemoryHeap* heap) : Stream(0, heap, 0, 0), FileAttributes(0) {}

    bool Initialize(File*, LogState*, ZlibSupportBase*, ParseControl*, bool = 0);
};

// src: PDB 1.10.155 (class, bases, GetMovieInfo)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    bool GetMovieInfo(const char*, MovieInfo*, bool, unsigned int);
};

bool LoaderImpl::GetMovieInfo(const char* pfilename, MovieInfo* pinfo, bool getTagCount, unsigned int loadConstants)
{
    if (!pinfo)
        return false;
    pinfo->Clear();

    // the loading states, taken from this loader
    Ptr<LoadStates> states = *new LoadStates(this);

    if (!states->GetLib())
        return false;

    // the full address of the file
    URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename);
    String fileName;
    states->BuildURL(&fileName, loc);

    // the movie data the library already holds for this file, if any
    Ptr<Resource> found;

    {
        // the file's key: its address, its modify time, the opener and the image creator
        ImageCreator* keyCreator = states->GetLoadTimeImageCreator(loadConstants);
        FileOpener* opener = states->GetFileOpener();
        __int64 fileTime = opener ? opener->GetFileModifyTime(fileName.ToCStr()) : 0;

        ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), fileTime, opener, keyCreator);
        found = *states->GetLib()->GetResource(fileDataKey);
    }

    if (found)
    {
        // the facts come from the loaded movie data
        MovieDataDef* dataDef = (MovieDataDef*)found.GetPtr();
        dataDef->GetMovieInfo(pinfo);

        if (getTagCount)
            pinfo->TagCount = dataDef->GetTagCount();
    }
    else
    {
        Ptr<File> file;
        if (URLBuilder::IsProtocol(fileName))
        {
            // a protocol address is not read in this build
        }
        else
        {
            file = *states->OpenFile(fileName.ToCStr());
        }

        if (!file)
            return false;

        // the file's header, read into a process info of its own
        SWFProcessInfo pi(Memory::GetGlobalHeap());
        if (!pi.Initialize(file, states->GetLogState(), states->GetZlibSupport(), states->pParseControl))
            return false;

        pi.Header.GFx_MovieHeaderData_GetMovieInfo(pinfo);

        if (getTagCount)
        {
            // every tag up to the end of the file is counted
            while ((unsigned int)pi.Stream.Tell() < pi.FileEndPos)
            {
                pi.Stream.OpenTag();
                pi.Stream.CloseTag();
                pinfo->TagCount++;
            }
        }
    }

    return true;
}
}
}
}   // namespace f4m_14212d770

// @f4 0x14212dc90
// Scaleform::GFx::SWFProcessInfo::Initialize   gfx_loaderimpl.cpp:137
namespace f4m_14212dca0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, SWFProcessInfo::Initialize
// src: PC_PDB_2019 0x14212dca0
// Note: Stream::ReadU16 uses __forceinline, which is what the library's SF_INLINE on it (GFx_Stream.h:93) expands to on MSVC (Kernel/SF_Types.h:388).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
    inline C* operator -> () const { return pObject; }
    inline operator C* () const { return pObject; }
};

class File : public RefCountVImpl
{
public:
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual int  Tell() = 0;
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual int  Read(UByte* pbufer, int numBytes) = 0;

    UInt32  PRead32()           { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    inline UInt32  ReadUInt32()                { return (UInt32)PRead32();  }
};

class Log;

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) : Id(other.Id) { }
    operator int () const { return Id; }
};

enum { Log_Parse = 0x5000 };

namespace Render {
template<class T>
class Rect
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};
}
typedef Render::Rect<float> RectF;

Log* Scaleform_Log_GetGlobalLog();   // Log::GetGlobalLog

namespace GFx {

class State : public RefCountVImpl
{
public:
    int SType;
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase() {}
    void LogError(const char* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState>
{
public:
    Ptr<Log> pLog;

    void    LogMessageByType(LogMessageId messageType, const char* pfmt, ...);
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog(); }
};

class ZlibSupportBase : public State
{
public:
    virtual File*   CreateZlibFile(File* in) = 0;
};

class ParseControl : public State
{
public:
    enum { VerboseParse = 0x01 };
    unsigned ParseFlags;
    bool    IsVerboseParse() const { return (ParseFlags & VerboseParse) != 0; }
};

enum TagType
{
    Tag_FileAttributes = 69,
    Tag_ExporterInfo = 1000,
    Tag_GFX_TagTableBegin = 1000
};

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

class Stream
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    char     pad2[4];
    UByte*   pBuffer;
    char     pad3[0x270 - 0x68];

    void Initialize(File* pinput, Log* plog, ParseControl* pparseControl);
    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
public:
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    __forceinline UInt16 ReadU16();
    inline int Tell();
    void SetPosition(int pos);
    TagType OpenTag();
    TagType OpenTag(TagInfo* ptagInfo);
    void CloseTag();
    void ReadRect(RectF* pr);
};

UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}

int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}

class ExporterInfoImpl
{
public:
    void ReadExporterInfoTag(Stream* pin, TagType tagType);
    void*  SI[5];          // ExporterInfo
    void*  Prefix;         // String
    void*  SWFName;        // String
    void*  CodeOffsets[3]; // Array<UInt32>
};

class MovieInfo
{
public:
    enum { SWF_Compressed = 0x0001, SWF_Stripped = 0x0010 };
};

struct MovieHeaderData
{
    UInt32              FileLength;
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};

struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    UInt32           FileEndPos;
    UInt32           NextActionBlock;
    MovieHeaderData  Header;
    UInt16           FileAttributes;

    bool    Initialize(File *pfile, LogState *plog, ZlibSupportBase* zlib,
                       ParseControl* pparseControl, bool parseMsg = 0);
};

bool    SWFProcessInfo::Initialize(File *pin, LogState *plog, ZlibSupportBase* zlib,
                                   ParseControl* pparseControl, bool parseMsg)
{
    UInt32  header;
    bool    compressed;

    FileStartPos        = pin->Tell();
    header              = pin->ReadUInt32();
    Header.FileLength   = pin->ReadUInt32();
    FileEndPos          = FileStartPos + Header.FileLength;
    NextActionBlock     = 0;
    Header.Version      = (header >> 24) & 255;
    Header.SWFFlags     = 0;
    compressed          = (header & 255) == 'C';
    FileAttributes      = 0;

    // Verify header
    if ( ((header & 0x0FFFFFF) != 0x00535746) && // FWS
        ((header & 0x0FFFFFF) != 0x00535743) && // CWS
        ((header & 0x0FFFFFF) != 0x00584647) && // GFX
        ((header & 0x0FFFFFF) != 0x00584643) )  // CFX
    {
        if (plog)
            plog->LogError("Loader read failed - file does not start with a SWF header");
        return 0;
    }
    if (((header >> 16) & 0xFF) == 'X')
        Header.SWFFlags |= MovieInfo::SWF_Stripped;
    if (compressed)
        Header.SWFFlags |= MovieInfo::SWF_Compressed;

    if (!plog || !pparseControl || !pparseControl->IsVerboseParse())
        parseMsg = false;

    if (parseMsg)
        plog->LogMessageByType(Log_Parse,
        "SWF File version = %d, File length = %d\n",
        Header.Version, Header.FileLength);

    // AddRef to file
    Ptr<File> pfileIn = pin;
    if (compressed)
    {
        if (!zlib)
        {
            if (plog)
                plog->LogError("Loader - unable to read compressed SWF data; GFxZlibState is not set.");
            return 0;
        }
        if (parseMsg)
            plog->LogMessageByType(Log_Parse, "SWF file is compressed.\n");

        pfileIn = *zlib->CreateZlibFile(pfileIn);

        FileEndPos = Header.FileLength - 8;
    }

    Stream.Initialize(pfileIn, plog->GetLog(), pparseControl);

    Stream.ReadRect(& Header.FrameRect);
    Header.FPS         = Stream.ReadU16() / 256.0f;
    Header.FrameCount  = Stream.ReadU16();

    if (Header.SWFFlags & MovieInfo::SWF_Stripped) // GFX file case
    {
        if ((UInt32) Stream.Tell() < FileEndPos)
        {
            if (Stream.OpenTag() == Tag_ExporterInfo)
            {
                Header.mExporterInfo.ReadExporterInfoTag(&Stream, Tag_ExporterInfo);
            }
            else
            {
                if (plog)
                    plog->LogError(
                    "Loader read failed - no mExporterInfo tag in GFX file header");
                return 0;
            }
            Stream.CloseTag();
        }

        if (Header.Version >= 9 && (UInt32) Stream.Tell() < FileEndPos)
        {
            int off = Stream.Tell();
            TagInfo tagInfo;
            while (Stream.OpenTag(&tagInfo) >= Tag_GFX_TagTableBegin)
            {
                Stream.CloseTag();
            }
            if (tagInfo.TagType == Tag_FileAttributes)
            {
                FileAttributes = Stream.ReadU16();
            }
            Stream.CloseTag();
            Stream.SetPosition(off);
        }
    }
    else // SWF file case
    {
        if (Header.Version >= 9 && (UInt32) Stream.Tell() < FileEndPos)
        {
            TagInfo tagInfo;
            if (Stream.OpenTag(&tagInfo) == Tag_FileAttributes)
            {
                FileAttributes = Stream.ReadU16();
            }
            Stream.CloseTag();
            Stream.SetPosition(tagInfo.TagOffset);
        }
    }
    return 1;
}

}} // Scaleform::GFx
}   // namespace f4m_14212dca0
