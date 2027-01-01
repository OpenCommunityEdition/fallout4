#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14018f8d0
// BGSQueuedGrassModelHandles::AddRequest   bgsgrassmanager.cpp:126
namespace f4m_14018f8e0 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();

    const char* pData;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()      { Policy::ReleaseReader(pObject); }
    T& operator*() const    { return *pObject; }

    T* pObject;
};

namespace BSModelDB
{
    enum ENUM_LOD_MULT
    {
        LOD_MULT_FULL
    };

    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0,
        ERROR_NOT_FOUND = 1,
        ERROR_INVALID = 2,
        ERROR_MEMORY = 3,
        ERROR_IO = 4,
        ERROR_BAD_SIZE = 5,
        ERROR_BUSY = 6
    };

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID(const char* apName);
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir)
            : FileID(auiFile, auiExt), uiDir(auiDir) { }

        unsigned int uiDir;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiLength,
        const char* apName, const char* apPrefix);

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            REQUEST_NONE = 0,
            REQUEST_QUEUE = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& areAction,
            unsigned int auiFlags) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);

        struct Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            unsigned long long unk00;
        };
    };

    template <class DataT, class ArgsT>
    class Entry : public EntryBase
    {
    public:
        Entry<DataT, ArgsT>* pNext;
        DataT Data;
        unsigned int UserFlags;
    };

    template <class EntryT>
    struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS>
    struct EntryBucketQueue
    {
        void Push(EntryT* apEntry)
        {
            unsigned int index = uiStep + (BUCKETS / 2U);
            index += (BUCKETS / 2U - 1U);
            index &= (BUCKETS - 1U);
            Buckets[index].Push(apEntry);
        }

        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;
        unsigned long long unkTail[15];
    };

    struct DAP
    {
        unsigned long long unk00;
    };

    template <class DataT, class ArgsT, class PolicyT, unsigned int BUCKETS>
    struct EntryCacheTraits
    {
        unsigned long long unk00;
    };

    template <class CacheTraits>
    class REntryCache
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        EntryType* AcquireIfExist(ID const& arID);
        template <class FunctorT>
        EntryType* Acquire(ID const& arID, FunctorT const& arFunctor);

        unsigned int Ctrl;
        EntryType** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned int unk24;
        unsigned long long unk28[11];
    };

    template <class EntryT, class DB>
    class RHandleType;

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry,
            unsigned int auiFlags,
            BSModelDB::DBTraits::ArgsType const& arArgs);

        unsigned long long unkTraits[14];
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> > ECache;
        unsigned long long unkStreamer[69792];
        EntryBucketQueue<EntryType, 512> ReleaseQueue;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        unsigned long long unkIEntryDB[32];
        EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > Base;
    };

    namespace SDirectory2
    {
        class Cursor;

        class HandlePolicy
        {
        public:
            static void ReleaseReader(Cursor* apCursor);
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, ID const& arID);
    }
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;
extern unsigned int DAT_1458d4728;
extern void (*DAT_1436d8c38)();

namespace BSResource
{
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType(EntryT* apEntry) : pEntry(apEntry) { }
        RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) { arOther.pEntry = 0; }
        ~RHandleType()
        {
            if (pEntry != 0)
            {
                EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->Base.ReleaseQueue.Push(pEntry);
                }
            }
        }

        EntryT* pEntry;
    };
}

class QueuedFile
{
};

class BSQueuedResourceCollectionBase : public QueuedFile
{
};

template <class T, class Alloc>
class BSTArray
{
public:
    unsigned int Add(T&& arElem);
    unsigned int uiFlags;
    unsigned int pad04;
    T* pData;
    unsigned int pad10[10];
};

template <unsigned int BYTES>
class BSTSmallArrayHeapAllocator
{
};

template <class DB, unsigned int SLOTS>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef BSResource::Entry<NiPointer<NiNode>,
        typename BSResource::EntryDBTraits<BSModelDB::DBTraits, DB>::CArgs> EntryType;

    struct HandleEntry
    {
        HandleEntry(BSResource::RHandleType<EntryType, DB>&& arHandle, BSFixedString&& arName)
            : Handle(static_cast<BSResource::RHandleType<EntryType, DB>&&>(arHandle))
            , Name(static_cast<BSFixedString&&>(arName))
            , iNext(-1)
        {}

        BSResource::RHandleType<EntryType, DB> Handle;
        BSFixedString Name;
        int iNext;
    };

    void Add(BSResource::RHandleType<EntryType, DB>&& arHandle, bool abBusy,
        BSFixedString&& arName);

    uint8_t unk00[0x78];
    unsigned int uiBusyCount;
    uint8_t unk7c[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<0x30> > Entries;
    int iFirstBusy;
};

class TESModel
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual const char* GetModel();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class TESBoundObject
{
public:
    virtual void Unk000();

    unsigned long long unk008[12];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    unsigned long long unk070[4];
    unsigned long long Data[4];
};

namespace TESModelDB
{
    void QueueTextureSet(TESModel* apModel, QueuedFile* apQueuedFile,
        unsigned int auiLoadLevel);
}

class lambda_94f3b8e40301ab4a3ff1ae6b97e1f822
{
public:
    lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : pReader(&arReader) { }

    BSTSmartPointer<BSResource::SDirectory2::Cursor,
        BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

namespace
{
    struct NameContext
    {
        NameContext(const char* apName)
        {
            pFullName = BSResource::PrepareName(cName,
                static_cast<unsigned int>(sizeof(cName)), apName, "meshes\\");
        }

        char cName[260];
        const char* pFullName;
    };
}

class BGSQueuedGrassModelHandles :
    public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
{
public:
    void AddRequest(TESGrass* apGrass, BSModelDB::DBTraits::ArgsType const& arArgs);
};


// @f4-second-body 0x1401961c0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::Add(
    BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&& arHandle,
    bool abBusy,
    BSFixedString&& arName)
{
    if (arHandle.pEntry != 0)
    {
        HandleEntry entry(static_cast<BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&&>(arHandle),
            static_cast<BSFixedString&&>(arName));
        unsigned int uiIdx = Entries.Add(static_cast<HandleEntry&&>(entry));
        if (abBusy)
        {
            ++uiBusyCount;
            HandleEntry* pData = (Entries.uiFlags & 0x80000000) ? reinterpret_cast<HandleEntry*>(&Entries.pData) : Entries.pData;
            pData[uiIdx].iNext = iFirstBusy;
            iFirstBusy = static_cast<int>(uiIdx);
        }
    }
}

// src: PC_PDB_2019 0x14018f8e0
void BGSQueuedGrassModelHandles::AddRequest(TESGrass* apGrass,
    BSModelDB::DBTraits::ArgsType const& arArgs)
{
    typedef BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<BSModelDB::DBTraits,
            BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType,
        BSResource::EntryDB<BSModelDB::DBTraits> > HandleType;

    TESModelDB::QueueTextureSet(apGrass, this, arArgs.uiLoadLevel);

    NameContext ctx(apGrass->GetModel());
    BSResource::ID grassID(ctx.pFullName);
    BSResource::ID cellGrassID(grassID.uiFile, grassID.uiExt, DAT_1458d4728);

    BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
    EntryType* pEntry = pDB->Base.ECache.AcquireIfExist(cellGrassID);
    if (pEntry == 0)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy> reader =
            BSResource::SDirectory2::GetReader();
        if (BSResource::SDirectory2::Exists(*reader, cellGrassID))
        {
            pEntry = pDB->Base.ECache.Acquire(cellGrassID,
                lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(reader));
        }
    }

    if (pEntry != 0)
    {
        BSResource::EntryDBBaseUtil::RequestAction action =
            BSResource::EntryDBBaseUtil::REQUEST_NONE;
        BSResource::ErrorCode eError = pDB->Base.RequestEntryAction(pEntry, action, 1);
        HandleType handle(pEntry);
        if (action == BSResource::EntryDBBaseUtil::REQUEST_QUEUE)
        {
            eError = pDB->Base.QueueToStreamer(0, pEntry, 1, arArgs);
        }

        if (eError == BSResource::ERROR_BUSY)
        {
            (*DAT_1436d8c38)();
        }

        switch (eError)
        {
        case BSResource::ERROR_NONE:
        case BSResource::ERROR_BUSY:
            Add(static_cast<HandleType&&>(handle), eError == BSResource::ERROR_BUSY,
                BSFixedString());
            break;

        default:
            break;
        }
    }
}
}   // namespace f4m_14018f8e0

// @f4 0x14018fae0
// BGSGrassManager::BGSGrassManager   bgsgrassmanager.cpp:147
namespace f4m_14018faf0 {
enum MEM_CONTEXT { MC_LOD_LAND = 0x20 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) { Enter(memContext, overridable, apFile, aiLine); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int) { iOldMemContext = (MEM_CONTEXT)etMemContextS; etMemContextS = (uint32_t)memContext; }
    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }
    ~AutoMemContext() { Leave(); }
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x14018faf0


inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

class GrassType;
extern char DAT_1436d8ca4[];          // the scatter table's end-of-chain sentinel
class BSInstanceTriShape;

// Gamebryo scene graph node; only the members this constructor uses.  src: PC_PDB_2019 (NiNode::NiNode bound)
class NiNode : public NiRefObject
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 16, true); }
    NiNode(unsigned int uiChildCount);
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    // slot 65 (+0x208)  src: PC_PDB_2019 (NiNode::SetAt slot; parameter type as written here is unproven)
    virtual void SetAt(unsigned int uiIndex, NiNode* pChild);

    char cUnknown10[0xBC - 0x10]; // not modelled
    float fUnknownBC;
    char cUnknownC0[0x108 - 0xC0]; // not modelled
    uint64_t uiUnknown108;
    char cUnknown110[0x140 - 0x110]; // not modelled
};

// Gamebryo intrusive smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource {
    struct FileID {
        FileID(const char* pPath);
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        ID(const char* pPath);
        unsigned uiDir;
    };
    namespace SDirectory2 {
        void ReplicateDirTo(const ID& kSource, const ID& kDest, bool bRecurse, unsigned int uiExt);
    }
}

class BSGrassShaderProperty
{
public:
    static void SetFadeParameters(float fNearStart, float fNearEnd, float fFarStart, float fFarEnd);
};

// Grass type map: a scatter table of 64-bit keys.  src: PC_PDB_2019 layout (size 48, members at their offsets)
struct GrassTypeMapEntry
{
    uint64_t uiKey;
    GrassType* pValue;
    GrassTypeMapEntry* pNext;
};

class GrassTypeMapTable
{
public:
    char cUnknown00[0x0C]; // not modelled
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    GrassTypeMapEntry* pTerminator;
    void* pUnknown20;
    GrassTypeMapEntry* pTable;
};

extern unsigned char DAT_1436d8af0;   // bDrawShaderGrass
extern const float DAT_142c4b1a0;     // 0.5f
extern const float DAT_142c49180;     // 2.0f
extern float DAT_1436d8b08;           // fGrassStartFadeDistance
extern float DAT_1436d8b68;           // fGrassMinStartFadeDistance
extern int DAT_1436d8be0;             // iGrassCellRadius (ini)
extern int BGSGrassManager_iGrassCellRadius;             // iGrassCellRadius
extern int DAT_1436e9720;             // iGrassEvalSize
extern NiNode* BSShaderManager_St;         // shadow scene node
extern float DAT_1436d8b50;           // fGrassFadeRange
extern unsigned int DAT_1436d9b50;    // uGridsToLoad
extern int DAT_1436d8b98;             // iMinGrassSize
extern unsigned char DAT_1436d8c10;   // bAllowCreateGrass
extern unsigned int DAT_1436d8ad0;    // NUM_FLOATS_PER_INSTANCE
extern bool DAT_1436d8bf8;            // bGenerateGrassDataFiles
extern BSResource::ID CellGrassDir_f;  // CellGrassDir

class BGSGrassManager;
extern BGSGrassManager* DAT_1458d0a98; // the singleton instance

class BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
class BSTSingletonSDMBase
{
};

// Registers the one instance of T.  src: PC_PDB_2019 (BGSGrassManager's base class)
template <class T, class Op>
class BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
public:
    BSTSingletonSDM() { DAT_1458d0a98 = static_cast<T*>(this); }
};

struct AttachQueueData
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSGrassManager();

    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock;
    BSNonReentrantSpinLock AttachQueueLock;
    AttachQueueData AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
    int iGrassEvalRadius;
    int iGrassEvalSquared;
    unsigned int uiEvalChunkRadius;
    unsigned short* pInstanceData;
    bool bEnabled;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& kAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* pArray);              // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 0x14018faf0
BGSGrassManager::BGSGrassManager()
{
    unsigned int uiCapacity = 1;
    for (unsigned int i = 31; uiCapacity < 64 && i--;)
        uiCapacity *= 2;
    GrassTypeMap.uiSize = uiCapacity;
    GrassTypeMap.uiFree = uiCapacity;
    GrassTypeMap.pTerminator = reinterpret_cast<GrassTypeMapEntry*>(DAT_1436d8ca4);
    GrassTypeMap.uiLastFree = uiCapacity;
    GrassTypeMapEntry* pEntry = static_cast<GrassTypeMapEntry*>(MemoryManager::Instance().Allocate(uiCapacity * sizeof(GrassTypeMapEntry), 0, false));
    GrassTypeMap.pTable = pEntry;
    if (pEntry) {
        for (unsigned int i = GrassTypeMap.uiSize; i != 0; --i, ++pEntry)
            pEntry->pNext = 0;
    }
    GrassTypeMapLock.uiLock = 0;
    AttachQueueLock.uiLock = 0;
    AttachQueueData* pQueue = &AttachQueue; // Q14: the attach queue, kept for the bytes (the PDB lists no such local); 853 B with it, 853 B without but the two queue base address computations differ
    BSTArrayHeapAllocator_ctor(pQueue->Allocator);
    BSTArrayBase_ctor(&pQueue->Base);
    pQueue->Base.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pQueue->Allocator), 64, sizeof(NiPointer<BSInstanceTriShape>));
    spGrassNode.m_pObject = 0;

    AutoMemContext memContext(MC_LOD_LAND, true, "", 0);
    bEnabled = DAT_1436d8af0 && DAT_1436d8b68 >= DAT_142c4b1a0 + DAT_1436d8b08;
    BGSGrassManager_iGrassCellRadius = DAT_1436d8be0;

    spGrassNode = new NiNode(64);
    NiNode* pGrassNode = spGrassNode;
    pGrassNode->uiUnknown108 |= 0x800;
    pGrassNode->fUnknownBC = 1.0f;
    BSShaderManager_St->SetAt(6, spGrassNode);

    iGrassEvalRadius = DAT_1436e9720;
    int iEvalSize = DAT_1436e9720;  // Q14: the eval size, kept for the bytes (the PDB lists no such local); 853 B with it, 857 B without
    iGrassEvalSquared = iEvalSize * iEvalSize;
    uiEvalChunkRadius = iEvalSize * 128;

    fGrassRadius = DAT_1436d8b50 + DAT_1436d8b68;
    if (fGrassRadius > static_cast<float>(DAT_1436d9b50 << 12))
        fGrassRadius = static_cast<float>(DAT_1436d9b50 << 12);
    float fFarStart = DAT_1436d8b68;
    if (fFarStart > fGrassRadius)
        fFarStart = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, fFarStart, fGrassRadius);

    unsigned int uiGrassPerSide = static_cast<unsigned int>(static_cast<float>(uiEvalChunkRadius) * DAT_142c49180 / static_cast<float>(DAT_1436d8b98));
    if (DAT_1436d8c10)
        pInstanceData = new unsigned short[DAT_1436d8ad0 * uiGrassPerSide * uiGrassPerSide];
    else
        pInstanceData = 0;

    bSavingData = DAT_1436d8bf8;
    BSResource::ID kGrassDir("meshes\\landscape\\grass\\");
    BSResource::SDirectory2::ReplicateDirTo(kGrassDir, CellGrassDir_f, true, BSResource::FileID(".nif").uiExt);
}
}   // namespace f4m_14018faf0

// @f4 0x1401915a0
// BGSGrassManager::RemoveCellGrass   bgsgrassmanager.cpp:899
namespace f4m_1401915b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS;

static inline void freeGrassMemory(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
}

template <class T>
static __forceinline void eraseSwap(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned j) {
    unsigned remaining = array.size - j - 1;
    unsigned count = 1;
    if (remaining < count)
        count = remaining;
    static_cast<T *>(array.data)[j].~T();
    array.MoveItems(array.data, j, array.size - count, count, sizeof(T));
    --array.size;
}

struct CellGrassData {
    unsigned __int64 key;
    char instanceData[16];
    BSTArray<unsigned, BSTArrayHeapAllocator> handles;
};

extern BSTArray<CellGrassData *, BSTArrayHeapAllocator> *ExtraDataList_GetGrassHandleArray(ExtraDataList *, bool);
extern void ExtraDataList_ClearGrassHandleArray(ExtraDataList *);
// The per-cell record is destroyed before its storage is freed.
extern void CellGrassData_dtor(CellGrassData *);
extern void BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue(BSTArray<unsigned, BSTArrayHeapAllocator> *apHandles);

class TESObjectCELL : public TESForm {
  public:
    char fullName[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

class NiAVObject : public NiRefObject {};
class BSInstanceTriShape : public NiAVObject {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
  public:
    char geometry[0x198];
    unsigned instanceCount;
    void removeHandle(unsigned handle) {
        struct Methods {
            void *geometryMethods[71];
            void (*removeHandle)(BSMultiStreamInstanceTriShape *, unsigned);
        };
        (*reinterpret_cast<Methods **>(this))->removeHandle(this, handle);
    }
};
extern void BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_2(BSMultiStreamInstanceTriShape *);
struct ModelEntry;
struct GrassType {
    BSMultiStreamInstanceTriShape *shape;
    ModelEntry *modelEntry;
    ~GrassType();
    static void operator delete(void *p) { freeGrassMemory(p); }
};
class NiNode : public NiAVObject {
  public:
    void DetachChild(NiAVObject *child) {
        struct Methods {
            void *nodeMethods[61];
            void (*detach)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Methods **>(this))->detach(this, child);
    }
};

struct ModelEntryQueue {
    BSNonReentrantSpinLock Lock;
    ModelEntry *pHead, **ppTail;
};
// The queue and release action share the same model entry pointer.
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry *apEntry);
extern void BSResource_EntryQueue_Push(ModelEntryQueue *self, ModelEntry *apEntry);
struct ReleaseQueue {
    ModelEntryQueue buckets[512];
    volatile unsigned step;
    void Push(ModelEntry *entry, unsigned delay) {
        delay += step;
        BSResource_EntryQueue_Push(&buckets[delay % 512], entry);
    }
};
struct ModelDatabase {
    char modelData[0x88700];
    ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);

inline GrassType::~GrassType() {
    ModelEntry *entry = modelEntry;
    if (entry) {
        ModelDatabase *db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
            db->queue.Push(entry, 511);
    }
}

struct GrassMap {
    struct Entry {
        unsigned __int64 key;
        GrassType *value;
        Entry *next;
    };
    void *allocator;
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *tableAllocator;
    Entry *entries;

    bool get(const unsigned __int64 &key, GrassType **out) const {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != 0;
        if (present && out)
            *out = found->value;
        return present;
    }
    __forceinline void remove(const unsigned __int64 &key, GrassType **out) {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        if (!entries)
            return;
        Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
        if (!entry->next)
            return;
        Entry *previous = 0;
        do {
            if (entry->key != key) {
                previous = entry;
                entry = entry->next;
            } else {
                if (out)
                    *out = entry->value;
                Entry *following = entry->next;
                if (following == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), following, sizeof(Entry));
                    following->next = 0;
                }
                ++freeCount;
                return;
            }
        } while (entry != sentinel);
    }
};

template <class T> struct QueueLockPolicy {
    static void Lock(T &lock) {
        struct SpinWait {
            unsigned spins;
            SpinWait() : spins(0) {}
            void wait() {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } spin;
        while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
            spin.wait();
        }
        _mm_mfence();
    }
    static void Unlock(T &lock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
    }
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};

template <class T> class NiPointer {
  public:
    T *m_pObject;
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
    bool bSavingData;
    GrassMap GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock, AttachQueueLock;
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;

  public:
    void RemoveCellGrass(TESObjectCELL &arCell);
};

// src: PC_PDB_2019 0x1401915b0
void BGSGrassManager::RemoveCellGrass(TESObjectCELL &arCell) {
    MemoryContext context(32);
    BSAutoLock<BSSpinLock> cellLock(arCell.GrassCreateLock);
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> *records =
        ExtraDataList_GetGrassHandleArray(arCell.spExtraList.pPtr, false);
    if (records) {
        for (unsigned i = 0; i < records->size; ++i) {
            CellGrassData *record = static_cast<CellGrassData **>(records->data)[i];
            GrassType *ptype = 0;
            if (GrassTypeMap.get(record->key, &ptype)) {
                BSMultiStreamInstanceTriShape *shape = ptype->shape;
                if (shape) {
                    for (unsigned j = 0; j < record->handles.size; ++j)
                        shape->removeHandle(static_cast<unsigned *>(record->handles.data)[j]);
                    if (!shape->instanceCount) {
                        {
                            BSAutoLock<BSNonReentrantSpinLock, QueueLockPolicy> guard(
                                AttachQueueLock);
                            spGrassNode->DetachChild(shape);
                            for (unsigned j = 0; j < AttachQueue.size; ++j) {
                                if (static_cast<NiPointer<BSInstanceTriShape> *>(
                                        AttachQueue.data)[j] == shape) {
                                    eraseSwap(AttachQueue, j);
                                    --j; // Recheck the element moved in from the end.
                                }
                            }
                        }
                        BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_2(shape);
                        GrassTypeMap.remove(record->key, &ptype);
                        delete ptype;
                    }
                }
            }
            BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue(&record->handles);
            CellGrassData_dtor(record);
            freeGrassMemory(record);
        }
        ExtraDataList_ClearGrassHandleArray(arCell.spExtraList.pPtr);
    }
}
}   // namespace f4m_1401915b0

// @f4 0x140191b10
// BGSGrassManager::Clear   bgsgrassmanager.cpp:987
namespace f4m_140191b20 {
extern __declspec(thread) int32_t etMemContextS;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiNode
{
public:
    void DetachAllChildren();
};

class GrassType;
void GrassType_scalar_deleting_destructor(GrassType* apGrassType, unsigned int auiFlags);

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitState);

public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    static void Free(void* apMemory)
    {
        GetSingleton()->Deallocate(apMemory, false);
    }
};

struct AllocationContextScope
{
    int32_t iOldContext;

    explicit AllocationContextScope(int32_t aiNewContext)
        : iOldContext(etMemContextS)
    {
        etMemContextS = aiNewContext;
    }

    ~AllocationContextScope()
    {
        etMemContextS = iOldContext;
    }
};

struct GrassTypeMapEntry
{
    uint64_t key;
    GrassType* value;
    GrassTypeMapEntry* pNext;
};

struct GrassTypeMapTable
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const GrassTypeMapEntry* pSentinel;
    uint64_t uiAllocatorPad;
    GrassTypeMapEntry* pEntries;
};

struct AttachQueueArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BGSGrassManager
{
public:
    void Clear();

    uint8_t bSingletonPad;
    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    AttachQueueArray AttachQueue;
    float fGrassRadius;
    NiNode* spGrassNode;
};

// src: PC_PDB_2019 0x140191b20
void BGSGrassManager::Clear()
{
    AllocationContextScope scope(0x20);

    spGrassNode->DetachAllChildren();

    GrassTypeMapEntry* pEntries = GrassTypeMap.pEntries;
    if (pEntries)
    {
        uint32_t uiRemaining = GrassTypeMap.uiSize;
        if (uiRemaining)
        {
            GrassTypeMapEntry* pEntry = pEntries;
            do
            {
                --uiRemaining;
                if (pEntry->pNext)
                {
                    GrassType* pGrass = pEntry->value;
                    if (pGrass)
                    {
                        GrassType_scalar_deleting_destructor(pGrass, 1);
                    }
                    pEntry->pNext = 0;
                }
                ++pEntry;
            } while (uiRemaining);
        }
        MemoryManager::Free(GrassTypeMap.pEntries);
        GrassTypeMap.pEntries = 0;
        GrassTypeMap.uiSize = 0;
    }
    else
    {
        GrassTypeMap.uiSize = 0;
    }

    GrassTypeMap.uiFreeCount = 0;
    GrassTypeMap.uiFreeOffset = 0;
}
}   // namespace f4m_140191b20

// @f4 0x1401931b0
// `anonymous namespace'::BGSGrassManagerDemandGrassModel   bgsgrassmanager.cpp:999
namespace f4m_1401931c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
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

class NiNode;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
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
  explicit EntryBase(const ID &arID) { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

struct ResourceEntry : EntryBase {
  ResourceEntry *pNext;
  NiPointer<NiNode> Data;
  unsigned UserFlags;
  ResourceEntry(const ID &arID) : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  // Construction is conditional on the allocator returning a nonnull address.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct Cache {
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
  static void insert(ResourceEntry **slots, unsigned count, ResourceEntry *entry) {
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
};
struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  explicit CursorInitializer(SDirectory2::Cursor *&c) : cursor(c) {}
  void operator()(ResourceEntry &entry) const { SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream); }
};
extern ResourceEntry DAT_1436d4100;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, const ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// The cache lookup takes a cursor capture by reference as its third argument.
// @f4-second-body 0x140193a50
ResourceEntry *BSResource_REntryCache_Acquire(Cache *cache, const ID &arID, const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(cache, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(cache);
        Cache::insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots =
          static_cast<ResourceEntry **>(BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &DAT_1436d4100)
          Cache::insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      Cache::insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}

enum ErrorCode { Success, NotExist, Busy = 6 };
struct EntryHandle {
  ResourceEntry *pEntry;
};

struct EntryDBBase {
  char storage[0x80];
  Cache cache;
};
struct EntryDB {
  char databaseState[0x100];
  EntryDBBase base;
};
} // namespace BSResource
using namespace BSResource;
using BSResource::SDirectory2::Cursor;
extern EntryDB *DAT_1458cd0a0;
struct Reader {
  Cursor *pCursor;
  ~Reader();
};

struct ModelArgs {
  int eLODFadeMult;
  unsigned uiLoadLevel;
  unsigned char flags;
};
extern ModelArgs cellGrassArgs;
extern unsigned DAT_1458d473c;
extern void BGSGrassManagerDemandGrassModel_2_destroy_cellGrassArgs();
extern void (*DAT_1436d8c38)();
namespace BSResource {
class IEntryDB {
public:
  static bool QCanRequestWait();
};
} // namespace BSResource
// AcquireIfExist receives the embedded cache and the resource ID.
extern ResourceEntry *BSResource_REntryCache_AcquireIfExist(Cache *cache, const ID &id);
// GetReader returns a single cursor with ownership transferred to the caller.
extern Reader BSResource_SDirectory2_GetReader();
namespace BSResource {
namespace SDirectory2 {
bool Exists(Cursor &cursor, const ID &id);
}
} // namespace BSResource
extern void SDirectory2_HandlePolicy_ReleaseReader(Cursor *cursor);
inline Reader::~Reader() { SDirectory2_HandlePolicy_ReleaseReader(pCursor); }
// The handle assignment and database methods receive the object first.
// RequestEntryAction writes its action through a 32-bit reference.
extern EntryHandle &BSResource_RHandleType_op_assign(EntryHandle *self, ResourceEntry *entry);
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(EntryDBBase *self, ResourceEntry *entry, unsigned &action, unsigned priority);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer(EntryDBBase *self, const char *name, ResourceEntry *entry, unsigned priority,
                               ModelArgs &args);
extern ErrorCode BSResource_EntryDB_WaitFor(EntryDB *db, EntryHandle &handle, bool flush, unsigned maxPriority);
extern ErrorCode BSResource_EntryDBBase_DemandEntry(EntryDBBase *self, const char *name, ResourceEntry *entry, EntryHandle &handle,
                               ModelArgs &args, bool search);

static __forceinline ResourceEntry *AcquireEntry(Cache &cache, const ID &id) {
  ResourceEntry *entry = BSResource_REntryCache_AcquireIfExist(&cache, id);
  if (!entry) {
    Reader reader = BSResource_SDirectory2_GetReader();
    if (SDirectory2::Exists(*reader.pCursor, id)) {
      entry = BSResource_REntryCache_Acquire(&cache, id, CursorInitializer(reader.pCursor));
    }
  }
  return entry;
}

static __forceinline ErrorCode RequestModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      BSResource_RHandleType_op_assign(&handle, 0);
    unsigned action = 0;
    ErrorCode code = BSResource_EntryDBBaseUtil_RequestEntryAction(db, entry, action, 1);
    BSResource_RHandleType_op_assign(&handle, entry);
    if (action == 1)
      code = BSResource_EntryDBBase_QueueToStreamer(db, 0, entry, 1, cellGrassArgs);
    result = code;
    if (code == Busy)
      DAT_1436d8c38();
  }
  return result;
}

static __forceinline ErrorCode DemandModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      BSResource_RHandleType_op_assign(&handle, 0);
    result = BSResource_EntryDBBase_DemandEntry(db, 0, entry, handle, cellGrassArgs, false);
  }
  return result;
}

// Request the model and wait when allowed, otherwise load it synchronously.
ErrorCode BGSGrassManagerDemandGrassModel_f(const ID &id, EntryHandle &handle) {
  if (!(DAT_1458d473c & 1)) {
    DAT_1458d473c |= 1;
    cellGrassArgs.eLODFadeMult = 0;
    cellGrassArgs.uiLoadLevel = 3;
    cellGrassArgs.flags = (cellGrassArgs.flags & 0xe0) | 0x20;
    atexit(BGSGrassManagerDemandGrassModel_2_destroy_cellGrassArgs);
  }
  ErrorCode result;
  if (IEntryDB::QCanRequestWait()) {
    result = RequestModel(&DAT_1458cd0a0->base, id, handle);
    if (result == Busy)
      result = BSResource_EntryDB_WaitFor(DAT_1458cd0a0, handle, false, 7);
  } else {
    result = DemandModel(&DAT_1458cd0a0->base, id, handle);
  }
  return result;
}
}   // namespace f4m_1401931c0

// @f4 0x140195f30
// BSResource::LooseFileLocation::`scalar deleting destructor'
namespace f4m_140195f40 {
// src: PC_PDB_2019 0x140195f40

extern "C" {
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void (*DAT_142c5bb78)(void*);
}

class BSFixedString {
public:
    ~BSFixedString();
    void* m_pData;
};

void f4_free(void* p);

class MemoryManager {
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* base, unsigned int* fence);
    friend void f4_free(void* p);
};

void f4_free(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
}

inline void operator delete(void* p)
{
    f4_free(p);
}

namespace BSResource {

class Location {
public:
    virtual ~Location()
    {
        if (m_bOwned)
            DAT_142c5bb78(this);
    }
protected:
    bool m_bOwned;
};

class LooseFileLocation : public Location {
public:
    virtual ~LooseFileLocation();

    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

LooseFileLocation::~LooseFileLocation()
{
}

}
}   // namespace f4m_140195f40

// @f4 0x1401961b0
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::Add   bsqueuedresourcecollection.h:150
namespace f4m_1401961c0 {
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& amOther);
    ~BSFixedString();

    struct BSStringPoolEntry* pData;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSModelDB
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
            unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(ModelEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t pad0[0x88600];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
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
        typedef RHandleType<ModelEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1458cd0a0;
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

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8 for N=2, 0xB0 for N=1)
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

// src: PC_PDB_2019 0x1401961c0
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

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> ModelCollection;
template void ModelCollection::Add(ModelCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace f4m_1401961c0

// @f4 0x140196e70
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:768
namespace f4m_140196e80 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};
namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            uint32_t uiUnk00;
            uint32_t uiUnk04;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
            ArgsType() : uiUnk00(0), uiUnk04(0) {
                bUnk0 = 1;
                bUnk1 = 0;
                bUnk2 = 1;
                bUnk3 = 1;
                bUnk4 = 0;
                bUnk5 = 1;
            }
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelTraits::CArgs> ModelEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> {
    public:
        uint8_t unk000[0x88500];
        ModelEntry* PopMatchingEntry(const ModelEntry* apEntry, ModelTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<ModelTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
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
        Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    protected:
        void ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(ModelEntry* apEntry, const ModelTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x140196e80
void BSResource::EntryDBBase<ModelTraits>::ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB) {
    ModelTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 511;
        ReleaseQueue.aQueues[ruiPrev & 511].Push(apEntry);
    }
}
}   // namespace f4m_140196e80

// @f4 0x140197ab0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_140197ac0 {
// The name half of an extra-data key: eight bytes, one pointer to the interned string. This
// unit builds one in storage it owns and releases it again, so both ends are explicit calls.
class BSFixedString
{
public:
    BSFixedString(const char* name);
    BSFixedString(const BSFixedString& copy);
    ~BSFixedString();

private:
    const char* m_str;
};

// The record the caller names the entry with: the form's own identity, and one bit per part of
// it the search should honour.
struct FormRecord
{
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
};

// What the extra-data searches take: that identity with the interned name built in the inline
// storage at +0x10, which the searches read through the pointer they are handed.
class ExtraKey
{
public:
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
    uint64_t name;
};

class ExtraDataList
{
public:
    char unknown00[0x8];
};

// The owner being searched; its extra-data list sits at +0x100.
class Owner
{
public:
    char unknown00[0x100];
    ExtraDataList extraDataList;
};

// The other half of the key: whatever the caller's record belongs to.
class OwnerKey
{
public:
    char unknown00[0xc];
    uint32_t kindFlags;
};

extern bool BSResource_Streamer_Request(ExtraDataList* extraDataList, OwnerKey* key, uint32_t count, ExtraKey* search);
extern bool BSResource_EntryDBBase_PopIfSameOrBetter(Owner* owner, uint32_t index, bool first);
extern void BSResource_EntryDBBase_LoadEntryFromQueue(Owner* owner, OwnerKey* key, ExtraKey* search, bool notify);

// BSResource_EntryDBBase_QueueToStreamer  // src: unknown
int BSResource_EntryDBBase_QueueToStreamer(Owner* owner, const char* name, OwnerKey* key, uint32_t count, const FormRecord* record)
{
    uint64_t nameStorage;
    ExtraKey entry;
    ExtraKey* search = &entry;

    BSFixedString* interned = new (&nameStorage) BSFixedString(name);

    search->formId = record->formId;
    search->fileId = record->fileId;
    search->formIdGiven = record->formIdGiven;
    search->fileIdGiven = record->fileIdGiven;
    search->nameGiven = record->nameGiven;
    search->ownerGiven = record->ownerGiven;
    search->countGiven = record->countGiven;
    search->kindGiven = record->kindGiven;

    new (&search->name) BSFixedString(*interned);
    ((BSFixedString*)&nameStorage)->~BSFixedString();

    uint32_t index = count != 0 ? count - 1 : 0;
    int result = 6;
    if (!BSResource_Streamer_Request(&owner->extraDataList, key, count, search)) {
        while (BSResource_EntryDBBase_PopIfSameOrBetter(owner, index, true)) {
            if (!BSResource_Streamer_Request(&owner->extraDataList, key, count, search)) {
                continue;
            }
            goto found;
        }

        BSResource_EntryDBBase_LoadEntryFromQueue(owner, key, search, false);
        result = (key->kindFlags & 0x70000000) != 0x30000000;
    }

found:
    ((BSFixedString*)&search->name)->~BSFixedString();
    return result;
}
}   // namespace f4m_140197ac0

// @f4 0x140198410
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:460
namespace f4m_140198420 {
namespace BSStringPool { class Entry; }

class NiNode;
template<class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {
        // Layout unknown; only the 16-byte size is used here (the copy is out of line).
        struct ArgsType {
            unsigned long long auiUnknown[2];   // meaning unknown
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
            CArgs(const CArgs& arOther);

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > ModelTraits;

    template<class Value>
    class Entry<Value, ModelTraits::CArgs> {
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
    typedef RHandleType<Entry<NiPointer<NiNode>, ModelTraits::CArgs>, EntryDB<BSModelDB::DBTraits> > ModelHandle;

    template<>
    class __declspec(align(128)) Streamer<ModelHandle, 4096> {
    public:
        typedef StreamerTraits<ModelHandle, 4096>::StreamRequest StreamRequest;
        typedef ModelTraits::CArgs CArgs;

        bool Request(Entry<NiPointer<NiNode>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[8192];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 4096, 0> Queue;
        CArgs CArgsA[4096];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };
}

// src: PC_PDB_2019 0x140198420
bool BSResource::Streamer<BSResource::ModelHandle, 4096>::Request(Entry<NiPointer<NiNode>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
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
}   // namespace f4m_140198420

// @f4 0x1429ae3d0
// `dynamic initializer for 'bAllowCreateGrass''   bgsgrassmanager.cpp:61
namespace f4m_1429ae3e0 {
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
}   // namespace f4m_1429ae3e0

// @f4 0x1429ae430
// `dynamic initializer for 'bAllowLoadGrass''   bgsgrassmanager.cpp:62
namespace f4m_1429ae440 {
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);
}   // namespace f4m_1429ae440

// @f4 0x1429ae490
// `dynamic initializer for 'bDrawShaderGrass''   bgsgrassmanager.cpp:46
namespace f4m_1429ae4a0 {
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
}   // namespace f4m_1429ae4a0

// @f4 0x1429ae4f0
// `dynamic initializer for 'bGenerateGrassDataFiles''   bgsgrassmanager.cpp:60
namespace f4m_1429ae500 {
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
}   // namespace f4m_1429ae500

// @f4 0x1429ae550
// `dynamic initializer for 'bGrassPointLighting''   bgsgrassmanager.cpp:55
namespace f4m_1429ae560 {
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
}   // namespace f4m_1429ae560

// @f4 0x1429ae5b0
// `dynamic initializer for 'fGrassDefaultStartFadeDistance''   bgsgrassmanager.cpp:49
namespace f4m_1429ae5c0 {
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
}   // namespace f4m_1429ae5c0

// @f4 0x1429ae620
// `dynamic initializer for 'fGrassFadeRange''   bgsgrassmanager.cpp:50
namespace f4m_1429ae630 {
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
}   // namespace f4m_1429ae630

// @f4 0x1429ae690
// `dynamic initializer for 'fGrassMaxStartFadeDistance''   bgsgrassmanager.cpp:48
namespace f4m_1429ae6a0 {
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
}   // namespace f4m_1429ae6a0

// @f4 0x1429ae700
// `dynamic initializer for 'fGrassMinStartFadeDistance''   bgsgrassmanager.cpp:47
namespace f4m_1429ae710 {
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
}   // namespace f4m_1429ae710

// @f4 0x1429ae7f0
// `dynamic initializer for 'fGrassWindMagnitudeMax''   bgsgrassmanager.cpp:57
namespace f4m_1429ae800 {
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
}   // namespace f4m_1429ae800

// @f4 0x1429ae860
// `dynamic initializer for 'fGrassWindMagnitudeMin''   bgsgrassmanager.cpp:58
namespace f4m_1429ae870 {
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
}   // namespace f4m_1429ae870

// @f4 0x1429ae8d0
// `dynamic initializer for 'iGrassCellRadiusINI''   bgsgrassmanager.cpp:59
namespace f4m_1429ae8e0 {
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
}   // namespace f4m_1429ae8e0

// @f4 0x1429ae930
// `dynamic initializer for 'iMinGrassSize''   bgsgrassmanager.cpp:56
namespace f4m_1429ae940 {
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
}   // namespace f4m_1429ae940

// @f4 0x142b58fc0
// `dynamic atexit destructor for 'bAllowCreateGrass''
namespace f4m_142b58fd0 {
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
}   // namespace f4m_142b58fd0

// @f4 0x142b59000
// `dynamic atexit destructor for 'bAllowLoadGrass''
namespace f4m_142b59010 {
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);
}   // namespace f4m_142b59010

// @f4 0x142b59040
// `dynamic atexit destructor for 'bDrawShaderGrass''
namespace f4m_142b59050 {
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
}   // namespace f4m_142b59050

// @f4 0x142b59080
// `dynamic atexit destructor for 'bGenerateGrassDataFiles''
namespace f4m_142b59090 {
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
}   // namespace f4m_142b59090

// @f4 0x142b590c0
// `dynamic atexit destructor for 'bGrassPointLighting''
namespace f4m_142b590d0 {
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
}   // namespace f4m_142b590d0

// @f4 0x142b59110
// `dynamic atexit destructor for 'fGrassDefaultStartFadeDistance''
namespace f4m_142b59120 {
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
}   // namespace f4m_142b59120

// @f4 0x142b59150
// `dynamic atexit destructor for 'fGrassFadeRange''
namespace f4m_142b59160 {
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
}   // namespace f4m_142b59160

// @f4 0x142b59190
// `dynamic atexit destructor for 'fGrassMaxStartFadeDistance''
namespace f4m_142b591a0 {
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
}   // namespace f4m_142b591a0

// @f4 0x142b591d0
// `dynamic atexit destructor for 'fGrassMinStartFadeDistance''
namespace f4m_142b591e0 {
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
}   // namespace f4m_142b591e0

// @f4 0x142b59250
// `dynamic atexit destructor for 'fGrassWindMagnitudeMax''
namespace f4m_142b59260 {
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
}   // namespace f4m_142b59260

// @f4 0x142b59290
// `dynamic atexit destructor for 'fGrassWindMagnitudeMin''
namespace f4m_142b592a0 {
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
}   // namespace f4m_142b592a0

// @f4 0x142b592d0
// `dynamic atexit destructor for 'iGrassCellRadiusINI''
namespace f4m_142b592e0 {
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
}   // namespace f4m_142b592e0

// @f4 0x142b59310
// `dynamic atexit destructor for 'iMinGrassSize''
namespace f4m_142b59320 {
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
}   // namespace f4m_142b59320
