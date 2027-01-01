#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include <string.h>

// @f4 0x141c8d6f0
// BSModelDB::DBTraits::Create   bsmodeldb.cpp:133
namespace f4m_141c8d700 {
// BSModelDB::DBTraits::Create: loads a model for the model database. Inside the model memory context it streams the
// file (or, when the file gives no objects, the error object), then takes the single node it holds, wrapped in a fade
// node when asked, or gathers every node and geometry it holds under a new node or fade node. The node goes to the
// caller, through the model processor when asked; face-generation models get dynamic triangle shapes and textured
// models their materials.
// src: PC_PDB_2019 0x141c8d700 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, Deallocate, UpdateInitState and their parameters); the main heap's instance
// buffer and init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMem, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_FILE_MODELDB = 0x10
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

private:
    MEM_CONTEXT iOldMemContext;
};

class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, QLength, QString)
class BSFixedString
{
public:
    unsigned int QLength() const;
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, DecRefCount, IncRefCount; the destructor in slot 0, DeleteThis in slot 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

protected:
    unsigned int m_uiRefCount;
};

class NiNode;
class BSFadeNode;
class BSGeometry;
class NiGeometry;

// src: PDB 1.10.155 (IsNode in slot 4, IsFadeNode in slot 6, IsGeometry in slot 8, IsNiGeometry in slot 14); the other
// slots NiObject adds by their offset
class NiObject : public NiRefObject
{
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual NiNode* IsNode();
    virtual void unknownVirtual028();
    virtual BSFadeNode* IsFadeNode();
    virtual void unknownVirtual038();
    virtual BSGeometry* IsGeometry();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual NiGeometry* IsNiGeometry();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
};

// src: PDB 1.10.155 (base)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (member, SetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool value, T mask)
    {
        if (value)
            Flags |= mask;
        else
            Flags &= ~mask;
    }

    T Flags;
};

// src: PDB 1.10.155 (member, operator new and its parameter, SetMaterialsApplied and its parameter); the slots
// NiAVObject adds by their offset
class NiAVObject : public NiObjectNET
{
public:
    static void* operator new(size_t blocksize) { return MemoryManager::Instance().Allocate(blocksize, 16, true); }

    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();

    // the materials-applied bit of the flags (bit 23), as the game's own copy of SetMaterialsApplied shows
    void SetMaterialsApplied(bool abVal) { m_uFlags.SetBit(abVal, 0x800000); }

    uint8_t unknown028[0xE0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (the constructor, SetAt in slot 65); the other slots NiNode adds by their offset
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int);

    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void unknownVirtual1E8();
    virtual void unknownVirtual1F0();
    virtual void unknownVirtual1F8();
    virtual void unknownVirtual200();
    virtual void SetAt(unsigned int, NiAVObject*);

    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (the two constructors)
class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    BSFadeNode(NiNode*);

    uint8_t unknown140[0x80];
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator=, the conversion, operator->, Acquire, Release
// and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiAVObjectPalette : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
};

// src: PDB 1.10.155 (member, GetObjectPalette, GetNiControllerManager)
class NiControllerManager : public NiObject
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);

    NiAVObjectPalette* GetObjectPalette() const { return m_spObjectPalette; }

    uint8_t unknown010[0xB0];
    NiPointer<NiAVObjectPalette> m_spObjectPalette;  // C0
};

// src: PDB 1.10.155 (QLoadLevel, SetLoadLevel)
class NiTexture
{
public:
    static unsigned int QLoadLevel();
    static void SetLoadLevel(unsigned int);
};

// src: PDB 1.10.155 (ConvertBSTriShapeToBSDynamicTriShape, ApplyMaterials and SetTriShapeStreamDynamicFlags in slots
// 12 to 14); the slots before them by their offset
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode*, NiDefaultAVObjectPalette*) = 0;
    virtual void ApplyMaterials(NiAVObject*) = 0;
    virtual void SetTriShapeStreamDynamicFlags(unsigned int) = 0;
};

// IRendererResourceManager::pInstance (src: PDB 1.10.155), a static member the shared map does not name
extern IRendererResourceManager* IRendererResourceManager_pInstance;

namespace BSResource
{
    // src: PDB 1.10.155 (the enumerator this function compares with)
    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: PDB 1.10.155 (member, DecRef; the destructor in slot 0): the reference count sits in the upper bits of the
    // flags (steps of 0x1000), lowered with a compare-exchange loop
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

    protected:
        uint8_t unknown008[0x4];
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (base)
    class Stream : public StreamBase
    {
    };

    class Location;
}

// src: PDB 1.10.155 (Release and its parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155
    ErrorCode GetOrCreateStream(const char*, BSTSmartPointer<Stream>&, bool, Location*);
}

// src: PDB 1.10.155 (the destructor in slot 0)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the constructor, the destructor)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream>&, bool, bool);
    virtual ~BSResourceNiBinaryStream();

    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T, class AllocInterface>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

protected:
    T* m_pBase;
    uint8_t unknown010[0x4];
    unsigned int m_uiSize;
    uint8_t unknown018[0x8];
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (members, the constructor, the destructor, GetObjectCount, GetObjectAt, SetFlag and their
// parameters, the stream flag)
class NiStream
{
public:
    enum STREAM_FLAGS
    {
        LOAD_TEXTURES = 1
    };

    NiStream();
    virtual ~NiStream();

    unsigned int GetObjectCount() const { return m_kTopObjects.GetSize(); }
    NiObject* GetObjectAt(unsigned int i) const { return m_kTopObjects.GetAt(i); }

    void SetFlag(unsigned int aFlags, bool abTF)
    {
        if (abTF)
            StreamFlags |= aFlags;
        else
            StreamFlags &= ~aFlags;
    }

    uint8_t unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;  // 358
    uint8_t unknown378[0x5E];
    unsigned short StreamFlags;  // 3D6
    uint8_t unknown3d8[0x320];
};

class NiObjectNET;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy, template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>, EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the policies of the stream's object reference map)
struct BSStreamObjectRefMap
{
    struct KVSPol;

    template <class KeyType, class T>
    struct MPol : public BSTScatterTable<KeyType, T, KVSPol, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
    {
    };
};

// src: PDB 1.10.155 (base)
class BSNodeReferences : public NiObject
{
};

// src: PDB 1.10.155 (members, the constructor, the destructor, KillObjectRefMap, FreeAllObjects, Load)
class BSStream : public NiStream
{
public:
    BSStream() { pObjectRefMap = 0; }
    virtual ~BSStream() { KillObjectRefMap(); }

    void KillObjectRefMap()
    {
        delete pObjectRefMap;
        pObjectRefMap = 0;
    }

    void FreeAllObjects();
    bool Load(const char*, NiBinaryStream*);

    BSTHashMap<const char*, NiObjectNET*, BSStreamObjectRefMap::MPol>* pObjectRefMap;  // 6F8
    NiPointer<BSNodeReferences> spNodeReferences;                                     // 700
};

// src: PDB 1.10.155 (enumerators)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

class BSModelDB
{
public:
    class BSModelProcessor;

    // src: PDB 1.10.155 (Create and its parameters, ArgsType's members)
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

        static void Create(BSTSmartPointer<BSResource::Stream>& arpStream, const char* apNameText, const ArgsType& aArgs, NiPointer<NiNode>& arpNode, unsigned int& aruiFlags);
    };

    static BSFixedString ErrorObjectName;
};

// pInstanceS (src: PDB 1.10.155), QinstancePtr's function-local static: the model processor singleton; the shared map
// does not name it
extern BSModelDB::BSModelProcessor* DAT_1458d3370;

// src: PDB 1.10.155 (QInstance, QInitialized, QinstancePtr); the template has one instance here, so QinstancePtr's
// zero-initialized local is read through its placeholder
template <class T>
class BSTSingletonExplicit
{
public:
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }

private:
    // The function-local static of QinstancePtr, which the game inlines here, read through its placeholder because the
    // checker binds only placeholders; it is zero-initialized, so there is no guard or registration to write.
    static T*& QinstancePtr() { return DAT_1458d3370; }
};

// src: PDB 1.10.155 (PostCreate in slot 1 and its parameters, the destructor in slot 0)
class BSModelDB::BSModelProcessor : public BSTSingletonExplicit<BSModelDB::BSModelProcessor>
{
public:
    virtual ~BSModelProcessor();
    virtual void PostCreate(const DBTraits::ArgsType& arArgs, const char* apNameText, NiPointer<NiNode>& arNode, unsigned int& aruiFlags);
};

// BSModelDB::ErrorObjectName (src: PDB 1.10.155), a static member the shared map does not name
extern BSFixedString BSModelDB_ErrorObjectName;

// src: PC_PDB_2019 0x141c8d700
void BSModelDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream>& arpStream, const char* apNameText, const ArgsType& aArgs, NiPointer<NiNode>& arpNode, unsigned int& aruiFlags)
{
    AutoMemContext memContext(MC_FILE_MODELDB, false, __FILE__, __LINE__);

    BSResourceNiBinaryStream nibinaryStream(arpStream, true, false);
    BSStream kstream;
    kstream.SetFlag(NiStream::LOAD_TEXTURES, aArgs.bLoadTextures);

    unsigned int uiOldLoadLevel = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(aArgs.uiLoadLevel);
    if (aArgs.bFaceGenModel)
        IRendererResourceManager_pInstance->SetTriShapeStreamDynamicFlags(0x101);

    bool bLoaded = kstream.Load(apNameText, &nibinaryStream);
    if (kstream.GetObjectCount() == 0)
    {
        // nothing came out of the file: load the error object in its place
        BSTSmartPointer<BSResource::Stream> sperrorStream;
        if (BSModelDB_ErrorObjectName.QLength() && BSResource::GetOrCreateStream(BSModelDB_ErrorObjectName.QString(), sperrorStream, false, 0) == BSResource::EC_NONE)
        {
            BSResourceNiBinaryStream errorNiBinaryStream(sperrorStream, true, false);
            kstream.FreeAllObjects();
            bLoaded = kstream.Load(BSModelDB_ErrorObjectName.QString(), &errorNiBinaryStream);
        }
    }

    if (bLoaded)
    {
        // a stream holding one node gives that node
        NiObject* pTopObject = kstream.GetObjectCount() == 1 ? kstream.GetObjectAt(0) : 0;
        NiNode* pNode = pTopObject ? pTopObject->IsNode() : 0;
        if (pNode)
        {
            if (aArgs.bCreateFadeNode && !pNode->IsFadeNode())
                pNode = new BSFadeNode(pNode);
        }
        else
        {
            // gather every node and geometry under one new node
            unsigned int uiChild = 0;
            for (unsigned int i = 0; i < kstream.GetObjectCount(); ++i)
            {
                NiObject* pObject = kstream.GetObjectAt(i);
                if (pObject && (pObject->IsNode() || pObject->IsGeometry() || pObject->IsNiGeometry()))
                {
                    if (!pNode)
                    {
                        if (aArgs.bCreateFadeNode)
                            pNode = new BSFadeNode;
                        else
                            pNode = new NiNode(0);
                    }
                    pNode->SetAt(uiChild++, static_cast<NiAVObject*>(pObject));
                }
            }
        }

        if (pNode)
        {
            arpNode = pNode;
            if (aArgs.bPerformProcess && BSTSingletonExplicit<BSModelProcessor>::QInitialized())
                BSTSingletonExplicit<BSModelProcessor>::QInstance().PostCreate(aArgs, apNameText, arpNode, aruiFlags);
            if (aArgs.bFaceGenModel)
            {
                NiControllerManager* pControllerManager = NiControllerManager::GetNiControllerManager(arpNode);
                IRendererResourceManager_pInstance->ConvertBSTriShapeToBSDynamicTriShape(arpNode, pControllerManager ? static_cast<NiDefaultAVObjectPalette*>(pControllerManager->GetObjectPalette()) : 0);
            }
            if (aArgs.bLoadTextures)
                IRendererResourceManager_pInstance->ApplyMaterials(arpNode);
            arpNode->SetMaterialsApplied(aArgs.bLoadTextures);
        }
    }

    NiTexture::SetLoadLevel(uiOldLoadLevel);
    IRendererResourceManager_pInstance->SetTriShapeStreamDynamicFlags(0);
}
}   // namespace f4m_141c8d700

// @f4 0x141c8df50
// BSModelDB::Demand   bsmodeldb.cpp:420
namespace f4m_141c8df60 {
// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;   // src: reasoned
};

template <class T>
class BSTAtomicValue {
public:
    T Value;   // 0x0
};

template <class T> class NiPointer;
class NiNode;

namespace BSResource {
    class Location;
    struct DAP;
    enum ErrorCode {};
    class Stream;

    struct FileID {
        unsigned int uiFile;   // 0x0
        unsigned int uiExt;    // 0x4
    };
    struct ID : public FileID {
        unsigned int uiDir;    // 0x8
        ID(const char* apNameText);   // src: map (exe symbol name)
    };

    template <class S, class C>
    class Entry;

    struct EntryDBBaseUtil {
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
    };

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x10
        };
    };

    template <class Traits> class EntryDB;

    template <class E>
    class EntryQueue {
    public:
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // src: PC_PDB_2019 EntryBucketQueue::uiStep volatile
    };

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
            unsigned int State;           // 0x08
            PostFlushNotify* pNext;       // 0x10
        };
        virtual ~IEntryDB();
        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 0x08
    };

    template <class S, class C, class P, unsigned int N>
    struct EntryCacheTraits;

    template <class T>
    class REntryCache;

    template <class S, class C, class P, unsigned int N>
    class __declspec(align(128)) REntryCache<EntryCacheTraits<S, C, P, N> > {
    public:
        BSTAtomicValue<unsigned int> Ctrl;   // PDB: BSTAtomicValue<unsigned int volatile>   // 0x00
        Entry<S, C>** ppTable;                        // 0x08
        unsigned int TableSize;                       // 0x10
        unsigned int TombstoneCount;                  // 0x14
        unsigned int Active;                          // 0x18
        unsigned int MaxActive;                       // 0x1c
        unsigned int Misses;                          // 0x20
    };

    template <class E, class DB>
    class RHandleType;

    template <class H, unsigned int N>
    struct StreamerTraits;

    template <class E, class DB, unsigned int N>
    struct StreamerTraits<RHandleType<E, DB>, N> {
        struct __declspec(align(64)) StreamRequest {
            unsigned __int64 KeyHigh;        // 0x00
            unsigned __int64 KeyLow;         // 0x08
            StreamRequest* pLeft;            // 0x10
            StreamRequest* pRight;           // 0x18
            StreamRequest** ppRoot;          // 0x20
            unsigned __int64 ParentAndBlack; // 0x28
            StreamRequest** ppTableSlot;     // 0x30
            E* pEntry;                       // 0x38
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int N, unsigned int F>
    struct PtrMultiProdCons {
        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };

    template <class Q, class T, unsigned int N, unsigned int F>
    struct ObjQueueBase {
        T ObjectA[N];
        Q Queued;
        Q Free;
    };

    template <class T, unsigned int N, unsigned int F>
    struct ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, N * 2, F>, T, N, F> {};
}

namespace BSResource {
    template <class H, unsigned int N>
    class Streamer;

    template <class S, class C, class DB, unsigned int N>
    class Streamer<RHandleType<Entry<S, C>, DB>, N> {
    public:
        typedef typename StreamerTraits<RHandleType<Entry<S, C>, DB>, N>::StreamRequest StreamRequest;
        StreamRequest* pTableA[N * 2];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
        C CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    template <class Traits>
    struct EntryDBBase;
}

enum ENUM_LOD_MULT {};

namespace BSModelDB {
    // src: PC_PDB_2019 BSModelDB::DBTraits
    struct DBTraits {
        // src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType
        struct ArgsType {
            ENUM_LOD_MULT eLODFadeMult;   // 0x0
            unsigned int uiLoadLevel;     // 0x4
            bool bPrepareAfterLoad : 1;   // 0x8
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
    BSResource::ErrorCode Demand(const char* apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arResult, const DBTraits::ArgsType& arArgs);
}

namespace BSResource {
    // src: PC_PDB_2019 EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
    template <>
    struct EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
        : public EntryDBBaseUtil, public BSModelDB::DBTraits {
        typedef EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs CArgs;
        typedef Entry<NiPointer<NiNode>, CArgs> EntryType;
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, CArgs, DAP, 64> > ECache;                   // 0x80
        Streamer<RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;             // 0x100
        EntryBucketQueue<EntryType, 512> ReleaseQueue;                                              // 0x88600
    private:
        friend class EntryDB<BSModelDB::DBTraits>;
        friend ErrorCode BSModelDB::Demand(const char* apNameText, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);
        ErrorCode Demand(const char* apNameText, const ID& arID, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned
    };

    // src: PC_PDB_2019 EntryDB<BSModelDB::DBTraits> (first two bases; the singleton base after them is not used here)
    template <>
    class EntryDB<BSModelDB::DBTraits>
        : public IEntryDB, public EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > {
    public:
        typedef EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > Base;
        // the kept copy is 0x141c90e60: the name's ID, then the base's Demand
        // NOT QUEUEABLE: __forceinline only because VS2012 /O2 will not inline this wrapper in a one-file build
        __forceinline ErrorCode Demand(const char* apNameText, RHandleType<Base::EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs)
        {
            return Base::Demand(apNameText, ID(apNameText), arResult, abForceReload, arArgs);
        }

    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apNameText, const char* apPrefix);   // src: map (exe symbol name); parameter names src: reasoned
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;   // the model database instance
inline BSResource::EntryDB<BSModelDB::DBTraits>* QModelDB() { return DAT_1458cd0a0; }   // src: reasoned (singleton accessor)
extern bool BSModelDB_bCreateIfNotExist;   // src: reasoned (switch: pass the name and force a reload)

namespace BSModelDB {
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > >::EntryType EntryType;   // src: reasoned
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<DBTraits> > HandleType;   // src: reasoned

    // src: PC_PDB_2019 (BSModelDB::NameContext; constructor 0x141c8d6b0, empty destructor 0x141c8d6f0); member names reasoned
    class NameContext {
    public:
        NameContext(const char* apNameText) { pName = BSResource::PrepareName(acBuffer, sizeof(acBuffer), apNameText, "meshes\\"); }
        ~NameContext() {}

        char acBuffer[260];      // 0x000
        const char* pName;       // 0x108
    };

    void Prepare(HandleType& arHandle, const DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned

    // src: PC_PDB_2019 0x141c8df60
    BSResource::ErrorCode Demand(const char* apNameText, HandleType& arResult, const DBTraits::ArgsType& arArgs)
    {
        MemoryContextScope kContext(0x10);
        BSResource::ErrorCode eError = BSResource::ErrorCode(1);
        if (apNameText && *apNameText) {
            NameContext ctx(apNameText);
            BSResource::ID id(ctx.pName);
            bool bForce = BSModelDB_bCreateIfNotExist;
            if (bForce)
                eError = QModelDB()->Demand(ctx.pName, arResult, bForce, arArgs);

            else
                eError = QModelDB()->Base::Demand(0, id, arResult, false, arArgs);
            if (eError == 0)
                Prepare(arResult, arArgs);
        }
        return eError;
    }
}
}   // namespace f4m_141c8df60

// @f4 0x141c8e240
// BSModelDB::FindModel   bsmodeldb.cpp:506
namespace f4m_141c8e250 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiNode : public NiRefObject {};

template <class T> class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arRHS) {
        T* pOld = m_pObject;
        T* pNew = arRHS.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        T data;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType();
        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <>
inline ModelHandle::~RHandleType() {
    if (pEntry) {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

namespace BSModelDB {
    bool GetCached(const char* apNameText, ModelHandle& arHandle);
    bool FindModel(const char* apNameText, NiPointer<NiNode>& arResult);
}

// src: PC_PDB_2019 0x141c8e250
bool BSModelDB::FindModel(const char* apNameText, NiPointer<NiNode>& arResult) {
    ModelHandle handle;
    bool bFound = GetCached(apNameText, handle);
    if (bFound)
        arResult = handle.pEntry->data;
    return bFound;
}
}   // namespace f4m_141c8e250

// @f4 0x141c8f380
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::CachedForEach<BSModelDB::`anonymous namespace'::OutputModelInfoFunctor>   bsresourceentrydb.h:1156
namespace f4m_141c8f390 {
namespace BSResource {
    struct EntryBase {
        char opaque[0x20];
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits;

    // The model-info output functor of the model database's report.  Reasoned type.
    struct OutputModelInfoFunctor;
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* entry);

        uint32_t lock;
        T* head;
        T** tail;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB> ModelDBTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;

namespace BSResource {
    template <>
    class EntryDB<BSModelDB::DBTraits> {
    public:
        EntryQueue<ModelEntry>& GetQueue(unsigned int index) { return releaseQueues[index & 511]; }

        void Release(ModelEntry* entry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                GetQueue(releaseIndex + 511).Push(entry);
            }
        }

        char prefix[0x88700];
        EntryQueue<ModelEntry> releaseQueues[512];
        volatile unsigned int releaseIndex;
    };
}

extern ModelDB* DAT_1458cd0a0;   // EntryDB<BSModelDB::DBTraits>::pinstanceS

// A handle to a model entry; releasing it returns the entry to the database.
struct ModelHandle {
    ModelHandle() : entry(nullptr) {}
    ~ModelHandle()
    {
        if (entry) {
            DAT_1458cd0a0->Release(entry);
        }
    }

    ModelEntry* entry;
};

// The visitor handed to the entry cache: the functor and the handle it may fill.
struct CachedForEachVisitor {
    BSModelDB::OutputModelInfoFunctor& rFunctor;
    ModelHandle& rHandle;
};

// BSResource::REntryCache<...>::ForEach<lambda> (bound in the shared symbol map)
void BSResource_REntryCache_ForEach(void* cache, CachedForEachVisitor& visitor);

namespace BSResource {
    template <class Traits>
    class EntryDBBase {
    public:
        template <class Functor>
        void CachedForEach(Functor& aFunctor);

        uint8_t unk000[0x80];
        uint8_t ECache[0x80];
    };
}

// src: PC_PDB_2019 0x141c8f390
template <>
template <>
void BSResource::EntryDBBase<ModelDBTraits>::CachedForEach<BSModelDB::OutputModelInfoFunctor>(BSModelDB::OutputModelInfoFunctor& aFunctor)
{
    ModelHandle h;
    CachedForEachVisitor visitor = { aFunctor, h };
    BSResource_REntryCache_ForEach(ECache, visitor);
}
}   // namespace f4m_141c8f390

// @f4 0x141c900b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:441
namespace f4m_141c900c0 {
// src: PC_PDB_2019 (BSFixedString default constructor 0x141b41ca0, destructor out of line)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {
        // 12 bytes: two dwords, then six one-bit flags (layout from the out-of-line CArgs constructors 0x140194bf0/0x140194c80)
        struct ArgsType {
            ArgsType()
                : uiFlags0(0), uiFlags1(0),
                  bFlag0(true), bFlag1(false), bFlag2(true), bFlag3(true), bFlag4(false), bFlag5(true) {}

            uint32_t uiFlags0;
            uint32_t uiFlags1;
            bool bFlag0 : 1;
            bool bFlag1 : 1;
            bool bFlag2 : 1;
            bool bFlag3 : 1;
            bool bFlag4 : 1;
            bool bFlag5 : 1;
        };
    };
}

namespace BSResource {
    template <class T> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs : public Traits::ArgsType {
            BSFixedString Name;
        };
    };

    template <class T, class Args> class Entry;
    template <class E, class DB> class RHandleType;

    template <class HandleT, unsigned int N>
    struct StreamerTraits {
        __declspec(align(64)) struct StreamRequest {
            StreamRequest() : pLeft((StreamRequest*)-1), pRight((StreamRequest*)-1), pParent(0), pNext(0), pPrev(0), uiID(0), uiPriority(0), pArgs(0) {}

            StreamRequest* pLeft;
            StreamRequest* pRight;
            StreamRequest* pParent;
            StreamRequest* pNext;
            StreamRequest* pPrev;
            uint64_t uiID;
            uint64_t uiPriority;
            void* pArgs;
        };
    };
}

// The lockless queue of stream requests: its base constructor (0x141c8fe40) is out of line.
struct LockFreeEntryMap_141c8fe40 {
    LockFreeEntryMap_141c8fe40();

    uint8_t aData[0x60400];
};

struct BSNonReentrantSpinLock {
    BSNonReentrantSpinLock() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
struct BSTAtomicValue {
    BSTAtomicValue() : Value(0) {}

    T Value;
};

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelDBTraits;
typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;
typedef BSResource::StreamerTraits<ModelHandle, 4096>::StreamRequest ModelStreamRequest;

extern ModelStreamRequest DAT_14384d128;  // the tombstone request ("deadbeef")

namespace BSResource {
    template <class HandleT, unsigned int N>
    class Streamer {
    public:
        typedef typename StreamerTraits<HandleT, N>::StreamRequest StreamRequest;

        Streamer();

        StreamRequest* pTableA[N * 2];
        LockFreeEntryMap_141c8fe40 Queue;
        ModelDBTraits::CArgs CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    // src: PC_PDB_2019 0x141c900c0
    template <>
    Streamer<ModelHandle, 4096>::Streamer()
        : pRoot(0), pLowest(0), pTombstone(&DAT_14384d128), TableActive(0)
    {
        RescheduleSearchRequest.pLeft = 0;
        RescheduleSearchRequest.pRight = 0;
        memset(pTableA, 0, sizeof(pTableA));
    }
}
}   // namespace f4m_141c900c0

// @f4 0x141c90f50
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_141c90f60 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class NiNode;

template <class T> class NiPointer {
public:
  T* pObject;
};

namespace BSModelDB {
  struct DBTraits {
    struct ArgsType {
      struct Unk00 { void* p; };
      ArgsType() : pUnk00() { bUnk08_0 = 1; bUnk08_1 = 0; uiUnk08_2 = 3; bUnk08_4 = 0; bUnk08_5 = 1; }
      Unk00 pUnk00;
      uint8_t bUnk08_0 : 1;
      uint8_t bUnk08_1 : 1;
      uint8_t uiUnk08_2 : 2;
      uint8_t bUnk08_4 : 1;
      uint8_t bUnk08_5 : 1;
    };
  };
}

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
      const uint64_t& ruiPrev = uiStep + (N - 1);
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
    uint8_t unk000[0x88500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
    struct CArgs {
      CArgs() {}
      BSModelDB::DBTraits::ArgsType kArgs;
      BSFixedString strName;
    };
  };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BSModelDB::DBTraits {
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
    Streamer<RHandleType<ThisEntry, ThisDB>, 4096> EStreamer;
    EntryBucketQueue<ThisEntry, 512> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x141c90f60
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_141c90f60

// @f4 0x141c91110
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:598
namespace f4m_141c91120 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c91120 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c91120 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c91120* pLeft;
    StreamRequest_141c91120* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c91120** ppSlot;
    Entry_141c91120* pEntry;
};

struct LightLock_141c91120 {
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

struct AutoLightLock_141c91120 {
    LightLock_141c91120* pLock;
    explicit AutoLightLock_141c91120(LightLock_141c91120& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c91120() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c91120 {
    const char* pData;
    BSFixedString_141c91120& operator=(const BSFixedString_141c91120& rhs);
};

struct CArgs_141c91120 {
    uint32_t f0;
    uint32_t f4;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    BSFixedString_141c91120 str;
    CArgs_141c91120& operator=(const CArgs_141c91120& rhs) {
        f0 = rhs.f0; f4 = rhs.f4;
        b0 = rhs.b0; b1 = rhs.b1; b2 = rhs.b2; b3 = rhs.b3; b4 = rhs.b4; b5 = rhs.b5;
        str = rhs.str;
        return *this;
    }
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_141c91120** appDeadHead);
extern BSResource::StreamRequest_141c91120* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_141c91120** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_141c91120* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_141c91120*& arpDeadHead);

inline BSResource::BSFixedString_141c91120& BSResource::BSFixedString_141c91120::operator=(const BSResource::BSFixedString_141c91120& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c91120 {
    uint8_t pad00[0x10000];
    StreamRequest_141c91120 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_141c91120 aArgs[4096];
    LightLock_141c91120 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c91120* pBestNode;
    StreamRequest_141c91120* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c91120* PopBestRequest(CArgs_141c91120* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c91120
Entry_141c91120* Streamer_141c91120::PopBestRequest(CArgs_141c91120* apArgs) {
    Entry_141c91120* pResult = 0;
    StreamRequest_141c91120* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c91120 guard(kLock);
            StreamRequest_141c91120* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                const CArgs_141c91120& src = aArgs[(uint32_t)(pReq - aRequests)];
                apArgs->f0 = src.f0;
                apArgs->f4 = src.f4;
                apArgs->b0 = src.b0; apArgs->b1 = src.b1; apArgs->b2 = src.b2;
                apArgs->b3 = src.b3; apArgs->b4 = src.b4; apArgs->b5 = src.b5;
                apArgs->str = src.str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c91120* right = pReq->pRight;
                    StreamRequest_141c91120* cur = pReq;
                    StreamRequest_141c91120* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c91120* parent = (StreamRequest_141c91120*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c91120*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_141c91120** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c91120* oldHead = pDeadHead;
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
}   // namespace f4m_141c91120
