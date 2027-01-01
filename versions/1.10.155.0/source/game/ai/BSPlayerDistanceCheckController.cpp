#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e91220
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140e91230 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e91230

// @f4 0x140e91240
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140e91250 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140e91250

// @f4 0x140e91280
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140e91290 {
struct Pair140e91290 { int value; };

Pair140e91290* lambda_3917b636_ctor(Pair140e91290* self, Pair140e91290* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140e91290

// @f4 0x140e91290
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e912a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e912a0

// @f4 0x140e912e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e912f0 {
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
}   // namespace f4m_140e912f0

// @f4 0x140e91330
// BSPlayerDistanceCheckController::CreateClone   bsplayerdistancecheckcontroller.cpp:123
namespace f4m_140e91340 {
class NiCloningProcess;
class NiObjectNET;

// src: PC_PDB_2019 (NiObject, 16 bytes)
// src: PC_PDB_2019 (NiTimeController, 0x48 bytes: its flags at 0x10)
class NiTimeController : public NiObject
{
public:
    NiTimeController() throw();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& kCloning);

    struct Flags
    {
        void Set(unsigned short ausMask) { usValue |= ausMask; }
        unsigned short usValue;
    };
    Flags m_uFlags;                            // 0x10
    NiObjectNET* m_pkTarget;                   // 0x18
    unsigned char unknown_0020[0x48 - 0x20];
};

// src: PC_PDB_2019 (BSPlayerDistanceCheckController, 96 bytes)
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    typedef void (*DistanceCheckCallback)();

    BSPlayerDistanceCheckController()
    {
        for (int i = 0; i < 2; ++i)
            fCheckDistance[i] = -1.0f;
        fLastDistance = -1.0f;
        pfnCallback = 0;
        m_uFlags.Set(0x100);
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // The index is clamped to the last entry, as in the out-of-line copies of these two.
    void SetCheckDistance(unsigned int auiIndex, float afDistance)
    {
        if (auiIndex > 1)
            auiIndex = 1;
        fCheckDistance[auiIndex] = afDistance;
    }
    float GetCheckDistance(unsigned int auiIndex) const
    {
        unsigned int uiIndex = 1;
        if (auiIndex < uiIndex)
            uiIndex = auiIndex;
        return fCheckDistance[uiIndex];
    }

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    DistanceCheckCallback pfnCallback;   // 0x58
};

// src: PC_PDB_2019 0x140e91340
NiObject* BSPlayerDistanceCheckController::CreateClone(NiCloningProcess& kCloning)
{
    BSPlayerDistanceCheckController* pClone = new BSPlayerDistanceCheckController;
    // Q14: the callback is read through a __restrict copy of this, so its load may pass the clone's stores.
    BSPlayerDistanceCheckController* __restrict pSrc = this;
    float fFirst = GetCheckDistance(0);
    pClone->SetCheckDistance(0, fFirst);
    float fSecond = GetCheckDistance(1);
    pClone->pfnCallback = pSrc->pfnCallback;
    pClone->SetCheckDistance(1, fSecond);

    NiTimeController::CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace f4m_140e91340

// @f4 0x140e91430
// BSPlayerDistanceCheckController::BSPlayerDistanceCheckController   bsplayerdistancecheckcontroller.cpp:30
namespace f4m_140e91440 {
extern uint8_t DAT_142d42ec8[];
void NiTimeController_ctor();

uint64_t * BSPlayerDistanceCheckController_ctor(uint64_t *argument1)

{
  NiTimeController_ctor();
  *argument1 = (uint64_t)DAT_142d42ec8;
  argument1[9] = 0xbf800000bf800000;
  *(uint32_t *)(argument1 + 10) = 0xbf800000;
  argument1[0xb] = 0;
  *(uint16_t *)(argument1 + 2) = *(uint16_t *)(argument1 + 2) | 0x100;
  return argument1;
}
}   // namespace f4m_140e91440

// @f4 0x140e914c0
// BSPlayerDistanceCheckController::SetCheckDistance   bsplayerdistancecheckcontroller.cpp:57
namespace f4m_140e914d0 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    float unk48[0x10];
};

extern "C" void BSPlayerDistanceCheckController_SetCheckDistance(TargetStruct* self, float val, uint32_t index)
{
    uint32_t r8 = index;
    if (r8 > 1)
    {
        r8 = 1;
    }
    self->unk48[r8] = val;
}
}   // namespace f4m_140e914d0

// @f4 0x140e914e0
// BSPlayerDistanceCheckController::GetCallback   bsplayerdistancecheckcontroller.cpp:66
namespace f4m_140e914f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* BSPlayerDistanceCheckController_GetCallback(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140e914f0

// @f4 0x140e914f0
// BSPlayerDistanceCheckController::SetCallback   bsplayerdistancecheckcontroller.cpp:74
namespace f4m_140e91500 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void BSPlayerDistanceCheckController_SetCallback(UnkObject* self, void* value) {
    self->unk58 = value;
}
}   // namespace f4m_140e91500

// @f4 0x140e91670
// BSPlayerDistanceCheckController::TargetIsRequiredType   bsplayerdistancecheckcontroller.cpp:114
namespace f4m_140e91680 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSPlayerDistanceCheckController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_140e91680

// @f4 0x140e916d0
// <lambda_9c82fc243c1e7c2e28f4f4e0631d33e8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e916e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9c82fc24_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e916e0

// @f4 0x140e91750
// <lambda_300c817e0b784c8f7023ac569c6c9d92>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e91760 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_300c817e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e91760

// @f4 0x140e917e0
// <lambda_9e6a1fb1e07bb3fe6cadfd475847d481>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e917f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9e6a1fb1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e917f0

// @f4 0x140e91800
// <lambda_9e6a1fb1e07bb3fe6cadfd475847d481>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e91810 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_9e6a1fb1(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e91810

// @f4 0x140e91850
// <lambda_9ed24e1d99138a0f3553c700c1e99477>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e91860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ed24e1d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e91860

// @f4 0x140e918a0
// <lambda_9ed24e1d99138a0f3553c700c1e99477>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e918b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ed24e1d(ManagedObject* const& object)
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
}   // namespace f4m_140e918b0

// @f4 0x140e91900
// BSPlayerDistanceCheckController::`scalar deleting destructor'
namespace f4m_140e91910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSPlayerDistanceCheckController, vtable slot 0 is its scalar deleting destructor)
class BSPlayerDistanceCheckController
{
public:
	virtual ~BSPlayerDistanceCheckController() { NiTimeController_dtor(this); }

	void* BSPlayerDistanceCheckController_scalar_deleting_destructor(unsigned int flags);
};

void* BSPlayerDistanceCheckController::BSPlayerDistanceCheckController_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e91910

// @f4 0x140e91960
// BSPlayerDistanceCheckController::GetRTTI   bsplayerdistancecheckcontroller.h:42
namespace f4m_140e91970 {
struct NiRTTI;
extern const NiRTTI BSPlayerDistanceCheckController_ms_RTTI;

class BSPlayerDistanceCheckController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPlayerDistanceCheckController::GetRTTI() const
{
    return &BSPlayerDistanceCheckController_ms_RTTI;
}
}   // namespace f4m_140e91970

// @f4 0x140e91970
// NiTimeController::SetMandatoryUpdate   nitimecontroller.inl:180
namespace f4m_140e91980 {
// NiTimeController_SetMandatoryUpdate: sets or clears flag 0x100 of the 16-bit flags at +0x10.
// src: reasoned (name unknown)
struct Object_140e91980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint16_t flags;  // 10

    void NiTimeController_SetMandatoryUpdate(bool a_set);
};

void Object_140e91980::NiTimeController_SetMandatoryUpdate(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_140e91980

// @f4 0x142aa9480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9490 {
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
}   // namespace f4m_142aa9490

// @f4 0x142aa94b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa94c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa94c0

// @f4 0x142aa94c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa94d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa94d0

// @f4 0x142aa94d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa94e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa94e0

// @f4 0x142aa94e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa94f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa94f0

// @f4 0x142aa94f0
// `dynamic initializer for 'BSPlayerDistanceCheckController::ms_RTTI''   bsplayerdistancecheckcontroller.cpp:26
namespace f4m_142aa9500 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSPlayerDistanceCheckController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSPlayerDistanceCheckController; registers this Gamebryo type.
void RegisterType_BSPlayerDistanceCheckController()
{
    NiRTTI_ctor(&BSPlayerDistanceCheckController_ms_RTTI, "BSPlayerDistanceCheckController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142aa9500

// @f4 0x142aa9510
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa9520 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa9520

// @f4 0x142aa9530
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa9540 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa9540

// @f4 0x142aa9550
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9560 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9560

// @f4 0x142aa9560
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa9570 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa9570

// @f4 0x142aa9580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa9590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa9590

// @f4 0x142aa95a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa95b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa95b0

// @f4 0x142aa95c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa95d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa95d0

// @f4 0x142aa95e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa95f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7af4;
extern float DAT_145ac7af8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7af4 = fBS2HkScaleSC_f;
	DAT_145ac7af8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa95f0

// @f4 0x142aa9610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa9620 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7ae4;
extern float DAT_145ac7ae8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7ae4 = fHk2BSScaleSC;
	DAT_145ac7ae8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa9620

// @f4 0x142bdffc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdffd0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdffd0

// @f4 0x142be0020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be0030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be0030

// @f4 0x142be0030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be0040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be0040

// @f4 0x142be0040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be0050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be0050
