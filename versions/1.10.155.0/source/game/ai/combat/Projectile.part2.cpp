#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "hkcdRay.h"
#include "hkAabb16.h"

// @f4 0x140fc87f0
// Projectile::ImpactData::FinishLoadGame   projectile.cpp:5043
namespace f4m_140fc8800 {
class NiAVObject;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) DeleteThis(); }
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual const char* GetFormEditorID() const;
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* GetCurrent3D() const;
    uint8_t pad08[0xc];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject kHandle;
    void IncRefCount() { kHandle.IncRefCount(); }
    void DecRefCount() { kHandle.DecRefCount(); }
};

class bhkNPCollisionObject : public NiRefObject {};
class NiNode : public NiRefObject {};
class BGSMaterialType;
class BGSLoadFormBuffer;

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& o)
    {
        T* pOld = m_pObject;
        if (pOld != o.m_pObject)
        {
            T* pNew = o.m_pObject;
            if (pNew) pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class U> class BSPointerHandle { public: U hHandle; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

struct bhkCollisionQueryResultHandle { uint64_t h; };

struct TraverseLambda
{
    void* pThis;
    short* pCount;
    NiPointer<bhkNPCollisionObject>* pFound;
};
void BSVisit_TraverseScenegraphNPCollision(NiAVObject* apObj, TraverseLambda& arFunctor);
void SaveGameWarning(const char* apFormat, ...);
extern const char DAT_142d58980[];

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollidee;
        uint32_t pad24;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        int eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        void FinishLoadGame(BGSLoadFormBuffer* __formal);
    };
};

// src: PC_PDB_2019 0x140fc8800
void Projectile::ImpactData::FinishLoadGame(BGSLoadFormBuffer* __formal)
{
    if (sTargetWorldObjectCount != 0 && sTargetWorldObjectIndex != -1)
    {
        NiPointer<TESObjectREFR> spcollidee;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
        if (spcollidee)
        {
            short scurrentWorldObjectCount = 0;
            NiPointer<bhkNPCollisionObject> spcolObjFound;
            TraverseLambda kFn = { this, &scurrentWorldObjectCount, &spcolObjFound };
            BSVisit_TraverseScenegraphNPCollision(spcollidee->GetCurrent3D(), kFn);
            if (sTargetWorldObjectCount != scurrentWorldObjectCount)
            {
            {
                uint32_t uiFormID = spcollidee->formID;
                SaveGameWarning(DAT_142d58980, spcollidee->GetFormEditorID(), uiFormID, sTargetWorldObjectCount, scurrentWorldObjectCount);
            }
            }
            else
            {
                spColObj = spcolObjFound;
            }
        }
    }
}
}   // namespace f4m_140fc8800

// @f4 0x140fc8970
// Projectile::ImpactData::FindClosestBone   projectile.cpp:5080
namespace f4m_140fc8980 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESFile;
struct TESFileContainer { TESFile** files; };

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& location, const NiPoint3& direction);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.uiHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

struct bhkCollisionQueryResultHandle
{
    uint64_t uiHandle;  // name is a guess
};

class bhkNPCollisionObject;
class BGSMaterialType;
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum COL_LAYER : int;

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR> hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;

        void FindClosestBone();
    };
};

// src: PC_PDB_2019 0x140fc8980
void Projectile::ImpactData::FindClosestBone()
{
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee)
    {
        Actor* actor = spcollidee->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : 0;
        if (actor && actor->TESObjectREFR::Get3D())
            spClosestBone = actor->GetClosestBone(kLocation, -kNormal);
    }
}
}   // namespace f4m_140fc8980

// @f4 0x140fc8a90
// Projectile::FindMatchingProjectileFunctor::operator()   projectile.cpp:248
namespace f4m_140fc8aa0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

template <class T_INTERFACE>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> >
{
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* QBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class ProjectileLaunchData
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    TESBoundObject* pProjectileBase;
    TESObjectREFR* pShooter;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int eCastingSource;
};

class Projectile : public TESObjectREFR
{
public:
    class FindMatchingProjectileFunctor
    {
    public:
        bool operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
                        const ProjectileLaunchData& arLaunchData) const;
    };

    // The shooter's handle (offset 0x1a8) and the casting source (offset 0x1d0) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QShooter() const { return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    int QCastingSource() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1d0); }
};

// src: PC_PDB_2019 0x140fc8aa0
bool Projectile::FindMatchingProjectileFunctor::operator()(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
    const ProjectileLaunchData& arLaunchData) const
{
    bool bMatch = false;
    if (aspProjectile.get())
    {
        NiPointer<TESObjectREFR> spshooter = GetReference(aspProjectile.get()->QShooter());
        bMatch = aspProjectile.get()->QBaseObject() == arLaunchData.pProjectileBase && spshooter == arLaunchData.pShooter &&
                 (arLaunchData.eCastingSource == 4 || aspProjectile.get()->QCastingSource() == arLaunchData.eCastingSource);
    }
    return bMatch;
}
}   // namespace f4m_140fc8aa0

// @f4 0x140fc8f90
// Projectile::Manager::Manager   projectile.cpp:320
namespace f4m_140fc8fa0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int);
extern void Projectile_PreCacheCollisionShapes();
class BSClonePools;
extern BSClonePools* BSClonePools_ctor(BSClonePools*);
extern BSClonePools DAT_145ad6fe0;
extern BSClonePools* DAT_1458d4bf0;
extern unsigned DAT_143727830;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

template<class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    void SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, count, sizeof(T));
    }
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class Projectile {
public:
    struct WobbleControl;
    class Manager;
};
extern Projectile::Manager* DAT_1458d32f0;
struct ManagerSingleton {
    ManagerSingleton(Projectile::Manager* manager) { DAT_1458d32f0 = manager; }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface;
template<class Interface> struct BSPointerHandleSmartPointer {
    void* value;
};
struct ProjectileBeginUpdateEvent;
struct ProjectileSpinLock : BSSpinLock {
    ProjectileSpinLock() { owningThread = 0; lockCount = 0; }
};
template<class Event>
struct BSTEventSource {
    ProjectileSpinLock lock;
    BSTArray<void*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
    BSTEventSource() : lock(), notifying(false) {}
};
class Projectile::Manager {
    ManagerSingleton singleton;
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > Handle;
    BSTArray<Handle> UnlimitedA, LimitedA, PendingA;
    ProjectileSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
public:
    Manager();
};
// src: PC_PDB_2019 0x140fc8fa0
Projectile::Manager::Manager() : singleton(this), ProjectileLock() {
    MemoryContext context(106);
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = BSClonePools_ctor(&DAT_145ad6fe0);
    Projectile_PreCacheCollisionShapes();
    LimitedA.SetAllocSize(DAT_143727830);
}
}   // namespace f4m_140fc8fa0

// @f4 0x140fc91e0
// Projectile::Manager::Add   projectile.cpp:354
namespace f4m_140fc91f0 {
class HandleManager;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class ActorCause;
class QueuedFile;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class BSMagicShaderParticles;
class TESObjectWEAP;
class TESObjectCELL;
class TESBoundObject;
class TESAmmo;
class TBO_InstanceData;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

class BSHandleRefObject : public NiRefObject {};
class NiAVObject;
template <class T>
class NiPointer
{
    T* m_pObject;
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct NiMatrix3
{
    NiPoint3A entry[3];  // Three rows of the rotation matrix.
};

struct NiTransform
{
    NiMatrix3 rotate;     // +00
    NiPoint3 translate;   // +30
    float scale;          // +3C
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle; // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

template <class Interface> class BSPointerHandleSmartPointer;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U> unsigned int Add(U);
};

class TESFile;
struct TESFileContainer { TESFile** files; };  // field name is a guess

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event&);
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    unsigned char cNotifying;                            // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    ExtraDataList* spExtraList;                  // +100 (a BSTSmartPointer in the source)
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1  // guess
    };
}

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0  // guess
    };
}

class BSSoundHandle
{
public:
    unsigned int uiID;     // +00 guess
    bool bAssumeSuccess;   // +04 guess
    unsigned char cState;  // +05 guess
};

class TESForm;
class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00 guess
    TBO_InstanceData* pInstanceData;  // +08 guess
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;  // guess
};

class Projectile : public TESObjectREFR
{
public:
    class Manager;
    struct ImpactData;
    class WobbleControl;
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    void* hMuzzleFlashDBHandle;                        // +1E8 (a model database handle in the source)
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
};

class ProjectileBeginUpdateEvent
{
public:
    Projectile* pProjectile; // name is a guess
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileHandleInterface;
typedef BSPointerHandleSmartPointer<ProjectileHandleInterface> ProjectileSmartPointer;

class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Add(Projectile* apProjectile);

    BSTArray<ProjectileSmartPointer> UnlimitedA;
    BSTArray<ProjectileSmartPointer> LimitedA;
    BSTArray<ProjectileSmartPointer> PendingA;
    BSSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
};

extern uint32_t BSUntypedPointerHandle_hNull;

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


// src: PC_PDB_2019 0x140fc91f0
void Projectile::Manager::Add(Projectile* apProjectile)
{
    MemoryContextScope kContext(0x6A);
    if (!apProjectile || !(apProjectile->m_uiRefCount & 0x3FF))
        return;

    BSPointerHandle<Projectile> created = ProjectileHandleInterface::CreateHandle(apProjectile);
    BSPointerHandle<Projectile> handle(created);
    if (handle.iHandle == BSUntypedPointerHandle_hNull)
        return;

    BSAutoLock<BSSpinLock> lock(ProjectileLock);
    if (static_cast<bool>((apProjectile->uiFlags >> 8) & 1))
    {
        UnlimitedA.Add(handle);
        ProjectileBeginUpdateEvent event = { apProjectile };
        ProjectileCreatedSource.Notify(event);
    }
    else
    {
        PendingA.Add(handle);
    }
}
}   // namespace f4m_140fc91f0

// @f4 0x140fc9730
// Projectile::Manager::ForceCleanup   projectile.cpp:545
namespace f4m_140fc9740 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // ConditionalRemove<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>, kept out of line (no spellable name in the map)
    void BSTArray_ConditionalRemove(const lambda_b505f105c4c5b4c01c8fd5c41f7cca49& aFunctor, bool abRemoveFast);
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR; only what is used here)
class TESObjectREFR
{
public:
    char cPad000[0xb8];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

// src: PC_PDB_2019 (BSTSingletonSDM<T, Op>: the singleton base; its byte is not read here)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ForceCleanup();

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
};

// The closure of the delete-and-remove lambda: captures this.  src: PC_PDB_2019 (<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>)
struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49
{
    Projectile::Manager* pThis;
};

// The closure of the pending-list lambda (no captures): marks projectiles that are gone or finished.
struct ShouldRemovePending
{
    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        abShouldDelete = !pProjectile || !pProjectile->pParentCell
                         || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                             && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)));
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fc9740
void Projectile::Manager::ForceCleanup()
{
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    ShouldRemovePending shouldRemove;
    PendingA.ConditionalRemove(shouldRemove, true);
    lambda_b505f105c4c5b4c01c8fd5c41f7cca49 deleteProjectileAndRemove = { this };
    LimitedA.BSTArray_ConditionalRemove(deleteProjectileAndRemove, false);
    UnlimitedA.BSTArray_ConditionalRemove(deleteProjectileAndRemove, true);
}
}   // namespace f4m_140fc9740

// @f4 0x140fc9990
// Projectile::Projectile   projectile.cpp:731
namespace f4m_140fc99a0 {
class TESForm {
public:
  virtual ~TESForm();
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  TESObjectREFR();
  char referenceData[0xb0];
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator &);
extern void BSTArrayBase_ctor(BSTArrayBase &);
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(count);
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
class __declspec(align(16)) NiTransform {
  float rotation[12], translation[3], scale;

public:
  NiTransform() : scale(1.0f) {}
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
  BSSoundHandle() : soundID(~0u), assumeSuccess(0), state(0) {}
};
class TBO_InstanceData;
class BGSObjectInstance {
  void *object, *instanceData;

public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo;
struct BGSEquipIndex {
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
  ~BGSEquipIndex() {}
};
class Projectile : public TESObjectREFR {
  struct ImpactData;
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  Projectile();
  virtual ~Projectile();
};
extern void NiTransform_MakeIdentity(NiTransform *);
extern void Projectile_Initialize(Projectile *);

// src: PC_PDB_2019 0x140fc99a0
Projectile::Projectile()
    : MovementDirection(NiPoint3_ZERO), Velocity(NiPoint3_ZERO), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(0), eCastingSource(4),
      pAVEffect(0), hMuzzleFlashDBHandle(0), pParticles(0), eTargetLimb(-1),
      pClonePoolKey(0), fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0),
      fDamage(0), fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0),
      pAmmoSource(0), fDistanceMoved(0), fMovementDelta(0), fScale(1.0f),
      uiFlags(0), bArtRequested(false), bAnimationsLoaded(false) {
  NiTransform_MakeIdentity(&kFollowOffset);
  Projectile_Initialize(this);
}
}   // namespace f4m_140fc99a0

// @f4 0x140fc9bb0
// Projectile::Projectile   projectile.cpp:782
namespace f4m_140fc9bc0 {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) NiTransform {
  char rotationAndTranslation[0x3c];
  float scale;
  NiTransform() : scale(1.0f) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct ImpactArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ImpactArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
template <class T> struct NiPointer {
  T *pointer;
  NiPointer() : pointer(0) {}
};
struct BSSoundHandle {
  unsigned id;
  unsigned short state;
  BSSoundHandle() : id(~0u), state(0) {}
};
class MagicItem;
class ProjectileLaunchData {
public:
  char trajectory[0x68];
  MagicItem *spell;
  int castingSource;
};
struct WeaponInstance;
extern void BGSObjectInstance_ctor(WeaponInstance *, void *, void *);
struct WeaponInstance {
  void *object;
  void *data;
  WeaponInstance() { BGSObjectInstance_ctor(this, 0, 0); }
};
class Projectile;
extern void Projectile_InitializeFromLaunch(Projectile *, const ProjectileLaunchData &);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

class Projectile : public TESObjectREFR {
public:
  Projectile(const ProjectileLaunchData &arData);
  virtual ~Projectile();
  ImpactArray ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<void> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<void> spLight, spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  void *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  void *pAVEffect;
  NiPointer<void> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<void> spMuzzleFlashArt;
  void *pParticles;
  int eTargetLimb;
  void *spTargetLimbObj, *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  WeaponInstance WeaponSource;
  void *pAmmoSource;
  struct BGSEquipIndex {
    unsigned index;
    BGSEquipIndex(unsigned i = ~0u) : index(i) {}
  };
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;
};

// src: PC_PDB_2019 0x140fc9bc0
Projectile::Projectile(const ProjectileLaunchData &arData)
    : spCollisionObject(), spDroppedRefr(), MovementDirection(NiPoint3_ZERO),
      Velocity(NiPoint3_ZERO), spLight(), spActorCause(), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(arData.spell),
      eCastingSource(arData.castingSource), pAVEffect(0),
      spProjectileDBFiles(), hMuzzleFlashDBHandle(0), spMuzzleFlashArt(),
      pParticles(0), eTargetLimb(-1), spTargetLimbObj(0), pClonePoolKey(0),
      fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0), fDamage(0),
      fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0), pAmmoSource(0) {
  fDistanceMoved = 0;
  fMovementDelta = 0;
  fScale = 1.0f;
  uiFlags = 0;
  bArtRequested = bAnimationsLoaded = false;
  Projectile_InitializeFromLaunch(this, arData);
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), false);
}
}   // namespace f4m_140fc9bc0

// @f4 0x140fcab30
// Projectile::SpawnProjectileInInventory   projectile.cpp:1230
namespace f4m_140fcab40 {
class BGSExplosion;
class TESObjectCELL;
class Actor;
class ActorCause;
class BGSLocation;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSDialogueBranch;
class TESObjectWEAP;

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> inline T *AllocateObject(size_t alignment) {
  return static_cast<T *>(MemoryManager::Instance().Allocate(
      sizeof(T), static_cast<unsigned>(alignment), alignment != 0));
}
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = pInstanceData;
    if (instance && !_InterlockedDecrement(&instance->uiRefCount))
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
struct BGSProjectileData {
  unsigned iFlags;
  char projectileProperties[0x24];
  BGSExplosion *pExplosionType;
};
class BGSProjectile : public TESForm {
public:
  char modelAndComponents[0xc0 - 0x20];
  BGSProjectileData Data;
};
class BSHandleRefObject : public NiRefObject {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *) throw();
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char rotation[0x10];
  NiPoint3 location;
  void SetLocationOnReference(const NiPoint3 &) throw();
};
class Actor : public TESObjectREFR {};
class ActorCause {
public:
  ActorCause(Actor *) throw();
  char causeData[0x18];
};
class TESObjectCELL {
public:
  void AddReference(TESObjectREFR *, bool) throw();
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
extern ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR *) throw();
extern ObjectRefHandle BSUntypedPointerHandle_hNull;
extern NiPoint3 NiPoint3_ZERO;
extern float DAT_143727980;
class ProjectileLaunchData {
public:
  ProjectileLaunchData() throw();
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  class CombatController *shooterCombatController;
  BGSObjectInstanceT<TESObjectWEAP> fromWeapon;
  class TESAmmo *fromAmmo;
  unsigned equipIndex;
  float zAngle, xAngle, yAngle;
  TESObjectREFR *homingTarget;
  TESObjectCELL *parentCell;
  class MagicItem *spell;
  int castingSource;
  class AlchemyItem *poison;
  int area;
  float power, scale, coneOfFireRadiusMult;
  int targetLimb;
  bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin,
      deferInitialization, tracer, forceConeOfFire, intentionalMiss, allow3D,
      penetrates, ignoreNearCollisions;
};

class Projectile : public TESObjectREFR {
public:
  char projectileState[0x1ac - 0xe0];
  ObjectRefHandle hDesiredTarget;
  char sound[0x10];
  BGSExplosion *pExplosion;
  char ballistics[0x230 - 0x1c8];
  float fExplosionTimer;
  char impactState[0x260 - 0x234];
  unsigned __int64 uiFlags;
  void Initialize() throw();
  static Projectile *
  SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *,
                             const BGSObjectInstanceT<TESObjectWEAP> &);
};
class GrenadeProjectile : public Projectile {
public:
  char grenadeState[0x280 - 0x268];
  GrenadeProjectile(const ProjectileLaunchData &) throw();
};

// src: PC_PDB_2019 0x140fcab40
Projectile *Projectile::SpawnProjectileInInventory(
    BGSProjectile *apProjectileBase, TESObjectREFR *apShooter,
    TESObjectREFR *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arFromWeapon) {
  MemoryContext context(0x6a);
  Projectile *projectile = 0;
  if (apProjectileBase &&
      (apProjectileBase->Data.iFlags & 0x7f0000) == 0x20000) {
    {
      ProjectileLaunchData data;
      data.projectileBase = apProjectileBase;
      data.shooter = apShooter;
      data.fromWeapon = arFromWeapon;
      data.origin.x = NiPoint3_ZERO.x;
      data.origin.y = NiPoint3_ZERO.y;
      data.origin.z = NiPoint3_ZERO.z;
      data.zAngle = data.xAngle = 0.0f;
      void *memory = AllocateObject<GrenadeProjectile>(16);
      projectile = memory ? ::new (memory) GrenadeProjectile(data) : 0;
    }
    if (projectile) {
      if (apShooter) {
        Actor *actor =
            apShooter->cFormType == 0x41 ? static_cast<Actor *>(apShooter) : 0;
        if (actor) {
          void *memory = AllocateObject<ActorCause>(0);
          projectile->SetActorCause(memory ? ::new (memory) ActorCause(actor)
                                           : 0);
        }
      }
      projectile->uiFlags |= 0x8502;
      if (apTarget && !(apTarget->m_uiRefCount & 0x3ff))
        projectile->hDesiredTarget = BSUntypedPointerHandle_hNull;
      else {
        ObjectRefHandle target = BSPointerHandleManagerInterface_CreateHandle(apTarget);
        projectile->hDesiredTarget = target;
      }
      projectile->Initialize();
      projectile->pExplosion = apProjectileBase->Data.pExplosionType;
      apTarget->parentCell->AddReference(projectile, false);
      projectile->SetLocationOnReference(apTarget->location);
      projectile->fExplosionTimer = DAT_143727980;
    }
  }
  return projectile;
}
}   // namespace f4m_140fcab40

// @f4 0x140fcb6c0
// Projectile::Initialize   projectile.cpp:1375
namespace f4m_140fcb6d0 {
class IntrusiveSharedObject : public NiRefObject {};

class NiAVObject : public IntrusiveSharedObject {};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool abTestScenegraph, bool abDefer);
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject);
    IntrusiveSharedObject* pObject;
};

class BGSBodyPart {
public:
    char data[8];
    BSFixedString targetName;
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x12];
    unsigned char formType;
    char formData2[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod1();
    virtual void RefMethod2();
    virtual void RefMethod3();
    virtual void RefMethod4();
    virtual void RefMethod5();
    virtual void RefMethod6();
    virtual void RefMethod7();
    virtual void RefMethod8();
    virtual void RefMethod9();
    virtual void RefMethod10();
    virtual void RefMethod11();
    virtual void RefMethod12();
    virtual void RefMethod13();
    virtual void RefMethod14();
    virtual void RefMethod15();
    virtual void RefMethod16();
    virtual void RefMethod17();
    virtual void RefMethod18();
    virtual void RefMethod19();
    virtual void RefMethod20();
    virtual void RefMethod21();
    virtual void RefMethod22();
    virtual void RefMethod23();
    virtual void RefMethod24();
    virtual void RefMethod25();
    virtual void RefMethod26();
    virtual void RefMethod27();
    virtual void RefMethod28();
    virtual void RefMethod29();
    virtual void RefMethod30();
    virtual void RefMethod31();
    virtual void RefMethod32();
    virtual void RefMethod33();
    virtual void RefMethod34();
    virtual void RefMethod35();
    virtual void RefMethod36();
    virtual void RefMethod37();
    virtual void RefMethod38();
    virtual void RefMethod39();
    virtual void RefMethod40();
    virtual void RefMethod41();
    virtual void RefMethod42();
    virtual void RefMethod43();
    virtual void RefMethod44();
    virtual void RefMethod45();
    virtual void RefMethod46();
    virtual void RefMethod47();
    virtual void RefMethod48();
    virtual void RefMethod49();
    virtual void RefMethod50();
    virtual void RefMethod51();
    virtual void RefMethod52();
    virtual void RefMethod53();
    virtual void RefMethod54();
    virtual void RefMethod55();
    virtual void RefMethod56();
    virtual void RefMethod57();
    virtual void RefMethod58();
    virtual void RefMethod59();
    virtual void RefMethod60();
    virtual void RefMethod61();
    virtual void RefMethod62();
    virtual void RefMethod63();
    virtual void RefMethod64();
    virtual void RefMethod65();
    virtual void RefMethod66();
    virtual void RefMethod67();
    virtual void RefMethod68();
    virtual void RefMethod69();
    virtual void RefMethod70();
    virtual void RefMethod71();
    virtual void RefMethod72();
    virtual void RefMethod73();
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void RefMethod97();
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual NiAVObject* Get3D() const;
    char refData[0x110 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned*, SmartPtr_14000ac90&);
struct SmartPtr_14000ac90 {
    TESObjectREFR* p;
    __forceinline SmartPtr_14000ac90(unsigned ahHandle) : p(0) { ResolveHandle_14000ac90(&ahHandle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle_14000ac90(const unsigned* ahHandle, SmartPtr_14000ac90& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class Projectile : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Projectile* apProjectile);
    };
    virtual void ProjMethod141();
    virtual void ProjMethod142();
    virtual void ProjMethod143();
    virtual void ProjMethod144();
    virtual void ProjMethod145();
    virtual void ProjMethod146();
    virtual void ProjMethod147();
    virtual void ProjMethod148();
    virtual void ProjMethod149();
    virtual void ProjMethod150();
    virtual void ProjMethod151();
    virtual void ProjMethod152();
    virtual void ProjMethod153();
    virtual void ProjMethod154();
    virtual void ProjMethod155();
    virtual void ProjMethod156();
    virtual void ProjMethod157();
    virtual void ProjMethod158();
    virtual void ProjMethod159();
    virtual void ProjMethod160();
    virtual void ProjMethod161();
    virtual void ProjMethod162();
    virtual void ProjMethod163();
    virtual void ProjMethod164();
    virtual void ProjMethod165();
    virtual void ProjMethod166();
    virtual void ProjMethod167();
    virtual void ProjMethod168();
    virtual void ProjMethod169();
    virtual void ProjMethod170();
    virtual void ProjMethod171();
    virtual void ProjMethod172();
    virtual void ProjMethod173();
    virtual void ProjMethod174();
    virtual void ProjMethod175();
    virtual void ProjMethod176();
    virtual void ProjMethod177();
    virtual void ProjMethod178();
    virtual void ProjMethod179();
    virtual void ProjMethod180();
    virtual void ProjMethod181();
    virtual void ProjMethod182();
    virtual void ProjMethod183();
    virtual void ProjMethod184();
    virtual void ProjMethod185();
    virtual void ProjMethod186();
    virtual void ProjMethod187();
    virtual void ProjMethod188();
    virtual void ProjMethod189();
    virtual void ProjMethod190();
    virtual void ProjMethod191();
    virtual void ProjMethod192();
    virtual void ProjMethod193();
    virtual void ProjMethod194();
    virtual void ProjMethod195();
    virtual void ProjMethod196();
    virtual void ProjMethod197();
    virtual void ProjMethod198();
    virtual void ProjMethod199();
    virtual void ProjMethod200();
    virtual void ProjMethod201();
    virtual void ProjMethod202();
    virtual void ProjMethod203();
    virtual void ProjMethod204();
    virtual void ProjMethod205();
    virtual void ProjMethod206();
    virtual void ProjMethod207();
    virtual void ProjMethod208();
    virtual void ProjMethod209();
    virtual void ProjMethod210();
    virtual void ProjMethod211();
    virtual void ProjMethod212();
    virtual void ProjMethod213();
    virtual void ProjMethod214();
    virtual void ProjMethod215();
    virtual void ProjMethod216();
    virtual void ProjMethod217();
    virtual void ProjMethod218();
    virtual void ProjMethod219();
    virtual void ProjMethod220();
    virtual void ProjMethod221();
    virtual void ProjMethod222();
    virtual void ProjMethod223();
    virtual void ProjMethod224();
    virtual void ProjMethod225();
    virtual void ProjMethod226();
    char projData1[0x1ac - 0x110];
    unsigned hDesiredTarget;
    char projData2[0x200 - 0x1b0];
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    char projData3[4];
    IntrusiveObjectPtr spTargetLimbObj;
    char projData4[0x260 - 0x210];
    unsigned long long uiFlags;
    bool flag(unsigned n) const { return static_cast<unsigned char>(uiFlags >> n) & 1; }
    void Initialize();
private:
    void RequestArt();
protected:
    bool Check3DLoaded();
};

extern Projectile::Manager* DAT_1458d32f0;

// src: PC_PDB_2019 0x140fcb6d0
void Projectile::Initialize()
{
    SmartPtr_14000ac90 sptarget(hDesiredTarget);
    if (sptarget.p && eTargetLimb != BGSBodyPartDefs::LIMB_NONE) {
        Actor* pActor = sptarget.p->formType == 0x41 ? static_cast<Actor*>(sptarget.p) : 0;
        BGSBodyPartData* pData = pActor ? pActor->GetBodyPartData() : 0;
        NiAVObject* sp3D = sptarget.p->Get3D();
        if (sp3D)
            sp3D->IncRefCount();
        if (pActor && pData && sp3D) {
            BGSBodyPart* pPart = pData->GetBodyPart(eTargetLimb);
            if (pPart)
                spTargetLimbObj = BSUtilities::GetObjectByName(sp3D, pPart->targetName, true, true);
        }
        if (sp3D)
            sp3D->DecRefCount();
    }
    ProjMethod226();
    if (!flag(16)) {
        RequestArt();
        if (flag(0))
            Check3DLoaded();
        DAT_1458d32f0->Add(this);
        uiFlags |= 0x10000;
    }
}
}   // namespace f4m_140fcb6d0

// @f4 0x140fcba20
// Projectile::InitHavok   projectile.cpp:1728
namespace f4m_140fcba30 {
extern __declspec(thread) unsigned etMemContextS; // thread memory context

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

class hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
  explicit hknpBodyQualityId(int value)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value)
      : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
  static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { PROJECTILE_BODY_FLAG = 0x100 };

struct hknpBodyCinfo {
  hknpBodyCinfo();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial();
  void synchronizeFlags();

  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  char materialState[0x3f];
};

class hknpMotionCinfo {
public:
  unsigned short m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo();
  void initializeAsKeyFramed(const hknpBodyCinfo *, int);
};
extern void *op_new(size_t) throw();
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();

  hkArray<hknpMaterial> m_materials;
  hkArray<char> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};

class bhkPhysicsSystem {
public:
  void *operator new(size_t size) throw() { return op_new(size); }
  bhkPhysicsSystem(hknpPhysicsSystemData &data);
  char systemState[0x28];
};

class bhkWorld;
class NiAVObject;
class TESObjectCELL;
class BGSProjectile;
class bhkNPCollisionObject {
public:
  struct Methods {
    void *destroy;
    void (*DeleteThis)(bhkNPCollisionObject *);
    void *objectMethods[38];
    void (*SetSceneObject)(bhkNPCollisionObject *, NiAVObject *);
    void *bodyMethods[4];
    void (*CreateInstance)(bhkNPCollisionObject *, bhkWorld *);
    void (*SetWorld)(bhkNPCollisionObject *, bhkWorld *);
  } *methods;
  long refCount;
  NiAVObject *sceneObject;
  char collisionState[0x30 - 0x18];
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  static void *operator new(size_t n) throw() { return op_new(n); }
  bhkNPCollisionObjectUnlinked(unsigned, bhkPhysicsSystem &);
};
class Projectile;
struct ProjectileMethods {
  void *baseMethods[140];
  NiAVObject *(*Get3D)(Projectile *);
  void *referenceMethods[60];
  bool (*IsBeamProjectile)(Projectile *);
  void *projectileMethods[22];
  unsigned (*GetCollisionGroup)(Projectile *);
  hknpShape *(*GetCollisionShape)(Projectile *);
};
struct Projectile3DState {
  char data[0x20];
  unsigned short flags;
};
class Projectile {
public:
  ProjectileMethods *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *parentCell;
  char transform[0x10];
  NiPoint3 location;
  BGSProjectile *objectReference;
  void *extraData;
  Projectile3DState *loadedData;
  char runtimeState[0x170 - 0xf8];
  bhkNPCollisionObject *spCollisionObject;
  bool PhysicsInitialized() const {
    if (!loadedData)
      return false;
    return (loadedData->flags & 1) != 0;
  }
  void InitHavok();
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void bhkUtilFunctions_RemoveHavokFromSceneGraph(NiAVObject *);
extern int BGSProjectile_GetCollisionLayer(const BGSProjectile *);
extern void hkReferencedObject_removeReference(const hkReferencedObject *);
extern void *NiPointer_op_assign(void *, bhkNPCollisionObject *);
extern void Projectile_HandleNew3D(Projectile *, NiAVObject *);
struct bhkIAddToWorld;
extern bool bhkWorld_AddObjects(bhkWorld *, NiAVObject *, bool, bool, unsigned, bool,
                          const bhkIAddToWorld *);
extern bool bhkNPCollisionObject_HasInstance(const bhkNPCollisionObject *);
extern void Projectile_Kill(Projectile *);
extern void Projectile_SetPosition(Projectile *, const NiPoint3 &);
// src: PC_PDB_2019 0x140fcba30
void Projectile::InitHavok() {
  if (PhysicsInitialized() || !parentCell)
    return;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
  if (!world || methods->IsBeamProjectile(this))
    return;
  NiAVObject *object = methods->Get3D(this);
  unsigned group = methods->GetCollisionGroup(this);
  if (!spCollisionObject) {
    bhkUtilFunctions_RemoveHavokFromSceneGraph(object);
    hknpShape *shape = methods->GetCollisionShape(this);
    hknpPhysicsSystemData *data = new hknpPhysicsSystemData;
    hknpBodyCinfo &body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = BGSProjectile_GetCollisionLayer(objectReference) | (group << 16);
    body.m_shape = shape;
    body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
    body.m_flags.orWith(PROJECTILE_BODY_FLAG);
    hknpMotionCinfo &motion = data->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    data->m_materials.expandOne();
    data->m_referencedObjects.pushBack(shape);
    bhkPhysicsSystem *system = new bhkPhysicsSystem(*data);
    hkReferencedObject_removeReference(data);
    {
      MemoryContextScope context(65);
      NiPointer_op_assign(&spCollisionObject,
                    new bhkNPCollisionObjectUnlinked(0, *system));
      spCollisionObject->methods->SetSceneObject(spCollisionObject, object);
      spCollisionObject->methods->CreateInstance(spCollisionObject, world);
      spCollisionObject->methods->SetWorld(spCollisionObject, world);
    }
    Projectile_HandleNew3D(this, object);
  }
  if (object != spCollisionObject->sceneObject) {
    Projectile_HandleNew3D(this, object);
    bhkWorld_AddObjects(world, object, true, false, group, false, 0);
  }
  if (!bhkNPCollisionObject_HasInstance(spCollisionObject)) {
    bhkNPCollisionObject *old = spCollisionObject;
    if (old) {
      spCollisionObject = 0;
      if (!_InterlockedDecrement(&old->refCount))
        old->methods->DeleteThis(old);
    }
    Projectile_Kill(this);
  }
  Projectile_SetPosition(this, location);
  if (loadedData)
    loadedData->flags |= 1;
}
}   // namespace f4m_140fcba30

// @f4 0x140fcbef0
// Projectile::Load3D   projectile.cpp:5214
#pragma push_macro("VSLOT")
namespace f4m_140fcbf00 {
class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                // 00
    void* pCamera;              // 08 NiCamera*
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    void NiAVObject_Update(NiUpdateData& arData);   // NiAVObject::Update
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* TESObjectCELL_GetbhkWorld();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205)
    virtual void VirtualSlot206(NiAVObject* apObject3D);   // slot 206 (+0x670)
    virtual NiAVObject* Load3D(bool abBackgroundLoading);

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* parentCell;   // B8
};

class Projectile : public TESObjectREFR
{
public:
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
};

// src: PC_PDB_2019 0x140fcbf00
NiAVObject* Projectile::Load3D(bool abBackgroundLoading)
{
    NiAVObject* p3D = TESObjectREFR::Load3D(abBackgroundLoading);
    if (p3D)
    {
        VirtualSlot206(p3D);
        if (parentCell)
        {
            bhkWorldLock lock(parentCell->TESObjectCELL_GetbhkWorld(), bhkWorldLock::kWrite);
            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::KEYFRAMED, true, false, true);
        }
        NiUpdateData data;
        p3D->NiAVObject_Update(data);
    }
    return p3D;
}
}   // namespace f4m_140fcbf00
#pragma pop_macro("VSLOT")

// @f4 0x140fcc000
// Projectile::Set3D   projectile.cpp:5239
namespace f4m_140fcc010 {
class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }

    volatile long m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiAVObject : public NiRefObject {
public:
    NiNode* GetParent() const { return m_pkParent; }

    char pad10[0x18];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30();
    virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58();
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0(); virtual void VA8();
    virtual void VB0(); virtual void VB8(); virtual void VC0(); virtual void VC8(); virtual void VD0();
    virtual void VD8(); virtual void VE0(); virtual void VE8(); virtual void VF0(); virtual void VF8();
    virtual void V100(); virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140(); virtual void V148();
    virtual void V150(); virtual void V158(); virtual void V160(); virtual void V168(); virtual void V170();
    virtual void V178(); virtual void V180(); virtual void V188(); virtual void V190(); virtual void V198();
    virtual void V1A0(); virtual void V1A8(); virtual void V1B0(); virtual void V1B8(); virtual void V1C0();
    virtual void V1C8(); virtual void V1D0(); virtual void V1D8(); virtual void V1E0();
    virtual void DetachChild(NiAVObject* apChild);   // 0x1e8
};

class NiLight : public NiAVObject {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSClonePools {
public:
    void ReleaseClone(NiAVObject* apKey, NiAVObject* apClone);
};

extern BSClonePools* DAT_1458d4bf0;

class TESObjectREFR {
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    void ResetAnimation();
};

class Projectile : public TESObjectREFR {
public:
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

    char pad08[0x198 - 8];
    NiPointer<NiLight> spLight;          // 0x198
    char pad1a0[0x210 - 0x1a0];
    NiAVObject* pClonePoolKey;           // 0x210
    char pad218[0x260 - 0x218];
    uint64_t uiFlags;                    // 0x260
};

// src: PC_PDB_2019 0x140fcc010
void Projectile::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
    NiPointer<NiAVObject> spOld3D = Get3D();
    if (pClonePoolKey && spOld3D) {
        ResetAnimation();
        NiNode* pParent = spLight ? spLight->GetParent() : 0;
        if (pParent)
            pParent->DetachChild(spLight);
    }
    if (!apObject)
        uiFlags &= ~0x100ui64;
    TESObjectREFR::Set3D(apObject, abQueue3DTasks);
    if (pClonePoolKey && spOld3D && DAT_1458d4bf0) {
        DAT_1458d4bf0->ReleaseClone(pClonePoolKey, spOld3D);
        pClonePoolKey = 0;
    }
}
}   // namespace f4m_140fcc010

// @f4 0x140fcda90
// Projectile::LoadGame   projectile.cpp:4364
namespace f4m_140fcdaa0 {
class BGSLoadFormBuffer;
class NiAVObject;

class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void LoadGame(BGSLoadFormBuffer *);
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void Reserved68();
  virtual void Reserved69();
  virtual void Reserved70();
  virtual void Reserved71();
  virtual void Reserved72();
  virtual void Reserved73();
  virtual void Reserved74();
  virtual void Reserved75();
  virtual void Reserved76();
  virtual void Reserved77();
  virtual void Reserved78();
  virtual void Reserved79();
  virtual void Reserved80();
  virtual void Reserved81();
  virtual void Reserved82();
  virtual void Reserved83();
  virtual void Reserved84();
  virtual void Reserved85();
  virtual void Reserved86();
  virtual void Reserved87();
  virtual void Reserved88();
  virtual void Reserved89();
  virtual void Reserved90();
  virtual void Reserved91();
  virtual void Reserved92();
  virtual void Reserved93();
  virtual void Reserved94();
  virtual void Reserved95();
  virtual void Reserved96();
  virtual void Reserved97();
  virtual void Reserved98();
  virtual void Reserved99();
  virtual void Reserved100();
  virtual void Reserved101();
  virtual void Reserved102();
  virtual void Reserved103();
  virtual void Reserved104();
  virtual void Reserved105();
  virtual void Reserved106();
  virtual void Reserved107();
  virtual void Reserved108();
  virtual void Reserved109();
  virtual void Reserved110();
  virtual void Reserved111();
  virtual void Reserved112();
  virtual void Reserved113();
  virtual void Reserved114();
  virtual void Reserved115();
  virtual void Reserved116();
  virtual void Reserved117();
  virtual void Reserved118();
  virtual void Reserved119();
  virtual void Reserved120();
  virtual void Reserved121();
  virtual void Reserved122();
  virtual void Reserved123();
  virtual void Reserved124();
  virtual void Reserved125();
  virtual void Reserved126();
  virtual void Reserved127();
  virtual void Reserved128();
  virtual void Reserved129();
  virtual void Reserved130();
  virtual void Reserved131();
  virtual void Reserved132();
  virtual void Reserved133();
  virtual void Reserved134();
  virtual void Reserved135();
  virtual void Reserved136();
  virtual void Reserved137();
  virtual void Reserved138();
  virtual void Reserved139();
  virtual NiAVObject *Get3D() const;
  char referenceData[0xb0];
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};
class NiMatrix3 { float row[3][4]; };
class __declspec(align(16)) NiTransform {
public:
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
template <class T> struct NiPointer {
  T *ptr;
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
};
class BGSObjectInstance {
  void *object, *instanceData;
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause { public: char causeData[20]; long refCount; };
class BGSExplosion : public TESForm {};
class MagicItem : public TESForm {};
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo : public TESForm {};
struct BGSEquipIndex {
  unsigned index;
};
class Projectile : public TESObjectREFR {
  class ImpactData {
  public:
    NiPoint3 location, normal;
    void *impactDecalQuery;
    unsigned collidee;
    void *colObj, *materialType;
    int damageLimb, collisionLayer;
    void *closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short targetWorldObjectCount, targetWorldObjectIndex;
    bool processed, spellCast, effectSpawned, backface;
  };
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  virtual ~Projectile();
};
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern void TESObjectREFR_LoadGame(TESObjectREFR *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void * apData, unsigned int auiSize, unsigned int auiElementSize);
extern void BGSObjectInstance_LoadGame(BGSObjectInstance *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, unsigned int & aiFormID);
extern class TESForm * TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void BGSEquipIndex_LoadGame(BGSEquipIndex *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID_2(BGSLoadGameBuffer *self, void * arhHandle);
extern void BGSLoadGameBuffer_LoadData(BGSLoadGameBuffer *self, class NiMatrix3 * apData, unsigned int auiSize);
extern class ActorCause * ActorCause_GetActorCauseByID(int aiActorCauseID);
extern void ActorCause_DecRefCount(ActorCause *self);
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self);
extern bool BSTArray_SetSize(void *self, unsigned int aiNewSize);
extern void Projectile_ImpactData_LoadGame(void *self, class BGSLoadFormBuffer * apLoadGameBuffer);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
template<class T> inline void ReadScalar(BGSLoadGameBuffer *buffer, T &value) {
    BGSLoadGameBuffer_LoadDataEndian(buffer, &value, sizeof(value), sizeof(value));
}
template<class T> inline T *ReadForm(BGSLoadGameBuffer *buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, id);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}

// src: PC_PDB_2019 0x140fcdaa0
void Projectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MemoryContext context(0x6a);
    TESObjectREFR_LoadGame(this, apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, uiFlags);
    ReadScalar(apLoadGameBuffer, fPower);
    ReadScalar(apLoadGameBuffer, fRange);
    ReadScalar(apLoadGameBuffer, fSpeedMult);
    ReadScalar(apLoadGameBuffer, fAge);
    ReadScalar(apLoadGameBuffer, fDamage);
    ReadScalar(apLoadGameBuffer, fAlpha);
    ReadScalar(apLoadGameBuffer, fExplosionTimer);
    ReadScalar(apLoadGameBuffer, fBlinkTimer);

    BGSObjectInstance_LoadGame(&WeaponSource, apLoadGameBuffer);
    pAmmoSource = ReadForm<TESAmmo>(apLoadGameBuffer);
    BGSEquipIndex_LoadGame(&EquipIndex, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_2(apLoadGameBuffer, &hShooter);
    BGSLoadGameBuffer_LoadFormID_2(apLoadGameBuffer, &hDesiredTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &MovementDirection, sizeof(MovementDirection), sizeof(float));
    ReadScalar(apLoadGameBuffer, fDistanceMoved);
    BGSLoadGameBuffer_LoadData(apLoadGameBuffer, &kFollowOffset.rotation, sizeof(NiMatrix3));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &kFollowOffset.translation, sizeof(NiPoint3), sizeof(float));
    ReadScalar(apLoadGameBuffer, kFollowOffset.scale);
    int iactorCauseID = -1;
    ReadScalar(apLoadGameBuffer, iactorCauseID);
    ActorCause *cause = ActorCause_GetActorCauseByID(iactorCauseID);
    ActorCause *previous = spActorCause.ptr;
    if (previous != cause) {
        if (cause) _InterlockedIncrement(&cause->refCount);
        spActorCause.ptr = cause;
        if (previous) ActorCause_DecRefCount(previous);
    }
    bool resetProcessed = !Get3D();
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize(&ImpactsA, count);
    for (unsigned i = 0; i < count; ++i) {
        ImpactData &impact = static_cast<ImpactData *>(ImpactsA.allocator.data)[i];
        Projectile_ImpactData_LoadGame(&impact, apLoadGameBuffer);
        if (resetProcessed) impact.processed = false;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Velocity, sizeof(Velocity), sizeof(float));
    pExplosion = ReadForm<BGSExplosion>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, fScale);
    pSpell = ReadForm<MagicItem>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, eCastingSource);
    ReadScalar(apLoadGameBuffer, eTargetLimb);
    TESObjectREFR *dropped = ReadForm<TESObjectREFR>(apLoadGameBuffer);
    TESObjectREFR *old = spDroppedRefr.ptr;
    if (old != dropped) {
        if (dropped) _InterlockedIncrement(&dropped->refCount);
        spDroppedRefr.ptr = dropped;
        if (old) {
            BSHandleRefObject *ref = old;
            unsigned remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if (!(remaining & 0x3ff)) ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140fcdaa0

// @f4 0x140fce020
// Projectile::Revert   projectile.cpp:4455
namespace f4m_140fce030 {
extern "C" __declspec(thread) int etMemContextS;
extern const NiPoint3 NiPoint3_ZERO;

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

class MemoryContextScope
{
public:
    explicit MemoryContextScope(int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = previous;
    }

private:
    int previous;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    char referenceData[0xe0];
};

template <class T>
class NiPointer
{
public:
    void Reset()
    {
        T* object = m_pObject;
        if (object)
        {
            m_pObject = nullptr;
            object->DecRefCount();
        }
    }

private:
    T* m_pObject;
};

class NiLight : public NiRefObject {};

class ActorCause
{
public:
    void DecRefCount();
};

class NiTransform
{
public:
    void MakeIdentity();

private:
    float rotation[3][3];
    NiPoint3 translation;
    float scale;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& source);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = pInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }

private:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData) {}
};

template <class T>
struct BSPointerHandle
{
    uint32_t handle;
};

extern "C" const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

class BSMagicShaderParticles
{
public:
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BGSExplosion;
class MagicItem;
class EffectSetting;
class NiAVObject;
class TESAmmo;

namespace MagicSystem
{
    enum CastingSource { kOther = 4 };
}

class Projectile : public TESObjectREFR
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void RemoveImpacts();

private:
    char impactData[0x20];
    NiTransform kFollowOffset;
    char followData[0x14];
    NiPointer<TESObjectREFR> spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiPointer<NiLight> spLight;
    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<TESObjectREFR> hShooter;
    BSPointerHandle<TESObjectREFR> hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    char projectileArt[0x18];
    BSMagicShaderParticles* pParticles;
    char targetLimb[0x10];
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    char equipIndex[4];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

// src: PC_PDB_2019 0x140fce030
void Projectile::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope context(0x6a);

    TESObjectREFR::Revert(apLoadGameBuffer);
    RemoveImpacts();

    fPower = 1.0f;
    fSpeedMult = 1.0f;
    fRange = 0.0f;
    fAlpha = 1.0f;
    uiFlags = 0;
    fAge = 0.0f;
    fDamage = 0.0f;
    fDistanceMoved = 0.0f;
    Velocity.x = NiPoint3_ZERO.x;
    Velocity.y = NiPoint3_ZERO.y;
    Velocity.z = NiPoint3_ZERO.z;
    Assign(MovementDirection, Velocity);

    WeaponSource = BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr);
    pAmmoSource = nullptr;
    hShooter = BSUntypedPointerHandle_hNull;
    hDesiredTarget = BSUntypedPointerHandle_hNull;
    spLight.Reset();
    spActorCause.Reset();

    fExplosionTimer = FLT_MAX;
    fBlinkTimer = 0.0f;
    kFollowOffset.MakeIdentity();

    pSpell = nullptr;
    eCastingSource = MagicSystem::kOther;
    pExplosion = nullptr;
    pAVEffect = nullptr;
    if (pParticles)
    {
        delete pParticles;
        pParticles = nullptr;
    }

    fScale = 1.0f;
    spDroppedRefr.Reset();
    pClonePoolKey = nullptr;
}
}   // namespace f4m_140fce030

// @f4 0x140fcf680
// Projectile::GetMineReactsToTarget   projectile.cpp:4019
namespace f4m_140fcf690 {
class HandleManager;
class TESFaction;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}
    // src: reasoned name (the same handle seen as a handle of a related class)
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle == arHandle.m_handle.m_handle;
    }
    template <class U>
    bool operator!=(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle != arHandle.m_handle.m_handle;
    }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da3a30
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
    // src: PC_PDB_2019 0x140da2fb0
    FIGHT_REACTION GetFactionFightReaction(Actor* apOther);
    // src: PC_PDB_2019 0x140da2610
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    bool GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0 (for Actor)
    // Makes a handle for the object, registering it with the handle manager when it has none yet.
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    // Looks the object up by handle. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// src: reasoned name (a test switch: above zero, a mine also reacts to the reference that placed it)
extern int DAT_1437279b0;

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSPointerHandle<Actor>(BSUntypedPointerHandle_hNull);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: reasoned name (the reaction is neither ally nor friend)
inline bool IsUnfriendly(FIGHT_REACTION aeReaction)
{
    return aeReaction == FIGHT_REACTION_NEUTRAL || aeReaction == FIGHT_REACTION_ENEMY;
}

// src: PC_PDB_2019 0x140fcf690
bool Projectile::GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction)
{
    // Q14: the test switch is read into a local first; reading the global where it is tested compiles to
    // different code (the read moves after the lookup and the saved registers change).
    int iDebugSetting = DAT_1437279b0;
    bool bReacts = false;
    if (apTarget) {
        // Look the shooter up by its handle; the holder drops the reference at the end of the block.
        // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
        // different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        // The mine reacts to a living target other than its shooter, that is not in the owner's faction and that
        // the shooter is not allied or friendly with.
        // Q14: the reaction is tested through a helper comparing it with neutral and enemy; a plain
        // less-than-ally compare compiles to a signed compare where the game has an unsigned one.
        if ((iDebugSetting > 0 || apTarget != spshooter) && !apTarget->IsDead(false)
            && !(apOwnerFaction && apTarget->GetFactionRank(apOwnerFaction, true) > -1)
            && (!apShooterActor || IsUnfriendly(apShooterActor->GetFactionFightReaction(apTarget))))
            bReacts = true;

        // It does not react to a target commanded by the shooter.
        // Q14: the result is assigned once and returned at the end; returning it from inside the block gives the
        // early exit an epilogue of its own.
        BSPointerHandle<Actor> htargetCommander = apTarget->GetCommandingActor();
        bReacts = bReacts && (htargetCommander == BSUntypedPointerHandle_hNull || htargetCommander != GetActorHandle(apShooterActor));
    }
    return bReacts;
}
}   // namespace f4m_140fcf690

// @f4 0x140fcf850
// Projectile::RunTargetPick   projectile.cpp:2633
namespace f4m_140fcf860 {
extern const hkSimdFloat32 DAT_143828670;
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = DAT_143828670;
  }
};

class CFilter {
public:
  unsigned value;
  CFilter() : value(0) {}
};
class bhkPickData {
public:
  hkVector4f npCastQuery[6];
  hknpCollisionResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter filter, const NiPoint3 &origin, const NiPoint3 &dir, float length);
};
class TESObjectCELL;
class bhkWorld;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char referenceState[176];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
class Projectile : public TESObjectREFR {
public:
  virtual bool RunTargetPick();
};
extern TESObjectREFR *pPlayer;
extern const __m128 DirectX_g_XMInfinity;
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void Projectile_ComputeCastInfo(const Projectile *, const bhkWorld &, NiPoint3A &, NiPoint3A &, CFilter &);
extern bool bhkWorld_PickObject(bhkWorld *, bhkPickData &);
extern bool Projectile_ProcessTargetPick(bhkPickData &, Projectile *);
extern void Projectile_Kill(Projectile *);

// DirectXMath-style 3-component normalize that also returns the length
static __forceinline float UnitizeWithLength(NiPoint3A &arResult, const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
  vLengthSq = DirectX_g_XMInfinity;
  vLengthSq = _mm_cmpneq_ps(vLengthSq, vLength);
  __m128 vResult = _mm_div_ps(v, vLength);
  vResult = _mm_and_ps(vResult, vZeroMask);
  vLength = _mm_and_ps(vLength, vLengthSq);
  vResult = _mm_and_ps(vResult, vLengthSq);
  _mm_store_ps(&arResult.x, vResult);
  return _mm_cvtss_f32(vLength);
}

// src: PC_PDB_2019 0x140fcf860
bool Projectile::RunTargetPick() {
  bool hit = false;
  if (parentCell) {
    bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
    if (world) {
      // NiPoint3A is 16-byte aligned; the kit header does not declare it yet
      __declspec(align(16)) NiPoint3A origin, dir;
      CFilter filter;
      Projectile_ComputeCastInfo(this, *world, origin, dir, filter);
      __declspec(align(16)) NiPoint3A direction;
      float klength = UnitizeWithLength(direction, dir);
      bhkPickData pd(filter, origin, direction, klength);
      hknpAllHitsCollector collector;
      pd.pnpCollector = &collector;
      pd.eCollectorType = 0;
      hit = bhkWorld_PickObject(TESObjectCELL_GetbhkWorld(pPlayer->GetParentCell()), pd);
      if (hit)
        hit = Projectile_ProcessTargetPick(pd, this);
      if (pd.bPickFailed)
        Projectile_Kill(this);
    }
  }
  return hit;
}
}   // namespace f4m_140fcf860

// @f4 0x140fd0840
// Projectile::DetermineMagicCaster   projectile.cpp:5368
namespace f4m_140fd0850 {
class HandleManager;
class MagicCaster;
class MagicItem;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    // src: PC_PDB_2019 0x140401f90 (slot 7c)
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    MagicCaster* DetermineMagicCaster() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0850
MagicCaster* Projectile::DetermineMagicCaster() const
{
    // Only a projectile cast as a spell has a caster: the shooter's caster for the projectile's casting source.
    // Q14: the answer goes through a local set in the branch; returning it from inside the branch compiles to
    // different code (the saved register is stored at the top and the two empty exits share one block).
    MagicCaster* pCaster = 0;
    if (pSpell) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to different code. The handle is handed over as a copy from the getter; passing the
        // member itself also compiles to different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter)
            pCaster = spshooter->GetMagicCaster(eCastingSource);
    }
    return pCaster;
}
}   // namespace f4m_140fd0850

// @f4 0x140fd08e0
// Projectile::SetPosition   projectile.cpp:4785
namespace f4m_140fd08f0 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody;

struct hknpActivationBehavior
{
    enum Enum
    {
        MANUAL = 0,
        ACTIVATE = 1
    };
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior = hknpActivationBehavior::ACTIVATE);

    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    hknpBSWorld* bhkNPCollisionObject_AccessWorld() const;   // AccessWorld
};

extern float fBS2HkScaleSC;   // havok world scale

class Projectile
{
public:
    void SetPosition(const NiPoint3& arLoc);

    hkUint8 pad000[0x170];
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 170
};


__forceinline void NiPoint3ToHkVector4(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = fBS2HkScaleSC * arPoint.x;
    arVector(1) = fBS2HkScaleSC * arPoint.y;
    arVector(2) = fBS2HkScaleSC * arPoint.z;
    arVector(3) = 0.0f;
}

__forceinline hkVector4f NiPoint3ToHkVector4(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector(0) = fBS2HkScaleSC * arPoint.x;
    kVector(1) = fBS2HkScaleSC * arPoint.y;
    kVector(2) = fBS2HkScaleSC * arPoint.z;
    kVector(3) = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x140fd08f0
void Projectile::SetPosition(const NiPoint3& arLoc)
{
    if (spCollisionObject && spCollisionObject->GetBody())
    {
        hkVector4f transl;
        transl(0) = fBS2HkScaleSC * arLoc.x;
        transl(1) = fBS2HkScaleSC * arLoc.y;
        transl(2) = fBS2HkScaleSC * arLoc.z;
        transl(3) = 0.0f;
        bhkWorldLock lock(spCollisionObject->bhkNPCollisionObject_AccessWorld(), bhkWorldLock::kWrite);
        spCollisionObject->bhkNPCollisionObject_AccessWorld()->setBodyPosition(spCollisionObject->GetBodyId(), transl);
    }
}
}   // namespace f4m_140fd08f0

// @f4 0x140fd0e10
// Projectile::GetFireNode   projectile.cpp:4922
namespace f4m_140fd0e20 {
class HandleManager;
class MagicItem;
class NiAVObject;
class TESObjectCELL;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}

// src: RTTI (MagicCaster)
// src: reasoned name (the node a caster's spells leave from, in virtual slot 0f; none of the other slots is used
// here, each carries its slot number)
class MagicCaster
{
public:
    virtual ~MagicCaster();                 // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e();
    virtual NiAVObject* GetMagicNode();     // 0f
};

// src: PC_PDB_2019 (BGSEquipIndex, a 4-byte index of an equipped item)
class BGSEquipIndex
{
public:
    uint32_t iIndex;
};

// src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 0x14034cf40
    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponRoot, bool abFirstPerson) const;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its instance data)
struct BGSObjectInstanceWEAP
{
    TESObjectWEAP* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0850
    MagicCaster* DetermineMagicCaster() const;
    NiAVObject* GetFireNode() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    BGSObjectInstanceWEAP WeaponSource;     // 238
    void* pAmmoSource;                      // 248
    BGSEquipIndex EquipIndex;               // 250
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d979b0
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0e20
NiAVObject* Projectile::GetFireNode() const
{
    // A projectile cast as a spell leaves from the magic node of its caster.
    MagicCaster* pCaster = DetermineMagicCaster();
    NiAVObject* pFireNode = pCaster ? pCaster->GetMagicNode() : 0;
    // Q14: the caster is tested again with the node; testing the node alone compiles to different code (the
    // node is known to be null below, so its register and the separate early exit are dropped).
    if (pCaster && pFireNode)
        return pFireNode;

    // Otherwise the shooter decides: an actor fires from its equipped item, any other reference from the fire
    // node of the projectile's weapon on its 3D.
    // Q14: the holder lives in a block of its own that returns its own result; one result variable for the
    // whole function, or the holder in the function scope, compiles to different code (the result and the
    // zero trade registers and the exit without a shooter shares the last epilogue).
    {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder
        // with a destructor compiles to different code. The handle is handed over as a copy from the getter.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter) {
            NiAVObject* pNode = 0;
            Actor* pActor = spshooter->formType == 0x41 ? static_cast<Actor*>(spshooter.m_pObject) : 0;
            if (pActor) {
                pNode = pActor->GetFireNode(EquipIndex);
            } else {
                TESObjectWEAP* pWeapon = WeaponSource.pObject;
                if (pWeapon)
                    pNode = pWeapon->GetFireNode(spshooter->Get3D(), 0, true);
            }
            return pNode;
        }
    }
    return pFireNode;
}
}   // namespace f4m_140fd0e20

// @f4 0x140fd0f00
// Projectile::GetFireNodePos   projectile.cpp:4945
namespace f4m_140fd0f10 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (NiPoint3: x, y, z)
class NiPoint3
{
public:
    // Q14: the assignment and the sum are written out member by member; with the implicit assignment the node's
    // position is copied through a different register and the function is 2 bytes shorter, and with the three
    // sums written in the body the first addition takes its operands the other way round.
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (NiRefObject)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: modding-community layout (NiTransform: a rotation of three 16-byte rows, the translation, the scale)
class NiTransform
{
public:
    float m_Rotate[12];         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)
class NiAVObject : public NiRefObject
{
public:
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
};

// src: reasoned name (holds one counted reference to a scene object and drops it when it goes out of scope)
class NiAVObjectRef
{
public:
    explicit NiAVObjectRef(NiAVObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiAVObjectRef()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator NiAVObject*() const { return m_pObject; }
    NiAVObject* operator->() const { return m_pObject; }

private:
    NiAVObjectRef(const NiAVObjectRef&);
    NiAVObjectRef& operator=(const NiAVObjectRef&);

    NiAVObject* m_pObject;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    // src: reasoned name (slot 8e answers a yes/no question about the reference; nothing bound to the slot names
    // it, and the player's position is added to the fire node only when it says no)
    virtual bool Virtual8e() const;
    virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float angleW;                           // cc
    NiPoint3 location;                      // d0
    float locationW;                        // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (PlayerCharacter: its TESObjectREFR base is at 0)
class PlayerCharacter : public TESObjectREFR
{
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0e20
    NiAVObject* GetFireNode() const;
    bool GetFireNodePos(NiPoint3& arPos) const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: modding-community layout (the player as a reference, the player character)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;

// src: PC_PDB_2019 0x140fd0f10
bool Projectile::GetFireNodePos(NiPoint3& arPos) const
{
    // The position starts at the world position of the projectile's fire node, held for the whole function.
    // Q14: the node is kept in a named pointer and the test is made on it, not on the holder; testing the holder
    // (or building the holder straight from the call) makes the projectile and the node trade registers and the
    // node is read again for each member of the copy.
    NiAVObject* pFireNode = GetFireNode();
    NiAVObjectRef spfirenode(pFireNode);
    if (pFireNode)
        arPos = spfirenode->m_kWorld.m_Translate;

    // When the player fired it and slot 8e says no, the player's own position is added.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code. The handle is handed over as a copy from the getter.
    BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
    if (spshooter && spshooter == TESObjectREFR_pPlayerRefr && !pPlayer->Virtual8e())
        arPos += spshooter->location;

    return spfirenode != 0;
}
}   // namespace f4m_140fd0f10

// @f4 0x140fd2070
// Projectile::FreeCachedCollisionShapes   projectile.cpp:5279
namespace f4m_140fd2080 {
// src: PC_PDB_2019 0x140fd2080

struct Ref_140fd2080 {
    virtual void Delete(unsigned);
    virtual void slot1();
    virtual void slot2();
    virtual void Release() throw();
    union {
        long refs;
        struct {
            unsigned short count;
            unsigned short flags;
        };
    };
    void Drop() {
        if (flags) {
            long old, next;
            do {
                old = refs;
                next = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&refs, next, old) != old);
            if ((unsigned short)next == 0)
                Release();
        }
    }
};

inline void Reset(Ref_140fd2080*& ptr) {
    if (ptr)
        ptr->Drop();
    ptr = 0;
}

extern __declspec(thread) int etMemContextS;
extern Ref_140fd2080* Projectile_spPreCachedShape1S;
extern Ref_140fd2080* Projectile_spPreCachedShape2S;
extern Ref_140fd2080* Projectile_spPreCachedShape3S;
extern Ref_140fd2080* Projectile_spAtLargeCachedShapeS;

class Projectile {
public:
    static void FreeCachedCollisionShapes();
};

void Projectile::FreeCachedCollisionShapes() {
    struct ScopedCtx {
        int prev;
        ScopedCtx(int v) : prev(etMemContextS) { etMemContextS = v; }
        ~ScopedCtx() { etMemContextS = prev; }
    } ctx(0x37);
    Reset(Projectile_spPreCachedShape1S);
    Reset(Projectile_spPreCachedShape2S);
    Reset(Projectile_spPreCachedShape3S);
    Reset(Projectile_spAtLargeCachedShapeS);
}
}   // namespace f4m_140fd2080

// @f4 0x140fd22a0
// Projectile::GetCollisionGroup   projectile.cpp:1691
namespace f4m_140fd22b0 {
class NiAVObject;
class bhkNPCollisionObject;

class CFilter {
public:
    uint16_t flagsAndLayer;
    uint16_t systemGroup;

    CFilter() : flagsAndLayer(0), systemGroup(0) {}
    uint16_t GetSystemGroup() const { return systemGroup; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2A();
    virtual void VSlot2B();
    virtual void VSlot2C();
    virtual void VSlot2D();
    virtual void VSlot2E();
    virtual void VSlot2F();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3A();
    virtual void VSlot3B();
    virtual void VSlot3C();
    virtual void VSlot3D();
    virtual void VSlot3E();
    virtual void VSlot3F();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4A();
    virtual void VSlot4B();
    virtual void VSlot4C();
    virtual void VSlot4D();
    virtual void VSlot4E();
    virtual void VSlot4F();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5A();
    virtual void VSlot5B();
    virtual void VSlot5C();
    virtual void VSlot5D();
    virtual void VSlot5E();
    virtual void VSlot5F();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6A();
    virtual void VSlot6B();
    virtual void VSlot6C();
    virtual void VSlot6D();
    virtual void VSlot6E();
    virtual void VSlot6F();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7A();
    virtual void VSlot7B();
    virtual void VSlot7C();
    virtual void VSlot7D();
    virtual void VSlot7E();
    virtual void VSlot7F();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8A();
    virtual void VSlot8B();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    CFilter GetCollisionFilter() const;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter {
    uint32_t pad00[7];
    uint32_t uiNextSystemGroup;

    uint32_t GetNewSystemGroup() {
        uiNextSystemGroup = (uiNextSystemGroup + 1) & 0xFFFF;
        if (uiNextSystemGroup == 0) {
            uiNextSystemGroup = 10;
        }
        return uiNextSystemGroup;
    }
};

extern bhkCollisionFilter* DAT_1458e0ad8;

struct SmartPtr_14000ac90 {
    TESObjectREFR* pObject;

    SmartPtr_14000ac90() : pObject(nullptr) {}
    ~SmartPtr_14000ac90() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
};

extern TESObjectREFR* g_handleLookupTable[];
extern uint32_t g_handleAgeTable[];
extern volatile long g_handleSpinLock;
extern void HandleManagerLock();
extern void HandleManagerUnlock();
extern void HandleManagerYield(uint32_t uiSpin);

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut) {
    if (!apHandle) {
        return false;
    }
    unsigned int h = *apHandle;
    if (h == 0) {
        if (arOut.pObject) {
            arOut.pObject->DecRefCount();
            arOut.pObject = nullptr;
        }
        return false;
    }
    uint32_t uiSpins = 0;
    while (_InterlockedCompareExchange(&g_handleSpinLock, 1, 0) != 0) {
        HandleManagerYield(++uiSpins);
    }
    HandleManagerLock();
    uint32_t uiIndex = h & 0x1FFFFF;
    uint32_t uiAge = (h >> 21) & 0x1F;
    TESObjectREFR* pFound = nullptr;
    if (g_handleAgeTable[uiIndex] == uiAge) {
        TESObjectREFR* pCandidate = g_handleLookupTable[uiIndex];
        if (pCandidate && (pCandidate->uiRefCount & 0x3FF) != 0) {
            _InterlockedIncrement(&pCandidate->uiRefCount);
            pFound = pCandidate;
        }
    }
    HandleManagerUnlock();
    _InterlockedExchange(&g_handleSpinLock, 0);
    if (pFound != arOut.pObject) {
        TESObjectREFR* pOld = arOut.pObject;
        arOut.pObject = pFound;
        if (pOld) {
            pOld->DecRefCount();
        }
    } else if (pFound) {
        pFound->DecRefCount();
    }
    return arOut.pObject != nullptr;
}

class Projectile {
public:
    virtual ~Projectile();
    uint64_t unk08[52];
    uint32_t hShooter;

    // src: PC_PDB_2019 0x140fd22b0
    virtual unsigned int GetCollisionGroup() const;
};

unsigned int Projectile::GetCollisionGroup() const {
    uint32_t uiGroup = 0;
    SmartPtr_14000ac90 spshooter;
    uint32_t handle = hShooter;
    ResolveHandle_14000ac90(&handle, spshooter);

    TESObjectREFR* pShooter = spshooter.pObject;
    if (pShooter) {
        NiAVObject* p3D = pShooter->Get3D();
        Actor* pActor = (pShooter->cFormType == 0x41) ? static_cast<Actor*>(pShooter) : nullptr;
        if (pActor && !pActor->IsOnMount()) {
            uiGroup = static_cast<Actor*>(pShooter)->GetCollisionFilter().GetSystemGroup();
        } else if (p3D) {
            bhkNPCollisionObject* pCol = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            if (pCol) {
                uiGroup = pCol->GetCollisionFilterInfo().GetSystemGroup();
            }
        }
    }

    if (uiGroup == 0) {
        uiGroup = DAT_1458e0ad8->GetNewSystemGroup();
    }

    return uiGroup;
}
}   // namespace f4m_140fd22b0

// @f4 0x140fd2680
// Projectile::Move   projectile.cpp:2066
#pragma push_macro("REFR_VIRTUAL_1")
#pragma push_macro("REFR_VIRTUAL_10")
namespace f4m_140fd2690 {
// Havok Physics (hknp) types used by the projectile sweep (hknpAllHitsCollector's out-of-line destructor is
// 0x140065550, its reset 0x140069620).
class hknpCollisionFilter;
class hknpShape;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() != 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint16 m_radiusOfComInWorld;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkInt16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_invDirection = invDir;
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpBody& body, hkVector4fParameter target)
    {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_body = &body;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(body.getTransform().getTranslation(), target);
    }

    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_state[0x10];
};

// Holds read access to a world's thread-safety check for the lifetime of the scope.
struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifiers[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld
{
public:
    __forceinline hknpCollisionFilter* getCollisionFilter() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    hkUint8 m_header[0x150];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_data[0x538];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// Bethesda's Havok wrappers.
class bhkWorld
{
public:
    hkUint8 m_object[0x60];
    hknpWorld* pWorld;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpAllHitsCollector;

#define REFR_VIRTUAL_1(n) virtual void VirtualSlot##n();
#define REFR_VIRTUAL_10(n) REFR_VIRTUAL_1(n##0) REFR_VIRTUAL_1(n##1) REFR_VIRTUAL_1(n##2) REFR_VIRTUAL_1(n##3) REFR_VIRTUAL_1(n##4) REFR_VIRTUAL_1(n##5) REFR_VIRTUAL_1(n##6) REFR_VIRTUAL_1(n##7) REFR_VIRTUAL_1(n##8) REFR_VIRTUAL_1(n##9)

// TESObjectREFR: the vftable of its TESForm base (slots 0-197 are not named here) and the parent cell.
class TESObjectREFR
{
public:
    REFR_VIRTUAL_10(00) REFR_VIRTUAL_10(01) REFR_VIRTUAL_10(02) REFR_VIRTUAL_10(03) REFR_VIRTUAL_10(04)
    REFR_VIRTUAL_10(05) REFR_VIRTUAL_10(06) REFR_VIRTUAL_10(07) REFR_VIRTUAL_10(08) REFR_VIRTUAL_10(09)
    REFR_VIRTUAL_10(10) REFR_VIRTUAL_10(11) REFR_VIRTUAL_10(12) REFR_VIRTUAL_10(13) REFR_VIRTUAL_10(14)
    REFR_VIRTUAL_10(15) REFR_VIRTUAL_10(16) REFR_VIRTUAL_10(17) REFR_VIRTUAL_10(18)
    REFR_VIRTUAL_1(190) REFR_VIRTUAL_1(191) REFR_VIRTUAL_1(192) REFR_VIRTUAL_1(193)
    REFR_VIRTUAL_1(194) REFR_VIRTUAL_1(195) REFR_VIRTUAL_1(196) REFR_VIRTUAL_1(197)

    void SetLocationOnReference(const NiPoint3& arPos);

    hkUint8 pFormData[0xb0];
    TESObjectCELL* pParentCell;
    hkUint8 kData[0xb0];
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    REFR_VIRTUAL_10(20) REFR_VIRTUAL_10(21)
    REFR_VIRTUAL_1(220) REFR_VIRTUAL_1(221) REFR_VIRTUAL_1(222) REFR_VIRTUAL_1(223) REFR_VIRTUAL_1(224)
    REFR_VIRTUAL_1(225) REFR_VIRTUAL_1(226) REFR_VIRTUAL_1(227) REFR_VIRTUAL_1(228)

    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);
    void SetPosition(const NiPoint3& arPos);
    void Kill();

protected:
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);

public:
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    void* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    hkUint8 kProjectileData[0xbc];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
};

float NiPoint3_UnitizeGetLength(NiPoint3* apVector);

extern const float fBS2HkScaleSC;
extern const __m128 vHk2BSScaleSC;
extern NiPoint3 LoadedAreaBound_MaxExtent;
extern NiPoint3 LoadedAreaBound_MinExtent;

// src: PC_PDB_2019 0x140fd2690
void Projectile::Move(const NiPoint3& arFrom, const NiPoint3& arTo)
{
    hknpAllHitsCollector col;
    if (spCollisionObject)
    {
        SetPosition(arFrom);
        if (pParentCell)
        {
            bhkWorld* pWorld = pParentCell->GetbhkWorld();
            if (pWorld)
            {
                hkRotationf rot;
                rot.setIdentity();
                hkVector4f toHk;
                toHk(0) = arTo.x * fBS2HkScaleSC;
                toHk(1) = arTo.y * fBS2HkScaleSC;
                toHk(2) = arTo.z * fBS2HkScaleSC;
                toHk(3) = 0.0f;
                const hknpBody* pBody = spCollisionObject->GetBody();
                hknpShapeCastQuery query(*pBody, toHk);
                query.m_filter = pWorld->pWorld->getCollisionFilter();
                pWorld->pWorld->castShape(query, rot, &col, 0);
            }
        }
    }

    NiPoint3 kDirection;
    kDirection.x = arTo.x - arFrom.x;
    kDirection.y = arTo.y - arFrom.y;
    kDirection.z = arTo.z - arFrom.z;
    MovementDirection = kDirection;
    fMovementDelta = NiPoint3_UnitizeGetLength(&MovementDirection);
    fDistanceMoved += fMovementDelta;

    if (col.hasHit())
    {
        col.sortHits();
        if (!HandleHits(col, arFrom, arTo))
        {
            return;
        }
    }

    if (IsMissileProjectile() || IsGrenadeProjectile())
    {
        if (LoadedAreaBound_MaxExtent.x > LoadedAreaBound_MinExtent.x)
        {
            if (!(arTo.x <= LoadedAreaBound_MaxExtent.x && arTo.y <= LoadedAreaBound_MaxExtent.y && arTo.z <= LoadedAreaBound_MaxExtent.z &&
                  !(arTo.x < LoadedAreaBound_MinExtent.x) && !(arTo.y < LoadedAreaBound_MinExtent.y) && !(arTo.z < LoadedAreaBound_MinExtent.z)))
            {
                Kill();
                return;
            }
        }
    }

    SetPosition(arTo);
    {
        hkVector4f ptpos;
        if (spCollisionObject && spCollisionObject->GetBody())
        {
            ptpos.m_quad = _mm_mul_ps(spCollisionObject->GetBody()->getTransform().getTranslation().m_quad, vHk2BSScaleSC);
        }
        SetLocationOnReference(reinterpret_cast<const NiPoint3&>(ptpos));
    }
}
}   // namespace f4m_140fd2690
#pragma pop_macro("REFR_VIRTUAL_1")
#pragma pop_macro("REFR_VIRTUAL_10")

// @f4 0x140fd2b10
// Projectile::AimProjectile   projectile.cpp:1289
namespace f4m_140fd2b20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform local;
};
class Actor;
class Projectile;
class PlayerCharacter;
class Actor {
public:
  struct Methods {
    void *preceding[199];
    float (*heading)(Actor *);
  };
  Methods *methods;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer;
extern unsigned hPlayer;
struct Camera {
  char state[64];
  int mode;
};
extern Camera *DAT_1458e2a30;
extern __declspec(thread) unsigned etMemContextS;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS) { etMemContextS = 106; }
  ~HeapScope() { etMemContextS = previous; }
};
extern NiAVObject *Projectile_GetFireNode(const Projectile *);
extern float Actor_GetLooking(const Actor *);
extern bool Actor_IsOnMount(const Actor *);
extern float Actor_GetAimHeading(const Actor *);
extern void PlayerCharacter_ApplyAutoAimActor(PlayerCharacter *, Projectile *, NiAVObject *,
                          float &, float &, NiPoint3 *, float, float);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3 *, float, float, float);
class Projectile {
public:
  struct Methods {
    void *preceding[140];
    NiAVObject *(*get3D)(Projectile *);
  };
  Methods *methods;
  char reference[184];
  NiPoint3 angle;
  float angleAlign;
  NiPoint3 position;
  char runtime[204];
  unsigned hShooter;
  char motion[180];
  unsigned __int64 uiFlags;
  bool flag(unsigned __int64 n) const {
    return static_cast<unsigned char>(uiFlags >> n) & 1;
  }
  void AimProjectile();
};
// src: PC_PDB_2019 0x140fd2b20
void Projectile::AimProjectile() {
  HeapScope scope;
  if (flag(2) && !flag(3) && DAT_1458e2a30->mode != 1 && !flag(17))
    return;
  NiAVObject *fire = Projectile_GetFireNode(this);
  if (fire) {
    if (flag(21) && hShooter == hPlayer) {
      float looking = Actor_GetLooking(pPlayer);
      float heading = Actor_IsOnMount(pPlayer)
                          ? Actor_GetAimHeading(pPlayer)
                          : pPlayer->methods->heading(pPlayer);
      PlayerCharacter_ApplyAutoAimActor(pPlayer, this, fire, angle.z, angle.x, &position,
                    heading, looking);
    }
    if (!flag(17)) {
      NiAVObject *obj = methods->get3D(this);
      if (obj) {
        obj->local.translate = position;
        NiMatrix3 rot;
        NiMatrix3_FromEulerAnglesZXY(&rot, angle.z, angle.x, angle.y);
        obj->local.rotate = rot;
      }
    }
  }
}
}   // namespace f4m_140fd2b20

// @f4 0x140fd3bd0
// Projectile::IsValidImpact   projectile.cpp:3672
namespace f4m_140fd3be0 {
class TESObjectREFR;
class Actor;
class BGSProjectile;
class TESObjectCELL;
class bhkWorld;
class bhkPhysicsSystem;
struct hknpBodyId { unsigned m_value; };
class CFilter {
public:
    unsigned uiFilter;
    unsigned Layer() const { return uiFilter & 0x7f; }
};
class bhkNPCollisionObject {
public:
    char collisionObject[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned uiSystemBodyIdx;
};
struct BodyCinfo { char bodyData[0x14]; CFilter collisionFilter; };
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
extern const ObjectHandle BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
struct Explosion;
struct ReferenceMethods {
    void* beforeExplosion[0xb4];
    Explosion* (*IsExplosion)(TESObjectREFR*);
    void* beforeDead[11];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ReferenceMethods* Methods() const { return *reinterpret_cast<ReferenceMethods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    BGSProjectile* pObjectReference;
};
class Actor : public TESObjectREFR {};
struct Explosion { char explosionData[0x590]; ObjectHandle hOwner; };
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - 0xe8];
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    char flightData[0x260 - 0x1b0];
    unsigned long long uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    __forceinline bool RejectsOtherTarget(TESObjectREFR* collidee) const {
        ObjectHandle target = hDesiredTarget;
        return HasFlag(35) && target.iBits != BSUntypedPointerHandle_hNull.iBits && collidee->GetHandle().iBits != target.iBits;
    }
protected:
    static bool IsValidImpact(TESObjectREFR*, CFilter, Projectile*, hknpBodyId);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->Release();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern bhkNPCollisionObject* bhkNPCollisionObject_Getbhk(const bhkWorld*, const hknpBodyId&);
extern bool bhkNPCollisionObject_IsTrigger(const bhkNPCollisionObject*);
extern bool BGSProjectile_CollidesWithSmallTransparentLayer(const BGSProjectile*);
extern const BodyCinfo& bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem*, unsigned);

extern bool Actor_GetGhost(const Actor*);
extern bool Actor_IsBeingRiddenBy(const Actor*, Actor*);

static inline Actor* AsActor(TESObjectREFR* ref)
{
    if (!ref) return 0;
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x140fd3be0
bool Projectile::IsValidImpact(TESObjectREFR* apCollidee, CFilter aiFilter, Projectile* apProjectile, hknpBodyId aHitBodyId)
{
    bool valid = true;
    bhkNPCollisionObject* collision = 0;
    if (apProjectile) {
        if (apProjectile->pParentCell) {
            collision = bhkNPCollisionObject_Getbhk(TESObjectCELL_GetbhkWorld(apProjectile->pParentCell), aHitBodyId);
            valid = !collision || !bhkNPCollisionObject_IsTrigger(collision);
        }
        const BGSProjectile* base = apProjectile->pObjectReference;
        if (valid && base && (aiFilter.Layer() == 26 || aiFilter.Layer() == 28) && !BGSProjectile_CollidesWithSmallTransparentLayer(base))
            valid = false;
    }
    if (valid) {
        Actor* actor = AsActor(apCollidee);
        if (actor) {
            if (apProjectile && apProjectile->RejectsOtherTarget(apCollidee))
                valid = false;
            else if (collision && collision->spSystem &&
                bhkPhysicsSystem_GetBodyCinfo(collision->spSystem, collision->uiSystemBodyIdx).collisionFilter.Layer() == 5 &&
                !actor->Methods()->IsDead(actor, false))
                valid = false;

            const ObjectHandle desired = apProjectile ? apProjectile->hDesiredTarget : BSUntypedPointerHandle_hNull;
            NiPointer<TESObjectREFR> spdesiredTarget;
            RefHandles::GetSmartPointer(desired, spdesiredTarget);
            if (valid) {
                if (Actor_GetGhost(actor) || (spdesiredTarget.ptr && spdesiredTarget.ptr == actor &&
                    apProjectile && apProjectile->HasFlag(34))) {
                    valid = false;
                } else if (apProjectile) {
                    const ObjectHandle shooter = apProjectile->hShooter;
                    NiPointer<TESObjectREFR> spshooter;
                    RefHandles::GetSmartPointer(shooter, spshooter);
                    Actor* rider = AsActor(spshooter.ptr);
                    if (rider == actor || Actor_IsBeingRiddenBy(actor, rider))
                        valid = false;
                }
            }
        } else if (apProjectile && apCollidee) {
            Explosion* explosion = apCollidee->Methods()->IsExplosion(apCollidee);
            if (explosion && explosion->hOwner.iBits != BSUntypedPointerHandle_hNull.iBits &&
                explosion->hOwner.iBits == apProjectile->hShooter.iBits)
                valid = false;
        }
    }
    return valid;
}
}   // namespace f4m_140fd3be0

// @f4 0x140fd4ac0
// Projectile::HandleSpellCollision   projectile.cpp:2138
namespace f4m_140fd4ad0 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
      const unsigned int iIndex = iBits & 0x1fffff;
      const unsigned int iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
      spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
          spSmartPointerOut = nullptr;
  } else {
      spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class TESAmmo;
class EnchantmentItem;
class MagicCaster;
struct CasterMethods {
  void *lifetime[2];
  void (*CastSpellImmediate)(MagicCaster *, EnchantmentItem *, bool, Actor *,
                             float, bool, float, TESObjectREFR *);
};
class MagicCaster {
public:
  CasterMethods *methods;
};
struct MagicMethods {
  void *formMethods[105];
  int (*GetCastingType)(const EnchantmentItem *);
  void *SetCastingType;
  int (*GetDelivery)(const EnchantmentItem *);
};
class EnchantmentItem {
public:
  MagicMethods *methods;
};
// The actor dispatch table extends the form slots through GetMagicCaster.
struct RefMethods {
  void *referenceMethods[124];
  MagicCaster *(*GetMagicCaster)(TESObjectREFR *, int);
};
inline MagicCaster *GetMagicCaster(Actor *actor, int source) {
  return (*reinterpret_cast<RefMethods **>(actor))->GetMagicCaster(actor, source);
}
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}

struct ApplyEnchantment {
  Actor *const &target;
  __forceinline void operator()(EnchantmentItem *item) const {
    if (item && item->methods->GetCastingType(item) == 1 &&
        item->methods->GetDelivery(item) == 1) {
      MagicCaster *caster = GetMagicCaster(target, 3);
      caster->methods->CastSpellImmediate(caster, item, false, target,
                                          1.0f, false, 0.0f, 0);
    }
  }
};

class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct EnchantmentArray : BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> {
  struct Iterator {
    EnchantmentItem **current;
    Iterator(EnchantmentItem **first) : current(first) {}
    EnchantmentItem *operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  Iterator end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class InstanceData;
struct InstanceMethods {
  void *dataMethods[7];
  EnchantmentArray *(*GetEnchantments)(InstanceData *);
};
class InstanceData {
public:
  InstanceMethods *methods;
};
struct WeaponMethods {
  void *formMethods[87];
  InstanceData *(*GetBaseInstanceData)(TESForm *);
};
class BGSExplosion {
public:
  char formAndData[0x134];
  unsigned flags;
  bool ignoreArea() const { return ((flags >> 7) & 1) != 0; }
};
class TESObjectWEAP : public TESForm {
public:
  InstanceData *GetBaseInstanceData() {
    return (*reinterpret_cast<WeaponMethods **>(this))->GetBaseInstanceData(this);
  }
};
template<class T> class BGSObjectInstanceT {
public:
  T *pObject;
  InstanceData *spInstanceData;
};
enum COL_LAYER : int;
class Projectile : public TESObjectREFR {
public:
  class ImpactData;
  char impactsAndMovement[0x98];
  ObjectRefHandle hShooter, hDesiredTarget;
  char hSndHandle[8];
  char hSndCountdown[8];
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  char effectAndArt[0x48];
  float fPower, fSpeedMult, fRange, fAge;
  float fDamage, fAlpha, fExplosionTimer, fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  unsigned EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  uint64_t uiFlags;
  bool ignoreSpellCollision() const { return ((uiFlags >> 17) & 1) != 0; }

protected:
  bool HandleSpellCollision(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &,
                            COL_LAYER, unsigned);
  void CastSpell(TESObjectREFR *, const NiPoint3 &, float, float);
  void SpawnCollisionEffects(TESObjectREFR *, const NiPoint3 &,
                             const NiPoint3 &, unsigned, bool, ImpactData *);
};
// src: PC_PDB_2019 0x140fd4ad0
bool Projectile::HandleSpellCollision(TESObjectREFR *apTargetRef,
                                      const NiPoint3 &arHitLocation,
                                      const NiPoint3 &arHitNormal,
                                      COL_LAYER aeCollisionLayer,
                                      unsigned auiMaterial) {
  bool handled = false;
  if (!ignoreSpellCollision()) {
    Actor *ptargetActor = AsActor(apTargetRef);

    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle shooterHandle = hShooter;
    BSPointerHandleManagerInterface_GetSmartPointer(shooterHandle, spshooter);
    Actor *shooterActor = AsActor(spshooter);
    if (pSpell) {
      float area = -1.0f;
      if (pExplosion && pExplosion->ignoreArea())
        area = 0.0f;
      handled = true;
      CastSpell(apTargetRef, arHitLocation, -1.0f, area);
      if (aeCollisionLayer != 12 && aeCollisionLayer != 23 &&
          aeCollisionLayer != 24)
        SpawnCollisionEffects(apTargetRef, arHitLocation, arHitNormal,
                              auiMaterial, false, 0);
    } else if (WeaponSource.pObject && spshooter && !shooterActor &&
               ptargetActor) {
      InstanceData *data = WeaponSource.spInstanceData;
      if (!data)
        data = WeaponSource.pObject->GetBaseInstanceData();
      TESForm *source = WeaponSource.pObject;
      TESEnchantableForm *enchanted = dynamic_cast<TESEnchantableForm *>(source);
      if (enchanted) {
        ApplyEnchantment apply = { ptargetActor };
        EnchantmentArray *items =
            data ? data->methods->GetEnchantments(data) : 0;
        if (items) {
          for (EnchantmentItem *item : *items)
            apply(item);
        }
        apply(enchanted->formEnchanting);
      }
    }
  }
  return handled;
}
}   // namespace f4m_140fd4ad0

// @f4 0x140fd5060
// Projectile::CheckTriggerBox   projectile.cpp:5164
namespace f4m_140fd5070 {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class NiAVObject;
class QueuedFile;
class BGSExplosion;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TBO_InstanceData;
class Projectile;
class TESObjectREFR;
class Actor;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteObject();  // name is a guess (slot 1, called when the count reaches zero)

    unsigned int uiRefCount;    // +08 name is a guess
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteObject();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // +00
    NiPoint3 m_Translate;    // +30
    float m_fScale;          // +3C
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : Handle(arHandle) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A

    unsigned int GetFormID() const { return iFormID; }
};

class TESBoundObject : public TESForm {};

// Collision layer indices; the names are the game's own layer name strings, in their order.
enum COL_LAYER
{
    L_TRIGGER = 12,
    L_PROJECTILEZONE = 23,
    L_GASTRAP = 24
};

class TESDescription
{
public:
    virtual ~TESDescription();

    unsigned int uiFileOffset;        // +08
    unsigned int uiChunkOffset;       // +0C
    uint64_t DescriptionText;         // +10 BGSLocalizedStringDL, not used here
};

// Layout from the constructor and Load (0x1404a6c00, 0x1404a6d00).
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    COL_LAYER eCollisionIdx;          // +38 read by BGSProjectile::GetCollisionLayer
    unsigned int uiUnknown3C;         // meaning unknown
    unsigned int uiFlags;             // +40 name is a guess
};

// Only the member this function reads. +138 is the layer that BGSProjectile::GetCollisionLayer reads.
class BGSProjectile : public TESBoundObject
{
public:
    uint64_t uiUnknown020;            // meaning unknown
    uint64_t uiUnknown028;            // meaning unknown
    uint64_t uiUnknown030;            // meaning unknown
    uint64_t uiUnknown038;            // meaning unknown
    uint64_t uiUnknown040;            // meaning unknown
    uint64_t uiUnknown048;            // meaning unknown
    uint64_t uiUnknown050;            // meaning unknown
    uint64_t uiUnknown058;            // meaning unknown
    uint64_t uiUnknown060;            // meaning unknown
    uint64_t uiUnknown068;            // meaning unknown
    uint64_t uiUnknown070;            // meaning unknown
    uint64_t uiUnknown078;            // meaning unknown
    uint64_t uiUnknown080;            // meaning unknown
    uint64_t uiUnknown088;            // meaning unknown
    uint64_t uiUnknown090;            // meaning unknown
    uint64_t uiUnknown098;            // meaning unknown
    uint64_t uiUnknown0A0;            // meaning unknown
    uint64_t uiUnknown0A8;            // meaning unknown
    uint64_t uiUnknown0B0;            // meaning unknown
    uint64_t uiUnknown0B8;            // meaning unknown
    uint64_t uiUnknown0C0;            // meaning unknown
    uint64_t uiUnknown0C8;            // meaning unknown
    uint64_t uiUnknown0D0;            // meaning unknown
    uint64_t uiUnknown0D8;            // meaning unknown
    uint64_t uiUnknown0E0;            // meaning unknown
    uint64_t uiUnknown0E8;            // meaning unknown
    uint64_t uiUnknown0F0;            // meaning unknown
    uint64_t uiUnknown0F8;            // meaning unknown
    uint64_t uiUnknown100;            // meaning unknown
    uint64_t uiUnknown108;            // meaning unknown
    uint64_t uiUnknown110;            // meaning unknown
    uint64_t uiUnknown118;            // meaning unknown
    uint64_t uiUnknown120;            // meaning unknown
    uint64_t uiUnknown128;            // meaning unknown
    uint64_t uiUnknown130;            // meaning unknown
    BGSCollisionLayer* pCollisionLayer;  // +138 name is a guess
};

class TESObjectWEAP : public TESForm {};
class MagicItem : public TESForm {};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    TESBoundObject* pObjectReference; // +20 name is a guess (the base object)
};

class ActorCause
{
public:
    BSPointerHandle<Actor> hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328();
    virtual ActorCause* GetActorCause() const;  // name is a guess (returns spActorCause in Projectile)
    virtual void UnknownVirtual338(), UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360();
    virtual void UnknownVirtual368(), UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390();
    virtual void UnknownVirtual398(), UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(), UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(), UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420();
    virtual void UnknownVirtual428(), UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    virtual void UnknownVirtual458(), UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480();
    virtual void UnknownVirtual488(), UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0();
    virtual void UnknownVirtual4B8(), UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(), UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510();
    virtual void UnknownVirtual518(), UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540();
    virtual void UnknownVirtual548(), UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570();
    virtual void UnknownVirtual578(), UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual Projectile* IsProjectile();  // name is a guess (null here, this in Projectile)
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// One slot of the global reference handle table (names are guesses).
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

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;   // the invalid reference handle

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    const char* pData;  // name is a guess
};

namespace TESObjectREFR_Events
{
void SendHit(const NiPointer<TESObjectREFR>& arspTarget, const NiPointer<TESObjectREFR>& arspCause,
             unsigned int auiSourceFormID, unsigned int auiProjectileFormID, const BSFixedString& arMaterialName);
}

class TESTrapListener
{
public:
    static bool CheckTargetValid(TESObjectREFR* apTarget, TESObjectREFR* apTrap);
};

class BSSoundHandle
{
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

namespace MagicSystem { enum CastingSource { CS_LEFT_HAND = 0 }; }      // enumerator name is a guess
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }        // enumerator name is a guess

class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00
    uint64_t spInstanceData;          // +08 BSTSmartPointer<TBO_InstanceData>, not used here
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728();
    virtual void OnEnterTrigger();  // name from the GrenadeProjectile override

    BGSProjectile* GetProjectileBase() const { return static_cast<BGSProjectile*>(data.pObjectReference); }

protected:
    bool CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer);

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType<...>, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
};

// src: PC_PDB_2019 0x140fd5070
bool Projectile::CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer)
{
    bool bHit = false;
    if (apTarget)
    {
        // A projectile whose collision layer has flag bit 0 set always counts; other references only on
        // the trigger, projectile zone and gas trap layers.
        bool bCheck = false;
        Projectile* pProjectile = apTarget->IsProjectile();
        if (pProjectile && pProjectile->GetProjectileBase()->pCollisionLayer
            && (pProjectile->GetProjectileBase()->pCollisionLayer->uiFlags & 1))
        {
            pProjectile->OnEnterTrigger();
            bCheck = true;
        }
        else if (aeCollisionLayer == L_TRIGGER || aeCollisionLayer == L_PROJECTILEZONE || aeCollisionLayer == L_GASTRAP)
        {
            bCheck = true;
        }

        if (bCheck)
        {
            unsigned int uiSourceFormID = 0;
            if (TESTrapListener::CheckTargetValid(apTarget, this))
            {
                TESForm* pSource = WeaponSource.pObject ? WeaponSource.pObject : pSpell;
                if (pSource)
                    uiSourceFormID = pSource->GetFormID();

                ActorCause* pCause = GetActorCause();
                BSPointerHandle<TESObjectREFR> hrefrCause = pCause ? pCause->hActor : BSUntypedPointerHandle_hNull;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, spref);
                TESObjectREFR_Events::SendHit(apTarget, spref, uiSourceFormID, GetProjectileBase()->GetFormID(),
                                              BSFixedString::QEmptyString());
                bHit = true;
            }
        }
    }
    return bHit;
}
}   // namespace f4m_140fd5070

// @f4 0x140fd7460
// Projectile::StartCountdownSound   projectile.cpp:4285
namespace f4m_140fd7470 {
class BGSProjectile;
class HandleManager;
class TESObjectCELL;

// src: modding-community layout (NiTransform: a rotation of three 16-byte rows, the translation, the scale)
class NiTransform
{
public:
    float m_Rotate[12];         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    long m_uiRefCount;          // 08
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    BGSProjectile* data_objectReference;    // e0  the base object
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: RTTI (BGSSoundDescriptorForm: TESForm at 0, BSISoundDescriptor at 20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: RTTI (BGSProjectile: TESForm at 0 through its TESBoundObject base)
// src: modding-community layout (the base sub-objects and the projectile data up to the countdown sound at 108;
// only the sound is used here)
class BGSProjectile : public TESForm
{
public:
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    BGSSoundDescriptorForm* pCountdownSound;    // 108
};

// src: PC_PDB_2019 (BSSoundHandle)
// src: modding-community layout (the sound id, then two flags)
class BSSoundHandle
{
public:
    void SetObjectToFollow(NiAVObject* apObject);   // src: PC_PDB_2019 0x141ac8720
    bool Play();                                    // src: PC_PDB_2019 0x141ac8040

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// src: PC_PDB_2019 (BSAudioManager; no members are used here)
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPoint) const;   // src: PC_PDB_2019 0x141accf10
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
        uint32_t auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);         // src: PC_PDB_2019 0x141aca5d0
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager* BSAudioManager_QInstance();

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the target handle at 1ac, the countdown sound handle at 1b8, the flags at 260)
class Projectile : public TESObjectREFR
{
protected:
    // src: PC_PDB_2019 0x140fd7470
    void StartCountdownSound();

public:

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    BSSoundHandle hSndHandle;               // 1b0
    BSSoundHandle hSndCountdown;            // 1b8
    void* pExplosion;                       // 1c0
    void* pSpell;                           // 1c8
    uint32_t eCastingSource;                // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    void* pWeaponObject;                    // 238
    void* spWeaponInstanceData;             // 240
    void* pAmmoSource;                      // 248
    uint32_t EquipIndex;                    // 250
    float fDistanceMoved;                   // 254
    float fMovementDelta;                   // 258
    float fScale;                           // 25c
    uint64_t uiFlags;                       // 260
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd7470
void Projectile::StartCountdownSound()
{
    // Nothing to play when the projectile's base object has no countdown sound.
    BGSSoundDescriptorForm* pSound = data_objectReference->pCountdownSound;
    if (!pSound)
        return;

    // The sound follows the projectile's own 3D; a projectile without 3D that is flagged to follow its desired
    // target uses the target's 3D instead.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    // Q14: the flag bit is tested on the byte of the shifted flags; testing it on the full 64-bit value
    // compiles to a bit test and turns the registers of this and the 3D round.
    if (!p3D && ((uint8_t)(uiFlags >> 10) & 1)) {
        // Q14: the handle is looked up through a local copy, and the looked-up pointer is copied into a second
        // holder that owns the release; passing the member itself, or a single holder with a destructor handed
        // straight to the lookup, compiles to different code.
        BSPointerHandle<TESObjectREFR> hTarget = hDesiredTarget;
        BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(hTarget));
        p3D = sptarget ? sptarget->Get3D() : 0;
    }

    // Start the countdown sound at the listener's distance from the 3D and attach it to the 3D.
    float fDistance = p3D ? BSAudioManager_QInstance()->GetListenerDistance(p3D->m_kWorld.m_Translate) : 0.0f;
    // Q14: the sound is read from the base object again; using the pointer tested above compiles to different
    // code (18 bytes shorter).
    BSISoundDescriptor* pDescriptor = data_objectReference->pCountdownSound;
    if (BSAudioManager_QInstance()->GetSoundHandle(hSndCountdown, *pDescriptor, fDistance, 0x10, 0)) {
        hSndCountdown.SetObjectToFollow(p3D);
        hSndCountdown.Play();
    }
}
}   // namespace f4m_140fd7470

// @f4 0x140fd7840
// Projectile::RequestArt   projectile.cpp:1326
namespace f4m_140fd7850 {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class TESModel
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel();
    BSFixedString cModel;
};

struct TESBoundObject_140fd7850
{
    uint8_t unk00[0x78];
    TESModel model;
    uint8_t unk88[0x38];
    uint32_t uiFlags;
    uint8_t unkc4[0x8c];
    TESModel muzzleFlashModel;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL };

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    void QueueMe();
    virtual void DeleteThis(uint32_t auiFlags);
    uint8_t unk08[0x28];
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            DeleteThis(1);
        return count;
    }
    volatile long iRefCount;
    uint8_t unk34[0x2c];
};

template<class T> class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnk(0)
            {
                b0 = 1;
                b1 = 0;
                b2 = 1;
                b3 = 1;
                b4 = 1;
                b5 = 1;
            }
            uint64_t uiUnk;
            uint8_t b0 : 1;
            uint8_t b1 : 1;
            uint8_t b2 : 1;
            uint8_t b3 : 1;
            uint8_t b4 : 1;
            uint8_t b5 : 1;
            uint8_t b6 : 1;
            uint8_t b7 : 1;
        };
    };
    struct ModelHandle
    {
        void* pEntry;
    };
    int BSModelDB_Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
    inline int Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags)
    {
        return BSModelDB_Request(apFilename, arHandle, arArgs, auiFlags);
    }
}

class BSMagicShaderParticles
{
public:
    void Load(const char* apName, bool abFlag);
};

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint8_t unk00[0xd0];
        void SetCallback(void* apCallback, void* apData) { pCallback = apCallback; pCallbackData = apData; }
        void* pCallbackData;
        void* pCallback;
    };
}

struct BSTSmartPointerGamebryoRefCount;

template<class T, class RC = BSTSmartPointerGamebryoRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent) : pItem(0), pParent(apParent), uiUnk(0) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (pItem)
        {
            pItem->QueueMe();
            QueuedFile* p = pItem;
            if (p)
                p->DecRefCount();
        }
    }
    const BSTSmartPointer<T>& operator->();
    QueuedFile* pItem;
    QueuedFile* pParent;
    uint32_t uiUnk;
};

extern uint8_t Projectile_AnimationsLoadedCallback;

inline bool Bit_140fd7850(uint64_t f, int n) { return (f >> n) & 1; }

class Projectile
{
private:
    void RequestArt();
public:
    virtual void Unk000();
    uint8_t unk008[0xb0];
    void* pLoadedData;
    uint8_t unkc0[0x20];
    TESBoundObject_140fd7850* pObjectReference;
    uint8_t unke8[0x38];
    uint32_t uiImpactCount;
    uint8_t unk124[0xbc];
    NiPointer<QueuedFile> spProjectileDBFiles;
    BSModelDB::ModelHandle hMuzzleFlashDBHandle;
    uint8_t unk1f0[8];
    BSMagicShaderParticles* pParticles;
    uint8_t unk200[0x60];
    uint64_t uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};

typedef TESModel* (*GetModelFn_140fd7850)(Projectile*);

// src: PC_PDB_2019 0x140fd7850 (Game/Ai/Combat/Projectile.cpp)
void Projectile::RequestArt()
{
    if (bArtRequested)
        return;
    if (!pObjectReference)
        return;
    if (!pLoadedData)
        return;
    if (Bit_140fd7850(uiFlags, 25))
    {
        if (!uiImpactCount)
            return;
        if (Bit_140fd7850(uiFlags, 22))
            return;
    }
    MemoryContextScope scope(0x6a);
    if (pObjectReference->model.cModel.QLength() && !Bit_140fd7850(uiFlags, 1))
    {
        bAnimationsLoaded = false;
        spProjectileDBFiles = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queuedWithAnim(spProjectileDBFiles.pObject);
        queuedWithAnim->SetCallback(&Projectile_AnimationsLoadedCallback, this);
        BSModelDB::DBTraits::ArgsType args;
        queuedWithAnim->AddRequest(
            reinterpret_cast<GetModelFn_140fd7850>((*reinterpret_cast<void***>(this))[0x480 / 8])(this), args);
        if (pParticles)
            pParticles->Load(pObjectReference->model.GetModel(), false);
    }
    if (Bit_140fd7850(pObjectReference->uiFlags, 3) && pObjectReference->muzzleFlashModel.cModel.QLength())
    {
        BSModelDB::DBTraits::ArgsType argstype;
        BSModelDB::BSModelDB_Request(pObjectReference->muzzleFlashModel.GetModel(), hMuzzleFlashDBHandle, argstype, 0);
    }
    bArtRequested = true;
}
}   // namespace f4m_140fd7850

// @f4 0x140fda420
// <lambda_3951ba7e7d986ceb1a09e2341f400625>::operator()   projectile.cpp:4507
namespace f4m_140fda430 {
enum COL_LAYER
{
    L_UNIDENTIFIED = 0x00,
    L_BIPED = 0x08,
    L_DEADBIP = 0x20,
    L_BIPED_NO_CC = 0x21
};

enum BIPED_PART
{
    P_OTHER = 0x00,
    P_HEAD = 0x01
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class CFilter
{
public:
    unsigned int uiFilter;

    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}

    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7fu); }
    BIPED_PART GetBipedPart() const { return static_cast<BIPED_PART>((uiFilter >> 8) & 0x1fu); }
    bool QNoCollision() const { return ((uiFilter >> 14) & 1u) != 0; }
    bool QBipLayer() const
    {
        COL_LAYER layer = GetLayer();
        return layer == L_BIPED || layer == L_DEADBIP || layer == L_BIPED_NO_CC;
    }
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
    explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpMaterialId
{
    unsigned short m_value;

    hknpMaterialId() : m_value(0xffffu) {}
    explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};

namespace hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0x0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 0x1,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 0x2,
        ENABLE_INSIDE_HITS = 0x4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 0x8
    };
}

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
}

class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpShapeKeyMask;
class hknpShape;
class hknpTriangleShape;
class hknpBody;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    static inline hkMonitorStream* getInstancePtr();

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream__m_instance.getData();
}

struct hkTimeFunctionHelper
{
    hkMonitorStream* m_streamPtr;

    __forceinline hkTimeFunctionHelper(hkMonitorStream* streamPtr) : m_streamPtr(streamPtr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        hkMonitorStream& stream = *m_streamPtr;
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffffu)
        , m_collisionFilterInfo(0u)
        , m_userData(0ull)
    {
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

__forceinline void hkcdRay_getEndPoint(const hkcdRay& ray, hkVector4f& endOut)
{
    endOut.setAddMul(ray.m_origin, ray.m_direction, ray.m_direction.getComponent<3>());
}

__forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f d = direction;
    d.setComponent<3>(fraction);
    d.zeroIfTrue(d.equalZero());
    ray.m_direction = d;

    hkVector4f invD;
    invD.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    invD.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invD;
    ray.m_origin = origin;
}

__forceinline void hkcdRay_setEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end)
{
    hkVector4f d;
    d.setSub(end, start);
    hkcdRay_setOriginDirection(ray, start, d, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;

    __forceinline hknpRayCastQuery(hkVector4fParameter from, hkVector4fParameter to)
        : m_flags(hkcdRayQueryFlags::ENABLE_INSIDE_HITS)
    {
        hkcdRay_setEndPoints(m_ray, from, to);
    }
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0u;
        m_shapeScaleMode = 0u;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;

    virtual void v4() const;
    virtual void v5() const;
    virtual void v6() const;
    virtual void v7() const;
    virtual void v8() const;
    virtual void v9() const;
    virtual void v10() const;
    virtual void v11() const;
    virtual void v12() const;
    virtual void v13() const;
    virtual void v14() const;
    virtual void v15() const;
    virtual void v16() const;
    virtual void v17() const;
    virtual void v18() const;
    virtual void v19() const;
    virtual void v20() const;
    virtual void v21() const;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

class hknpTriangleShape : public hknpShape
{
};

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float convexRadius);

    __forceinline hknpTriangleShape* getTriangleShape() const
    {
        return reinterpret_cast<hknpTriangleShape*>(const_cast<unsigned char*>(m_buffer));
    }

protected:
    __declspec(align(16)) unsigned char m_buffer[240];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;

    __forceinline hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0)
        , m_shapeTagCodec(0)
        , m_queryTriangle(queryTriangle)
        , m_targetTriangle(targetTriangle)
        , m_externallyAllocatedTriangles(1u)
    {
    }

    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;

        __forceinline BodyInfo()
        {
            reset();
        }

        __forceinline void reset()
        {
            m_bodyId = hknpBodyId(0x7fffffffu);
            m_shapeKey = 0xffffffffu;
            m_shapeMaterialId = hknpMaterialId(0xffffu);
            m_shapeCollisionFilterInfo = 0u;
            m_shapeUserData = 0ull;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;

    __forceinline hknpCollisionResult()
    {
        clear();
    }

    __forceinline void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0u;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>())
    {
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult m_hit;
    hkBool m_hasHit;

    __forceinline hknpClosestHitCollector()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }

    virtual ~hknpClosestHitCollector() {}
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_pad72[0x1e];

    __forceinline const hkTransformf& getTransform() const { return m_transform; }
};

class bhkNPCollisionObject
{
public:
    bool HasInstance() const;
    const hknpBody* GetBody() const;
};

class bhkPickData
{
public:
    hknpRayCastQuery npCastQuery;

    __forceinline const hknpRayCastQuery& QQuery() const { return npCastQuery; }
    void AddAllCollectorRayHit(const hknpCollisionResult& arResult);
};

class hknpShapeQueryInterface
{
public:
    static __forceinline void castRay(
        const hknpRayCastQuery& query,
        const hknpShape& shape,
        const hkTransformf& shapeToWorld,
        hknpCollisionQueryCollector* collector)
    {
        hkMonitorStream* streamPtr = hkMonitorStream::getInstancePtr();
        if (streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(streamPtr->getEnd());
            h->m_commandAndMonitor = "TtCastRay";
            h->setTime();
            streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(streamPtr);

        hknpInplaceTriangleShape triangleShape(0.0f);
        hknpCollisionQueryContext queryContext(0, triangleShape.getTriangleShape());
        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &shapeToWorld;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());
        shape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }
};

// src: PC_PDB_2019 0x140fda430  Projectile::PickSceneGraph::__l15::<lambda_3951ba7e7d986ceb1a09e2341f400625>::operator()
struct lambda_3951ba7e7d986ceb1a09e2341f400625
{
    bool& abIgnoreHead;
    bhkPickData& arPickData;
    bool& bhit;

    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj) const;
};

BSVisit::BSVisitControl lambda_3951ba7e7d986ceb1a09e2341f400625::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj && apColObj->HasInstance())
    {
        const hknpBody* pBody = apColObj->GetBody();
        if (pBody)
        {
            CFilter filter(pBody->m_collisionFilterInfo);
            if (filter.QBipLayer() && !filter.QNoCollision() && (!abIgnoreHead || filter.GetBipedPart() != P_HEAD))
            {
                hkVector4f localStart;
                localStart.setTransformedInversePos(pBody->getTransform(), arPickData.QQuery().m_ray.m_origin);

                hkVector4f worldEnd;
                hkcdRay_getEndPoint(arPickData.QQuery().m_ray, worldEnd);
                hkVector4f localEnd;
                localEnd.setTransformedInversePos(pBody->getTransform(), worldEnd);

                hknpRayCastQuery query(localStart, localEnd);
                hknpClosestHitCollector collector;
                hknpShapeQueryInterface::castRay(query, *pBody->m_shape, pBody->getTransform(), &collector);

                if (collector.m_hasHit)
                {
                    hknpCollisionResult result = collector.m_hit;
                    result.m_hitBodyInfo.m_bodyId = pBody->m_id;
                    result.m_hitBodyInfo.m_shapeMaterialId = pBody->m_materialId;
                    result.m_hitBodyInfo.m_shapeCollisionFilterInfo = pBody->m_collisionFilterInfo;
                    result.m_hitBodyInfo.m_shapeUserData = pBody->m_shape->m_userData;
                    result.m_queryBodyInfo.m_shapeUserData = reinterpret_cast<unsigned __int64>(apColObj);
                    arPickData.AddAllCollectorRayHit(result);
                    bhit = true;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_140fda430

// @f4 0x140fdb240
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_5c3f1ea466157aee1d324f1da157560e> >   bstarray.h:614
namespace f4m_140fdb250 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// Projectile: only the fields read here (a cell pointer at 0xb8, a count at 0x120, flags at 0x260; names assumed)
class Projectile
{
public:
    char cData[0xb8];
    void* pParentCell;          // 0xb8
    char cData2[0x60];
    unsigned int uiCount120;    // 0x120
    char cData3[0x13c];
    unsigned __int64 uiFlags;   // 0x260

    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object it keeps alive)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

// The lambda that marks projectiles to drop: gone, without a cell, or finished.
class lambda_5c3f1ea466157aee1d324f1da157560e
{
public:
    BSContainer::ForEachResult operator()(const ProjectileHandle& arspProjectile, bool& rbRemove) const
    {
        Projectile* pProjectile = arspProjectile.get();
        if (!pProjectile || !pProjectile->pParentCell)
            rbRemove = true;
        else if (pProjectile->IsFlagSet(25) && (pProjectile->uiCount120 == 0 || pProjectile->IsFlagSet(22)))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140fdb250
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ProjectileHandle>::ConditionalRemove<lambda_5c3f1ea466157aee1d324f1da157560e>(
    const lambda_5c3f1ea466157aee1d324f1da157560e& aFunctor, bool abRemoveFast);
}   // namespace f4m_140fdb250

// @f4 0x140fdb330
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_8640bcf29092e8cce29e12c037e11fd3> >   bstarray.h:614
namespace f4m_140fdb340 {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.

class TESObjectREFR;

template <class A, class B> class BSPointerHandleManagerInterface;
class Projectile;
class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<T>, reduced)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult lambda_8640bcf2_op_call(const CellReferenceRemoveFunctor* apFunctor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef, bool& abShouldDelete) const
    {
        return lambda_8640bcf2_op_call(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_140fdb340

// @f4 0x140fdb430
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_b505f105c4c5b4c01c8fd5c41f7cca49> >   bstarray.h:648
namespace f4m_140fdb440 {
// src: PC_PDB_2019 0x140fdb440
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,
// BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Game/Ai/Combat/Projectile.cpp): drops the handles of projectiles
// that are gone or finished; a finished projectile that still exists is taken out of its cell, its 3D is released and
// it is queued for deferred deletion. Its lambda's type name cannot be written in source, so it is a FUN_ member here.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// src: PC_PDB_2019 (TESForm, TESObjectREFR, Projectile: only the fields read here)
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char unk000[0x14];
    uint32_t formID;                // 014
    char unk018[0xb8 - 0x18];
    TESObjectCELL* parentCell;      // 0b8
};

bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue

class Projectile : public TESObjectREFR {
public:
    char unk0c0[0x120 - 0xc0];
    uint32_t uiImpacts;             // 120 (reasoned name)
    char unk124[0x260 - 0x124];
    uint64_t uiFlags;               // 260

    bool GetFlag22() const { return ((uiFlags >> 22) & 1) != 0; }
    bool GetFlag25() const { return ((uiFlags >> 25) & 1) != 0; }
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t auiFormID);
};
extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class TaskQueueInterface {
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<Interface>, reduced)
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of Projectile.cpp handed to ConditionalRemove.
struct ProjectileCleanupFunctor140fdb440 {
    BSContainer::ForEachResult operator()(ProjectileHandle& arHandle, bool& abShouldDelete) const
    {
        Projectile* pProjectile = arHandle.pObject;
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->parentCell ||
                   (pProjectile->GetFlag25() && (!pProjectile->uiImpacts || pProjectile->GetFlag22()))) {
            if (DAT_1458cf080->IsFormIDCreated(pProjectile->formID) && !TESObjectREFR_GetRefPersists(pProjectile)) {
                if (pProjectile->parentCell)
                    pProjectile->parentCell->RemoveReference(pProjectile);
                TaskQueueInterface_pInstance->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // ConditionalRemove<lambda>
    void BSTArray_ConditionalRemove(ProjectileCleanupFunctor140fdb440& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<ProjectileHandle, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove(ProjectileCleanupFunctor140fdb440& aFunctor,
                                                                                bool abRemoveFast);
}   // namespace f4m_140fdb440

// @f4 0x140fdb8f0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::ConstructItems<Projectile *>   bstarray.inl:1352
namespace f4m_140fdb900 {
struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiMatrix3 localRotation;
};

class Projectile;
struct ProjectileVTable {
    void* precedingMethods[0x8c];
    NiAVObject* (*Get3D)(const Projectile*);
};
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21,5> > ProjectileHandle;
extern ProjectileHandle BSUntypedPointerHandle_hNull;
extern ProjectileHandle BSPointerHandleManagerInterface_CreateHandle_2(Projectile* apPtr);

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > GetHandle(T* ptr) {
        if (ptr && !(ptr->refCount & 0x3ff))
            return BSUntypedPointerHandle_hNull;
        return BSPointerHandleManagerInterface_CreateHandle_2(ptr);
    }
};

class Projectile {
public:
    const ProjectileVTable* methods;
    unsigned char referenceState[0x20];
    long refCount;
    class WobbleControl {
        NiMatrix3 OriginalRotation;
        ProjectileHandle hProjectile;
        float fElapsedTime;
    public:
        WobbleControl(Projectile* projectile) : fElapsedTime(0.0f) {
            hProjectile = BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(projectile);
            NiAVObject* object = projectile->methods->Get3D(projectile);
            if (object)
                OriginalRotation = object->localRotation;
        }
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140fdb900
void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::ConstructItems<Projectile*>(
    unsigned aiStartIndex, unsigned aiCount, Projectile* aP0)
{
    Projectile::WobbleControl* next = static_cast<Projectile::WobbleControl*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Projectile::WobbleControl(aP0);
}
}   // namespace f4m_140fdb900

// @f4 0x142ab5e70
// `dynamic initializer for 'bProjectileDebug''   projectile.cpp:120
namespace f4m_142ab5e80 {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace f4m_142ab5e80

// @f4 0x142ab5ed0
// `dynamic initializer for 'bVATSProjectileDebug''   projectile.cpp:122
namespace f4m_142ab5ee0 {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace f4m_142ab5ee0

// @f4 0x142be8ec0
// `dynamic atexit destructor for 'bProjectileDebug''
namespace f4m_142be8ed0 {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace f4m_142be8ed0

// @f4 0x142be8f00
// `dynamic atexit destructor for 'bVATSProjectileDebug''
namespace f4m_142be8f10 {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace f4m_142be8f10

// @f4 0x142be9070
// `dynamic atexit destructor for 'fProjectileDebugDuration''
namespace f4m_142be9080 {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace f4m_142be9080

// @f4 0x142be90b0
// `dynamic atexit destructor for 'fProjectileDefaultWaterSplashSize''
namespace f4m_142be90c0 {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace f4m_142be90c0

// @f4 0x142be90f0
// `dynamic atexit destructor for 'fProjectileMaxPenetration''
namespace f4m_142be9100 {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace f4m_142be9100

// @f4 0x142be9130
// `dynamic atexit destructor for 'fProjectileNearMissDist''
namespace f4m_142be9140 {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace f4m_142be9140
