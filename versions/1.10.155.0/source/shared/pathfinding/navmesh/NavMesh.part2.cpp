#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"

// @f4 0x14073e2a0
// NavMesh::DeleteDoorPortalFromArray   navmesh.cpp:513
namespace f4m_14073e2b0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    void RemoveFast(unsigned index, unsigned count);
};

template <class T> class NiPointer;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H { public: NiPointer<T> get() const; };

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};



class ExtraNavMeshPortal : public BSExtraData
{
public:
    unsigned navMeshID; // inferred from comparison with iFormID
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData*, bool);
};

template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event> class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    char cNotifying;
};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR
{
    NiPoint3A rotation, position; // inferred transform fields
    class TESBoundObject* baseObject;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public: T* pPtr; };

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<struct BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<struct BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BSExtraData* GetExtraData(unsigned char) const;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
    struct LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};



template <class T, class H>
NiPointer<T> BSPointerHandle<T, H>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class TESChildCell { public: virtual ~TESChildCell(); };
class PathingDoor { public: BSPointerHandle<TESObjectREFR> QDoor() const; };
struct BSNavmeshTriangleDoorPortal
{
    PathingDoor* door; // names inferred from QDoor and GetDoorPortalArrayIndex
    unsigned short triangle;
};
struct BSNavmeshTriangle
{
    unsigned short vertices[3], edges[3]; // triangle corner and edge indices
    float uiUnknown0C; // meaning unknown
    unsigned flags;
    unsigned char uiUnknown14; // meaning unknown
};
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    int GetDoorPortalArrayIndex(unsigned short) const;
    BSTArray<struct BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<struct BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    void DeleteDoorPortalFromArray(unsigned int aiIndex);
};

// src: PC_PDB_2019 0x14073e2b0
void NavMesh::DeleteDoorPortalFromArray(unsigned int aiIndex)
{
    if (aiIndex >= DoorPortals.size)
        return;

    BSNavmeshTriangleDoorPortal* portal = &DoorPortals[aiIndex];
    unsigned short triangle = 0xffff;
    if (portal && portal->door) {
        triangle = portal->triangle;
        NiPointer<TESObjectREFR> spdoor = portal->door->QDoor().get();
        if (spdoor) {
            ExtraNavMeshPortal* extra = static_cast<ExtraNavMeshPortal*>(spdoor->GetExtraData(0x57));
            if (extra && extra->navMeshID == iFormID)
                spdoor->spExtraList.pPtr->RemoveExtra(extra, true);
        }
    }

    DoorPortals.RemoveFast(aiIndex, 1);
    if (triangle != 0xffff && GetDoorPortalArrayIndex(triangle) == -1)
        Triangles[triangle].flags &= ~0x400u;
}
}   // namespace f4m_14073e2b0

// @f4 0x14073e3e0
// NavMesh::UpdateNavMeshInfo   navmesh.cpp:3028
namespace f4m_14073e3f0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSNavmesh;
class BSPathingDoor;
class BSPathingCell;
class BSCompressedNavmeshBounds;
class NavMesh;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSIntrusivePointer {
    T* pointer;
};

class BSNavmeshInfo {
    unsigned int formID;
    NiPoint3 center;
    BSIntrusivePointer<BSPathingDoor>* doors;
    unsigned int* adjacentMeshIDs;
    BSTArray<unsigned int> adjacentDynamicMeshIDs;
    unsigned short doorCount;
    unsigned short adjacentMeshCount;
    float preferredTriangleRatio;
    BSNavmesh* mesh;
    BSCompressedNavmeshBounds* bounds;
    BSIntrusivePointer<BSPathingCell> cell;
    unsigned short nonPreferredAdjacentMeshCount;
    unsigned char flags;

public:
    bool IsIsolated() const
    {
        return doorCount == 0 && static_cast<unsigned short>(adjacentMeshCount + adjacentDynamicMeshIDs.size) == 0;
    }
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    NavMeshInfo();
    void CreateFromNavMesh(const NavMesh& mesh);
    void SetNavMesh(NavMesh* mesh);
};

class NavMeshInfoMap {
public:
    void AddNavMeshInfo(NavMeshInfo* info);
};

class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_f;

class NavMesh {
    unsigned char meshState[0x210];
    NavMeshInfo* meshInfo;

public:
    bool UpdateNavMeshInfo();
};

// src: PC_PDB_2019 0x14073e3f0
bool NavMesh::UpdateNavMeshInfo()
{
    if (!meshInfo) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(NavMeshInfo), 0, false);
        NavMeshInfo* info = storage ? new (storage) NavMeshInfo : nullptr;
        info->CreateFromNavMesh(*this);
        info->SetNavMesh(this);
        tes_f->GetNavMeshInfoMap()->AddNavMeshInfo(info);
        meshInfo = info;
    } else {
        meshInfo->CreateFromNavMesh(*this);
    }
    return !meshInfo->IsIsolated();
}
}   // namespace f4m_14073e3f0

// @f4 0x142a64710
// `dynamic initializer for 'bFixPortalEdgeindices''   navmesh.cpp:40
namespace f4m_142a64720 {
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);
}   // namespace f4m_142a64720

// @f4 0x142bbd870
// `dynamic atexit destructor for 'bFixPortalEdgeindices''
namespace f4m_142bbd880 {
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);
}   // namespace f4m_142bbd880

// @f4 0x142bbd8b0
// `anonymous namespace'::`dynamic atexit destructor for 'sNavMeshFactory''
namespace f4m_142bbd8c0 {
// Destroys the global ConcreteFormFactory<NavMesh, 76>: clears the factory slot of form type 76 (0x4c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bbd8c0 {
public:
    virtual ~FormFactoryBase_142bbd8c0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class NavMesh;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bbd8c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for NavMesh (form type 76).
extern ConcreteFormFactory<NavMesh, 76> sNavMeshFactory_f;

// Destroys the global factory at shutdown.
void destroy_sNavMeshFactory()
{
    sNavMeshFactory_f.ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory();
}
}   // namespace f4m_142bbd8c0
