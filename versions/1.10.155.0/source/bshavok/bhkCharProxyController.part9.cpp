#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>

// @f4 0x141dc27d0
// bhkCharProxyControllerCinfo::bhkCharProxyControllerCinfo   bhkcharproxycontroller.cpp:72
namespace f4m_141dc27e0 {
// Havok character-proxy controller creation data, with a vtable from RTTI. (the vtable and
// class locator for bhkCharProxyControllerCinfo)

extern "C" void bhkCharacterControllerCinfo_ctor(void* self, bool a, int b);
extern "C" void hknpCharacterProxyCinfo_ctor(void* self);

// Shared zero vector used to clear the controller's cached transforms.
extern __declspec(align(16)) float DAT_143828470[4];

// The base initializer installs its own state; this class only adds the derived vtable.
struct __declspec(novtable) ProxyBase {
    virtual void base_vf();
    ProxyBase(bool a, int b) { bhkCharacterControllerCinfo_ctor(this, a, b); }
};

class bhkCharProxyControllerCinfo : public ProxyBase {
public:
    bhkCharProxyControllerCinfo();  // src: RTTI
    virtual void vf();

private:
    char pad0[0x98];
    char sub[0x10];
    __m128 v1;
    char pad_v[0x10];
    __m128 v2;
    uint64_t q;
    char pad1[0x18];
    uint32_t field100, field104;
    char pad2[0x1c];
    int i1;
    float f2;
};

bhkCharProxyControllerCinfo::bhkCharProxyControllerCinfo() : ProxyBase(true, 0) {
    hknpCharacterProxyCinfo_ctor(sub);
    i1 = 4;
    f2 = 10.0f;
    v1 = _mm_load_ps(DAT_143828470);
    v2 = _mm_load_ps(DAT_143828470);
    q = 0x3f800000ULL;
    field100 = 0;
    field104 = 0;
}
}   // namespace f4m_141dc27e0

// @f4 0x141dc2900
// bhkCharProxyController::bhkCharProxyController   bhkcharproxycontroller.cpp:112
namespace f4m_141dc2910 {
extern __m128 DAT_143828660;
extern int bhkCharacterProxy_iCount;
extern BSSpinLock DAT_1465653f8;

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint8_t unk04[0x3c];
};
extern BSTSmallArrayHeapAllocator<160> DAT_143855000;
extern void* DAT_143855008;
extern BSTArrayBase DAT_1438550a8;

class bhkWorld;
class bhkCharacterControllerCinfo {
};

struct hknpBodyId {
    uint32_t bodyId;
    hknpBodyId(uint32_t value) : bodyId(value) {}
};

struct CachedVector {
    __m128 value;
    CachedVector() {}
    CachedVector(__m128 v) : value(v) {}
};

class bhkCharacterPointCollector {
public:
    bhkCharacterPointCollector(hknpBodyId bodyId, bhkWorld* world, bhkCharacterPointCollector* next);
    uint8_t unk00[0x420];
};

class NiObject {
protected:
    NiObject();
public:
    virtual void DeleteThis();
    uint8_t unk08[8];
};

class hkReferencedObject;

class bhkCharacterProxy : public NiObject {
public:
    bhkCharacterProxy()
        : NiObject()
        , spProxyNP()
        , m_ignoredCollisionStartCollector(0x7fffffff, nullptr, nullptr)
    {
    }
    struct ProxyRefPtr {
        hkReferencedObject* ptr;
        ProxyRefPtr() : ptr(nullptr) {}
    } spProxyNP;
    uint8_t unk18[8];
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;
};

class ReferencedObjectStandIn {
public:
    ReferencedObjectStandIn() : refCount(0xFFFF0001) {}
    virtual void DummyRef() {}
protected:
    uint32_t refCount;
};

class hknpCharacterProxyListener : public ReferencedObjectStandIn {
};

class bhkCharacterController {
public:
    bhkCharacterController(const bhkCharacterControllerCinfo& info);
    virtual void DummyController();
    uint8_t unk08[0x448];
};

class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    uint8_t unk00[0x150];
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    bhkCharProxyController(bhkCharProxyControllerCinfo& arInfo);
private:
    void Init(bhkCharProxyControllerCinfo& arInfo);
public:
    CachedVector CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    uint32_t NoSupportShapeKey;
    bool bNoStairFixup;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc2910
bhkCharProxyController::bhkCharProxyController(bhkCharProxyControllerCinfo& arInfo)
    : bhkCharacterController(arInfo)
    , CachedPredictedPosition(DAT_143828660)
    , Proxy()
{
    ++bhkCharacterProxy_iCount;
    NoSupportShapeKey = 0xffffffff;
    bNoStairFixup = false;
    pDeferredCommands = nullptr;
    Init(arInfo);

    DAT_1465653f8.Lock();

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160> > functor(&DAT_143855000);
    uint32_t capacity = DAT_143855000.flags & ~(1u << 31);
    uint32_t index = DAT_1438550a8.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff) {
        void* base = &DAT_143855008;
        if ((DAT_143855000.flags & (1u << 31)) == 0)
            base = DAT_143855008;
        bhkCharProxyController** slot = (bhkCharProxyController**)base + index;
        if (slot != 0)
            *slot = this;
    }

    DAT_1465653f8.Unlock();
}
}   // namespace f4m_141dc2910

// @f4 0x141dc2c40
// bhkCharProxyController::CreateInstance   bhkcharproxycontroller.cpp:1365
namespace f4m_141dc2c50 {
// The engine keeps a per-thread "physics world already locked" flag in its
// thread-local block.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkCharProxyController;
class bhkWorld;

// Stand-in for the world object a proxy update is applied to.  src: reasoned
// name (the object owns a bhkWorld* and is passed to the physics-world update)
class bhkWorldObject {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    bhkWorld* world;
};

void bhkNPCollisionObject_CreateInstance(bhkCharProxyController* controller, bhkWorldObject* object);
void bhkCharProxyController_SyncProxy(void* owner);
void hknpBSWorld_markForWrite(void* world);
void hknpBSWorld_unmarkForWrite(void* world);
void hknpBSWorld_unmarkForRead(void* world);

// bhkCharProxyController, virtual function slot 45.  src: RTTI (vtable slot)
void bhkCharProxyController_CreateInstance(bhkCharProxyController* self, bhkWorldObject* object)
{
    bhkNPCollisionObject_CreateInstance(self, object);

    // The world lock is only taken when the calling thread does not already
    // hold it; the unlock afterwards follows the same decision.
    int32_t unlockKind = 1;
    bhkWorld* world;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (object) {
            world = object->world;
            if (world) {
                hknpBSWorld_markForWrite(world);
            }
        } else {
            world = 0;
        }
    } else {
        unlockKind = 2;
        world = 0;
    }

    bhkCharProxyController_SyncProxy((char*)self - 0x10);

    if (world) {
        if (!unlockKind) {
            return hknpBSWorld_unmarkForRead(world);
        }
        hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace f4m_141dc2c50

// @f4 0x141dc2cf0
// bhkCharProxyController::SetCollisionFilterInfo   bhkcharproxycontroller.cpp:909
namespace f4m_141dc2d00 {
struct FUN_141dc2d00_Proxy {
    uint8_t base[0x34];
    uint32_t value;
};

struct FUN_141dc2d00_Controller {
    uint8_t base[0x470];
    FUN_141dc2d00_Proxy* proxy;
};

struct FUN_141dc2d00_Value {
    uint32_t bits;
};

void bhkNPCollisionObject_SetCollisionFilterInfo(FUN_141dc2d00_Controller* controller, FUN_141dc2d00_Value value);

// Stores the value on the character proxy when one exists, then forwards it to the controller update.
void bhkCharProxyController_SetCollisionFilterInfo(FUN_141dc2d00_Controller* controller, FUN_141dc2d00_Value value)
{
    if (controller->proxy) {
        controller->proxy->value = value.bits;
    }
    bhkNPCollisionObject_SetCollisionFilterInfo(controller, value);
}
}   // namespace f4m_141dc2d00

// @f4 0x141dc2d20
// bhkCharProxyController::AddToWorld   bhkcharproxycontroller.cpp:1373
namespace f4m_141dc2d30 {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;      // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write
void bhkCharProxyController_SyncProxy(void* controller) throw();   // bhkCharProxyController::SyncProxy

struct bhkWorld
{
    char pad00[0x60];
    void* lockTarget;   // 0x60
};

struct WorldLock_141dc2d30
{
    void* target;
    int mode;

    explicit WorldLock_141dc2d30(bhkWorld* world) throw()
    {
        mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                target = world->lockTarget;
                if (target)
                    hknpBSWorld_markForWrite(target);
            }
            else
                target = 0;
        }
        else
        {
            mode = 2;
            target = 0;
        }
    }

    ~WorldLock_141dc2d30() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld* apWorld) throw();
};

struct CharProxy_141dc2d30
{
    char pad00[0x38];
    void* pCharacter;           // 0x38
    char pad40[0x138 - 0x40];
    bool bAdded;                // 0x138
};

class bhkCharacterControllerSub_141dc2d30 : public bhkNPCollisionObject
{
public:
    void bhkCharProxyController_AddToWorld(bhkWorld& arWorld);

    char pad00[0x470];
    CharProxy_141dc2d30* pProxy;    // 0x470
};

void bhkCharacterControllerSub_141dc2d30::bhkCharProxyController_AddToWorld(bhkWorld& arWorld)
{
    bhkNPCollisionObject::AddToWorld(&arWorld);
    WorldLock_141dc2d30 lock(&arWorld);
    bhkCharProxyController_SyncProxy(reinterpret_cast<char*>(this) - 0x10);
    CharProxy_141dc2d30* proxy = pProxy;
    if (proxy->pCharacter && !proxy->bAdded)
        proxy->bAdded = true;
}
}   // namespace f4m_141dc2d30

// @f4 0x141dc2de0
// bhkCharProxyController::RemoveFromWorld   bhkcharproxycontroller.cpp:1382
namespace f4m_141dc2df0 {
// The per-thread save/load guard flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

// The object behind the controller.  src: reasoned name
struct ControllerTarget {
    char pad00[0x60];
    void* wrapper;   // +0x60
};

// The controller itself.  src: RTTI (bhkCharProxyController)
struct CharProxyController {
    char pad00[0x470];
    void* owner;     // +0x470
};

// The state block reached through the owner.  src: reasoned name
struct OwnerState {
    char pad00[0x38];
    void* object;     // +0x38
    char pad40[0xf8];
    uint8_t flag138;  // +0x138
};

typedef void* (*SlotFn)(void* self);

void hknpBSWorld_markForWrite(void* wrapper);
void hknpBSWorld_unmarkForWrite(void* wrapper);
void hknpBSWorld_unmarkForRead(void* wrapper);
void bhkNPCollisionObject_RemoveFromWorld(void* self);

// Runs the proxy controller's per-frame update.  src: reasoned name
void bhkCharProxyController_RemoveFromWorld(CharProxyController* self)
{
    void** vtable = *(void***)self;
    void* target = ((SlotFn)vtable[0x40])(self);

    int mode = 1;
    void* wrapper;

    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (target != NULL) {
            wrapper = ((ControllerTarget*)target)->wrapper;
            if (wrapper != NULL)
                hknpBSWorld_markForWrite(wrapper);
        } else {
            wrapper = NULL;
        }
    } else {
        mode = 2;
        wrapper = NULL;
    }

    bhkNPCollisionObject_RemoveFromWorld(self);

    OwnerState* state = (OwnerState*)self->owner;
    if (state->object != NULL && state->flag138 != 0)
        state->flag138 = 0;

    if (wrapper != NULL) {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(wrapper);
        else
            hknpBSWorld_unmarkForWrite(wrapper);
    }
}
}   // namespace f4m_141dc2df0

// @f4 0x141dc3f50
// bhkCharProxyController::contactAddedCallback   bhkcharproxycontroller.cpp:337
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dc3f60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141dc3f60 (symbol map: bhkCharProxyController::contactAddedCallback(hknpCharacterProxy const*,
//      hknpCharacterProxy::Contact const&); vtable slot 0x1d0 of the bhkCharacterController base is 0x141dc5c80, which
//      copies the hkVector4 into the proxy's velocity; the vector is the NiPoint3 global at 0x145c08da0 scaled by the
//      float global at 0x1465653f0)

class NiPoint3141dc3f60
{
public:
    float x, y, z;
};

extern NiPoint3141dc3f60 NiPoint3_ZERO;
extern float fBS2HkScaleSC_f;

class hknpCharacterProxy
{
public:
    struct Contact
    {
        struct FilterInfo
        {
            hkUint32 m_layer : 7;
            hkUint32 m_flags : 9;
            hkUint32 m_group : 16;
        };

        uint8_t unk00[0x34];
        FilterInfo m_collisionFilterInfo;   // 34
    };
};

class hknpCharacterProxyListener141dc3f60
{
public:
    virtual ~hknpCharacterProxyListener141dc3f60() {}
    virtual void contactAddedCallback(const hknpCharacterProxy* proxy, const hknpCharacterProxy::Contact& contact) {}

    hkUint32 m_memSizeAndRefCount;
};

class bhkCharacterController141dc3f60
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void SetLinearVelocityImpl(const hkVector4& velocity) = 0;   // 1d0
};

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener141dc3f60, public bhkCharacterController141dc3f60
{
public:
    virtual void contactAddedCallback(const hknpCharacterProxy* proxy, const hknpCharacterProxy::Contact& contact);

    uint8_t pad010[0x444 - 0x18];
    int m_contactCount;          // 444
    hkUint32 m_contactGroup;     // 448
    hkUint8 unk44c;              // 44c
    bool m_pushOnContact;        // 44d
};

void bhkCharProxyController::contactAddedCallback(const hknpCharacterProxy* proxy,
                                                  const hknpCharacterProxy::Contact& contact)
{
    const hknpCharacterProxy::Contact::FilterInfo filterInfo = contact.m_collisionFilterInfo;
    if (filterInfo.m_layer == 30) {
        if (m_contactGroup == 0 || filterInfo.m_group == m_contactGroup) {
            ++m_contactCount;
            if (m_pushOnContact) {
                const float scale = fBS2HkScaleSC_f;
                hkVector4 velocity;
                velocity(0) = NiPoint3_ZERO.x * scale;
                velocity(2) = NiPoint3_ZERO.z * scale;   // Q14: z before y, the game's store order
                velocity(1) = NiPoint3_ZERO.y * scale;
                velocity(3) = 0.0f;
                SetLinearVelocityImpl(velocity);
            }
        }
    }
}
}   // namespace f4m_141dc3f60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dc3ff0
// bhkCharProxyController::contactRemovedCallback   bhkcharproxycontroller.cpp:400
namespace f4m_141dc4000 {
struct UnknownBlock_141dc4000
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
};

struct Object_141dc4000
{
    UnknownBlock_141dc4000 unk000; 
    UnknownBlock_141dc4000 unk040; 
    UnknownBlock_141dc4000 unk080; 
    UnknownBlock_141dc4000 unk0c0; 
    UnknownBlock_141dc4000 unk100; 
    UnknownBlock_141dc4000 unk140; 
    UnknownBlock_141dc4000 unk180; 
    UnknownBlock_141dc4000 unk1c0; 
    UnknownBlock_141dc4000 unk200; 
    UnknownBlock_141dc4000 unk240; 
    UnknownBlock_141dc4000 unk280; 
    UnknownBlock_141dc4000 unk2c0; 
    UnknownBlock_141dc4000 unk300; 
    UnknownBlock_141dc4000 unk340; 
    UnknownBlock_141dc4000 unk380; 
    UnknownBlock_141dc4000 unk3c0; 
    UnknownBlock_141dc4000 unk400; 
    uint32_t unk440; 
    uint32_t count; 
    uint32_t other; 
};

struct Handle_141dc4000
{
    uint32_t kind : 7;    
    uint32_t unk07 : 9;   
    uint32_t index : 16;  
};

struct Argument_141dc4000
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t unk30; 
    Handle_141dc4000 handle; 
};

void bhkCharProxyController_contactRemovedCallback(Object_141dc4000* object, void* unused, Argument_141dc4000* arg)
{
    Handle_141dc4000 handle = arg->handle;
    uint32_t count = object->count;

    if (count == 0)
        return;

    if (handle.kind != 0x1e)
        return;

    uint32_t other = object->other;
    if (other != 0 && handle.index != other)
        return;

    object->count = count - 1;
}
}   // namespace f4m_141dc4000

// @f4 0x141dc4050
// bhkCharProxyController::characterInteractionCallback   bhkcharproxycontroller.cpp:308
namespace f4m_141dc4060 {
// src: RTTI
class hknpBSWorld;
// src: symbol map
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// src: PC_PDB_2019 0x141dc4060
class hkContactPoint {
public:
    __m128 m_position;
    __m128 m_separatingNormal;
};

// src: RTTI
class hknpCharacterProxy {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    hknpBodyId m_bodyId;
    uint32_t m_collisionFilterInfo;
    hknpBSWorld* m_world;
};

// src: PC_PDB_2019 0x141d9b700
class bhkCharacterController {
public:
    static void* FindBSReference(unsigned int filter, const hknpBSWorld* world, const hknpBodyId& bodyId);  // src: PC_PDB_2019 0x141d9b700
    void HandleBumpedCharacter(bhkCharacterController& other, const hkContactPoint& contact);  // src: PC_PDB_2019 0x141d9c080

    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448;
};

// Heap block of an array whose items are 16-byte aligned.  src: PC_PDB_2019 0x1402be080
template <unsigned int ALIGN>
struct BSTAlignedHeapArrayAllocator : public BSTArrayHeapAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };
};

// One bump between two characters, kept for later.
struct DeferredBump_141dc4060 {
    DeferredBump_141dc4060(__m128 position, __m128 separatingNormal, bhkCharacterController* controller, void* otherRef)
        : position(position), separatingNormal(separatingNormal), controller(controller), otherRef(otherRef) {}

    __m128 position;
    __m128 separatingNormal;
    bhkCharacterController* controller;
    void* otherRef;
};

// The deferred commands of one thread: an aligned array of bumps.
struct DeferredCommands_141dc4060 {
    BSTAlignedHeapArrayAllocator<16> allocator;
    BSTArrayBase base;
};

// src: RTTI
class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();
    uint64_t pad8;
};

class CollisionHandler_141dc4060 {
public:
    virtual ~CollisionHandler_141dc4060();
    virtual void OnBump(bhkCharacterController* controller, void* otherRef);
};

extern CollisionHandler_141dc4060* DAT_145ad2f70;

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    virtual void characterInteractionCallback(hknpCharacterProxy*, hknpCharacterProxy* apOtherProxy, const hkContactPoint& arContact);

    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8, unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0;
    DeferredCommands_141dc4060* pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc4060
void bhkCharProxyController::characterInteractionCallback(hknpCharacterProxy*, hknpCharacterProxy* apOtherProxy, const hkContactPoint& arContact)
{
    hknpBodyId bodyId = apOtherProxy->m_bodyId;
    void* otherRef = bhkCharacterController::FindBSReference(1001, apOtherProxy->m_world, bodyId);
    DeferredCommands_141dc4060* commands = pDeferredCommands;
    if (commands) {
        DeferredBump_141dc4060 bump(arContact.m_position, arContact.m_separatingNormal, this, otherRef);
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&commands->allocator);
        uint32_t index = commands->base.AddUninitialized(functor, commands->allocator.capacity, sizeof(DeferredBump_141dc4060));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<DeferredBump_141dc4060*>(commands->allocator.data)[index]) DeferredBump_141dc4060(bump.position, bump.separatingNormal, bump.controller, bump.otherRef);
        }
    } else {
        HandleBumpedCharacter(*static_cast<bhkCharacterController*>(otherRef), arContact);
        if (DAT_145ad2f70) {
            DAT_145ad2f70->OnBump(this, otherRef);
        }
    }
}
}   // namespace f4m_141dc4060

// @f4 0x141dc4150
// bhkCharProxyController::triggerVolumeInteractionCallback   bhkcharproxycontroller.cpp:360
namespace f4m_141dc4160 {
// Types and callees used by bhkCharProxyController::triggerVolumeInteractionCallback.
// The shared headers do not define them yet, so only what this function needs is declared.

class hknpWorld;
class hknpCharacterProxy;
class hknpEventSignal;
class hknpEventHandlerInput;
class hknpEvent;
class hknpThreadSafetyCheck;

struct hknpBodyIdBaseDiscriminant;

// hknpBodyId: hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant> (PDB 1.10.155)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    hknpBodyId(int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

hknpWorld* bhkNPCollisionObject_AccessWorld(void* collisionObject);                                         // bhkNPCollisionObject::AccessWorld
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);                                        // hknpThreadSafetyCheck::acquireReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);                                        // hknpThreadSafetyCheck::releaseReadAccess
hknpEventSignal* hknpWorld_getEventSignal(hknpWorld* world, int eventType, hknpBodyId bodyId);      // hknpWorld::getEventSignal
void hkSignal2_fire(hknpEventSignal* signal, const hknpEventHandlerInput* input, const hknpEvent* event);
unsigned int BSTArray_Add(void* array, const void* item);

// hknpCharacterProxy: only the body handle is read.
class hknpCharacterProxy
{
public:
    char pad0[0x30];
    hknpBodyId m_bodyId;   // 0x30
};

class hknpThreadSafetyCheck
{
public:
    char pad0[0x18];
};

typedef hkFlags<unsigned char, unsigned char> hknpBodyFlags;

// hknpBody: the element stride (0x90) and the flags byte (0x40) are what the code reads.
class hknpBody
{
public:
    char pad0[0x40];
    hknpBodyFlags m_flags;   // 0x40
    char pad1[0x90 - 0x41];
};

class hknpBodyManager
{
public:
    hkArray<hknpBody> m_bodies;   // 0
};

class hknpWorld
{
public:
    char pad0[0x20];
    hknpBodyManager m_bodyManager;                      // 0x20
    char pad1[0x690 - 0x20 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690

    struct ReadAccessGuard
    {
        hknpThreadSafetyCheck* m_check;
        explicit ReadAccessGuard(hknpThreadSafetyCheck* check) : m_check(check) { hknpThreadSafetyCheck_acquireReadAccess(m_check); }
        ~ReadAccessGuard() { hknpThreadSafetyCheck_releaseReadAccess(m_check); }
    };

    inline hkBool32 isBodyValid(hknpBodyId id)
    {
        ReadAccessGuard guard(&m_threadSafetyCheck);
        return id.isValid()
            && id.value() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[id.value()].m_flags.get(3) != 0;
    }
};

class hknpEventSignal
{
public:
    struct
    {
        unsigned __int64 m_ptrAndInt;
    } m_slots;
    bool hasSlots() const { return (m_slots.m_ptrAndInt & ~3) != 0; }
    void fire(const hknpEventHandlerInput& input, const hknpEvent& ev) { hkSignal2_fire(this, &input, &ev); }
};

// hknpEvent : hkCommand (PDB 1.10.155 layout)
class hknpEvent
{
public:
    unsigned short m_sizePaddedTo16;    // 0x00
    unsigned char m_filterBits;         // 0x02
    unsigned char m_primaryType;        // 0x03
    unsigned short m_secondaryType;     // 0x04
};

class hknpBinaryBodyEvent : public hknpEvent
{
public:
    hknpBodyId m_bodyIds[2];            // 0x08
};

class hknpTriggerEvent : public hknpBinaryBodyEvent
{
public:
    enum Source
    {
        SOURCE_CHARACTER = 1   // src: reasoned (the stored value)
    };
    enum Status
    {
        STATUS_UNKNOWN = 0
    };

    hkEnum<Source, unsigned char> m_source;    // 0x10
    hkEnum<Status, unsigned char> m_status;    // 0x11
    unsigned int m_shapeKeys[2];
    hknpTriggerEvent(hknpBodyId body0, hknpBodyId body1, Source src, Status st)
    {
        m_sizePaddedTo16 = 32;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = 0;
        m_bodyIds[0] = body0;
        m_bodyIds[1] = body1;
        m_source = src;
        m_status = st;
        m_shapeKeys[0] = 0xffffffff;
        m_shapeKeys[1] = 0xffffffff;
    }               // 0x14
};

class hknpEventHandlerInput
{
public:
    hknpWorld* m_world;                                  // 0x00
    void* m_solverData;                                  // 0x08
    void* m_commandWriter;                               // 0x10
    void* m_simulationThreadContext;                     // 0x18
    unsigned int m_bodiesAreReversed;
    hknpEventHandlerInput(hknpWorld* w) : m_world(w), m_bodiesAreReversed(0) {}                    // 0x20
};

namespace bhkCharProxyManager
{
    class TriggerVolumeEventCmd
    {
    public:
        hknpBodyId triggerBodyId;       // 0x00
        hknpBodyId characterBodyId;     // 0x04
        unsigned int status;           // 0x08
        hknpWorld* world;              // 0x10
    };

    class ThreadLocalCharRBDeferredCmds
    {
    public:
        class DeferredCmdArray
        {
        public:
            char pad0[8];
        };
        char pad0[0x30];
        DeferredCmdArray TriggerVolumeEventCmdA;   // 0x30
    };
}

// bhkCharacterController is reached at offset 0x10 of the controller; only its
// address is passed on.
class bhkCharacterController
{
public:
    char pad0[0x10];
};

// bhkCharacterProxy: the smart pointer to the Havok proxy at offset 0x10.
class bhkCharacterProxy
{
public:
    char pad0[0x10];
    hknpCharacterProxy* spProxyNP;   // 0x10
};

class bhkCharProxyController
{
public:
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy* proxy, hknpBodyId triggerBodyId,
                                                  unsigned int status, hknpTriggerEvent::Status cmd);

    char pad0[0x10 - sizeof(void*)];    // vtable pointer, then the listener data
    bhkCharacterController controller; // 0x10
    char pad1[0x470 - 0x10 - sizeof(bhkCharacterController)];
    bhkCharacterProxy Proxy;           // 0x470
    char pad2[0x8b8 - 0x470 - sizeof(bhkCharacterProxy)];
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;   // 0x8b8
};

// src: PC_PDB_2019 0x141dc4160
void bhkCharProxyController::triggerVolumeInteractionCallback(const hknpCharacterProxy* proxy, hknpBodyId triggerBodyId,
                                                              unsigned int status, hknpTriggerEvent::Status cmd)
{
    if (hknpWorld* world = bhkNPCollisionObject_AccessWorld(&this->controller))
    {
        hknpBodyId characterBodyId = this->Proxy.spProxyNP ? this->Proxy.spProxyNP->m_bodyId : hknpBodyId(0x7fffffff);
        if (characterBodyId.isValid() && world->isBodyValid(characterBodyId) &&
            triggerBodyId.isValid() && world->isBodyValid(triggerBodyId))
        {
            if (bhkCharProxyManager::ThreadLocalCharRBDeferredCmds* deferredCommands = this->pDeferredCommands)
            {
                bhkCharProxyManager::TriggerVolumeEventCmd event = { triggerBodyId, characterBodyId, static_cast<unsigned int>(cmd), world };
                BSTArray_Add(&deferredCommands->TriggerVolumeEventCmdA, &event);
            }
            else
            {
                hknpEventSignal* eventSignal = hknpWorld_getEventSignal(world, 0, triggerBodyId);
                if (eventSignal->hasSlots())
                {
                    hknpTriggerEvent event(triggerBodyId, characterBodyId, hknpTriggerEvent::SOURCE_CHARACTER, cmd);
                    hknpEventHandlerInput input(world);
                    eventSignal->fire(input, event);
                }
            }
        }
    }
}
}   // namespace f4m_141dc4160

// @f4 0x141dc4880
// bhkCharProxyController::BeforeWholePhysicsUpdate_Finish   bhkcharproxycontroller.cpp:1284
namespace f4m_141dc4890 {
// src: PC_PDB_2019 0x141dc4890

struct bhkCharacterController;
struct bhkCharRigidBodyController;
struct hknpCharacterProxy;
struct hknpObjectInteraction;
struct hknpWorld;

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline hknpBodyId(const hknpBodyId& other) : m_value(other.m_value) {}
    __forceinline explicit hknpBodyId(unsigned int i) : m_value(i) {}
    unsigned int m_value;
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpCharacterRigidBodyContactPointInfo
{
    hkContactPoint m_contactPoint;
    hknpBodyId m_otherBodyId;
    unsigned int m_characterShapeKey;
    float m_stickyFactor;
    unsigned int m_otherBodyShapeKey;
    unsigned char m_contactType;
    unsigned char m_debugWasOtherBodyRemoved;
};

// The command an event is replayed as, and the trigger event itself.  src: PDB 1.10.155
enum hkCommandPrimaryType
{
    TYPE_DEBUG_DISPLAY = 0,
    TYPE_PHYSICS_API = 1,
    TYPE_PHYSICS_INTERNAL = 2,
    TYPE_PHYSICS_EVENTS = 3,
    TYPE_DESTRUCTION_API = 4,
    TYPE_DESTRUCTION_INTERNAL = 5,
    TYPE_DESTRUCTION_EVENTS = 6,
};

struct hkCommand
{
    __forceinline hkCommand(hkCommandPrimaryType type, unsigned short subType, int sizeInBytes)
    {
        m_sizePaddedTo16 = (unsigned short)((sizeInBytes + 15) & ~15);
        m_filterBits = 0;
        m_primaryType = type;
        m_secondaryType = subType;
    }
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<hkCommandPrimaryType, unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};

struct __declspec(align(8)) hknpEvent : hkCommand
{
    __forceinline hknpEvent(int subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, (unsigned short)subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : hknpEvent
{
    __forceinline hknpBinaryBodyEvent(int subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB) : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2,
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2,
    };

    __forceinline hknpTriggerEvent(const hknpBodyId& bodyIdA, unsigned int shapeKeyA, const hknpBodyId& bodyIdB, unsigned int shapeKeyB, Status status)
        : hknpBinaryBodyEvent(0, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB)
    {
        m_source = SOURCE_NARROW_PHASE;
        m_status = status;
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    hkEnum<Source, unsigned char> m_source;
    hkEnum<Status, unsigned char> m_status;
    unsigned int m_shapeKeys[2];
};

struct hknpEventHandlerInput
{
    hknpWorld* m_world;
    void* m_solverData;
    void* m_commandWriter;
    void* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

struct hkSlot;
struct hkPtrAndInt
{
    unsigned __int64 m_ptrAndInt;

    const hkSlot* qSlot() const { return reinterpret_cast<const hkSlot*>(~(unsigned __int64)3 & m_ptrAndInt); }
};

struct hkSignal
{
    hkPtrAndInt m_slots;
};

struct hknpEventSignal : hkSignal
{
};

// One command array per deferred command type, and the set of arrays of one thread.
template <class T>
struct DeferredCmdArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const T* begin() const
    {
        if (!size)
            return nullptr;

        return static_cast<const T*>(data);
    }

    const T* end() const
    {
        if (0 == size)
            return nullptr;

        return static_cast<const T*>(data) + size;
    }
};

struct HandleBumpedCharacterCmd
{
    hkContactPoint ContactPoint;
    bhkCharacterController* pMyController;
    bhkCharacterController* pOtherController;
};

struct __declspec(align(16)) AddDynamicBodyContactCmd
{
    hknpCharacterRigidBodyContactPointInfo ContactPoint;
    bhkCharRigidBodyController* pOtherController;
};

struct TriggerVolumeEventCmd
{
    hknpBodyId TriggerBodyId;
    hknpBodyId OtherBodyId;
    hknpTriggerEvent::Status eStatus;
    hknpWorld* pPhysicsWorld;
};

struct DeferredHkObjectInteractionsCmd
{
    hknpCharacterProxy* pHkCharacterProxy;
    hkArray<hknpObjectInteraction, hkContainerHeapAllocator> ObjectInteractionsA;
};

struct ThreadLocalCharRBDeferredCmds
{
    DeferredCmdArray<HandleBumpedCharacterCmd> HandleBumpedCharacterCmdA;
    DeferredCmdArray<AddDynamicBodyContactCmd> AddDynamicBodyContactCmdA;
    DeferredCmdArray<TriggerVolumeEventCmd> TriggerVolumeEventCmdA;
    DeferredCmdArray<DeferredHkObjectInteractionsCmd> DeferredHkObjectInteractionsCmdA;
};

class bhkCharacterCollisionHandler
{
public:
    virtual void sub_0();
    virtual void HandleCharacterCollision(bhkCharacterController* apController, bhkCharacterController* apOther);
};

extern "C" bhkCharacterCollisionHandler* DAT_145ad2f70;

void bhkCharacterController_HandleBumpedCharacter(bhkCharacterController* apController, bhkCharacterController* apOther, const hkContactPoint* apContactPoint);
void bhkCharRigidBodyController_AddDynamicBodyContact(bhkCharRigidBodyController* apController, const hknpCharacterRigidBodyContactPointInfo* apContactPoint);
hknpEventSignal* hknpWorld_getEventSignal(hknpWorld* apWorld, int aeEventType, unsigned int aBodyId);
void hkSignal2_fire(hknpEventSignal* apSignal, const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
void hknpCharacterProxy_applyDeferredUpdates(hknpCharacterProxy* apProxy, const hkArray<hknpObjectInteraction, hkContainerHeapAllocator>* apInteractions);

void bhkCharProxyController_BeforeWholePhysicsUpdate_Finish(const DeferredCmdArray<ThreadLocalCharRBDeferredCmds>* apDeferredCommandsA)
{
    for (const ThreadLocalCharRBDeferredCmds& rCmd : *apDeferredCommandsA)
    {
        for (const HandleBumpedCharacterCmd& rBumped : rCmd.HandleBumpedCharacterCmdA)
        {
            bhkCharacterController_HandleBumpedCharacter(rBumped.pMyController, rBumped.pOtherController, &rBumped.ContactPoint);

            if (DAT_145ad2f70)
                DAT_145ad2f70->HandleCharacterCollision(rBumped.pMyController, rBumped.pOtherController);
        }

        for (const AddDynamicBodyContactCmd& rBodyContact : rCmd.AddDynamicBodyContactCmdA)
            bhkCharRigidBodyController_AddDynamicBodyContact(rBodyContact.pOtherController, &rBodyContact.ContactPoint);

        for (const TriggerVolumeEventCmd& rTrigger : rCmd.TriggerVolumeEventCmdA)
        {
            hknpEventSignal* pEventSignal = hknpWorld_getEventSignal(rTrigger.pPhysicsWorld, 0, rTrigger.TriggerBodyId.m_value);

            if (pEventSignal->m_slots.qSlot())
            {
                hknpTriggerEvent event(rTrigger.TriggerBodyId, 0xFFFFFFFF, rTrigger.OtherBodyId, 0xFFFFFFFF, rTrigger.eStatus);

                hknpEventHandlerInput input;
                input.m_world = rTrigger.pPhysicsWorld;
                input.m_bodiesAreReversed = 0;

                hkSignal2_fire(pEventSignal, input, event);
            }
        }

        for (const DeferredHkObjectInteractionsCmd& rInteraction : rCmd.DeferredHkObjectInteractionsCmdA)
            hknpCharacterProxy_applyDeferredUpdates(rInteraction.pHkCharacterProxy, &rInteraction.ObjectInteractionsA);
    }
}
}   // namespace f4m_141dc4890

// @f4 0x141dc4d40
// bhkCharProxyController::ClearOverlappingTriggers   bhkcharproxycontroller.cpp:1478
namespace f4m_141dc4d50 {
// src: RTTI
class hknpBSCharacterProxy {
public:
    // hknpBSCharacterProxy::clearOverlappingTriggers(void)  // src: modding community (Buffout 4 PDB)
    void hknpBSCharacterProxy_clearOverlappingTriggers();
};

// src: RTTI
class bhkCharProxyController {
public:
    void ClearOverlappingTriggers();

    uint8_t pad000[0x480];
    hknpBSCharacterProxy* hknpBSCharacterProxy;
};

// Forwards to the hknpBSCharacterProxy when there is one.  src: modding community (Buffout 4 PDB)
void bhkCharProxyController::ClearOverlappingTriggers()
{
    if (hknpBSCharacterProxy) {
        hknpBSCharacterProxy->hknpBSCharacterProxy_clearOverlappingTriggers();
    }
}
}   // namespace f4m_141dc4d50

// @f4 0x141dc4d60
// bhkCharProxyController::GetProxies   bhkcharproxycontroller.cpp:1123
namespace f4m_141dc4d70 {
// NiPointer<T>: a single pointer to a reference-counted object.
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The engine's array of pointers on the scrap heap: the allocator, then the count.
template <class T>
class BSScrapArray
{
public:
    BSScrapArrayAllocator alloc;    // +0x00 heap, +0x08 data, +0x10 capacity
    uint32_t size;                  // +0x18
};

class bhkCharProxyController
{
public:
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxyA);

    // The proxy's reference-counted base sits at +0x10.
    uint8_t pad_0000[0x10];
    NiRefObject ref;                // +0x10
};

extern BSSpinLock DAT_1465653f8;
extern uint32_t DAT_143855000;      // the small array's flags
extern uint64_t DAT_143855008;      // its first entry: the inline buffer, or the heap pointer
extern uint32_t DAT_1438550a8;      // its size

extern "C" void BSTArray_SetSize(BSScrapArray<NiPointer<bhkCharProxyController> >* ar, uint32_t count);

// src: PC_PDB_2019 0x141dc4d70
void bhkCharProxyController::GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxyA)
{
    DAT_1465653f8.Lock();

    bhkCharProxyController** items = (bhkCharProxyController**)arProxyA.alloc.data;
    if (items)
    {
        uint32_t count = arProxyA.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                bhkCharProxyController* proxy = *items;
                if (proxy)
                    proxy->ref.DecRefCount();
                ++items;
            } while (--remaining);
        }

        arProxyA.size = 0;
    }

    BSTArray_SetSize(&arProxyA, DAT_1438550a8);

    bhkCharProxyController** const inlineBase = (bhkCharProxyController**)&DAT_143855008;
    for (uint32_t i = 0; i < DAT_1438550a8; ++i)
    {
        bhkCharProxyController** source = (DAT_143855000 & 0x80000000u) ? inlineBase : (bhkCharProxyController**)inlineBase[0];
        bhkCharProxyController* incoming = source[i];
        bhkCharProxyController** slot = &((bhkCharProxyController**)arProxyA.alloc.data)[i];
        bhkCharProxyController* previous = *slot;
        if (previous == incoming)
            continue;
        if (incoming)
            incoming->ref.IncRefCount();
        *slot = incoming;
        if (previous)
            previous->ref.DecRefCount();
    }

    DAT_1465653f8.Unlock();
}
}   // namespace f4m_141dc4d70

// @f4 0x141dc4ea0
// bhkCharProxyController::Init   bhkcharproxycontroller.cpp:144
namespace f4m_141dc4eb0 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
};


class bhkWorld;
class hknpBSWorld;
struct hknpBodyId { unsigned m_value; };
class hknpCharacterProxy { public:
    char contactsAndListeners[0x30];
    hknpBodyId m_bodyId;
    void addListener(class hknpCharacterProxyListener*);
};
class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
    void setWorld(hknpBSWorld*);
    void syncBody();
};
struct hknpCharacterProxyCinfo {
    char motionAndFriction[0x60];
    const hknpShape* m_shape;
};
class bhkCharacterControllerCinfo {
public:
    virtual ~bhkCharacterControllerCinfo();
    void* pObject;
    unsigned iColFilter;
    bhkWorld* pWorld;
    char characterProperties[0xa0 - 0x20];
};
class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    hknpCharacterProxyCinfo ProxyInfo;
};
class bhkCharacterProxy {
public:
    char niObject[0x10];
    hknpBSCharacterProxy* spProxyNP;
    char m_ignoredCollisionStartCollector[0x440 - 0x18];
    void Init(const hknpCharacterProxyCinfo&);
};
class hknpCharacterProxyListener : public hkReferencedObject {};
class bhkNPCollisionObject {
public:
    struct Dispatch {
        void (*baseMethods[65])();
        hknpBodyId* (*getBodyId)(const bhkNPCollisionObject*, hknpBodyId*);
    } *dispatch;
    hknpBSWorld* AccessWorld() const;
    hknpBodyId GetBodyId() const {
        hknpBodyId id;
        dispatch->getBodyId(this, &id);
        return id;
    }
};
extern hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject const*);
inline hknpBSWorld* bhkNPCollisionObject::AccessWorld() const { return bhkNPCollisionObject_AccessWorld(this); }
class bhkCharacterController : public bhkNPCollisionObject {
public:
    char characterState[0x450 - 8];
protected:
    void Init(const bhkCharacterControllerCinfo&);
public:
    hknpShape* GetShape() const;
    void SetBSReference(unsigned, void*);
};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned NoSupportShapeKey;
private:
    void Init(bhkCharProxyControllerCinfo&);
};
extern unsigned noSupportCRC;
extern bool bgeneratedCRC;
namespace BSCRC32 {
    enum ForceCaseMode { PreserveCase, ForceCase = 1 };
    unsigned GenerateCRC(unsigned&, const char* __restrict, ForceCaseMode, unsigned);
}

// src: PC_PDB_2019 0x141dc4eb0
void bhkCharProxyController::Init(bhkCharProxyControllerCinfo& arInfo) {
    bhkCharacterController::Init(arInfo);
    hknpShape* shape = GetShape();
    arInfo.ProxyInfo.m_shape = shape;
    if (shape->getType() == 8) {
        const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(shape);
        hknpCompoundShape::Iterator iter(compound->m_instances);
        if (iter.valid()) {
            bool crcReady = bgeneratedCRC;
            do {
                const hknpShapeInstance& instance = iter.element();
                if (!crcReady) {
                    BSCRC32::GenerateCRC(noSupportCRC, "NoSupport", BSCRC32::ForceCase, 0);
                    bgeneratedCRC = crcReady = true;
                }
                if (instance.m_shape && instance.m_shape->m_userData == noSupportCRC)
                    NoSupportShapeKey = (unsigned(iter.id().value() + 1)
                                         << static_cast<unsigned char>(32 - compound->m_numShapeKeyBits)) - 1;
                iter.next();
            } while (iter.valid());
        }
    }
    Proxy.Init(arInfo.ProxyInfo);
    if (arInfo.pWorld) {
        hknpBSCharacterProxy* proxy = Proxy.spProxyNP;
        proxy->setWorld(AccessWorld());
        Proxy.spProxyNP->m_bodyId = GetBodyId();
        Proxy.spProxyNP->syncBody();
    }
    if (Proxy.spProxyNP)
        Proxy.spProxyNP->addListener(this);
    SetBSReference(1001, &static_cast<bhkCharacterController&>(*this));
}
}   // namespace f4m_141dc4eb0

// @f4 0x141dc50b0
// bhkCharProxyController::SyncProxy   bhkcharproxycontroller.cpp:1391
namespace f4m_141dc50c0 {
// src: PC_PDB_2019 0x141dc50c0 (symbol map: bhkCharProxyController::SyncProxy(), hknpBSCharacterProxy::setWorld and
//      syncBody; vtable slot 0x208 of the bhkCharacterController base is GetBodyIdImpl, which returns an hknpBodyId)

class hknpBSWorld;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hknpBSCharacterProxy
{
public:
    void setWorld(hknpBSWorld* world);
    void syncBody();

    uint8_t pad00[0x30];
    hknpBodyId m_bodyId;   // 30
};

class bhkCharacterController;
hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkCharacterController* controller);

class bhkCharacterController
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual hknpBodyId GetBodyIdImpl() const = 0;

    hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
};

class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener() {}
    uint32_t m_memSizeAndRefCount;
};

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    void SyncProxy();

    uint8_t pad10[0x480 - 0x18];
    hknpBSCharacterProxy* m_proxy;   // 480
};

void bhkCharProxyController::SyncProxy()
{
    hknpBSCharacterProxy* proxy = m_proxy;
    proxy->setWorld(bhkNPCollisionObject_AccessWorld(this));
    m_proxy->m_bodyId = GetBodyId();
    m_proxy->syncBody();
}
}   // namespace f4m_141dc50c0

// @f4 0x141dc5450
// bhkCharProxyController::GetBodyIdImpl   bhkcharproxycontroller.cpp:1023
namespace f4m_141dc5460 {
struct IndexedSource_141dc5460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
    uint32_t sourceKey;
};

uint32_t* bhkPhysicsSystem_GetBodyId(void* source, uint32_t* outValue, uint32_t key);

uint32_t* bhkCharProxyController_GetBodyIdImpl(IndexedSource_141dc5460* self, uint32_t* result)
{
    uint32_t localValue;
    uint32_t* found;

    if (self->source != 0)
    {
        found = bhkPhysicsSystem_GetBodyId(self->source, &localValue, self->sourceKey);
    }
    else
    {
        localValue = 0x7fffffff;
        found = &localValue;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_141dc5460

// @f4 0x141dc54a0
// bhkCharProxyController::GetBodyImpl   bhkcharproxycontroller.cpp:1029
namespace f4m_141dc54b0 {
void bhkNPCollisionObject_GetBody();

void bhkCharProxyController_GetBodyImpl(void)
{
    bhkNPCollisionObject_GetBody();
    return;
}
}   // namespace f4m_141dc54b0

// @f4 0x141dc54b0
// bhkCharProxyController::SetShapeImpl   bhkcharproxycontroller.cpp:1037
namespace f4m_141dc54c0 {
struct Object;
struct Type1_470;

struct Object
{
	char pad00[0x470];
	Type1_470* p470;
};

struct Type1_470
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void hknpCharacterProxy_setShape(Type1_470*);

unsigned char bhkCharProxyController_SetShapeImpl(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_470* v0 = apThis->p470;
	if (v0)
	{
	unsigned char v1 = auiArg1 != v0->u20;
	if ((v1))
	{
	hknpCharacterProxy_setShape(v0);
	}
	return (unsigned char)v1;
	}
	return 0;
}
}   // namespace f4m_141dc54c0

// @f4 0x141dc54f0
// bhkCharProxyController::SetWorldImpl   bhkcharproxycontroller.cpp:969
namespace f4m_141dc5500 {
uint64_t bhkCharacterController_GetShape();
typedef uint64_t (*MemberCallback141dc5500_27)(uint64_t);
uint64_t bhkCharacterProxy_SyncCharCollectorBodyId(uint64_t);
typedef uint64_t (*MemberCallback141dc5500_5d)(uint64_t, uint64_t);
uint64_t hknpBSCharacterProxy_clearOverlappingTriggers(uint64_t);
typedef uint64_t (*MemberCallback141dc5500_49)(uint64_t);

uint64_t bhkCharProxyController_SetWorldImpl(uint64_t arg1, uint64_t arg2)
{
    bhkCharacterController_GetShape();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
    const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback141dc5500_27*>(value261 + 0x200))(arg1);
    if (callResult391 == arg2) {
        return callResult391;
    } else {
        if (!(callResult391 == 0)) {
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            hknpBSCharacterProxy_clearOverlappingTriggers(value551);
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
            (*reinterpret_cast<const MemberCallback141dc5500_49*>(value671 + 0x178))(arg1);
        }
        if (!(arg2 == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1);
            (*reinterpret_cast<const MemberCallback141dc5500_5d*>(value841 + 0x170))(arg1, arg2);
        }
        *reinterpret_cast<uint32_t*>(value291 + 0x18) = 0;
        const uint64_t callResult1131 = bhkCharacterProxy_SyncCharCollectorBodyId(arg1 + 0x460);
        return callResult1131;
    }
}
}   // namespace f4m_141dc5500

// @f4 0x141dc5580
// bhkCharProxyController::GetWorldImpl   bhkcharproxycontroller.cpp:1001
namespace f4m_141dc5590 {
typedef uint64_t (*MemberCallback141dc5590_11)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback141dc5590_27)(uint64_t);
uint64_t bhkNPCollisionObject_IsPendingAddToWorld(uint64_t, uint32_t);

uint64_t bhkCharProxyController_GetWorldImpl(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback141dc5590_11*>(value61 + 0x208))(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value231 = outputValue1;
    if (!(value231 == 0x7fffffff)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback141dc5590_27*>(value331 + 0x210))(arg1);
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x6c);
        if (!((value451 + 1) != 0)) {
            const uint64_t callResult551 = bhkNPCollisionObject_IsPendingAddToWorld(arg1, (value451 + 1));
            if (!(static_cast<uint8_t>(callResult551) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
                if (!(value711 == 0)) {
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                    return value801;
                } else {
                    return static_cast<uint64_t>(0);
                }
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
            if (!(value711 == 0)) {
                const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                return value801;
            } else {
                return static_cast<uint64_t>(0);
            }
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_141dc5590

// @f4 0x141dc5600
// bhkCharProxyController::GetKeepDistanceImpl   bhkcharproxycontroller.cpp:1133
namespace f4m_141dc5610 {
struct Obj {
    char m_pad_0x0[0x470];
    char* m_value;
};

float bhkCharProxyController_GetKeepDistanceImpl(Obj* self) { return *(float*)(self->m_value + 0xe0); }
}   // namespace f4m_141dc5610

// @f4 0x141dc5620
// bhkCharProxyController::SetPositionImpl   bhkcharproxycontroller.cpp:185
namespace f4m_141dc5630 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMatrix3f
{
public:
    uint8_t unknown000[0x40];
};

class hkVector4f
{
public:
    __m128 quad;
    void setRotatedDir(const hkMatrix3f& matrix, const hkVector4f& direction);
};

class RotationState
{
public:
    uint8_t unknown000[0x40];
    hkMatrix3f rotation;
};

class bhkCharacterProxy
{
public:
    uint8_t unknown000[0x10];
    void SetPosition(const hkVector4f& position);
};

class bhkCharProxyController
{
public:
    uint8_t unknown000[0x1a0];
    hkVector4f centerOffset;
    uint8_t unknown1b0[0x2b0];
    bhkCharacterProxy Proxy;
    RotationState* state;
};

extern hkVector4f DAT_143828470;

void bhkCharProxyController_SetPositionImpl(bhkCharProxyController* object, const hkVector4f& position, bool applyCenterOffset, bool formal)
{
    hkVector4f cntr = DAT_143828470;
    if (applyCenterOffset)
    {
        cntr.setRotatedDir(object->state->rotation, object->centerOffset);
    }
    hkVector4f hkp;
    hkp.quad = _mm_add_ps(position.quad, cntr.quad);
    object->Proxy.SetPosition(hkp);
}
}   // namespace f4m_141dc5630

// @f4 0x141dc5690
// bhkCharProxyController::GetPositionImpl   bhkcharproxycontroller.cpp:202
namespace f4m_141dc56a0 {
extern const __m128 DAT_143828470;

struct MotionState
{
    uint8_t objectState[0x40];
    __m128 frame[3];
    __m128 position;
};

struct MotionQuery
{
    uint8_t objectState[0x1a0];
    uint8_t localFrame[0x2d0];
    MotionState* motion;

    void bhkCharProxyController_GetPositionImpl(__m128& displacement, bool transformOrigin);
};

void hkVector4f_setRotatedDir(__m128& origin, const __m128* frame, const void* localFrame);

void MotionQuery::bhkCharProxyController_GetPositionImpl(__m128& displacement, bool transformOrigin)
{
    __m128 origin = DAT_143828470;
    if (transformOrigin)
        hkVector4f_setRotatedDir(origin, motion->frame, localFrame);

    const __m128* position = &DAT_143828470;
    if (motion)
        position = &motion->position;
    displacement = _mm_sub_ps(*position, origin);
}
}   // namespace f4m_141dc56a0

// @f4 0x141dc5710
// bhkCharProxyController::GetPredictedPositionImpl   bhkcharproxycontroller.cpp:216
#pragma push_macro("g_vectorfConstants")
namespace f4m_141dc5720 {
#define g_vectorfConstants g_vectorfConstants_f

template <class T>
class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) throw() {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() throw() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

struct hkSurfaceConstraintInfo {
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};
struct hkSurfaceConstraintInteraction {
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};
struct hkSimplexSolverInput {
    hkSimplexSolverInput() {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo *m_constraints;
    int m_numConstraints;
};
struct hkSimplexSolverOutput {
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction *m_planeInteractions;
};
extern "C" void hkSimplexSolverSolve(const hkSimplexSolverInput &input, hkSimplexSolverOutput &output) throw();

class hknpCharacterProxyInternals;
extern hknpCharacterProxyInternals *hknpCharacterProxy_getInternals(class hknpCharacterProxy *proxy) throw();
extern void hknpCharacterProxyInternals_validateManifold(hknpCharacterProxyInternals *self) throw();
extern void hknpCharacterProxyInternals_createConstraintsFromManifold(hknpCharacterProxyInternals const *self, float timeTravelled,
                          hkArray<hkSurfaceConstraintInfo> &constraints) throw();
extern void hkVector4f_setRotatedDir(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b) throw();
extern float bhkWorld_fPhysicsUpdateRemainderS;

class hknpCharacterProxy {
  public:
    char pad00[0x18];
    int m_manifoldSize;
    char pad1c[0x40 - 0x1c];
    hkTransformf m_transform;
    char pad80[0xa0 - 0x80];
    hkVector4f m_velocity;
    char pad_b0[0xf0 - 0xb0];
    float m_maxSurfaceSpeed;
};

class bhkCharProxyController {
  public:
    virtual void pad00();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void pad61();
    virtual void pad62();
    virtual void pad63();
    virtual void *GetCharacterProxy() const;
    virtual void pad65();
    virtual void pad66();
    virtual void pad67();
    virtual void pad68();
    virtual void pad69();
    virtual bool IsPredictionEnabled() const;

    void GetPredictedPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;

    char padData08[0x1a0 - 8];
    hkVector4f CenterOffset;
    char pad1b0[0x1d0 - 0x1b0];
    hkVector4f UpVector;
    char pad1e0[0x450 - 0x1e0];
    mutable hkVector4f CachedPredictedPosition;
    char pad460[0x470 - 0x460];
    hknpCharacterProxy *pProxy;
};

// src: PC_PDB_2019 0x141dc5720
void bhkCharProxyController::GetPredictedPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const {
    hkVector4f cntr;
    if (IsPredictionEnabled()) {
        const hkVector4f &invalid = hkVector4f::getConstant<HK_QUADREAL_MAX>();
        hkVector4f cached = CachedPredictedPosition;
        if (_mm_movemask_ps(_mm_cmpeq_ps(invalid.m_quad, cached.m_quad))) {
            const hkVector4f *position = &hkVector4f::getZero();
            if (pProxy)
                position = &pProxy->m_transform.getTranslation();
            arPos = *position;
            if (GetCharacterProxy()) {
                hkLocalArray<hkSurfaceConstraintInfo> constraints(pProxy->m_manifoldSize + 10);
                hknpCharacterProxyInternals_validateManifold(hknpCharacterProxy_getInternals(pProxy));
                hknpCharacterProxyInternals_createConstraintsFromManifold(hknpCharacterProxy_getInternals(pProxy), 0.0f, constraints);
                hkSimplexSolverInput input;
                input.m_constraints = constraints.begin();
                input.m_numConstraints = constraints.getSize();
                input.m_velocity = pProxy->m_velocity;
                input.m_deltaTime = bhkWorld_fPhysicsUpdateRemainderS;
                input.m_minDeltaTime = 0.0f;
                input.m_position.setZero();
                input.m_upVector = UpVector;
                input.m_maxSurfaceVelocity.setXYZ(hkSimdFloat32::fromFloat(pProxy->m_maxSurfaceSpeed));
                hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize());
                hkSimplexSolverOutput output;
                output.m_planeInteractions = interactions.begin();
                hkSimplexSolverSolve(input, output);
                hkVector4f originalPosition = arPos;
                arPos = output.m_position;
                arPos.add(originalPosition);
            }
            cntr = hkVector4f::getZero();
            if (abApplyCenterOffset)
                hkVector4f_setRotatedDir(&cntr, pProxy->m_transform.getRotation(), CenterOffset);
            arPos.sub(cntr);
            CachedPredictedPosition = arPos;
        } else
            arPos = cached;
    } else {
        const hkVector4f *position = &hkVector4f::getZero();
        if (pProxy)
            position = &pProxy->m_transform.getTranslation();
        arPos = *position;
        cntr = hkVector4f::getZero();
        if (abApplyCenterOffset)
            hkVector4f_setRotatedDir(&cntr, pProxy->m_transform.getRotation(), CenterOffset);
        arPos.sub(cntr);
    }
}
}   // namespace f4m_141dc5720
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dc5b20
// bhkCharProxyController::GetTransformImpl   bhkcharproxycontroller.cpp:1008
namespace f4m_141dc5b30 {
struct Rotation
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
};

struct Transform
{
    Rotation rotation;
    __m128 translation;
};

struct MotionState
{
    uint8_t state[0x40];
    Transform transform;
};

struct MotionOwner
{
    uint8_t state[0x470];
    MotionState* motion;

    void bhkCharProxyController_GetTransformImpl(Transform& output) const;
};

void MotionOwner::bhkCharProxyController_GetTransformImpl(Transform& output) const
{
    output.translation = motion->transform.translation;
    output.rotation = motion->transform.rotation;
}
}   // namespace f4m_141dc5b30

// @f4 0x141dc5c40
// bhkCharProxyController::GetLinearVelocityImpl   bhkcharproxycontroller.cpp:290
namespace f4m_141dc5c50 {
// bhkCharProxyController_GetLinearVelocityImpl: bhkCharProxyController, virtual function slot 57: returns the character
// proxy's position (or the zero vector when there is no proxy).

extern __m128 DAT_143828470;

struct CharacterProxy
{
    unsigned char pad00[0xa0];
    __m128 position;
};

class bhkCharProxyController
{
public:
    void bhkCharProxyController_GetLinearVelocityImpl(__m128* a_out) const;

    unsigned char pad000[0x470];
    CharacterProxy* proxy;
};

void bhkCharProxyController::bhkCharProxyController_GetLinearVelocityImpl(__m128* a_out) const
{
    if (proxy) {
        *a_out = proxy->position;
    } else {
        *a_out = DAT_143828470;
    }
}
}   // namespace f4m_141dc5c50

// @f4 0x141dc5c70
// bhkCharProxyController::SetLinearVelocityImpl   bhkcharproxycontroller.cpp:283
namespace f4m_141dc5c80 {
class bhkCharProxyController;

// src: RTTI (slot 58 of bhkCharProxyController's vtable); the function's name is not known. Stores the vector it is
// given at +0xA0 of the controller's proxy (+0x470), when there is one.
void bhkCharProxyController_SetLinearVelocityImpl(bhkCharProxyController* object, const __m128* value)
{
    char* proxy = *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x470);
    if (proxy) {
        *reinterpret_cast<__m128*>(proxy + 0xA0) = *value;
    }
}
}   // namespace f4m_141dc5c80

// @f4 0x141dc5e60
// bhkCharProxyController::FinishMoveImpl   bhkcharproxycontroller.cpp:959
namespace f4m_141dc5e70 {
struct Context_141dc5e70 {
    char unk00[0x29];
    uint8_t flag;
};

struct Holder_141dc5e70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void *unk200();
};

void bhkWorld_RegisterCharacterForNextUpdate(void *target, void *arg);

void bhkCharProxyController_FinishMoveImpl(Holder_141dc5e70 *holder, Context_141dc5e70 *context)
{
    if (context->flag == 0)
        return;

    void *inner = holder->unk200();
    if (inner == 0)
        return;

    bhkWorld_RegisterCharacterForNextUpdate(inner, (char *)holder - 0x10 != 0 ? (void *)holder : 0);
}
}   // namespace f4m_141dc5e70

// @f4 0x141dc5eb0
// bhkCharProxyController::CheckSupportImpl   bhkcharproxycontroller.cpp:1058
namespace f4m_141dc5ec0 {
struct Object;

struct Member270_Object
{
	char data[0x90];
};

struct Member460_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x270];
	Member270_Object k270;
	unsigned int u300;
	char pad304[0x15c];
	Member460_Object k460;
};

extern char bhkCharacterController_DownVecSC[];
void bhkCharacterProxy_CheckSupport(void*, void*, void*);

void bhkCharProxyController_CheckSupportImpl(Object* apThis)
{
	apThis->u300 = apThis->u300 & 0xfffffbff;
	bhkCharacterProxy_CheckSupport(&apThis->k460, bhkCharacterController_DownVecSC, &apThis->k270);
}
}   // namespace f4m_141dc5ec0

// @f4 0x141dc61f0
// bhkCharProxyController::SendEventOnNonSupportContactsImpl   bhkcharproxycontroller.cpp:1141
namespace f4m_141dc6200 {
void BSTEventSource_RegisterSink(char* controller, void* argument);
void BSTEventSource_UnregisterSink(char* controller, void* argument);

// src: RTTI (slot 74 of bhkCharProxyController's vtable, a base at -0x88); the function's name is not known. Forwards
// to BSTEventSource_RegisterSink when the flag is set, otherwise to BSTEventSource_UnregisterSink, for the full controller.
void bhkCharProxyController_SendEventOnNonSupportContactsImpl(char* base, void* argument, bool flag)
{
    char* controller = base + 0x88;
    if (flag) {
        BSTEventSource_RegisterSink(controller, argument);
    } else {
        BSTEventSource_UnregisterSink(controller, argument);
    }
}
}   // namespace f4m_141dc6200

// @f4 0x141dc6210
// bhkCharProxyController::ClearPreviousStepCachedDataImpl   bhkcharproxycontroller.cpp:1350
namespace f4m_141dc6220 {
class bhkCharProxyController;

extern const __m128 DAT_143828660;  // the default up vector

// src: RTTI (slot 54 of bhkCharProxyController's vtable); the function's name is not known. Resets the proxy (+0x470):
// clears its state (+0x18) and velocity (+0xB0), and restores the controller's up vector (+0x450).
void bhkCharProxyController_ClearPreviousStepCachedDataImpl(bhkCharProxyController* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(bytes + 0x470) + 0x18) = 0;
    *reinterpret_cast<__m128*>(*reinterpret_cast<char**>(bytes + 0x470) + 0xB0) = _mm_setzero_ps();
    *reinterpret_cast<__m128*>(bytes + 0x450) = DAT_143828660;
}
}   // namespace f4m_141dc6220

// @f4 0x141dc6250
// bhkCharProxyController::ApplyMoveImmediately   bhkcharproxycontroller.cpp:1359
namespace f4m_141dc6260 {
void bhkCharProxyController_BeforeWholePhysicsUpdate(unsigned __int64, unsigned int);

void bhkCharProxyController_ApplyMoveImmediately(unsigned __int64 auiArg0)
{
	bhkCharProxyController_BeforeWholePhysicsUpdate(auiArg0 + 0xfffffffffffffff0, 0);
}
}   // namespace f4m_141dc6260

// @f4 0x141dc6270
// bhkCharProxyController::HasPhysicsStepSubscriptionsImpl   bhkcharproxycontroller.cpp:1401
namespace f4m_141dc6280 {
class bhkCharProxyController;

// src: RTTI (slot 70 of bhkCharProxyController's vtable); the function's name is not known. Returns the flag byte at
// +0x138 of the controller's proxy (+0x470), or 0 without a proxy.
uint8_t bhkCharProxyController_HasPhysicsStepSubscriptionsImpl(bhkCharProxyController* object)
{
    const char* proxy = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x470);
    if (proxy) {
        return proxy[0x138];
    }
    return 0;
}
}   // namespace f4m_141dc6280

// @f4 0x141dc6290
// bhkCharProxyController::AddPhysicsStepSubscriptionsImpl   bhkcharproxycontroller.cpp:1410
namespace f4m_141dc62a0 {
// src: PC_PDB_2019 0x141dc62a0

class bhkCharacterProxy
{
public:
    unsigned char m_pad_000[0x38];
    void* m_rigidBody;
    unsigned char m_pad_040[0x138 - 0x40];
    bool m_bSubscribed;
};

class bhkCharProxyController
{
public:
    unsigned char m_pad_000[0x468];
    bhkCharacterProxy* m_proxy;

private:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
};

static bool StartSteps(bhkCharacterProxy* proxy)
{
    if (!proxy->m_bSubscribed)
    {
        proxy->m_bSubscribed = true;
        return true;
    }
    return false;
}

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    if (!m_proxy->m_bSubscribed)
    {
        if (m_proxy->m_rigidBody)
            StartSteps(m_proxy);
        return true;
    }
    return false;
}
}   // namespace f4m_141dc62a0

// @f4 0x141dc62d0
// bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl   bhkcharproxycontroller.cpp:1423
namespace f4m_141dc62e0 {
// src: PC_PDB_2019 0x141dc62e0
// bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl
//   own field 0x470 is the bhkCharacterProxy*; its 0x138 byte is the enabled
//   flag and its 0x38 pointer is the listener list.

class bhkCharacterProxy
{
public:
    uint8_t pad00[0x38];
    void* list;          // 0x38
    uint8_t pad40[0xf8];
    bool enabled;        // 0x138

    bool IsEnabled() const { return enabled; }
    void Disable() { if (enabled) enabled = false; }
};

class bhkCharProxyController
{
public:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    uint8_t pad08[0x468];
    bhkCharacterProxy* proxy;   // 0x470
};

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    bhkCharacterProxy* p = proxy;
    bool ok = false;
    if (p->enabled) {
        ok = true;
        if (p->list != 0) {
            bool* flag = (bool*)((uint8_t*)p + 0x138);
            if (*flag)
                *flag = false;
        }
    }
    return ok;
}
}   // namespace f4m_141dc62e0

// @f4 0x141dc6310
// bhkCharProxyController::ClearCollectorDataImpl   bhkcharproxycontroller.cpp:1489
namespace f4m_141dc6320 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void bhkCharacterProxy_ClearCollectorCollisionData(void*);

void bhkCharProxyController_ClearCollectorDataImpl(Object* apArg1)
{
    bhkCharacterProxy_ClearCollectorCollisionData(&apArg1->m460);
}
}   // namespace f4m_141dc6320

// @f4 0x141dc6cd0
// hknpCharacterProxyCinfo::hknpCharacterProxyCinfo   hknpcharacterproxycinfo.h:30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dc6ce0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141dc6ce0 (symbol map: hknpCharacterProxyCinfo::hknpCharacterProxyCinfo(), vtable
//      ??_7hknpCharacterProxyCinfo@@6B@; field names follow the Havok 2014 character proxy cinfo)

class hknpShape;
class hknpWorld;

// src: RTTI
struct hknpCharacterProxyCinfo : public hkReferencedObject
{
    hknpCharacterProxyCinfo();

    hkVector4 m_position;                       // 10
    hkQuaternion m_orientation;                 // 20
    hkVector4 m_velocity;                       // 30
    hkReal m_dynamicFriction;                   // 40
    hkReal m_staticFriction;                    // 44
    hkReal m_keepContactTolerance;              // 48
    hkVector4 m_up;                             // 50
    const hknpShape* m_shape;                   // 60
    hknpWorld* m_world;                         // 68
    hkUlong m_userData;                         // 70
    hkUint32 m_collisionFilterInfo;             // 78
    hkReal m_keepDistance;                      // 7c
    hkReal m_contactAngleSensitivity;           // 80
    hkUint32 m_userPlanes;                      // 84
    hkReal m_maxCharacterSpeedForSolver;        // 88
    hkReal m_characterStrength;                 // 8c
    hkReal m_characterMass;                     // 90
    hkReal m_maxSlope;                          // 94
    hkReal m_penetrationRecoverySpeed;          // 98
    int m_maxCastIterations;                    // 9c
    hkBool m_refreshManifoldInCheckSupport;     // a0
    hkBool m_presenceInWorld;                   // a1
};

hknpCharacterProxyCinfo::hknpCharacterProxyCinfo()
{
    m_position.setZero();
    m_orientation.setIdentity();
    m_velocity.setZero();
    m_dynamicFriction = 1.0f;
    m_staticFriction = 0.0f;
    m_keepContactTolerance = 0.1f;
    m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
    m_shape = 0;
    m_world = 0;
    m_userData = 0;
    m_collisionFilterInfo = 0;
    m_keepDistance = 0.05f;
    m_contactAngleSensitivity = 10.0f;
    m_userPlanes = 4;
    m_maxCharacterSpeedForSolver = 10.0f;
    m_characterStrength = 3.40282e+38f;   // HK_REAL_MAX
    m_characterMass = 0.0f;
    m_maxSlope = 3.14159265358979f * 0.5f;   // HK_REAL_PI * 0.5f
    m_penetrationRecoverySpeed = 1.0f;
    m_maxCastIterations = 10;
    m_refreshManifoldInCheckSupport = false;
    m_presenceInWorld = false;
}
}   // namespace f4m_141dc6ce0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dc6e80
// BSTSmallArray<bhkCharProxyController *,20>::~BSTSmallArray<bhkCharProxyController *,20>
namespace f4m_141dc6e90 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141dc6e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141dc6e90 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141dc6e90 allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray_141dc6e90::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141dc6e90

// @f4 0x141dc7240
// bhkCharProxyController::`scalar deleting destructor'
namespace f4m_141dc7250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyController_dtor(void*, int);

void* bhkCharProxyController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharProxyController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141dc7250

// @f4 0x141dc7900
// bhkCharacterProxy::CheckSupport   bhkcharacterproxy.h:272
namespace f4m_141dc7910 {
class hkVector4f;
struct hknpCharacterSurfaceInfo;
class bhkCharacterProxy
{
public:
    void CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround);
};

extern "C" void* bhkCharacterProxy_GethknpBSWorld(void* self);
extern "C" void hknpBSWorld_markForRead(void* world);
extern "C" void hknpBSWorld_unmarkForRead(void* world);
extern "C" void hknpBSWorld_unmarkForWrite(void* world);
extern "C" void bhkCharacterPointCollector_ctor(void* collector, unsigned int bodyId, void* userData, void* ignored);
extern "C" void bhkCharacterPointCollector_dtor(void* collector);
extern "C" void hknpCharacterProxy_checkSupportWithCollector(void* proxy, const hkVector4f* dir, hknpCharacterSurfaceInfo* ground, void* collector);

extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;

// bhkCharacterProxy::CheckSupport  // src: PC_PDB_2019 0x141dc7910
void bhkCharacterProxy::CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround)
{
    char* self = (char*)this;
    void* sub = *(void**)(self + 0x10);
    if (sub == nullptr) return;
    void* owner = bhkCharacterProxy_GethknpBSWorld(self);
    void* userData;
    if (owner != nullptr) userData = *(void**)((char*)owner + 0x6d0);
    else userData = nullptr;
    int state = 0;
    void* world;
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (userData != nullptr) {
            world = *(void**)((char*)userData + 0x60);
            if (world != nullptr) hknpBSWorld_markForRead(world);
            goto LABEL;
        }
    } else {
        state = 2;
    }
    world = nullptr;
LABEL:

    char collector[0x420];
    bhkCharacterPointCollector_ctor(collector, *(unsigned int*)((char*)sub + 0x30), userData, self + 0x20);
    *(void**)(self + 0x420) = userData;
    hknpCharacterProxy_checkSupportWithCollector(sub, &arDirection, &arGround, collector);
    *(void**)(self + 0x420) = nullptr;
    bhkCharacterPointCollector_dtor(collector);
    if (world != nullptr) {
        if (state == 0) hknpBSWorld_unmarkForRead(world);
        else hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace f4m_141dc7910

// @f4 0x141dc7b00
// bhkCharacterProxy::GethkBodyId   bhkcharacterproxy.h:265
namespace f4m_141dc7b10 {
class hknpBodyId
{
public:
    hknpBodyId() : m_value(0x7FFFFFFF)
    {
    }

    explicit hknpBodyId(unsigned int auiValue) : m_value(auiValue)
    {
    }

    unsigned int m_value;                                   // +0x00
};

class bhkCharacterProxy
{
public:
    unsigned char m_pad_0000[0x30];                         // +0x00
    unsigned int m_uiBodyId;                                // +0x30
};

class bhkCharacterProxyOwner
{
public:
    hknpBodyId GethkBodyId() const;

    unsigned char m_pad_0000[0x10];                         // +0x00
    bhkCharacterProxy* m_pProxy;                            // +0x10
};

// src: PC_PDB_2019 0x141dc7b10
hknpBodyId bhkCharacterProxyOwner::GethkBodyId() const
{
    return m_pProxy ? hknpBodyId(m_pProxy->m_uiBodyId) : hknpBodyId();
}
}   // namespace f4m_141dc7b10

// @f4 0x141dc8760
// bhkCharacterProxy::SetPosition   bhkcharacterproxy.h:240
namespace f4m_141dc8770 {
extern __declspec(thread) unsigned char g_146a8d539[];

struct Node {
    char pad0[24];
    int state;                  // +0x18
    char pad1c[28];
    void* lock;                 // +0x38
    char pad40[48];
    __m128 position;            // +0x70
    char pad80[48];
    __m128 velocity;            // +0xb0
};
struct Holder { char pad[16]; Node* node; };   // +0x10

__int64 hknpCharacterProxy_getInternals(Node*);
void hknpCharacterProxyInternals_updatePhantom(__int64);
void hknpBSWorld_markForWrite(void*);
void hknpBSWorld_unmarkForWrite(void*);
void hknpBSWorld_unmarkForRead(void*);

void bhkCharacterProxy_SetPosition(Holder* self, const __m128* pos)
{
    Node* n = self->node;
    if (n) {
        void* lock = n->lock;
        unsigned int mode = 1;
        if (g_146a8d539[0] == 0) {
            if (lock)
                hknpBSWorld_markForWrite(lock);
        } else {
            lock = 0;
            mode = 2;
        }
        n->position = *pos;
        if (n->lock)
            hknpCharacterProxyInternals_updatePhantom(hknpCharacterProxy_getInternals(n));
        self->node->velocity = _mm_setzero_ps();
        n->state = 0;
        if (lock) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(lock);
            else
                hknpBSWorld_unmarkForWrite(lock);
        }
    }
}
}   // namespace f4m_141dc8770

// @f4 0x141dc8c80
// hknpBSCharacterProxy::clearOverlappingTriggers   bhkcharacterproxy.h:124
namespace f4m_141dc8c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (hkMemoryRouter::s_memoryRouter, the TLS slot of the thread's router)
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes) throw();

public:
    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

// src: Havok (hkDeallocateStack)
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    __forceinline ~hkArray() { _clearAndDeallocate(Allocator::get()); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>)
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray() : m_initialCapacity(0)
    {
        this->m_data = 0;
        this->m_capacityAndFlags = hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

class hknpCharacterProxyInternals;

// src: Havok (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    // src: Havok (hknpCharacterProxy::TriggerShape)
    struct TriggerShape
    {
        unsigned int m_bodyId;      // 00
        unsigned int m_shapeKey;    // 04
        unsigned int m_flags;       // 08
    };

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy) throw();
};

// src: Havok (hknpCharacterProxyInternals)
class hknpCharacterProxyInternals
{
public:
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggers) throw();
};

// src: PC_PDB_2019 (hknpBSCharacterProxy)
class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void clearOverlappingTriggers();
};

// src: PC_PDB_2019 0x141dc8c90
void hknpBSCharacterProxy::clearOverlappingTriggers()
{
    hknpCharacterProxyInternals* internals = getInternals(this);
    hkLocalArray<TriggerShape> emptyTriggerA;
    internals->updateOverlappingTriggers(emptyTriggerA);
}
}   // namespace f4m_141dc8c90

// @f4 0x142af8c00
// `anonymous namespace'::`dynamic initializer for 'ProxyControllerA''   bhkcharproxycontroller.cpp:63
namespace f4m_142af8c10 {
struct GlobalObject;
extern GlobalObject DAT_1438550a8;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_ProxyControllerA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProxyControllerA()
{
    BSTArrayBase_ctor(&DAT_1438550a8);
    return atexit_f(destroy_ProxyControllerA);
}
}   // namespace f4m_142af8c10

// @f4 0x142af8c20
// `anonymous namespace'::`dynamic initializer for 'ProxyControllerALock''   bhkcharproxycontroller.cpp:66
namespace f4m_142af8c30 {
extern int DAT_1465653fc;

void init_ProxyControllerALock()
{
    DAT_1465653fc = 0;
}
}   // namespace f4m_142af8c30

// @f4 0x142c006f0
// `anonymous namespace'::`dynamic atexit destructor for 'ProxyControllerA''
namespace f4m_142c00700 {
extern uint32_t DAT_143855000;
extern uint64_t DAT_143855008;
extern uint32_t DAT_1438550a8;

void BSTArray_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_ProxyControllerA()
{
    if ((DAT_143855000 & 0x80000000u) != 0 || DAT_143855008 != 0)
    {
        BSTArray_DestructItems(&DAT_143855000, 0, DAT_1438550a8);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143855000);
        DAT_1438550a8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1438550a8);
}
}   // namespace f4m_142c00700
