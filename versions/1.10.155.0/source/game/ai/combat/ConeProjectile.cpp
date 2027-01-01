#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "NiPoint3.h"
#include <BSTArray.h>
#include <stdint.h>
#include <math.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140fa7650
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa7660 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa7660

// @f4 0x140fa76a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa76b0 {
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
}   // namespace f4m_140fa76b0

// @f4 0x140fa76f0
// ConeProjectile::ConeProjectile   coneprojectile.cpp:60
namespace f4m_140fa7700 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

template <class T>
class BSTEventSink {
public:
    virtual void DummySink();
};

class TESForm {
public:
    virtual void DummyForm();
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[5];
};

class BSHandleRefObject {
public:
    virtual void DummyHandleRef();
    uint64_t pad08;
};

class IAnimationGraphManagerHolder {
public:
    virtual void DummyAnimGraph();
};

class IKeywordFormBase {
public:
    virtual void DummyKeyword();
};

class ActorValueOwner {
public:
    virtual void DummyAVO();
};

class Projectile
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
{
public:
    Projectile();
    uint8_t pad60[0x270 - 0x60];
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

class ConeProjectile : public Projectile {
public:
    ConeProjectile();
    uint64_t unk270;
    uint64_t unk278;
    uint8_t pad280[0x10];
    uint64_t unk290;
    ArrWrap arr298;
};

ConeProjectile::ConeProjectile()
    : Projectile()
    , unk270(0)
    , unk278(0)
    , unk290(0)
    , arr298()
{
    formType = 0x47;
}
}   // namespace f4m_140fa7700

// @f4 0x140fa77a0
// ConeProjectile::ConeProjectile   coneprojectile.cpp:67
namespace f4m_140fa77b0 {
// src: PC_PDB_2019 0x140fa77b0

struct BSActiveGraphIfInactiveEvent {};
struct BSAnimationGraphEvent {};
namespace BGSInventoryListEvent { struct Event {}; }

class ProjectileLaunchData
{
public:
    NiPoint3 Origin;            // +0x00
    char     m_pad0[160 - 12];
};

class TESForm
{
public:
    virtual ~TESForm();

private:
    char          m_pad0[0x12];

public:
    unsigned char m_formType;   // +0x1a

private:
    char          m_pad1[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

private:
    char m_pad0[8];
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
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

class Projectile : public TESForm,
                   public BSHandleRefObject,
                   public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                   public BSTEventSink<BSAnimationGraphEvent>,
                   public BSTEventSink<BGSInventoryListEvent::Event>,
                   public IAnimationGraphManagerHolder,
                   public IKeywordFormBase,
                   public ActorValueOwner
{
public:
    Projectile(const ProjectileLaunchData& arLaunchData);

private:
    char m_pad0[624 - 0x60];
};

// The shared header does not declare these two constructors yet; call them by placeholder.
extern "C" void BSTArrayHeapAllocator_ctor(void* pAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(void* pBase);        // BSTArrayBase::BSTArrayBase

struct BSTArrayOfBodyId
{
    BSTArrayOfBodyId()
    {
        BSTArrayHeapAllocator_ctor(&m_allocator);
        BSTArrayBase_ctor(&m_base);
    }

    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase          m_base;        // +0x10
    char                  m_pad0[4];
};

class ConeProjectile : public Projectile
{
public:
    ConeProjectile(const ProjectileLaunchData& arLaunchData);

private:
    int       eImpactResult;                  // +624
    float     fEnvironmentTimer;              // +628
    float     fConeAngleTangent;              // +632
    float     fInitialCollisionSphereRadius;  // +636
    NiPoint3  Origin;                         // +640
    void*     spCollisionShape;               // +656
    BSTArrayOfBodyId Collisions;              // +664
};

ConeProjectile::ConeProjectile(const ProjectileLaunchData& arLaunchData)
    : Projectile(arLaunchData)
    , eImpactResult(0)
    , fEnvironmentTimer(0.0f)
    , fConeAngleTangent(0.0f)
    , fInitialCollisionSphereRadius(0.0f)
    , spCollisionShape(0)
{
    m_formType = 0x47;

    Origin = arLaunchData.Origin;
}
}   // namespace f4m_140fa77b0

// @f4 0x140fa7880
// ConeProjectile::~ConeProjectile   coneprojectile.cpp:74
namespace f4m_140fa7890 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
    uint8_t pad28[0x8];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    uint8_t pad60[0x230];
    void* m290;
    unsigned char m298;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

extern unsigned char DAT_142d53ee8[];
extern unsigned char DAT_142d54640[];
extern unsigned char DAT_142d54658[];
extern unsigned char DAT_142d54670[];
extern unsigned char DAT_142d54688[];
extern unsigned char DAT_142d546a8[];
extern unsigned char DAT_142d54780[];
extern unsigned char DAT_142d547a8[];
extern "C" void TESObjectREFR_Predestroy(Object*);
extern "C" void Projectile_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(Object2*);
extern "C" void BSTArrayHeapAllocator_dtor(Object2*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void ConeProjectile_dtor(Object* apArg1)
{
    (&apArg1->m0)[0] = DAT_142d53ee8;
    (&apArg1->m20)[0] = DAT_142d54640;
    (&apArg1->m30)[0] = DAT_142d54658;
    (&apArg1->m38)[0] = DAT_142d54670;
    (&apArg1->m40)[0] = DAT_142d54688;
    (&apArg1->m48)[0] = DAT_142d546a8;
    (&apArg1->m50)[0] = DAT_142d54780;
    (&apArg1->m58)[0] = DAT_142d547a8;
    TESObjectREFR_Predestroy(apArg1);
    Object2* sub = (Object2*)&apArg1->m298;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        (&sub->m10)[0] = 0;
        if (sub->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub);
            (&sub->m10)[0] = 0;
        }
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (apArg1->m290 != 0)
    {
        HkRemoveReference(apArg1->m290);
    }
    (&apArg1->m290)[0] = 0;
    Projectile_dtor(apArg1);
}
}   // namespace f4m_140fa7890

// @f4 0x140fa79a0
// ConeProjectile::Process3D   coneprojectile.cpp:108
namespace f4m_140fa79b0 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
extern uint8_t NiNode_ms_RTTI[];

void ConeProjectile_Process3D(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x460)))();

  if ((value1 != (int64_t *)0x0) && (value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1)), value2 != 0)) {

    do {

      if (value2 == reinterpret_cast<uintptr_t>(NiNode_ms_RTTI)) {

                    

                    

        (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x168)))((uint64_t)(value1), (uint64_t)(0));

        return;

      }

      value2 = *(int64_t *)(value2 + 8);

    } while (value2 != 0);

    return;

  }

  return;

}
}   // namespace f4m_140fa79b0

// @f4 0x140fa7cc0
// ConeProjectile::SaveGame   coneprojectile.cpp:583
namespace f4m_140fa7cd0 {
class BGSSaveFormBuffer;
class TESForm;

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    void* pForm;            // 28
};

// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x270 - 0x08];
};

// src: PC_PDB_2019 (ConeProjectile)
class ConeProjectile : public Projectile
{
public:
    // src: PC_PDB_2019 (ConeProjectile::ImpactResult)
    enum ImpactResult
    {
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ImpactResult eImpactResult;             // 270
    float fEnvironmentTimer;                // 274
    float fConeAngleTangent;                // 278
    float fInitialCollisionSphereRadius;    // 27c
    NiPoint3 Origin;                        // 280
    uint8_t pad28c[0x2b0 - 0x28c];
};

// src: PC_PDB_2019 0x140fa7cd0
void ConeProjectile::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eImpactResult, 4, 4, 0);
    apSaveGameBuffer->Write(fConeAngleTangent);
    apSaveGameBuffer->Write(fInitialCollisionSphereRadius);
    apSaveGameBuffer->Write(fEnvironmentTimer);
    apSaveGameBuffer->Write(Origin);
}
}   // namespace f4m_140fa7cd0

// @f4 0x140fa7e00
// ConeProjectile::LoadGame   coneprojectile.cpp:599
namespace f4m_140fa7e10 {
class ConeProjectileLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(ConeProjectileLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVConeProjectile@@, a Projectile); fields from this function
struct ConeProjectileLoadView {
    uint8_t unk000[0x270];
    uint32_t unk270;      // 270
    uint32_t unk274;      // 274
    uint32_t unk278;      // 278
    uint32_t unk27C;      // 27C
    float unk280[3];      // 280 (three floats read as one 12-byte block of 4-byte elements)
};

void Projectile_LoadGame(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer);  // the base projectile's load

// src: RTTI (slot 18 of ConeProjectile's vtable); the function's name is not known. Loads the base projectile, then
// four 4-byte fields (+0x270, +0x278, +0x27C, +0x274) and the 12-byte block at +0x280.
void ConeProjectile_LoadGame(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer)
{
    Projectile_LoadGame(projectile, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk270, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk278, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk27C, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk274, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, projectile->unk280, sizeof(projectile->unk280), 4);
}
}   // namespace f4m_140fa7e10

// @f4 0x140fa7ea0
// ConeProjectile::InitLoadGame   coneprojectile.cpp:615
namespace f4m_140fa7eb0 {
void Projectile_InitLoadGame();

void ConeProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace f4m_140fa7eb0

// @f4 0x140fa7eb0
// ConeProjectile::FinishLoadGame   coneprojectile.cpp:622
namespace f4m_140fa7ec0 {
void Projectile_FinishLoadGame();

void ConeProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}
}   // namespace f4m_140fa7ec0

// @f4 0x140fa7ec0
// ConeProjectile::Revert   coneprojectile.cpp:629
namespace f4m_140fa7ed0 {
struct BGSLoadFormBuffer;

// Persisted projectile state that a load game restores.  src: PDB 1.10.155
struct Projectile {
    unsigned char m_base[0x270];
};

// The projectile-form data a cone projectile re-reads on revert.  src: PDB 1.10.155
struct BGSProjectileData {
    uint32_t iFlags;                // 0x00
    float fGravity;                 // 0x04
    float fSpeed;                   // 0x08
    float fRange;                   // 0x0C
    void* pLight;                   // 0x10
    void* pMuzzleFlashLight;        // 0x18
    float fExplosionProximity;      // 0x20
    float fExplosionTimer;          // 0x24
    void* pExplosionType;           // 0x28
    void* pActiveSoundLoop;         // 0x30
    float fMuzzleFlashDuration;     // 0x38
    float fFadeOutTime;             // 0x3C
    float fForce;                   // 0x40
    void* pCountdownSound;          // 0x48
    void* pDeactivateSound;         // 0x50
    void* pDefaultWeaponSource;     // 0x58
    float fConeSpread;              // 0x60
    float fCollisionRadius;         // 0x64
};

struct BGSProjectile {
    unsigned char m_base[0xC0];
    BGSProjectileData Data;         // 0xC0
};

// hknpBodyId list of the bodies the cone already touched.
struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Frees the heap block and drops the element count.
    void Release()
    {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }
};

// A live cone projectile.  src: PDB 1.10.155
struct ConeProjectile : Projectile {
    int32_t eImpactResult;                  // 0x270
    float fEnvironmentTimer;                // 0x274
    float fConeAngleTangent;                // 0x278
    float fInitialCollisionSphereRadius;    // 0x27C
    NiPoint3 Origin;                        // 0x280
    void* spCollisionShape;                 // 0x290
    CollisionArray Collisions;              // 0x298
};

extern float DEG_TO_RAD;

void Projectile_Revert(Projectile* projectile, BGSLoadFormBuffer* apLoadGameBuffer);
BGSProjectile* Projectile_GetProjectileBase(Projectile* projectile);
float tanf_f(float angleInDegrees);

// ConeProjectile::Revert  // src: PDB 1.10.155
void ConeProjectile_Revert(ConeProjectile* this_, BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile_Revert(this_, apLoadGameBuffer);

    this_->eImpactResult = 0;
    this_->fEnvironmentTimer = 0.0f;
    this_->fConeAngleTangent = 0.0f;
    this_->fInitialCollisionSphereRadius = 0.0f;

    this_->Collisions.Release();

    BGSProjectile* projectileBase = Projectile_GetProjectileBase(this_);
    float coneAngleTangent = 0.0f;

    if (projectileBase->Data.fConeSpread > 0.0f)
        coneAngleTangent = tanf_f(projectileBase->Data.fConeSpread * DEG_TO_RAD);

    this_->fConeAngleTangent = coneAngleTangent;
    this_->fInitialCollisionSphereRadius = projectileBase->Data.fCollisionRadius;
}
}   // namespace f4m_140fa7ed0

// @f4 0x140fa7f60
// ConeProjectile::GetKillOnCollision   coneprojectile.cpp:80
namespace f4m_140fa7f70 {
class ConeProjectile;

bool ConeProjectile_GetKillOnCollision(const ConeProjectile*)
{
    return false;
}
}   // namespace f4m_140fa7f70

// @f4 0x140fa7f70
// ConeProjectile::GetCollisionShape   coneprojectile.cpp:124
namespace f4m_140fa7f80 {
// src: PC_PDB_2019 0x140fa7f80 (Game/AI/Combat/ConeProjectile.cpp)

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

extern const float fBS2HkScaleSC_f;   // fBS2HkScale

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    float m_quad[4];
};

extern const hkVector4f DAT_143828470;   // the zero vector (sphere centre)

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hknpShape / hknpSphereShape)
class hknpShape : public hkReferencedObject
{
};

class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius) throw();
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* val() const { return m_pntr; }

    T* m_pntr;
};

// src: PC_PDB_2019 (ConeProjectile, reduced to the fields used here)
class ConeProjectile
{
public:
    virtual hknpShape* GetCollisionShape() throw();

    float GetInitialCollisionSphereRadius() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x27c);
    }

    hkRefPtr<hknpSphereShape>& CollisionShape()
    {
        return *reinterpret_cast<hkRefPtr<hknpSphereShape>*>(reinterpret_cast<char*>(this) + 0x290);
    }
};

hknpShape* ConeProjectile::GetCollisionShape() throw()
{
    MemoryContextScope memoryContext(0x37);
    if (!CollisionShape().val())
    {
        CollisionShape().setAndDontIncrementRefCount(
            hknpSphereShape::createSphereShape(DAT_143828470, fBS2HkScaleSC_f * GetInitialCollisionSphereRadius()));
    }
    return CollisionShape().val();
}
}   // namespace f4m_140fa7f80

// @f4 0x140fa8060
// ConeProjectile::AddImpact   coneprojectile.cpp:212
namespace f4m_140fa8070 {
struct Object;
struct FlagsA
{
    unsigned char value; // +0x0
};
struct Flags16
{
    uint16_t value; // +0x0
};

extern "C" unsigned char Projectile_IsValidImpact(void*, int, void*, int);
extern "C" int Projectile_AddImpact(void*, Object*);

unsigned int ConeProjectile_AddImpact(__int64 a0, __int64 a1)
{
    unsigned int v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1028;
    FlagsA* flags1;
    Flags16* flags2;

    v1003 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 44));
    v1004 = (__int64)((__int64)(a1));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 40));
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)(*(__int64*)((char*)(v1004) + 32));
    if (Projectile_IsValidImpact((void*)v1008, (int)v1005, (void*)v1007, (int)v1003) != 0)
    {
        v1028 = (unsigned int)Projectile_AddImpact((void*)v1006, (Object*)v1004);
        if (v1028 == (unsigned int)-1) goto L140fa80df;
        if (*(int*)((char*)v1006 + 288) == 0) goto L140fa80df;
        flags1 = (FlagsA*)((char*)v1006 + 608);
        flags2 = (Flags16*)((char*)v1006 + 608);
        if ((flags1->value & 1) == 0) goto L140fa80df;
        if (((unsigned char)(flags2->value >> 1) & 1) != 0) goto L140fa80df;
        *(int*)((char*)v1006 + 624) = 0;
        return v1028;
    }
    v1028 = (unsigned int)-1;
L140fa80df:
    return v1028;
}
}   // namespace f4m_140fa8070

// @f4 0x140fa8990
// ConeProjectile::Handle3DLoaded   coneprojectile.cpp:85
namespace f4m_140fa89a0 {
class BGSProjectile
{
public:
    uint8_t pad000[0xc0];
    uint32_t iFlags;            // 0xc0
    float fGravity;             // 0xc4
    uint8_t pad0c8[0x120 - 0xc8];
    float fConeSpread;          // 0x120
    float fCollisionRadius;     // 0x124

    bool IgnoresGravity() const { return ((iFlags >> 17) & 1) != 0; }
    float GetGravity() const { if (IgnoresGravity()) return DAT_142c48d60; return fGravity; }
    bool GetFlag1() const { return (iFlags & 1) != 0; }
    static const float DAT_142c48d60;
};

class VATS
{
public:
    uint8_t pad000[0x40];
    int eMode;                  // 0x40
};
extern VATS* DAT_1458e2a30;
extern const float DEG_TO_RAD;

class Projectile
{
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    void SetFlag(uint64_t uiFlag, bool bSet) { if (bSet) uiFlags |= uiFlag; else uiFlags &= ~uiFlag; }
protected:
    virtual void Handle3DLoaded();
public:
    uint8_t pad008[0x260 - 8];
    uint64_t uiFlags;           // 0x260
    bool bArtRequested;         // 0x268
    bool bAnimationsLoaded;     // 0x269
};

struct hknpBodyId { uint32_t value; };

class ConeProjectile : public Projectile
{
protected:
    virtual void Handle3DLoaded();
public:
    int eImpactResult;                      // 0x270
    float fEnvironmentTimer;                // 0x274
    float fConeAngleTangent;                // 0x278
    float fInitialCollisionSphereRadius;    // 0x27c
    float Origin[4];                        // 0x280
    void* spCollisionShape;                 // 0x290
    struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
        void Clear() { if (data) { Deallocate(); size = 0; } }
    } Collisions;                           // 0x298
};

// src: PC_PDB_2019 0x140fa89a0
void ConeProjectile::Handle3DLoaded()
{
    bool bAim;
    if (DAT_1458e2a30->eMode == 1)
        bAim = false;
    else
        bAim = GetProjectileBase()->GetFlag1();
    bool bGravity = GetProjectileBase()->GetGravity() > 0.0f;
    SetFlag(1, bAim);
    SetFlag(8, bAim);
    SetFlag(0x20, bAim);
    SetFlag(2, bAim);
    SetFlag(0x40, bGravity && !bAim);
    SetFlag(0x8000, !bAim);
    SetFlag(0x2000, bAim);
    uiFlags |= 0x800000;

    BGSProjectile* pBase = GetProjectileBase();
    float fTan = 0.0f;
    if (pBase->fConeSpread > 0.0f)
        fTan = tanf(pBase->fConeSpread * DEG_TO_RAD);
    fConeAngleTangent = fTan;
    fInitialCollisionSphereRadius = pBase->fCollisionRadius;
    Collisions.Clear();
}
}   // namespace f4m_140fa89a0

// @f4 0x140fa8f30
// ConeProjectile::DoPick   coneprojectile.cpp:237
#pragma push_macro("g_vectorfConstants")
namespace f4m_140fa8f40 {
#define g_vectorfConstants g_vectorfConstants_f
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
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
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() throw() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    void addHit(const hknpCollisionResult &);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult *getHits() const;
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpBSWorld;
class bhkPickData {
public:
    class NiAVObject *GetNiAVObject(const hknpRayCastQueryResult &arResult) const throw();
    void SetCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector; eCollectorType = 0;
    }

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};
class bhkWorld {
public:
    bool PickObject(bhkPickData &arPickData) throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn) throw();
};
template <class T> struct NiPointer {
    T *m_pObject;
    NiPointer(T *object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRef(); }
};
template <unsigned IndexBits, unsigned AgeBits> struct BSUntypedPointerHandle {
    unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle &handle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - sizeof(TESObjectREFR)];
    ObjectRefHandle hShooter;
};
class ConeProjectile : public Projectile {
    bool DoPick(TESObjectREFR *apCollidee, bhkWorld *apWorld, bhkPickData &arPickData);
};

// src: PC_PDB_2019 0x140fa8f40
bool ConeProjectile::DoPick(TESObjectREFR *apCollidee, bhkWorld *apWorld, bhkPickData &arPickData) {
    hknpAllHitsCollector collector;
    arPickData.SetCollector(&collector);
    apWorld->PickObject(arPickData);
    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle handle = hShooter;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spshooter);
    int otherHits = 0;
    for (int i = 0; i < collector.m_hits.getSize(); ++i) {
        const hknpRayCastQueryResult &hit = static_cast<const hknpRayCastQueryResult &>(collector.m_hits[i]);
        NiAVObject *object = arPickData.GetNiAVObject(hit);
        if (object) {
            NiPointer<TESObjectREFR> reference(TESObjectREFR::FindReferenceFor3D(object));
            if (reference.m_pObject && reference.m_pObject != spshooter.m_pObject &&
                reference.m_pObject != apCollidee) ++otherHits;
        }
    }
    arPickData.SetCollector(0);
    return otherHits == 0;
}
}   // namespace f4m_140fa8f40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140fa9580
// ConeProjectile::InitializeCollisionRadiusData   coneprojectile.cpp:646
namespace f4m_140fa9590 {
extern "C" void* Projectile_GetProjectileBase(void* self);
extern "C" float tanf_f(float x);
extern "C" float DEG_TO_RAD;

struct Cls_140fa9590 {
    uint8_t unk00[0x278];
    float f278;
    uint32_t u27c;
};

struct Cls_140fce280 {
    uint8_t unk00[0x120];
    float f120;
    uint32_t u124;
};

extern "C" void ConeProjectile_InitializeCollisionRadiusData(Cls_140fa9590* self)
{
    Cls_140fce280* p = static_cast<Cls_140fce280*>(Projectile_GetProjectileBase(self));
    float v = 0.0f;
    if (p->f120 > 0.0f) {
        v = tanf_f(p->f120 * DEG_TO_RAD);
    }
    self->f278 = v;
    self->u27c = p->u124;
}
}   // namespace f4m_140fa9590

// @f4 0x140fa95f0
// <lambda_9669accf2e9aaa4495607cd0ccc0a0cb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa9600 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9669accf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9600

// @f4 0x140fa9670
// <lambda_bb9348528f67b8d3feaa9b28886c72e6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa9680 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb934852_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9680

// @f4 0x140fa9700
// <lambda_188b42735af9ef9cf9e968db66e6b080>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa9710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_188b4273_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa9710

// @f4 0x140fa9750
// <lambda_188b42735af9ef9cf9e968db66e6b080>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa9760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_188b4273(ManagedObject* const& object)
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
}   // namespace f4m_140fa9760

// @f4 0x140fa97d0
// <lambda_5f30a2741c6427457179ed6820e515fc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa97e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5f30a274_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa97e0

// @f4 0x140fa97f0
// <lambda_5f30a2741c6427457179ed6820e515fc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa9800 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5f30a274(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa9800

// @f4 0x140fa9860
// Find<hknpBodyId,ArrayEqualFunctor<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator,hknpBodyId>   bstarrayalg.h:197
namespace f4m_140fa9870 {
// Array of 32-bit values: heap block followed by the element count.
struct UInt32Array : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: reasoned name (BSTArray<uint32_t>::Find: index of the first matching item at or after startIndex, or -1)
int UInt32Array_Find(UInt32Array* array, const uint32_t& item, uint32_t startIndex)
{
    int index = -1;
    for (uint32_t i = startIndex; i < array->size && index == -1; ++i) {
        if (static_cast<uint32_t*>(array->data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140fa9870

// @f4 0x140fa98b0
// Find<hknpBodyId,BSTArrayHeapAllocator,hknpBodyId>   bstarrayalg.h:215
namespace f4m_140fa98c0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fa98c0

// @f4 0x140fa9960
// ConeProjectile::`scalar deleting destructor'
namespace f4m_140fa9970 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ConeProjectile;

void ConeProjectile_dtor(ConeProjectile* object);  // ConeProjectile's destructor

// src: RTTI (slot 0 of ConeProjectile's vtable, .?AVConeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ConeProjectile* object, unsigned int flags)
{
    ConeProjectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa9970

// @f4 0x140fa99c0
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140fa99d0 {
// hknpBodyId
struct HknpBodyId {
    HknpBodyId(const HknpBodyId& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(HknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t HknpBodyIdArray::Add(HknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBodyId));
    new (&static_cast<HknpBodyId*>(data)[index]) HknpBodyId(static_cast<HknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_140fa99d0

// @f4 0x142ab4a80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab4a90 {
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
}   // namespace f4m_142ab4a90

// @f4 0x142ab4ab0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab4ac0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab4ac0

// @f4 0x142ab4ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab4ad0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab4ad0

// @f4 0x142ab4ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab4ae0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab4ae0

// @f4 0x142ab4ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab4af0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab4af0

// @f4 0x142ab4af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab4b00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab4b00

// @f4 0x142ab4b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab4b10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab4b10

// @f4 0x142ab4b10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab4b20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab4b20

// @f4 0x142ab4b30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab4b40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab4b40

// @f4 0x142ab4b50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4b60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4b60

// @f4 0x142ab4b60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4b70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4b70

// @f4 0x142ab4b80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab4b90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab4b90

// @f4 0x142ab4ba0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab4bb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab4bb0

// @f4 0x142ab4bc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab4bd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab4bd0

// @f4 0x142ab4be0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4bf0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6c84;
extern float DAT_145ad6c88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6c84 = fBS2HkScaleSC_f;
    DAT_145ad6c88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4bf0

// @f4 0x142ab4c10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4c20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6c74;
extern float DAT_145ad6c78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6c74 = fHk2BSScaleSC;
    DAT_145ad6c78 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4c20

// @f4 0x142be84a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be84b0 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142be84b0

// @f4 0x142be8500
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8510

// @f4 0x142be8510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8520

// @f4 0x142be8520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8530

// @f4 0x142be8530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8540

// @f4 0x142be8540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8550
