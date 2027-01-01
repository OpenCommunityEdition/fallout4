#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3A.h"
#include <stdint.h>

// @f4 0x140fbdd70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fbdd80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbdd80

// @f4 0x140fbddc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fbddd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbddd0

// @f4 0x140fbde10
// HitData::HitData   hitdata.cpp:80
namespace f4m_140fbde20 {
struct TimerBlock;
struct TrackedObject;

void DamageImpactData_ctor(TrackedObject* object);
void BGSObjectInstance_ctor(TimerBlock* block, void* first, void* second);
void HitData_ClearData(TrackedObject* object);

// Reference to another object by pointer and ID.
struct ObjectRef
{
    void* object;
    uint32_t id;

    void Clear()
    {
        object = 0;
        id = 0;
    }
};

// Pair of links with a count between them.
struct LinkPair
{
    void* first;
    uint64_t count;
    void* second;

    void Clear()
    {
        first = 0;
        second = 0;
    }
};

struct TrackedObject
{
    uint8_t base[0x40];
    ObjectRef target;    // 0x40
    void* source;        // 0x50
    uint8_t timer[0x20]; // 0x58
    LinkPair links;      // 0x78
    uint8_t pad90[0x38];
    int32_t index;       // 0xc8

    TrackedObject* HitData_ctor();
};

// Constructs the object: base part, cleared references, the timer, no index, then the shared reset.
TrackedObject* TrackedObject::HitData_ctor()
{
    DamageImpactData_ctor(this);
    target.Clear();
    source = 0;
    BGSObjectInstance_ctor((TimerBlock*)timer, 0, 0);
    links.Clear();
    index = -1;
    HitData_ClearData(this);
    return this;
}
}   // namespace f4m_140fbde20

// @f4 0x140fbde70
// HitData::HitData   hitdata.cpp:87
namespace f4m_140fbde80 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
    uint8_t pad90[0x38];
    unsigned int mc8; // +0xc8
};

void BGSObjectInstance_ctor(void*, int, int);
void HitData_Copy(void*, void*);
void DamageImpactData_ctor(void*, void*);

void* HitData_ctor_2(Object* apArg1, void* apArg2)
{
    DamageImpactData_ctor(apArg1, apArg2);
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    BGSObjectInstance_ctor(&apArg1->m58, 0, 0);
    apArg1->m78 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->mc8 = 0xffffffff;
    HitData_Copy(apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_140fbde80

// @f4 0x140fbdee0
// HitData::~HitData   hitdata.cpp:94
namespace f4m_140fbdef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
    uint8_t pad38[0x18];
    Object4* m50; // +0x50
    uint8_t pad58[0x8];
    Object3* m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BGSTypedFormValuePair_Clear(Object2*);
void BSTSmartPointerIntrusiveRefCount_Release(void*);

void HitData_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m88;
    if (sub->m0 != 0)
    {
        BGSTypedFormValuePair_Clear(sub);
    }
    BSTSmartPointerIntrusiveRefCount_Release(apArg1->m78);
    if (apArg1->m60 != 0)
    {
        Object3* value4 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object4* value6 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object5* value8 = apArg1->m30;
        long count2 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count2 == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_140fbdef0

// @f4 0x140fbdf60
// HitData::ClearData   hitdata.cpp:102
namespace f4m_140fbdf70 {
struct RefObject_140fbdf70
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle_140fbdf70
{
    ~Handle_140fbdf70() throw()
    {
        RefObject_140fbdf70* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_140fbdf70* object;    // 0x08
};

void BGSObjectInstance_ctor(Handle_140fbdf70* out, void* a, void* b) throw();
void BGSObjectInstance_op_assign(void* out, const Handle_140fbdf70& handle) throw();
void BSTSmartPointerIntrusiveRefCount_Release(void* p) throw();
void BGSTypedFormValuePair_Clear(void* p) throw();

struct Thing_140fbdf70
{
    char pad00[0x58];
    char field58[0x10];
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    void* p78;                      // 0x78
    void* p80;                      // 0x80
    char field88[0x8];              // 0x88
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pa0;                      // 0xa0
    void* pa8;                      // 0xa8
    float fb0;                      // 0xb0
    float fb4;                      // 0xb4
    uint64_t pb8;                   // 0xb8
    uint64_t pc0;                   // 0xc0
    char padc8[4];
    uint32_t pcc;                   // 0xcc
    int32_t pd0;                    // 0xd0

    void HitData_ClearData();
};

void Thing_140fbdf70::HitData_ClearData()
{
    pd0 = -1;
    p90 = 0;
    p98 = 0;
    pa0 = 0;
    pa8 = 0;
    {
        Handle_140fbdf70 h;
        BGSObjectInstance_ctor(&h, 0, 0);
        BGSObjectInstance_op_assign(&field58, h);
    }
    void** q = &p68;
    q[0] = 0;
    q[1] = 0;
    void* p = p78;
    if (p)
    {
        p78 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(p);
    }
    p80 = 0;
    BGSTypedFormValuePair_Clear(&field88);
    pb8 = 0;
    pcc = 0;
    pc0 = 0x3f800000;
    fb4 = 1.0f;
    fb0 = 1.0f;
}
}   // namespace f4m_140fbdf70

// @f4 0x140fbe040
// HitData::InitializeHitData   hitdata.cpp:244
namespace f4m_140fbe050 {
struct BSTSmartPointerIntrusiveRefCount {};
class VATSCommand {
public:
    volatile long refCount;
    uint32_t actionID;
    uint32_t hTargetRef;
    uint8_t pad[0x121 - 0xc];
    uint8_t flags121;
};
template <class T, class Policy> struct BSTSmartPointer { T* pPtr; };

class TBOInstanceData {
public:
    virtual ~TBOInstanceData() throw() {}
    volatile long refCount;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() throw()
    {
        TBOInstanceData* pending = spInstanceData;
        if (pending && !_InterlockedDecrement(&pending->refCount))
            delete pending;
    }
    void* pObject;
    TBOInstanceData* spInstanceData;
};
class BGSEquipIndex { public: uint32_t index; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;
    __forceinline void DecRef() throw()
    {
        if (!((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1[5];
    BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const throw();
};
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

extern Actor* pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* hRef, NiPointer<TESObjectREFR>* out) throw();
void __declspec(noalias) BSTSmartPointerIntrusiveRefCount_Release(VATSCommand* p) throw();
bool ActionPoints_IsMeleeAttackAction(uint32_t actionID) throw();

class HitData {
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& aWeapon, BGSEquipIndex aIndex, bool abIsMelee) throw();
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw();

    uint8_t pad0[120];
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    uint8_t pad1[16];
    float fHealthDamage, fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage, fResistedTypedDamage;
    uint32_t eStagger;
    uint8_t pad2[20];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140fbe050
void HitData::InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw()
{
    VATSCommand* command = aspVATSCommand.pPtr;
    if (!command || !command->hTargetRef)
        return;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(&command->hTargetRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (!refr)
        return;
    VATSCommand* incoming = aspVATSCommand.pPtr;
    VATSCommand* previous = spVATSCommand.pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        spVATSCommand.pPtr = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    VATSCommand* current = spVATSCommand.pPtr;
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        Actor* target = refr->formType == 0x41 ? (Actor*)refr : 0;
        Actor* player = pPlayer;
        InitializeHitData(player, target, weapon, BGSEquipIndex_DEFAULT, ActionPoints_IsMeleeAttackAction(current->actionID));
    }
    if (!(aspVATSCommand.pPtr->flags121 & 0x80)) {
        uiFlags &= 0xfffffe07;
        *(uint64_t*)&fHealthDamage = 0;
        fTargetedLimbDamage = 0;
        *(uint64_t*)&fResistedPhysicalDamage = 0;
        eStagger = 0;
    }
    refr->handleRef.DecRef();
}
}   // namespace f4m_140fbe050

// @f4 0x140fbe1c0
// HitData::InitializeHitData   hitdata.cpp:267
namespace f4m_140fbe1d0 {
// src: PC_PDB_2019 0x140fbe1d0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle) {
        m_uiHandle = arHandle.m_uiHandle;
        return *this;
    }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0) {
                pOld->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Havok-to-game world scale.
extern __m128 vHk2BSScaleSC_f;  // vHk2BSScaleSC

class NiPoint3A : public NiPoint3 {
public:
    float fPad;
};

inline void HkToNi(const hkVector4f& arVector, NiPoint3& arPoint) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, vHk2BSScaleSC_f);
    arPoint.x = _mm_cvtss_f32(v);
    arPoint.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    arPoint.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
}

inline void HkToNiPair(const hkVector4f& arVector, NiPoint3& arA, NiPoint3& arB) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, vHk2BSScaleSC_f);
    const float x = _mm_cvtss_f32(v);
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
    arA.x = x;
    arA.y = y;
    arA.z = z;
    arB.x = x;
    arB.y = y;
    arB.z = z;
}

class bhkNPCollisionObject : public NiRefObject {};

struct DamageImpactData {
    NiPoint3A kLocation;   // 0x00
    NiPoint3A kNormal;     // 0x10
    NiPoint3A kVelocity;   // 0x20
    NiPointer<bhkNPCollisionObject> spCollisionObj;  // 0x30
    void* pUnknown38;
};

class Actor;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public TESObjectREFRBases, public ActorValueOwner {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

enum STAGGER_MAGNITUDE { STAGGER_NONE = 0 };

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStagger);
};

class TrapData {
public:
    BSPointerHandle<TESObjectREFRBases> hTrap;  // 0x00
    float fDamage;                         // 0x04
    float fLeveledDamage;                  // 0x08
    float fMinVelocity;                    // 0x0c
    float fPushBack;                       // 0x10
    float fDeathPushback;                  // 0x14
    float fStagger;                        // 0x18
    bool bContinuous;                      // 0x1c
    hkVector4f kPushbackVector;            // 0x20
    hkVector4f kHitLocation;               // 0x30
    unsigned int eMaterial;                // 0x40
};

class HitData {
public:
    void InitializeHitData(TrapData& arTrapData, Actor* apTarget);

private:
    void ReduceDamage(bool abUnknown);
    void SetSourceRef(BSPointerHandle<TESObjectREFRBases> ahSourceRef) { hSourceRef = ahSourceRef; }
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;               // 0x00
    BSPointerHandle<Actor> hAggressor;         // 0x40
    BSPointerHandle<Actor> hTarget;            // 0x44
    BSPointerHandle<TESObjectREFRBases> hSourceRef;  // 0x48
    void* spAttackData;       // 0x50
    void* pWeaponObject;      // 0x58
    void* pWeaponData;        // 0x60
    void* pCriticalEffect;    // 0x68
    void* pHitEffect;         // 0x70
    void* spVATSCommand;      // 0x78
    const void* pAmmo;        // 0x80
    void* pDamageTypesA;      // 0x88
    float fHealthDamage;      // 0x90
    float fTotalDamage;       // 0x94
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;  // 0xac
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;          // 0xb8
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    unsigned int EquipIndex;  // 0xc8
    unsigned int uiMaterial;  // 0xcc
    unsigned int eDamageLimb; // 0xd0
};

// Fills the hit from a trap's damage, impact vectors (scaled from Havok space), push-back, stagger and material.
void HitData::InitializeHitData(TrapData& arTrapData, Actor* apTarget) {
    const float fDamage = arTrapData.fLeveledDamage + arTrapData.fDamage;
    if (apTarget) {
        hTarget = apTarget->GetActorHandle();
    }
    fHealthDamage = fDamage;
    fTotalDamage = fDamage;
    ReduceDamage(false);
    DetermineOutcome();
    SetSourceRef(arTrapData.hTrap);
    ImpactData.spCollisionObj = nullptr;
    HkToNi(arTrapData.kHitLocation, ImpactData.kLocation);
    HkToNiPair(arTrapData.kPushbackVector, ImpactData.kNormal, ImpactData.kVelocity);
    fPushBack = arTrapData.fPushBack;
    eStagger = CombatFormulas::CalcStagger(nullptr, apTarget, static_cast<int>(arTrapData.fStagger));
    uiMaterial = arTrapData.eMaterial;
}
}   // namespace f4m_140fbe1d0

// @f4 0x140fbea60
// HitData::InitializeHitData   hitdata.cpp:434
namespace f4m_140fbea70 {
// src: PC_PDB_2019 0x140fbea70 (function name and parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases, layouts and sizes of the
// stand-in types; ranges this function does not touch are gaps named by their offset)

// TESObjectWEAP::ucDefaultNumProjectiles (src: PDB 1.10.155): the shared map has no name at this address, so it is
// read through its address.
extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;

class Actor;
class BGSAttackData;
class bhkNPCollisionObject;
class SpellItem;
class TESAmmo;
class VATSCommand;
class BSTArrayHeapAllocator;
template <class TArrayElement, class TArrayAllocator>
class BSTArray;
template <class TTupleFirst, class TTupleSecond>
struct BSTTuple;
namespace BGSTypedFormValuePair
{
    union SharedVal;
}
enum STAGGER_MAGNITUDE : int;
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM : int;
}

// src: PDB 1.10.155 (class template, the member, the size, 0x8)
template <class TNiObject>
class NiPointer
{
public:
    TNiObject* m_pObject;
};

// src: PDB 1.10.155 (struct, members, the size, 0x40; 16-byte aligned like the shared OBJ_REFR over NiPoint3A)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};

// src: PDB 1.10.155 (class, base over the shared TESForm, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class, base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x68 - 0x20];
};

// src: PDB 1.10.155 (class, the size, 0x10)
class TBO_InstanceData
{
public:
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class template over the shared BSUntypedPointerHandle<21,5>: base, the copy constructor and the
// copy assignment with their parameters, the bodies of their kept copies 0x14001ea00 and 0x140020520)
template <class THandleTarget, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) { this->iBits = ahThat.iBits; }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class, GetHandle, the size, 0x110)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    unsigned char unknown000[0x110];
};

// src: PDB 1.10.155 (class, base, GetActorHandle, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (struct, empty)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, the member, the size, 0x8)
template <class TSmartTarget, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TSmartTarget* pPtr;
};

// src: PDB 1.10.155 (class, base, members, GetNumProjectiles with its parameter and its body, the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    // src: PDB 1.10.155 (struct, the member read here at its offset, the size, 0x30)
    struct RangedData
    {
        unsigned char unknown000[0x2c];
        unsigned char cNumProjectiles;
        unsigned char unknown02d[0x3];
    };

    // src: PDB 1.10.155 (struct, base, the member read here at its offset, the size, 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char unknown0a0[0x138 - 0xa0];
    };

    // src: PDB 1.10.155 (struct, base, the size, 0x138)
    struct Data : public InstanceData
    {
    };

    unsigned char GetNumProjectiles(const InstanceData* apData) const
    {
        unsigned char ucNumProjectiles = TESObjectWEAP_ucDefaultNumProjectiles;
        if (apData && apData->pRangedData)
            ucNumProjectiles = apData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            ucNumProjectiles = WeaponData.pRangedData->cNumProjectiles;
        return ucNumProjectiles;
    }

    unsigned char unknown068[0x198 - 0x68];
    Data WeaponData;
    unsigned char unknown2d0[0x300 - 0x2d0];
};

// src: PDB 1.10.155 (class, the member, the size, 0x4)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (class, members, the assignment, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, QObject, QInstanceData, the size, 0x10)
template <class TInstanceForm>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    TInstanceForm* QObject() const { return static_cast<TInstanceForm*>(pObject); }
    const typename TInstanceForm::InstanceData* QInstanceData() const
    {
        return static_cast<const typename TInstanceForm::InstanceData*>(spInstanceData.pPtr);
    }
};

// src: PDB 1.10.155 (class, base, members, IsFlagSet with its parameter and its body, GetDistanceDamageMult, the
// size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }
    float GetDistanceDamageMult(TESObjectREFR* apTarget) const;

    unsigned char unknown110[0x218 - 0x110];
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
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
    unsigned char unknown26a[0x270 - 0x26a];
};

// src: PDB 1.10.155 (class, members, Flag with its enumerators, IsFlagSet and SetFlag with their parameters and
// bodies, the called members with their parameters, the size, 0xe0)
class HitData
{
public:
    enum Flag
    {
        HD_BLOCKED = 1,
        HD_BLOCK_WITH_WEAPON = 2,
        HD_BLOCK_CANDIDATE = 4,
        HD_CRITICAL = 8,
        HD_CRITICAL_ON_DEATH = 0x10,
        HD_FATAL = 0x20,
        HD_DISMEMBER_LIMB = 0x40,
        HD_EXPLODE_LIMB = 0x80,
        HD_CRIPPLE_LIMB = 0x100,
        HD_DISARM = 0x200,
        HD_DISABLE_WEAPON = 0x400,
        HD_SNEAK_ATTACK = 0x800,
        HD_IGNORE_CRITICAL = 0x1000,
        HD_PREDICT_DAMAGE = 0x2000,
        HD_PREDICT_BASE_DAMAGE = 0x4000,
        HD_BASH = 0x8000,
        HD_TIMED_BASH = 0x10000,
        HD_POWER_ATTACK = 0x20000,
        HD_MELEE_ATTACK = 0x40000,
        HD_RICOCHET = 0x80000,
        HD_EXPLOSION = 0x100000
    };

    void InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile);

    bool IsFlagSet(Flag aeFlag) const { return (uiFlags & aeFlag) != 0; }
    void SetFlag(Flag aeFlag, bool abValue)
    {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    void MultLimbDamage();

private:
    float DetermineCriticalDamage();
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult);
    void AdjustAttackDamage();
    void SetTargetedLimb(Projectile* apProjectile);
    void ReduceDamage(bool abIgnoreBlocking);
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    BGSEquipIndex EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
    unsigned char unknown0d4[0xe0 - 0xd4];
};

// src: PC_PDB_2019 0x140fbea70
void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile)
{
    SetFlag(HD_RICOCHET, apProjectile->IsFlagSet(0x1000000000ull)); // the projectile's flag bit 36
    if (apAggressor)
        hAggressor = apAggressor->GetActorHandle();
    if (apTarget)
        hTarget = apTarget->GetActorHandle();
    Weapon = apProjectile->WeaponSource;
    EquipIndex = apProjectile->EquipIndex;
    pAmmo = apProjectile->pAmmoSource;
    hSourceRef = apProjectile->GetHandle();
    fHealthDamage = apProjectile->fDamage;
    float fProjectileCount;
    if (Weapon.QObject())
        fProjectileCount = (float)Weapon.QObject()->GetNumProjectiles(Weapon.QInstanceData());
    else
        fProjectileCount = 1.0f;
    float fPower = 0.0f;
    if (apProjectile->fPower >= 0.0f)
        fPower = apProjectile->fPower;
    float fDamageMult = apProjectile->GetDistanceDamageMult(apTarget) * fPower * fProjectileCount;
    fHealthDamage *= fDamageMult;
    float fCriticalHealthDamage = DetermineCriticalDamage();
    float fCriticalPhysicalDamage = fCriticalHealthDamage;
    float fBaseHealthDamage = fHealthDamage;
    float fBasePhysicalDamage = fHealthDamage; // Q14: the physical damage before the weapon damage is collected, kept for the bytes (the PDB lists no such local); without it (fBaseHealthDamage used in its place) the function is the same 789 B with 8 B differing, the float register choices in the critical-damage sums
    fPhysicalDamage = fBasePhysicalDamage;
    CollectDamage(Weapon, fDamageMult);
    fCriticalHealthDamage += (fHealthDamage - fBaseHealthDamage) * (fCriticalDamageMult - 1.0f);
    fCriticalPhysicalDamage += (fPhysicalDamage - fBasePhysicalDamage) * (fCriticalDamageMult - 1.0f);
    fTotalDamage = fHealthDamage;
    AdjustAttackDamage();
    SetFlag(HD_BLOCK_CANDIDATE, apProjectile->IsFlagSet(0x8000000ull)); // the projectile's flag bit 27
    fHealthDamage += fCriticalHealthDamage;
    fPhysicalDamage += fCriticalPhysicalDamage;
    SetTargetedLimb(apProjectile);
    ReduceDamage(!IsFlagSet(HD_BLOCK_CANDIDATE));
    if (fProjectileCount > 1.0f)
    {
        float fInverseCount = 1.0f / fProjectileCount;
        fHealthDamage *= fInverseCount;
        fPhysicalDamage *= fInverseCount;
        fTotalDamage *= fInverseCount;
        fTargetedLimbDamage *= fInverseCount;
        fResistedTypedDamage *= fInverseCount;
        fResistedPhysicalDamage *= fInverseCount;
    }
    MultLimbDamage();
    DetermineOutcome();
}
}   // namespace f4m_140fbea70

// @f4 0x140fbed80
// HitData::InitializeHitData   hitdata.cpp:496
namespace f4m_140fbed90 {
struct Target_140fbed90 {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c[0x44];
    float unk90;
    float unk94;
};

uint32_t* Actor_GetActorHandle(void* source, void* out);
uint32_t* TESObjectREFR_GetHandle(void* source, void* out);
void HitData_ReduceDamage(Target_140fbed90* target, int flag);
void HitData_DetermineOutcome(Target_140fbed90* target);

void HitData_InitializeHitData(Target_140fbed90* target, void* sourceA, void* sourceB, float value)
{
    if (sourceA != 0) {
        uint32_t scratch;
        target->unk40 = *Actor_GetActorHandle(sourceA, &scratch);
        target->unk48 = *TESObjectREFR_GetHandle(sourceA, &scratch);
    }

    if (sourceB != 0) {
        uint32_t scratch;
        target->unk44 = *Actor_GetActorHandle(sourceB, &scratch);
    }

    target->unk90 = value;
    target->unk94 = value;
    HitData_ReduceDamage(target, 0);
    HitData_DetermineOutcome(target);
}
}   // namespace f4m_140fbed90

// @f4 0x140fbee20
// HitData::InitializeExplosionData   hitdata.cpp:517
namespace f4m_140fbee30 {
// Intrusively reference-counted object (count at +8, deleting destructor in slot 0).
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    long refCount;
};

// Object pointer plus a counted owner reference; released by hand.
struct SharedTarget {
    void* object;
    RefCountedObject* owner;

    SharedTarget* BGSObjectInstance_ctor_2(const SharedTarget& other);
    void Release() {
        RefCountedObject* current = owner;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class ObjectHandle {
public:
    ObjectHandle();
    uint32_t handle;
};

extern ObjectHandle BSUntypedPointerHandle_hNull;

struct SourceObject {
    uint8_t unk000[0x5b0];
    SharedTarget unk5b0;
    uint8_t unk5c0[0x38];
    uint32_t unk5f8;

    bool IsFlag7Set() const { return (unk5f8 >> 7) & 1; }
    float Explosion_GetDamage();
    void* Explosion_GetExplosionBase();
    ObjectHandle TESObjectREFR_GetHandle();
};

struct TargetState {
    uint8_t unk00[0x40];
    ObjectHandle unk40;
    uint32_t unk44;
    ObjectHandle unk48;

    void HitData_InitializeExplosionData(void* first, void* second, SharedTarget* target, void* extra, float scale, float value);
    void HitData_InitializeExplosionData_2(void* first, void* second, SourceObject* source, float value);
};

void TargetState::HitData_InitializeExplosionData_2(void* first, void* second, SourceObject* source, float value) {
    SharedTarget target;
    target.BGSObjectInstance_ctor_2(source->unk5b0);
    HitData_InitializeExplosionData(first, second, &target, source->Explosion_GetExplosionBase(), source->Explosion_GetDamage(), value);
    target.Release();
    unk48 = source->TESObjectREFR_GetHandle();
    if (source->IsFlag7Set())
        unk40 = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140fbee30

// @f4 0x140fbef00
// HitData::InitializeExplosionData   hitdata.cpp:534
namespace f4m_140fbef10 {
enum STAGGER_MAGNITUDE { kNone };
template <int IndexBits, int GenerationBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &r) : value(r.value) {}
  BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &r) {
    value = r.value;
    return *this;
  }
};
template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  U handle;
  BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class ActorBase {
public:
  virtual ~ActorBase();
  char state[0x50];
};
class Actor : public ActorBase, public ActorValueOwner {
public:
  BSPointerHandle<Actor> GetActorHandle();
};
class TESObjectREFR;
class TESObjectWEAP;
class TESAmmo;
class BGSExplosion;
class BGSObjectInstance {
public:
  void *object;
  void *data;
  BGSObjectInstance &operator=(const BGSObjectInstance &);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcExplosionStagger(ActorValueOwner *apTarget,
                                                BGSExplosion *apExplosion,
                                                float afPower);
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT {};
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
extern Actor *TESObjectREFR_pPlayerRefr;

class HitData {
public:
  char ImpactData[64];
  BSPointerHandle<Actor> hAggressor, hTarget;
  BSPointerHandle<TESObjectREFR> hSourceRef;
  void *spAttackData;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  void *pCriticalEffect, *pHitEffect, *spVATSCommand;
  TESAmmo *pAmmo;
  void *pDamageTypesA;
  float fHealthDamage, fTotalDamage, fPhysicalDamage, fTargetedLimbDamage,
      fPercentBlocked, fResistedPhysicalDamage, fResistedTypedDamage;
  STAGGER_MAGNITUDE eStagger;
  float fSneakAttackBonus, fBonusHealthDamageMult, fPushBack, fReflectedDamage,
      fCriticalDamageMult;
  unsigned uiFlags, EquipIndex;
  bool HasFlag(unsigned i) const { return ((uiFlags >> i) & 1) != 0; }
  void InitializeExplosionData(Actor *apExplosionOwner, Actor *apTarget,
                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                               BGSExplosion &arExplosion, float afDamage,
                               float afPower);

private:
  float DetermineCriticalDamage();
  void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP> &, float);
  void AdjustAttackDamage();
  void ReduceDamage(bool);
  void DetermineOutcome();
};

// src: PC_PDB_2019 0x140fbef10
void HitData::InitializeExplosionData(
    Actor *apExplosionOwner, Actor *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSExplosion &arExplosion,
    float afDamage, float afPower) {
  uiFlags |= 0x100000;
  if (apExplosionOwner)
    hAggressor = apExplosionOwner->GetActorHandle();
  if (apTarget)
    hTarget = apTarget->GetActorHandle();
  Weapon = arWeapon;
  fHealthDamage = afDamage * afPower;
  float criticalHealth = DetermineCriticalDamage();
  float criticalPhysical = criticalHealth;
  float base = fHealthDamage;
  fPhysicalDamage = base;
  CollectDamage(arWeapon, afPower);
  criticalHealth += (fHealthDamage - base) * (fCriticalDamageMult - 1.0f);
  criticalPhysical += (fPhysicalDamage - base) * (fCriticalDamageMult - 1.0f);
  eStagger = !HasFlag(14) ? CombatFormulas::CalcExplosionStagger(
                               apTarget, &arExplosion, afPower) : kNone;
  if (apExplosionOwner && apExplosionOwner == TESObjectREFR_pPlayerRefr)
    BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x63,
                                    apExplosionOwner, &Weapon, &fHealthDamage);
  BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x7c, apTarget,
                                  &fHealthDamage);
  AdjustAttackDamage();
  fHealthDamage += criticalHealth;
  fPhysicalDamage += criticalPhysical;
  ReduceDamage(true);
  DetermineOutcome();
}
}   // namespace f4m_140fbef10

// @f4 0x140fbf350
// HitData::SetAllDamageToZero   hitdata.cpp:653
namespace f4m_140fbf360 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x4];
	unsigned int u9c;
	char pada0[0x4];
	unsigned __int64 ua4;
	unsigned int uac;
	char padb0[0x14];
	unsigned int uc4;
};
#pragma pack(pop)



void HitData_SetAllDamageToZero(Object* apThis)
{
	apThis->uc4 = apThis->uc4 & 0xfffffe07;
	apThis->u90 = 0;
	apThis->u9c = 0;
	apThis->ua4 = 0;
	apThis->uac = 0;
}
}   // namespace f4m_140fbf360

// @f4 0x140fbfbf0
// HitData::ApplyTypedDamageToDestructibleRef   hitdata.cpp:749
namespace f4m_140fbfc00 {
// src: PC_PDB_2019 0x140fbfc00
class ActorValueInfo;
class TESForm {
public:
    char header[0x1a];
    unsigned char type;
};
struct DamageType : TESForm {
    char alignment[5];
    ActorValueInfo* resistance;
};
struct DamageValue { DamageType* type; unsigned value; };
struct Damages : BSTArrayHeapAllocator, BSTArrayBase {};
struct InstanceData { char properties[0xb0]; Damages* damages; };
struct Weapon {
    struct Methods { void* slots[87]; InstanceData* (*GetInstanceData)(Weapon*); };
    Methods* methods;
};
class TESObjectREFR {
public:
    char refState[0xe0];
    TESForm* baseForm;
};
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueUpdateDestructibleObject(TESObjectREFR*, float, const ActorValueInfo*, bool);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
class HitData {
    char hitState[0x58];
    Weapon* weapon;
    InstanceData* instance;
public:
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier);
};
void HitData::ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier) {
    BGSDestructibleObjectForm* destruction = target ? BGSDestructibleObjectForm::GetDestructionForm(target->baseForm) : 0;
    InstanceData* data = instance ? instance : weapon ? weapon->methods->GetInstanceData(weapon) : 0;
    if (destruction && data && data->damages) {
        Damages* values = data->damages;
        DamageValue* it = 0;
        if (values->size) it = static_cast<DamageValue*>(values->data);
        DamageValue* end = values->size ? static_cast<DamageValue*>(values->data) + values->size : 0;
        for (; it != end; ++it) {
            DamageType* type = it->type;
            unsigned value = it->value;
            if (type && value && type->type == 12)
                TaskQueueInterface_pInstance->TaskQueueInterface_QueueUpdateDestructibleObject(target, value * multiplier, type->resistance, false);
        }
    }
}
}   // namespace f4m_140fbfc00

// @f4 0x140fbfd30
// HitData::ClearVATSCommand   hitdata.cpp:1473
namespace f4m_140fbfd40 {
struct FUN_140fbfd40_Object
{
    uint8_t unk00[0x78];
    void* target;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* rcx);

extern "C" void HitData_ClearVATSCommand(void* rcx)
{
    FUN_140fbfd40_Object* self = (FUN_140fbfd40_Object*)rcx;
    void* target = self->target;

    if (target != nullptr)
    {
        self->target = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(target);
    }
}
}   // namespace f4m_140fbfd40

// @f4 0x140fbfd60
// HitData::SetAttackData   hitdata.cpp:1459
namespace f4m_140fbfd70 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(const NiObjectPointer& other) {
        NiRefObject* old = object;
        NiRefObject* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ObjectSlot {
    uint8_t unk00[0x50];
    NiObjectPointer object;

    void HitData_SetAttackData(const NiObjectPointer& incoming);
};

// Replaces the slot's object.
void ObjectSlot::HitData_SetAttackData(const NiObjectPointer& incoming) {
    object = incoming;
}
}   // namespace f4m_140fbfd70

// @f4 0x140fbfda0
// HitData::SetVATSCommand   hitdata.cpp:1470
namespace f4m_140fbfdb0 {
struct Counted_142568a00 {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(Counted_142568a00* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x78: takes a reference on the new pointee and drops the old one.
void HitData_SetVATSCommand(char* object, Counted_142568a00* const* source)
{
    Counted_142568a00* incoming = *source;
    Counted_142568a00* old = *reinterpret_cast<Counted_142568a00**>(object + 0x78);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted_142568a00**>(object + 0x78) = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
}
}   // namespace f4m_140fbfdb0

// @f4 0x140fbfdd0
// HitData::Copy   hitdata.cpp:134
namespace f4m_140fbfde0 {
// src: PC_PDB_2019 0x140fbfde0 (declaration types; members are read and written at byte offsets)

uint8_t* BGSObjectInstance_op_assign(uint8_t*, uint8_t*);
uint8_t* DamageImpactData_op_assign(uint8_t*, uint8_t*);
void BGSTypedFormValuePair_Copy(uint8_t*, uint8_t*);
void BSTSmartPointerIntrusiveRefCount_Release(uint8_t*);

void HitData_Copy(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    DamageImpactData_op_assign(self, a1);
    *(uint32_t*)(self + 0x40) = *(uint32_t*)(a1 + 0x40);
    *(uint32_t*)(self + 0x44) = *(uint32_t*)(a1 + 0x44);
    *(uint32_t*)(self + 0x48) = *(uint32_t*)(a1 + 0x48);
    t0 = ((uint64_t*)(self + 0x50))[0];
    t1 = *(uint64_t*)(a1 + 0x50);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x50) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    BGSObjectInstance_op_assign((self + 0x58), (a1 + 0x58));
    *(uint64_t*)(self + 0x68) = *(uint64_t*)(a1 + 0x68);
    *(uint64_t*)(self + 0x70) = *(uint64_t*)(a1 + 0x70);
    t3 = *(uint64_t*)(a1 + 0x78);
    t4 = ((uint64_t*)(self + 0x78))[0];
    if ((t3 != t4)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t3);
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x78) = v1;
        BSTSmartPointerIntrusiveRefCount_Release((uint8_t*)t4);
    }
    *(uint64_t*)(self + 0x80) = *(uint64_t*)(a1 + 0x80);
    BGSTypedFormValuePair_Copy((self + 0x88), (uint8_t*)*(uint64_t*)(a1 + 0x88));
    *(uint32_t*)(self + 0x90) = *(uint32_t*)(a1 + 0x90);
    *(uint32_t*)(self + 0x94) = *(uint32_t*)(a1 + 0x94);
    *(uint32_t*)(self + 0x98) = *(uint32_t*)(a1 + 0x98);
    *(uint32_t*)(self + 0x9c) = *(uint32_t*)(a1 + 0x9c);
    *(uint32_t*)(self + 0xa0) = *(uint32_t*)(a1 + 0xa0);
    *(uint32_t*)(self + 0xa4) = *(uint32_t*)(a1 + 0xa4);
    *(uint32_t*)(self + 0xa8) = *(uint32_t*)(a1 + 0xa8);
    *(uint32_t*)(self + 0xac) = *(uint32_t*)(a1 + 0xac);
    *(uint32_t*)(self + 0xb0) = *(uint32_t*)(a1 + 0xb0);
    *(uint32_t*)(self + 0xb4) = *(uint32_t*)(a1 + 0xb4);
    *(uint32_t*)(self + 0xb8) = *(uint32_t*)(a1 + 0xb8);
    *(uint32_t*)(self + 0xbc) = *(uint32_t*)(a1 + 0xbc);
    *(uint32_t*)(self + 0xc0) = *(uint32_t*)(a1 + 0xc0);
    *(uint32_t*)(self + 0xc4) = *(uint32_t*)(a1 + 0xc4);
    *(uint32_t*)(self + 0xc8) = *(uint32_t*)(a1 + 0xc8);
    *(uint32_t*)(self + 0xcc) = *(uint32_t*)(a1 + 0xcc);
    *(uint32_t*)(self + 0xd0) = *(uint32_t*)(a1 + 0xd0);
}
}   // namespace f4m_140fbfde0

// @f4 0x140fc1af0
// HitData::DetermineCriticalDamage   hitdata.cpp:1211
namespace f4m_140fc1b00 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b198;

struct BSPHandle
{
    unsigned int iBits;
};

struct HandleRefVtbl
{
    void* destructor;
    void (*deleteThis)(void* self);
};

struct HandleRef
{
    HandleRefVtbl* vtable;
    volatile long count;
};

struct ActorMethods
{
    void* base[182];
    void* (*isProjectile)(void* self);
};

struct Actor
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned int formFlags;
};

struct TESObjectREFR
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned long long formFlags;
};

struct ActorRef
{
    Actor* ptr;
};

struct RefrRef
{
    TESObjectREFR* ptr;
};

struct TESObjectWEAP
{
    char pad0[0x210];
    void* criticalEffect;
    char pad1[0x29c - 0x218];
    float criticalMultiplier;
    char pad2[0x2a8 - 0x2a0];
    unsigned int flags2a8;
    char pad3[0x2cf - 0x2ac];
    unsigned char type;
};

struct TBO_InstanceDataVtbl
{
    void (*destructor)(void* self, int flag);
};

struct TBO_InstanceData
{
    TBO_InstanceDataVtbl* vtable;
    volatile long refCount;
    char pad0[0x78 - 0x10];
    void* criticalEffect;
    char pad1[0x104 - 0x80];
    float criticalMultiplier;
    char pad2[0x110 - 0x108];
    unsigned int flags;
};

struct BGSObjectInstance
{
    void* pObject;
    TBO_InstanceData* spInstanceData;
};

struct VATSCommand
{
    char pad0[0x122];
    unsigned char criticalAttack;
};

struct HitData
{
    char pad0[0x40];
    BSPHandle hAggressor;
    BSPHandle hTarget;
    BSPHandle hSourceRef;
    char pad1[0x58 - 0x4c];
    TESObjectWEAP* pWeapon;
    TBO_InstanceData* pInstanceData;
    void* pCriticalEffect;
    char pad2[0x78 - 0x70];
    VATSCommand* pVATSCommand;
    char pad3[0x90 - 0x80];
    float fHealthDamage;
    char pad4[0xc0 - 0x94];
    float fCriticalDamageMult;
    unsigned int uiFlags;

    float DetermineCriticalDamage();  // src: PC_PDB_2019 0x140fc1b00
};

extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPHandle* handle, Actor** out);
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(BSPHandle* handle, TESObjectREFR** out);
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* self, void* form, TBO_InstanceData* instance);
extern "C" float CombatFormulas_GetCriticalChance(Actor* actor);
extern "C" bool BGSEntryPoint_HandleEntryPoint(int entry, void* actor, ...);
extern "C" float BSRandom_Float0To1();

float HitData::DetermineCriticalDamage()  // src: PC_PDB_2019 0x140fc1b00
{
    bool bCritical = false;

    ActorRef spaggressor;
    spaggressor.ptr = nullptr;
    BSPHandle aggressorHandle;
    aggressorHandle.iBits = hAggressor.iBits;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&aggressorHandle, &spaggressor.ptr);

    ActorRef sptarget;
    sptarget.ptr = nullptr;
    BSPHandle targetHandle;
    targetHandle.iBits = hTarget.iBits;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&targetHandle, &sptarget.ptr);

    BGSObjectInstance aggressorInstance;
    BGSObjectInstance_ctor(&aggressorInstance, spaggressor.ptr, nullptr);
    BGSObjectInstance targetInstance;
    BGSObjectInstance_ctor(&targetInstance, sptarget.ptr, nullptr);

    if (!(((unsigned char)(uiFlags >> 12) & 1) ||
          ((unsigned char)(uiFlags >> 14) & 1) ||
          ((unsigned char)(uiFlags >> 13) & 1)))
    {
        float fchance = CombatFormulas_GetCriticalChance(spaggressor.ptr);
        BGSEntryPoint_HandleEntryPoint(1, spaggressor.ptr, &pWeapon, &targetInstance, &fchance);
        BGSEntryPoint_HandleEntryPoint(17, sptarget.ptr, &pWeapon, &aggressorInstance, &fchance);
        if (((unsigned char)(uiFlags >> 18) & 1) && pWeapon != nullptr && pWeapon->type == 9)
            BGSEntryPoint_HandleEntryPoint(154, spaggressor.ptr, &pWeapon, &fchance);

        float chance = fchance * 0.01f;
        bCritical = chance >= BSRandom_Float0To1();

        RefrRef spsource;
        spsource.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&hSourceRef, &spsource.ptr);
        if (spsource.ptr != nullptr)
        {
            if (spsource.ptr->vtable->isProjectile(spsource.ptr) != nullptr &&
                (bCritical || (((unsigned char)(spsource.ptr->formFlags >> 24) & 1) != 0)))
                bCritical = true;
            HandleRef* ref = &spsource.ptr->handleRef;
            if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
                ref->vtable->deleteThis(ref);
        }
    }

    if (!bCritical && pVATSCommand != nullptr)
        bCritical = ((unsigned char)(pVATSCommand->criticalAttack >> 1) & 1) != 0;

    float result = 0.0f;
    if (bCritical)
    {
        uiFlags |= 8;
        if (pWeapon != nullptr)
        {
            float mult = (pInstanceData != nullptr) ? pInstanceData->criticalMultiplier : pWeapon->criticalMultiplier;
            fCriticalDamageMult = mult;
            BGSEntryPoint_HandleEntryPoint(2, spaggressor.ptr, &pWeapon, &targetInstance, &fCriticalDamageMult);
            result = (fCriticalDamageMult - 1.0f) * fHealthDamage;
            if (pWeapon->type != 9 || !((unsigned char)(uiFlags >> 18) & 1))
            {
                bool significant = (pInstanceData != nullptr)
                    ? (((pInstanceData->flags >> 8) & 1) != 0)
                    : (((pWeapon->flags2a8 >> 8) & 1) != 0);
                if (significant)
                    uiFlags |= 0x10;
                else
                    uiFlags &= ~0x10u;
                pCriticalEffect = (pInstanceData != nullptr) ? pInstanceData->criticalEffect : pWeapon->criticalEffect;
            }
        }
    }

    TBO_InstanceData* targetInst = targetInstance.spInstanceData;
    if (targetInst != nullptr && _InterlockedDecrement(&targetInst->refCount) == 0)
        targetInst->vtable->destructor(targetInst, 1);

    TBO_InstanceData* aggressorInst = aggressorInstance.spInstanceData;
    if (aggressorInst != nullptr && _InterlockedDecrement(&aggressorInst->refCount) == 0)
        aggressorInst->vtable->destructor(aggressorInst, 1);

    if (sptarget.ptr != nullptr)
    {
        HandleRef* ref = &sptarget.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    if (spaggressor.ptr != nullptr)
    {
        HandleRef* ref = &spaggressor.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    return result;
}
}   // namespace f4m_140fc1b00

// @f4 0x140fc1e60
// <lambda_31dc6531aa6b5965ec8ea635ab46de3b>::operator()   aiprocess.h:1380
namespace f4m_140fc1e70 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_31dc6531_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140fc1e70

// @f4 0x140fc1e90
// <lambda_52b39d6ea5cd349addc30595f3375a59>::operator()   aiprocess.h:1395
namespace f4m_140fc1ea0 {
// Appends an element to the container held by the wrapper. src: reasoned name
void BSTArray_Add_2(void* array, const void* element);

int WrapperArrayAppend(void** owner, const void* element)
{
    BSTArray_Add_2(*owner, element);
    return 1;
}
}   // namespace f4m_140fc1ea0

// @f4 0x140fc2020
// <lambda_268abb99c6c0e80fd6e37707367f90f6>::operator()   hitdata.cpp:225
namespace f4m_140fc2030 {
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* avA;            // 0xd8
    char padE0[0x1d0 - 0xe0];
    ActorValueInfo* avB;            // 0x1d0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class EffectSetting
{
public:
    char pad00[0x70];
    uint32_t flags;                 // 0x70
    char pad74[0xd0 - 0x74];
    int archetype;                  // 0xd0
    char padD4[4];
    ActorValueInfo* primaryAV;      // 0xd8

    bool HasFlag() const { return (flags >> 2) & 1; }
};

class EffectItem
{
public:
    char pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10

    float GetMagnitude() const;
    int GetDuration() const;
};

struct Lambda_140fc2030
{
    float* total;

    int operator()(EffectItem* apEffect) const;
};

int Lambda_140fc2030::operator()(EffectItem* apEffect) const
{
    if (apEffect)
    {
        EffectSetting* setting = apEffect->pEffectSetting;
        if (setting->archetype == 0 && setting->HasFlag())
        {
            ActorValueInfo* av = setting->primaryAV;
            if (av == BSTSingletonImplicit<ActorValue>::QInstance().avA ||
                (av = apEffect->pEffectSetting->primaryAV) == BSTSingletonImplicit<ActorValue>::QInstance().avB)
            {
                int duration = apEffect->GetDuration();
                float* sum = total;
                int count = duration > 1 ? duration : 1;
                *sum += apEffect->GetMagnitude() * (float)count;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fc2030

// @f4 0x140fc24b0
// <lambda_591cfa57a4467255b1b2154bfc868f85>::operator()   hitdata.cpp:756
namespace f4m_140fc24c0 {
uint64_t TaskQueueInterface_QueueUpdateDestructibleObject(uint64_t, uint64_t, float, uint64_t, uint8_t);

extern uint64_t TaskQueueInterface_pInstance;

uint32_t lambda_591cfa57_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint32_t>(arg3) == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
            if (!(value1 != 12)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value4 = TaskQueueInterface_pInstance;
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
                const float value6 = *reinterpret_cast<const float*>(value2);
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
                TaskQueueInterface_QueueUpdateDestructibleObject(value4, value5, (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(arg3)))) * value6), value7, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140fc24c0

// @f4 0x140fc2520
// <lambda_a0a3f5edbfb22536b734e5573f380e6f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc2530 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_a0a3f5ed_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fc2530

// @f4 0x140fc25a0
// <lambda_b8f09657b961622bffbfd7e5f7b8b48b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc25b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b8f09657_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc25b0

// @f4 0x140fc2620
// <lambda_9544e6008d4a4cf927a0d6902705dd2e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc2630 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9544e600_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc2630

// @f4 0x140fc26b0
// <lambda_3dbcd7a6f89cf36cf49838f7d612770d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc26c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3dbcd7a6_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc26c0

// @f4 0x140fc2700
// <lambda_3dbcd7a6f89cf36cf49838f7d612770d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc2710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3dbcd7a6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc2710

// @f4 0x140fc2780
// <lambda_f0a9df852be315dfb8f9a826bbfa4b03>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc2790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f0a9df85_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc2790

// @f4 0x140fc27a0
// <lambda_f0a9df852be315dfb8f9a826bbfa4b03>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc27b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f0a9df85(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc27b0

// @f4 0x140fc27f0
// <lambda_2916f4c0bac3f255015bd690a0ba9be1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc2800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2916f4c0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc2800

// @f4 0x140fc2840
// <lambda_2916f4c0bac3f255015bd690a0ba9be1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc2850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2916f4c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc2850

// @f4 0x140fc28c0
// <lambda_6e2fd0dbd304d8663dfcfd5058725cf1>::operator()   aiprocess.h:1441
namespace f4m_140fc28d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6e2fd0db_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc28d0

// @f4 0x140fc2900
// <lambda_697a13eb4f264a2eac7c52a4fda0dc14>::operator()   aiprocess.h:1453
namespace f4m_140fc2910 {
void BSTArray_Add_2(void* apArg1);

int lambda_697a13eb_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140fc2910

// @f4 0x140fc2940
// <lambda_a8ec8d4f48284dfa9ac12dc646df464f>::operator()   aiprocess.h:1441
namespace f4m_140fc2950 {
struct Form_140fc2950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc2950
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140fc2950** form);

struct Functor_140fc2950
{
    const uint8_t* formType;
    Collector_140fc2950** collector;

    uint32_t operator()(Form_140fc2950** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_a8ec8d4f_op_call(Functor_140fc2950* self, Form_140fc2950** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc2950

// @f4 0x140fc2970
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_268abb99c6c0e80fd6e37707367f90f6> >   bstarray.h:712
namespace f4m_140fc2980 {
struct Item;
struct Context;

uint32_t lambda_268abb99_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_268abb99_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fc2980

// @f4 0x140fc29e0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_a2ad2d38d737966876fc69c69aeaa0d5> >   bstarray.h:712
namespace f4m_140fc29f0 {
struct Item;
struct Context;

uint32_t lambda_a2ad2d38_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_a2ad2d38_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fc29f0

// @f4 0x140fc2aa0
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_a2ad2d38d737966876fc69c69aeaa0d5> >   tesenchantableform.h:84
namespace f4m_140fc2ab0 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_ForEach_2(void* target, Output* output);
void lambda_a2ad2d38_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_2(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_a2ad2d38_op_call(output, value);
    }
}
}   // namespace f4m_140fc2ab0

// @f4 0x140fc2b50
// BGSTypedFormValuePair::ForEachPair<<lambda_591cfa57a4467255b1b2154bfc868f85> >   tesform.h:1571
namespace f4m_140fc2b60 {
// BGSTypedFormValuePair::ForEachPair<lambda>: src: PC_PDB_2019 0x140fc2b60. The lambda (Game/AI/Combat/HitData.cpp)
// queues destructible-object damage on the hit reference for each damage type of the hit, scaled by its value; it is
// written here as a named functor with the same by-reference captures.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data;
        return p;
    }

    const T* end() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data + this->size;
        return p;
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class ActorValueInfo;
class TESObjectREFR;
class SpellItem;

enum { kFormType_DMGT = 0x0C };

// src: RTTI (BGSDamageType: the resisting actor value and an optional spell)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance;   // 20
        SpellItem* pSpell;             // 28
    };

    Data data;
};

class TaskQueueInterface
{
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apDamageAV, bool abUnused);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    template <class F>
    static void ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
};

template <class F>
void BGSTypedFormValuePair::ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs) {
        for (const BSTTuple<TESForm*, SharedVal>* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
            arFunc(it->first, it->second.i);
    }
}

// src: reasoned (stand-in for the HitData.cpp lambda)
struct QueueDestructibleDamageFunctor
{
    void operator()(TESForm* apForm, uint32_t auiValue) const
    {
        if (apForm && auiValue && apForm->cFormType == kFormType_DMGT) {
            const BGSDamageType* pDamageType = static_cast<const BGSDamageType*>(apForm);
            TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(rpTarget, (float)auiValue * rfScale, pDamageType->data.pResistance, false);
        }
    }

    TESObjectREFR* const& rpTarget;
    const float& rfScale;
};

template void BGSTypedFormValuePair::ForEachPair<QueueDestructibleDamageFunctor>(const QueueDestructibleDamageFunctor&,
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*);
}   // namespace f4m_140fc2b60

// @f4 0x140fc2bf0
// BGSTypedFormValuePair::ForEachPair<<lambda_86cde3556b99907f66e79f12c3ac3a61> >   tesform.h:1571
namespace f4m_140fc2c00 {
extern "C" int lambda_86cde355_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_86cde355_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140fc2c00

// @f4 0x140fc2d50
// HitData::MultLimbDamage   hitdata.cpp:1180
namespace f4m_140fc2d60 {
class Actor;
class BGSBodyPartData;

struct BGSBodyPart_140fc2d60
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float fDamageMult;
    uint32_t unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100, unk108;
    uint32_t unk110;
    uint8_t unk114;
    uint8_t flags115;
};

struct HandleRefObject_140fc2d60
{
    void* vtable;
    long uiRefCount;
};

struct Actor_140fc2d60
{
    uint64_t unk00, unk08, unk10, unk18;
    HandleRefObject_140fc2d60 refObject;
};

struct NiPointerActor_140fc2d60
{
    Actor_140fc2d60* pObject;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* a_handle, NiPointerActor_140fc2d60* a_pointer);
BGSBodyPartData* Actor_GetBodyPartData(const Actor_140fc2d60* a_actor);
BGSBodyPart_140fc2d60* BGSBodyPartData_GetBodyPart(const BGSBodyPartData* a_data, uint32_t a_limb);

extern Actor_140fc2d60* TESObjectREFR_pPlayerRefr;
extern float DAT_142c48d60;
extern float DAT_1437283b8;

class HitData
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t hAggressor;
    uint32_t hTarget;
    uint32_t hSourceRef;
    void* spAttackData;
    uint64_t Weapon0, Weapon1;
    void* pCriticalEffect;
    void* pHitEffect;
    void* spVATSCommand;
    void* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    uint32_t eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    uint32_t uiFlags;
    uint32_t EquipIndex;
    uint32_t uiMaterial;
    uint32_t eDamageLimb;

    void MultLimbDamage();
};

// src: PC_PDB_2019 0x140fc2d60
void HitData::MultLimbDamage()
{
    NiPointerActor_140fc2d60 spTarget = { 0 };
    uint32_t handle = hTarget;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &spTarget);
    NiPointerActor_140fc2d60 target = spTarget;
    if (target.pObject)
    {
        if (eDamageLimb != 0xFFFFFFFFu)
        {
            BGSBodyPartData* data = Actor_GetBodyPartData(target.pObject);
            if (data)
            {
                BGSBodyPart_140fc2d60* part = BGSBodyPartData_GetBodyPart(data, eDamageLimb);
                if (part)
                {
                    float mult = part->fDamageMult;
                    if (target.pObject == TESObjectREFR_pPlayerRefr)
                    {
                        if (part->flags115 == 1)
                            mult = DAT_142c48d60;
                        mult *= DAT_1437283b8;
                    }
                    fHealthDamage *= mult;
                    fTargetedLimbDamage *= mult;
                }
            }
        }
        HandleRefObject_140fc2d60* ref = &target.pObject->refObject;
        long count = _InterlockedExchangeAdd(&ref->uiRefCount, -1) - 1;
        if ((count & 0x3FF) == 0)
            (*reinterpret_cast<void (**)(HandleRefObject_140fc2d60*)>(reinterpret_cast<void**>(ref->vtable) + 1))(ref);
    }
}
}   // namespace f4m_140fc2d60

// @f4 0x140fc2e30
// BSWeightedRandom<BGSBodyPart *,26>::PickResult   bsweightedrandom.h:76
namespace f4m_140fc2e40 {
extern "C" uint32_t BSRandom_UnsignedInt(uint32_t selector);

// Object holding a table of entries and the run length of each entry.
struct EntryTable {
    void* entries[26];       // 0x000
    uint32_t runs[26];       // 0x0d0
    uint32_t selector;       // 0x138
    uint32_t runCount;       // 0x13c
};

// src: reasoned name - resolves an entry by walking the run-length table.
void* BSWeightedRandom_PickResult(EntryTable* table) {
    uint32_t selector = table->selector;
    uint32_t index = BSRandom_UnsignedInt(selector);
    uint32_t count = table->runCount;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t run = table->runs[i];
        if (index < run)
            return table->entries[i];
        index -= run;
    }
    return nullptr;
}
}   // namespace f4m_140fc2e40

// @f4 0x140fc2f00
// ActorValue::QREFLECT_DAMAGE   actorvalue.h:253
namespace f4m_140fc2f10 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1E8() {
    return BSTSingletonImplicit_QInstance()[61];
}
}   // namespace f4m_140fc2f10

// @f4 0x140fc2f20
// ActorValue::QSHIELD_PERKS   actorvalue.h:259
namespace f4m_140fc2f30 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot218() {
    return BSTSingletonImplicit_QInstance()[67];
}
}   // namespace f4m_140fc2f30

// @f4 0x142ab55a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab55b0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab55b0

// @f4 0x142ab55d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab55e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab55e0

// @f4 0x142ab55e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab55f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab55f0

// @f4 0x142ab55f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab5600 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab5600

// @f4 0x142ab5600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab5610 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab5610

// @f4 0x142ab5610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5620 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab5620

// @f4 0x142ab5620
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5630 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5630

// @f4 0x142ab5640
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab5650 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab5650

// @f4 0x142ab5660
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab5670 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab5670

// @f4 0x142ab5670
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab5680 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab5680

// @f4 0x142ab5690
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab56a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab56a0

// @f4 0x142ab56b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab56c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab56c0

// @f4 0x142ab56d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab56e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab56e0

// @f4 0x142ab56f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab5700 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab5700

// @f4 0x142ab5710
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab5720 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6e44;
extern float DAT_145ad6e48;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6e44 = fBS2HkScaleSC_f;
    DAT_145ad6e48 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab5720

// @f4 0x142ab5740
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab5750 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6e34;
extern float DAT_145ad6e38;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6e34 = fHk2BSScaleSC;
    DAT_145ad6e38 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab5750

// @f4 0x142be8980
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8990 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8990() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8990

// @f4 0x142be89e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be89f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be89f0

// @f4 0x142be89f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8a00

// @f4 0x142be8a00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be8a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8a10

// @f4 0x142be8a10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8a20
