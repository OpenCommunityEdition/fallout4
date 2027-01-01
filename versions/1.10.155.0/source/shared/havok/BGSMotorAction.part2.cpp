#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"

// @f4 0x140059c20
// BGSMotorAction::GetVelForce   bgsmotoraction.cpp:495
namespace f4m_140059c20 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Sub20 {
    uint8_t unk00[0x20];
    __m128 vec20;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0059c20 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern Sub20* ExtraInitActions_Find(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140059c20
bool fn_140059c20(Obj0059c20* self, __m128* outVec) {
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x16);
    }
    if (e) {
        Sub20* s = ExtraInitActions_Find(e, 1);
        if (s) {
            *outVec = s->vec20;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059c20

// @f4 0x140059df0
// BGSMotorAction::IsOn   bgsmotoraction.cpp:561
namespace f4m_140059df0 {
struct BSReadWriteLock_140059df0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140059df0
{
    explicit BSAutoWriteLock_140059df0(BSReadWriteLock_140059df0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140059df0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140059df0* lock;
};

struct Result_140059df0
{
    char pad00[0x30];
    uint8_t flag;               // 0x30
};

struct Table_140059df0
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_140059df0 lock;     // 0x20
};

struct Found_140059df0;
Found_140059df0* BaseExtraList_GetExtraData(void* entries, uint8_t kind);
Result_140059df0* ExtraInitActions_Find(Found_140059df0* found, int arg);

struct Owner_140059df0
{
    char pad00[0x100];
    Table_140059df0* table;     // 0x100

    bool BGSMotorAction_IsOn();
};

bool Owner_140059df0::BGSMotorAction_IsOn()
{
    Table_140059df0* t = table;
    Found_140059df0* found;
    {
        BSAutoWriteLock_140059df0 guard(&t->lock);
        found = BaseExtraList_GetExtraData(t->entries, 0x16);
    }
    if (found)
    {
        Result_140059df0* r = ExtraInitActions_Find(found, 1);
        if (r && r->flag)
            return true;
    }
    return false;
}
}   // namespace f4m_140059df0

// @f4 0x14005a250
// BGSMotorAction::FanMotor::FanMotor   bgsmotoraction.cpp:179
namespace f4m_14005a250 {
// src: PC_PDB_2019 0x14005a250 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class InitActionI
{
public:
    InitActionI() : unk08(0) {}
    virtual ~InitActionI();

    uint64_t unk08;   // 08
};

struct hkRefPtr_BGSMotorAction_Action
{
    hkRefPtr_BGSMotorAction_Action() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

namespace BGSMotorAction {
class FanMotor : public InitActionI
{
public:
    FanMotor(BSFixedString const&, hkVector4f const&, bool);

    hkRefPtr_BGSMotorAction_Action spAction;   // 10 hkRefPtr<BGSMotorAction::Action>
    BSFixedString Target;   // 18
    hkVector4f VelForce;   // 20 hkVector4f
    bool bOn;   // 30
};
}


BGSMotorAction::FanMotor::FanMotor(BSFixedString const& arTarget, hkVector4f const& arVelForce, bool abOn)
    : spAction(), Target(arTarget), VelForce(*(const __m128*)((const uint8_t*)&arVelForce + 0x0)), bOn(abOn)
{
}
}   // namespace f4m_14005a250

// @f4 0x14005aaa0
// BSTDerivedCreator<BGSMotorAction::FanMotor,InitActionI>::Create   bstcreatefactory.h:110
namespace f4m_14005aaa0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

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

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
void BSFixedString_ctor(void* string);

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSFixedString {
    BSFixedString() { BSFixedString_ctor(this); }

    const char* data;
};

// An action run when an object is set up.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InitActionI {
public:
    InitActionI() : owner(0) {}
    virtual ~InitActionI();

    void* owner;
};

// The default spin axis and speed.  src: reasoned (.rdata)
extern const __m128 DAT_142c4cb10;

namespace BGSMotorAction {
// Spins a fan part of an object.  src: RTTI (vtable name); layout src: reasoned
class FanMotor : public InitActionI {
public:
    FanMotor() : node(0), axis(DAT_142c4cb10), running(false)
    {
    }
    ~FanMotor();

    void* node;
    BSFixedString nodeName;
    __m128 axis;
    bool running;
};
}

// Allocates and constructs a new BGSMotorAction::FanMotor.  src: modding community (Buffout 4 PDB)
template <>
InitActionI* BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x40, 0, false);  // sizeof(BGSMotorAction::FanMotor)
    return memory ? new (memory) BGSMotorAction::FanMotor : 0;
}
}   // namespace f4m_14005aaa0

// @f4 0x14005acd0
// BGSMotorAction::FanMotor::OnDetach   bgsmotoraction.cpp:237
namespace f4m_14005acd0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iIndex(-1) {}
    NiPointer<NiAVObject> spBone;
    int iIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};

class hknpBSWorld;

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld

class TESObjectREFR {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiAVObject* Get3D() const;   // slot 0x460/8
};

namespace BGSMotorAction {

class Action : public hkReferencedObject {
public:
    bool Detach(hknpBSWorld* apWorld);
};

class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnAttach(TESObjectREFR& arReference);
    virtual unsigned int OnDetach(TESObjectREFR& arReference);
    char pad08[0x8];
};

class FanMotor : public InitActionI {
public:
    virtual unsigned int OnDetach(TESObjectREFR& arReference);

    hkRefPtr<Action> spAction;   // 0x10
    BSFixedString Target;        // 0x18
};

// src: PC_PDB_2019 0x14005acd0
unsigned int FanMotor::OnDetach(TESObjectREFR& arReference)
{
    unsigned int uiresult = 5;
    if (spAction) {
        NiAVObject* p3D = arReference.Get3D();
        if (p3D) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(p3D, Target, refData)) {
                bhkNPCollisionObject* pcollisionObject =
                    refData.spBone ? bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone) : 0;
                if (pcollisionObject) {
                    hknpBSWorld* pworld = bhkNPCollisionObject_AccessWorld(pcollisionObject);
                    if (pworld) {
                        spAction->Detach(pworld);
                        spAction = 0;
                        uiresult = 0;
                    }
                } else {
                    uiresult = 3;
                }
            } else {
                uiresult = 2;
            }
        } else {
            uiresult = 1;
        }
    }
    return uiresult;
}

}
}   // namespace f4m_14005acd0

// @f4 0x14005ae00
// BGSMotorAction::FanMotor::OnInit   bgsmotoraction.cpp:186
namespace f4m_14005ae00 {
class NiAVObject : public NiRefObject {};
class hknpBSWorld;
struct hknpBodyId {
    unsigned int value;
};
class BSFlattenedBoneRef {
public:
    NiPointer<NiAVObject> spBone;
    int index;
    BSFlattenedBoneRef() : index(-1) {}
};
class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arRef);
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    hknpBodyId GetBodyId() const;
};
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apCollision);

class hknpAction : public hkReferencedObject {
public:
    void* m_world;
    hknpAction() : m_world(0) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;
    hknpUnaryAction(hknpBodyId aId) : m_bodyId(aId) {}
};

namespace BGSMotorAction {
class Action : public hknpUnaryAction {
public:
    Action(hknpBodyId aId, const hkVector4f& arVel)
        : hknpUnaryAction(aId), VelForce(arVel), bOn(false), bAttached(false) {}
    bool Attach(hknpBSWorld* apWorld);
    hkVector4f VelForce;
    bool bOn;
    bool bAttached;
};
class InitActionI {
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arReference) = 0;
    void* pOwner;
};
class FanMotor : public InitActionI {
public:
    virtual unsigned int OnInit(TESObjectREFR& arReference);
    hkRefPtr<Action> spAction;
    BSFixedString Target;
    hkVector4f VelForce;
    bool bOn;
};

// src: PC_PDB_2019 0x14005ae00
unsigned int FanMotor::OnInit(TESObjectREFR& arReference)
{
    // Q4: the shared TESObjectREFR layout omits the Get3D virtual slot.
    typedef NiAVObject* (*Get3DFn)(TESObjectREFR*);
    unsigned int result = 1;
    NiAVObject* root = (*reinterpret_cast<Get3DFn**>(&arReference))[140](&arReference);
    if (root) {
        BSFlattenedBoneRef refData;
        if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData) && refData.spBone) {
            bhkNPCollisionObject* col = bhkNPCollisionObject::GetbhkNPCollisionObject(refData.spBone);
            if (col) {
                hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(col);
                if (world) {
                    if (!spAction) {
                        hknpBodyId id = col->GetBodyId();
                        spAction = new Action(id, VelForce);
                        spAction->bOn = bOn;
                    } else {
                        spAction->VelForce = VelForce;
                        spAction->bOn = bOn;
                    }
                    result = spAction->Attach(world) ? 0 : 4;
                } else {
                    result = 3;
                }
            } else {
                result = 2;
            }
        } else {
            result = 2;
        }
    }
    return result;
}
}
}   // namespace f4m_14005ae00

// @f4 0x14005b030
// BGSMotorAction::FanMotor::Remove   bgsmotoraction.cpp:292
namespace f4m_14005b030 {
struct NiAVObject : public NiRefObject
{
};

template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

struct BSFlattenedBoneRef
{
    NiPointer<NiAVObject> spBone;
    int iIndex;

    BSFlattenedBoneRef() : iIndex(-1) {}
};

struct TESObjectREFR_VTable
{
    void* slots[0x460 / 8];
    NiAVObject* (__fastcall* Get3D)(const TESObjectREFR*);
};

struct bhkNPCollisionObject;
struct hknpBSWorld;

struct InitActionI
{
    virtual ~InitActionI();
    void* upNext;
};

namespace BGSMotorAction
{
    enum Errors
    {
        ERR_OK = 0,
        ERR_NO_3D = 1,
        ERR_BAD_TARGET = 2,
        ERR_NO_WORLD = 3,
        ERR_ALREADY_ADDED = 4,
        ERR_NOT_FOUND = 5
    };

    struct Action : public hkReferencedObject
    {
    };

    struct FanMotor : public InitActionI
    {
        mutable hkRefPtr<Action> spAction;
        BSFixedString Target;
        hkVector4f VelForce;
        bool bOn;

        Errors BGSMotorAction_FanMotor_Remove(TESObjectREFR& arReference) const;
    };
}

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&) throw();
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(NiAVObject*);
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject*);
bool BGSMotorAction_Action_Detach(BGSMotorAction::Action*, hknpBSWorld*);

BGSMotorAction::Errors BGSMotorAction::FanMotor::BGSMotorAction_FanMotor_Remove(TESObjectREFR& arReference) const
{
    Errors result = ERR_NOT_FOUND;
    if (spAction)
    {
        result = ERR_NO_3D;
        NiAVObject* p3D = (*(TESObjectREFR_VTable**)&arReference)->Get3D(&arReference);
        if (p3D)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(p3D, Target, refData))
            {
                if (refData.spBone.m_pObject)
                {
                    bhkNPCollisionObject* pCol = bhkNPCollisionObject_GetbhkNPCollisionObject(refData.spBone.m_pObject);
                    if (pCol)
                    {
                        hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(pCol);
                        if (pWorld)
                        {
                            BGSMotorAction_Action_Detach(spAction, pWorld);
                            result = ERR_OK;
                        }
                        else
                        {
                            result = ERR_NO_WORLD;
                        }
                    }
                }
            }
        }

        spAction = 0;
    }

    return result;
}
}   // namespace f4m_14005b030
