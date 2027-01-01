#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140f9b620
// BSPassByTargetTriggerModifierInterface::BSPassByTargetTriggerModifierInterface   bspassbytargettriggermodifierinterface.cpp:46
namespace f4m_140f9b630 {
class BSPassByTargetTriggerModifierInterface;

extern BSPassByTargetTriggerModifierInterface* DAT_145ad6908;
extern const void* DAT_142d51ad8[];

struct BSIPassByTargetTriggerModifierSingleton
{
    const void* const* vtable;  // 00
};

BSIPassByTargetTriggerModifierSingleton* BSIPassByTargetTriggerModifierSingleton_ctor(BSIPassByTargetTriggerModifierSingleton* self);

template <class T>
struct BSTSingletonSDM
{
    void Register() { DAT_145ad6908 = static_cast<T*>(this); }
};

class BSPassByTargetTriggerModifierInterface :
    public BSIPassByTargetTriggerModifierSingleton,
    public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface>
{
public:
    BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface_ctor();
};

// Constructs the interface: base singleton, registers the instance, then installs the vtable.
BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface::BSPassByTargetTriggerModifierInterface_ctor()
{
    BSIPassByTargetTriggerModifierSingleton_ctor(this);
    Register();
    vtable = DAT_142d51ad8;
    return this;
}
}   // namespace f4m_140f9b630

// @f4 0x140f9b6a0
// BSPassByTargetTriggerModifierInterface::GetEnabledImpl   bspassbytargettriggermodifierinterface.cpp:59
namespace f4m_140f9b6b0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PassByHandleRefObject {
public:
    virtual ~PassByHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PassByReference {
    uint8_t unk00[0x20];
    PassByHandleRefObject handleRef;  // 20
};

extern PassByReference* pPlayer;  // the player's reference

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct PassByReferencePointer {
    PassByReference* object;

    PassByReferencePointer() : object(0) {}
    ~PassByReferencePointer()
    {
        if (object) {
            PassByHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from this function: a form whose type byte (+0x1A) is 0x41
struct PassByForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function
struct PassByObjectData {
    uint8_t unk000[0x380];
    PassByForm* form;  // 380
};

// src: reasoned layout from this function
struct PassByTriggerObject {
    uint8_t unk00[0x30];
    PassByObjectData* data;  // 30
};

// src: reasoned layout from this function
struct PassByTriggerOwner {
    uint8_t unk00[0x80];
    PassByTriggerObject* object;  // 80
};

// src: reasoned layout from this function: the trigger arguments (an owner, and the object that passed by)
struct PassByTriggerArguments {
    PassByTriggerOwner* owner;    // 00
    PassByTriggerObject* object;  // 08
};

bool Actor_GetRider(PassByForm* form, PassByReferencePointer& reference) throw();  // the reference the form stands for

class BSPassByTargetTriggerModifierInterface;

// src: RTTI (slot 1 of BSPassByTargetTriggerModifierInterface's vtable); the function's name is not known. True
// unless the passing object (or else the owner's) is backed by a type-0x41 form whose reference is the player.
bool BSPassByTargetTriggerModifierInterface_GetEnabledImpl(BSPassByTargetTriggerModifierInterface* modifier, PassByTriggerArguments* arguments)
{
    bool result = true;
    PassByTriggerObject* object = arguments->object ? arguments->object : arguments->owner->object;
    if (object && object->data) {
        PassByForm* form = object->data->form;
        form = form->formType == 0x41 ? form : 0;
        if (form) {
            PassByReferencePointer reference;
            if (Actor_GetRider(form, reference)) {
                result = reference.object != pPlayer;
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9b6b0

// @f4 0x140f9b740
// BSPassByTargetTriggerModifierInterface::GetInfoImpl   bspassbytargettriggermodifierinterface.cpp:79
namespace f4m_140f9b750 {
// Callees and data bound by address in the shared symbol map.
void  PlayerCamera_GetCameraPosition(void* context, void* out, bool flag);
extern void* DAT_1458ceb28;
extern __m128 DirectX_g_XMMask3;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct OutVec {
    float x;
    float y;
    float z;
    int   unused;
};

struct TriggerNode {
    char     pad0[0x1a];
    uint8_t  kind;
    char     pad1[0xd0 - 0x1b];
    float    bounds[4];
};

struct MidNode {
    char         pad0[0x30];
    MidNode*     child;
    char         pad1[0x380 - 0x38];
    TriggerNode* trigger;
};

struct Owner {
    char     pad0[0x30];
    MidNode* child;
};

struct IndirectRef {
    char     pad0[0x80];
    Owner*   owner;
};

struct SourceRef {
    IndirectRef* direct;
    Owner*       indirect;
};

// BSPassByTargetTriggerModifierInterface, virtual function slot 2.  src: RTTI
void BSPassByTargetTriggerModifierInterface_GetInfoImpl(void* self, SourceRef* source, __m128* result, OutVec* out)
{
    TriggerNode* found = 0;
    Vec3 tmp;
    PlayerCamera_GetCameraPosition(DAT_1458ceb28, &tmp, true);

    out->unused = 0;
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;

    Owner* owner = source->indirect ? source->indirect : source->direct->owner;
    if (!owner)
        return;
    MidNode* node = owner->child;
    if (!node)
        return;
    TriggerNode* trigger = node->trigger;
    found = trigger->kind == 0x41 ? trigger : 0;
    if (!found)
        return;

    __m128 v = _mm_load_ps(found->bounds);
    _mm_store_ps((float*)result, _mm_and_ps(v, DirectX_g_XMMask3));
}
}   // namespace f4m_140f9b750

// @f4 0x140f9b7f0
// BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl   bspassbytargettriggermodifierinterface.cpp:101
namespace f4m_140f9b800 {
class hkVector4f
{
public:
	__m128 m_quad;
};

class IMovementState
{
public:
	virtual ~IMovementState();

	void GetDirectionVector(NiPoint3& arDirection, bool abIncludePitch) const;
};

enum
{
	FORM_TYPE_ACHR = 0x41
};

// Stand-in for TESObjectREFR and the other bases that precede IMovementState in Actor.
class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	char pad08[0x1a - 0x8];
	uint8_t formType;
	char pad1b[0x128 - 0x1b];
};

class Actor : public TESObjectREFR, public IMovementState
{
};

class BShkbAnimationGraph
{
public:
	char pad00[0x380];
	TESObjectREFR* pHolder;
};

class hkbBehaviorGraph
{
public:
	char pad00[0x30];
	BShkbAnimationGraph* m_userData;
};

class hkbCharacter
{
public:
	char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
};

class BSPassByTargetTriggerModifierInterface
{
public:
	virtual void GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection);
};

// src: PC_PDB_2019 0x140f9b800
void BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection)
{
	hkbBehaviorGraph* pGraph = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
	if (!pGraph)
		return;
	BShkbAnimationGraph* pAnimGraph = pGraph->m_userData;
	if (!pAnimGraph)
		return;
	TESObjectREFR* pHolder = pAnimGraph->pHolder;
	Actor* pActor = pHolder->formType == FORM_TYPE_ACHR ? static_cast<Actor*>(pHolder) : 0;
	if (pActor)
	{
		NiPoint3 directionVec;
		pActor->GetDirectionVector(directionVec, false);
		arMovementDirection.m_quad.m128_f32[3] = 0.0f;
		arMovementDirection.m_quad.m128_f32[0] = directionVec.x;
		arMovementDirection.m_quad.m128_f32[1] = directionVec.y;
		arMovementDirection.m_quad.m128_f32[2] = directionVec.z;
	}
}
}   // namespace f4m_140f9b800

// @f4 0x142ab4030
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab4040 {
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
}   // namespace f4m_142ab4040

// @f4 0x142ab4060
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab4070 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab4070

// @f4 0x142be8000
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8010 {
// Compiler intrinsic for the atomic count-down on an engine object.
extern "C" long _InterlockedDecrement(long volatile* value);

// A handle-referenced engine object.  The reference count shares its dword
// with the object's handle index, which the table validation reads from the
// upper bits.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    BSHandleRefObject();
    virtual ~BSHandleRefObject();   // +0x00, vtable slot 0
    virtual void DeleteThis();      // +0x00, vtable slot 1
    long refCountAndIndex;          // +0x08
};

// One slot of the process-wide reference handle table: a flags word and the
// object the handle points at.  src: reasoned name (handle table entry)
struct ReferenceHandleEntry {
    uint32_t flags;                  // +0x00
    uint32_t pad04;                  // +0x04
    BSHandleRefObject* object;       // +0x08
};

// The reference handle table, one 16-byte entry per 21-bit handle index.
extern "C" ReferenceHandleEntry BSPointerHandleManager_HandleEntries[0x200000];

// Drops the handle's reference to every object still registered in the
// reference handle table, from the last entry back to the first, and deletes
// the objects whose reference count reaches zero.
// src: reasoned name (reference handle table release at shutdown)
void ReleaseAllReferenceHandles()
{
    int index = 0x1fffff;
    ReferenceHandleEntry* entry = BSPointerHandleManager_HandleEntries + 0x200000;
    for (; index >= 0; --index) {
        BSHandleRefObject* object = (--entry)->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCountAndIndex) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8010
