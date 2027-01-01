#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x1401600e0
// TESModel::LoadModelChunk   tesmodel.cpp:376
namespace f4m_1401600f0 {
enum CHUNK_ID
{
    CHUNK_MODL = 0x4c444f4d,
    CHUNK_MODD = 0x44444f4d,
    CHUNK_MODS = 0x44534f4d,
    CHUNK_MODT = 0x54444f4d,
    CHUNK_PNAM = 0x4d414e50
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool GetChunkData(char* apBuffer);

    char pad000[0x2b8];
    unsigned int m_actualChunkSize;     // 0x2b8
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned long long size, unsigned long long alignment);
        ~AutoScrapBuffer();
        void* Get() const { return pBuffer; }
    private:
        void* pBuffer;
    };
};

class BaseFormComponent
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void SetModel(const char* apModel);
};

class TESModel : public BaseFormComponent
{
public:
    static void LoadModelChunk(TESModel* apModel, TESFile* apFile);
    static void LoadModelChildDataChunk(TESModel* apModel, TESFile* apFile);

    char pad08[0x2c - 8];
    unsigned char cFlags;               // 0x2c
};

// src: PC_PDB_2019 0x1401600f0
void TESModel::LoadModelChunk(TESModel* apModel, TESFile* apFile)
{
    if (!apFile)
        return;
    if (!apModel)
        return;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_MODD:
    case CHUNK_MODS:
    {
        unsigned char flags;
        apFile->GetChunkData(&flags, 1);
        apModel->cFlags = flags;
        break;
    }
    case CHUNK_MODL:
    case CHUNK_PNAM:
    {
        MemoryManager::AutoScrapBuffer buff(apFile->m_actualChunkSize, 8);
        char* data = (char*)buff.Get();
        apFile->GetChunkData(data);
        apModel->SetModel(data);
        break;
    }
    case CHUNK_MODT:
        LoadModelChildDataChunk(apModel, apFile);
        break;
    }
}
}   // namespace f4m_1401600f0

// @f4 0x140160a10
// TESModel::QueueChildData   tesmodel.cpp:1471
namespace f4m_140160a20 {
enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};
class QueuedChildren;
template<class T> class NiPointer { public: T* m_pObject; };

class IOTask
{
public:
    virtual ~IOTask();

    // Names inferred from scheduling and tree insertion.
    uint64_t scheduleKey;
    IOTask* left;
    IOTask* right;
    IOTask** parentLink;
    uint64_t treeColor;
    long refCount;
    unsigned int uiUnknown34; // meaning unknown
    bool uiUnknown38; // meaning unknown

    void Release(int auiFlags)
    {
        ((void (__fastcall *)(IOTask*, int))(*(void***)this)[0])(this, auiFlags);
    }

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release(1);
        return count;
    }
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource {
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
        unsigned int uiUnknown08; // meaning unknown
        PostFlushNotify* uiUnknown10; // meaning unknown
    };
};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    unsigned int uiUnknown78; // meaning unknown
    unsigned int uiUnknown7C; // meaning unknown
    bool uiUnknown80; // meaning unknown
};

namespace BSTextureDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }
namespace BSMaterialDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }

struct BSTSmartPointerGamebryoRefCount {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T>
class BSAutoQueuedResourceCollection
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> Pointer;
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent)
        : pParent(parent), ePriority(priority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles.pPtr)
            handles->QueueMe();
    }
    const Pointer& operator->();

private:
    Pointer handles;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESModel
{
public:
    void QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const;
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>&, unsigned int) const;
    void QueueMaterials(BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>&) const;
    void QueueAddons(QueuedFile*, unsigned int) const;
};

// src: PC_PDB_2019 0x140160a20
void TESModel::QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const
{
    if (!apParent)
        return;

    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedtex->uiUnknown80 = false;
    QueueTextures(queuedtex, auiLoadLevel);

    BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> queuedmat(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedmat->uiUnknown80 = false;
    QueueMaterials(queuedmat);
    QueueAddons(apParent, auiLoadLevel);
}
}   // namespace f4m_140160a20

// @f4 0x140160c30
// TESModel::QueueTextures   tesmodel.cpp:1503
namespace f4m_140160c40 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
};

// src: PC_PDB_2019 (class name)
class QueuedFile;

namespace BSResource {
    // src: PC_PDB_2019 (class name)
    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static void Release(T* object) { object->DecRefCount(); }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* oldObject = pObject;
        if (object != oldObject) {
            if (object) {
                RefManager::Acquire(object);
            }
            pObject = object;
            if (oldObject) {
                RefManager::Release(oldObject);
            }
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == 0; }

    T* pObject;
};

namespace BSTextureDB {
    // src: PC_PDB_2019 (class name)
    class QueuedHandles {
    public:
        void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

        // src: PC_PDB_2019 0x141c97a50
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

        virtual void DeleteThis(uint32_t flags);

        // src: PC_PDB_2019 0x141c97b30
        void AddRequest(const BSResource::ID& arID, bool abAllowSearch, bool abIsCubeMap, uint32_t auiLoadLevel,
                        bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);

        void IncRefCount() { _InterlockedIncrement(&refCount); }
        void DecRefCount()
        {
            uint32_t newRefCount = _InterlockedDecrement(&refCount);
            if (newRefCount == 0) {
                DeleteThis(1);
            }
        }

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        long refCount;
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
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection();

    // src: PC_PDB_2019 0x1400eb450
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->()
    {
        if (!spQueue) {
            spQueue = new T(ePriority, pParent);
        }
        return spQueue;
    }

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

// src: PC_PDB_2019 (class name)
class TESModel {
public:
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const;

    uint64_t unk00;
    uint64_t unk08;
    BSResource::ID* pTextures;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t ucNumTextures;
    uint8_t ucNumSRGBTextures;
};

// src: PC_PDB_2019 0x140160c40
void TESModel::QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const
{
    if (ucNumTextures) {
        uint32_t uiFirstSRGB = ucNumTextures - ucNumSRGBTextures;
        for (uint32_t i = 0; i < uiFirstSRGB; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, false, true);
        }
        for (uint32_t i = uiFirstSRGB; i < ucNumTextures; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, true, true);
        }
    }
}
}   // namespace f4m_140160c40

// @f4 0x140161200
// `anonymous namespace'::LoadModelChildDataChunkIntoArrays_Helper<BSScrapArrayAllocator>   tesmodel.cpp:417
namespace f4m_140161210 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown140161210Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown140161210FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown140161210FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown140161210Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

class ScrapHeap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140161210Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown140161210Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown140161210Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown140161210Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140161210Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161210 (LoadModelChildDataChunkIntoArrays_Helper<BSScrapArrayAllocator>, in an anonymous namespace)
void LoadModelChildDataChunkIntoArrays_Helper_f(Unknown140161210Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown140161210Array<uint32_t>& arAddOnsA, Unknown140161210Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace f4m_140161210

// @f4 0x140161510
// `anonymous namespace'::LoadModelChildDataChunkIntoArrays_Helper<BSTArrayHeapAllocator>   tesmodel.cpp:417
namespace f4m_140161520 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown140161520Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown140161520FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown140161520FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown140161520Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140161520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown140161520Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown140161520Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown140161520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140161520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161520 (LoadModelChildDataChunkIntoArrays_Helper<BSTArrayHeapAllocator>, in an anonymous namespace)
void LoadModelChildDataChunkIntoArrays_Helper_2(Unknown140161520Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown140161520Array<uint32_t>& arAddOnsA, Unknown140161520Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace f4m_140161520

// @f4 0x1429ac8a0
// `dynamic initializer for 'bUseOptimizedTextureLoading''   tesmodel.cpp:59
namespace f4m_1429ac8b0 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_1429ac8b0

// @f4 0x1429ac900
// `dynamic initializer for 'bWarnOnMissingFileEntry''   tesmodel.cpp:58
namespace f4m_1429ac910 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_1429ac910

// @f4 0x142b58160
// `dynamic atexit destructor for 'bUseOptimizedTextureLoading''
namespace f4m_142b58170 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_142b58170

// @f4 0x142b581a0
// `dynamic atexit destructor for 'bWarnOnMissingFileEntry''
namespace f4m_142b581b0 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_142b581b0
