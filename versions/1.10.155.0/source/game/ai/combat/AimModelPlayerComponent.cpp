#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140843cd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140843ce0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140843ce0

// @f4 0x140843d20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140843d30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140843d30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140843d30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140843d30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140843d30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140843d30** item)
{
    EntryManager140843d30* manager = DAT_1458cd0a0;
    Entry140843d30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140843d30

// @f4 0x140843d70
// AimModelPlayerComponent::AimModelPlayerComponent   aimmodelplayercomponent.cpp:176
namespace f4m_140843d80 {
// The pair of aim offsets a player component starts from.  src: reasoned name (the aim update adds this pair to a
// caller's two offsets and restores the pair from it).
struct AimOffset {
    float horizontal;
    float vertical;
};

// The per-actor aim model a player component owns; its own constructor builds it, so this unit only lays the block
// out.  src: reasoned name (the aim state the component's update walks entry by entry).
struct AimModelData {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The aim offsets every component starts with.
extern AimOffset NiPoint2_ZERO;

// Builds the aim model that begins at the given address.
void AimModelPlayerComponent_ActorTargetCollector_ctor(AimModelData* aimModel);

// src: RTTI (class key AimModelPlayerComponent; its vtable holds the destroy, update and offset-add entries)
class AimModelPlayerComponent {
public:
    virtual void Destroy(bool freeMemory);
    virtual void Update(float delta);
    virtual void AddAimOffset(float* offset);

    AimModelPlayerComponent(void* owner);

    void* owner;              // 0x008, the actor that owns this component
    AimModelData aimModel;    // 0x010
    uint64_t unk90;           // 0x090
    uint64_t unk98;           // 0x098
    uint64_t unkA0;           // 0x0a0
    uint64_t unkA8;           // 0x0a8
    uint64_t unkB0;           // 0x0b0
    uint64_t unkB8;           // 0x0b8
    uint64_t unkC0;           // 0x0c0
    uint64_t unkC8;           // 0x0c8
    uint64_t unkD0;           // 0x0d0
    uint64_t unkD8;           // 0x0d8
    void* target;             // 0x0e0, the actor aimed at, released when tracking ends
    AimOffset aimOffset;      // 0x0e8, accumulated aim drift
    float aimTime;            // 0x0f0, how long the current target has been tracked
    bool tracking;            // 0x0f4
};

AimModelPlayerComponent::AimModelPlayerComponent(void* owner) : owner(owner)
{
    AimModelPlayerComponent_ActorTargetCollector_ctor(&aimModel);
    target = 0;
    aimOffset = NiPoint2_ZERO;
    aimTime = 0.0f;
    tracking = false;
}
}   // namespace f4m_140843d80

// @f4 0x1408447a0
// AimModelPlayerComponent::ApplyAimAdjust   aimmodelplayercomponent.cpp:350
namespace f4m_1408447b0 {
extern uint64_t NiPoint2_ZERO;

struct Point3_1408447b0
{
    float x;
    float y;
    float z;
};

struct TransformState_1408447b0
{
    char pad00[0xe8];
    float offsetX;
    float offsetY;
};

void AimModelPlayerComponent_ApplyAimAdjust(TransformState_1408447b0* state, Point3_1408447b0* point)
{
    point->x = point->x + state->offsetX;
    point->y = state->offsetY + point->y;
    *(uint64_t*)&state->offsetX = NiPoint2_ZERO;
}
}   // namespace f4m_1408447b0

// @f4 0x1408447e0
// AimModelPlayerComponent::ActorTargetDistComparator   aimmodelplayercomponent.cpp:180
namespace f4m_1408447f0 {
// src: reasoned name. The fields this function touches.
struct Record_1408447f0 {
    char unk0[0x10];
    float value;  // 10
};

// src: reasoned name. Compares the two records by their float at +0x10 (1, -1 or 0).
int32_t AimModelPlayerComponent_ActorTargetDistComparator(const Record_1408447f0* first, const Record_1408447f0* second)
{
    float a = first->value;
    float b = second->value;
    int32_t result = 0;
    if (b > a) {
        result = -1;
    }
    if (a > b) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1408447f0

// @f4 0x140844810
// AimModelPlayerComponent::ActorTargetCollector::ActorTargetCollector   aimmodelplayercomponent.cpp:76
namespace f4m_140844820 {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142d08be0[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t AimModelPlayerComponent_ActorTargetCollector_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint32_t*>(arg1) = 0x80000000u;
    BSTArrayBase_ctor((arg1 + 0x68));
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142d08be0);
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x68, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0x18) - 0x14), 0x18);
    const float value6 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1 + 0x70) = value6;
    const float value8 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x74) = value8;
    const float value10 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x78) = value10;
    const float value12 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1 + 0x80) = value12;
    const float value14 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x84) = value14;
    const float value16 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x88) = value16;
    return arg1;
}
}   // namespace f4m_140844820

// @f4 0x140844eb0
// <lambda_b984267f214161a5ac3040e77c75ab27>::operator()   aiprocess.h:1380
namespace f4m_140844ec0 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_b984267f_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_140844ec0

// @f4 0x140844ee0
// <lambda_a700f3b2b44e29f13c9f994a603fe1f8>::operator()   aiprocess.h:1395
namespace f4m_140844ef0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_a700f3b2_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_140844ef0

// @f4 0x140844f00
// `anonymous namespace'::GetPlayerAimPos   aimmodelplayercomponent.cpp:42
namespace f4m_140844f10 {
struct PlayerCamera;

class CameraNode_140844f10
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long references;
    char unknown0c[0x94];
    float x;                    // 0xa0
    float y;                    // 0xa4
    float z;                    // 0xa8
};

struct ZeroVector_140844f10
{
    char unknown[0xd0];
    __m128 value;               // 0xd0
};

struct Position_140844f10
{
    __m128 value;
};

extern PlayerCamera* DAT_1458ceb28;
extern ZeroVector_140844f10* pPlayer;

bool TESCamera_GetCameraRoot(PlayerCamera*, CameraNode_140844f10**) throw();

struct NodeRef_140844f10
{
    NodeRef_140844f10() throw() : node(0) {}
    ~NodeRef_140844f10() throw()
    {
        CameraNode_140844f10* n = node;
        if (n && _InterlockedDecrement(&n->references) == 0)
            n->DeleteThis();
    }
    CameraNode_140844f10* node;
};

void GetPlayerAimPos_f(Position_140844f10* out, void* unused1)
{
    NodeRef_140844f10 ref;
    TESCamera_GetCameraRoot(DAT_1458ceb28, &ref.node);
    CameraNode_140844f10* node = ref.node;
    if (node)
    {
        float* p = (float*)out;
        p[0] = node->x;
        p[1] = node->y;
        p[2] = node->z;
    }
    else
        out->value = pPlayer->value;
}
}   // namespace f4m_140844f10

// @f4 0x140845050
// <lambda_e5abba9976ce97a957c9d10eb91ffd8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140845060 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_e5abba99_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140845060

// @f4 0x1408450d0
// <lambda_eb5dec8ddefe5e8701e3f04ff99d2bb9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408450e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_eb5dec8d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408450e0

// @f4 0x140845180
// <lambda_391b65b333b034d3a5183f95009d36eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140845190 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_391b65b3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140845190

// @f4 0x1408451a0
// <lambda_391b65b333b034d3a5183f95009d36eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408451b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_391b65b3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408451b0

// @f4 0x1408451f0
// <lambda_71fb27bfd106a2948f436e84d0883d9a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140845200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71fb27bf_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140845200

// @f4 0x140845240
// <lambda_71fb27bfd106a2948f436e84d0883d9a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140845250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71fb27bf(ManagedObject* const& object)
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
}   // namespace f4m_140845250

// @f4 0x140845300
// <lambda_2791e64a02c27a8eefc61127881db0db>::operator()   aiprocess.h:1441
namespace f4m_140845310 {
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
int lambda_2791e64a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140845310

// @f4 0x140845340
// <lambda_d550d0e2c04674fa4df90a87b7cfd32d>::operator()   aiprocess.h:1453
namespace f4m_140845350 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_d550d0e2_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140845350

// @f4 0x140845380
// <lambda_b2197b2a8b7ad0930e3df7787752c462>::operator()   aiprocess.h:1441
namespace f4m_140845390 {
// Appends one equipped weapon to a BSTArray<EquippedWeapon, BSScrapArrayAllocator>.
extern void BSTArray_Add_2(void* pArray, const void* pWeapon);

// Form type byte stored at the head of the captured form.  // src: reasoned
struct FormTypeRef {
    unsigned char cFormType; // 0x00
};

// Form of an equipped object.  // src: PDB 1.10.155
struct TESForm {
    void* vftable;           // 0x00
    void* unk08;             // 0x08
    void* unk10;             // 0x10
    unsigned short unk18;    // 0x18
    unsigned char cFormType; // 0x1a
};

// Equipped weapon handed to the filter.  // src: PDB 1.10.155
struct EquippedWeapon {
    TESForm* pObject;        // 0x00
};

// Weapon array held by the item's instance data.  // src: reasoned
struct WeaponArrayHolder {
    void* pWeapons;          // 0x00
};

// Instance-data slot that owns the weapon array holder.  // src: reasoned
struct InstanceDataSlot {
    WeaponArrayHolder* pHolder; // 0x00
};

// State the filter captures: the item's form type byte and its instance data.  // src: reasoned
struct WeaponFilterCapture {
    const FormTypeRef* pFormType;        // 0x00
    const InstanceDataSlot* pInstance;   // 0x08
};

// EquippedItem::FilterWeaponsByType::__l::operator()  // src: reasoned
int lambda_b2197b2a_op_call(const WeaponFilterCapture* apCapture, const EquippedWeapon* apWeapon)
{
    if (apWeapon->pObject->cFormType == apCapture->pFormType->cFormType) {
        BSTArray_Add_2(apCapture->pInstance->pHolder->pWeapons, apWeapon);
    }
    return 1;
}
}   // namespace f4m_140845390

// @f4 0x140845420
// FindFirstGreaterEqualSorted<AimModelPlayerComponent::ActorTarget,int __cdecl(AimModelPlayerComponent::ActorTarget const &,AimModelPlayerComponent::ActorTarget const &),BSTSmallArrayHeapAllocator<96>,A   bstarrayalg.inl:262
namespace f4m_140845430 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        if (usesInlineStorage) {
            return storage.inlineData;
        }
        return storage.heapData;
    }

private:
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;

    union {
        void* heapData;
        uint8_t inlineData[InlineBytes];
    } storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

class AimModelPlayerComponent {
public:
    class ActorTarget {
    public:
        uint64_t spActor;
        uint64_t hCollisionQuery;
        float fAimDeviation;
        bool bOcclusionChecked;
        bool bOccluded;
        uint16_t pad16;
    };
};

// src: PC_PDB_2019 0x140845430
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    AimModelPlayerComponent::ActorTarget,
    int(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&),
    BSTSmallArrayHeapAllocator<96>,
    AimModelPlayerComponent::ActorTarget>(
    const BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96> >& arArray,
    const AimModelPlayerComponent::ActorTarget& arValue,
    int (&arFunctor)(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&)) {
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<uint32_t>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace f4m_140845430

// @f4 0x1408454d0
// FindFirstGreaterEqualSorted<AimModelPlayerComponent::ActorTarget,int __cdecl(AimModelPlayerComponent::ActorTarget const &,AimModelPlayerComponent::ActorTarget const &),BSTSmallArrayHeapAllocator<96>,A   bstarrayalg.inl:210
namespace f4m_1408454e0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? static_cast<const void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

class Actor;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface;
// Inner fields of the two handle types are guessed; only the ActorTarget offsets (24-byte element) are known.
template <class T> class BSPointerHandleSmartPointer {
public:
    uint32_t uiHandle;
};
class bhkCollisionQueryResultHandle {
public:
    uint64_t uiUnknown00; // meaning unknown
};

namespace AimModelPlayerComponent {
class ActorTarget {
public:
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
    bhkCollisionQueryResultHandle hCollisionQuery;
    float fAimDeviation;
    bool bOcclusionChecked;
    bool bOccluded;
};
}

// src: PC_PDB_2019 0x1408454e0
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

typedef AimModelPlayerComponent::ActorTarget ActorTarget;
typedef int ActorTargetCompare(const ActorTarget&, const ActorTarget&);

template unsigned int FindFirstGreaterEqualSorted<ActorTarget, ActorTargetCompare, BSTSmallArrayHeapAllocator<96>,
    ActorTarget>(const BSTArray<ActorTarget, BSTSmallArrayHeapAllocator<96> >&, const ActorTarget&,
    ActorTargetCompare&, bool&);
}   // namespace f4m_1408454e0

// @f4 0x140845580
// ProcessLists::ForHighProcessArray<AimModelPlayerComponent::ActorTargetCollector>   processlists.h:413
namespace f4m_140845590 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool AimModelPlayerComponent_ActorTargetCollector_op_call(void* destination, uint32_t* element, uint32_t* items);

void ProcessLists_ForHighProcessArray(Object* object, void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
        keepGoing = AimModelPlayerComponent_ActorTargetCollector_op_call(destination, &object->items[index], object->items);
}
}   // namespace f4m_140845590

// @f4 0x1408455d0
// SortedInsert<AimModelPlayerComponent::ActorTarget,int __cdecl(AimModelPlayerComponent::ActorTarget const &,AimModelPlayerComponent::ActorTarget const &),BSTSmallArrayHeapAllocator<96> >   bstarrayalg.inl:336
namespace f4m_1408455e0 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1408455e0

// @f4 0x140845610
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:56
namespace f4m_140845620 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d08be0;

struct FUN_140845620_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" FUN_140845620_Struct* BSTArray_ctor(FUN_140845620_Struct* self, uint32_t count)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d08be0;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 0x18);
    return self;
}
}   // namespace f4m_140845620

// @f4 0x140845690
// BSTSmallArray<AimModelPlayerComponent::ActorTarget,4>::BSTSmallArray<AimModelPlayerComponent::ActorTarget,4>   bstsmallarray.inl:141
namespace f4m_1408456a0 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d08be0;

struct FUN_140845620_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" FUN_140845620_Struct* BSTSmallArray_ctor(FUN_140845620_Struct* self, uint32_t count)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d08be0;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 0x18);
    return self;
}
}   // namespace f4m_1408456a0

// @f4 0x140845790
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::~BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:155
namespace f4m_1408457a0 {
struct ObjectReferenceCount {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&referenceCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldObject {
    unsigned char objectState[0x20];
    ObjectReferenceCount handle;
};

struct TrackedEntry {
    WorldObject* object;
    void* context;
    uint64_t trackingState;

    void Release()
    {
        WorldObject* retained = object;
        if (retained)
            retained->handle.Release();
    }
};

struct InlineStorage {
    uint32_t capacityFlags;
    union {
        TrackedEntry* allocated;
        TrackedEntry embedded[4];
    };

    TrackedEntry* Data()
    {
        return (capacityFlags >> 31) ? embedded : allocated;
    }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineStorage* storage);
void BSTArrayBase_dtor(uint32_t* size);

struct TrackedArray {
    InlineStorage storage;
    uint32_t count;

    void BSTArray_dtor();
};

void TrackedArray::BSTArray_dtor()
{
    if (storage.Data())
    {
        const uint32_t size = count;
        TrackedEntry* entry = storage.Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        count = 0;
    }
    return BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1408457a0

// @f4 0x140845890
// AimModelPlayerComponent::~AimModelPlayerComponent
namespace f4m_1408458a0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object with a member at +0x10 and a reference at +0xe0.
struct ReferenceKeeperE0 {
    char unk00[0x10];
    char member[8];                    // 10
    char unk18[0xc8];
    HandleTargetReference* reference;  // E0
};

void BSTArray_dtor(void* member);           // the member's destructor
void AimModel_Component_dtor(ReferenceKeeperE0* object);  // the base part's destructor

// src: reasoned name (a destructor, written out). Drops the reference, destroys the member, then the base part.
void AimModelPlayerComponent_dtor(ReferenceKeeperE0* object)
{
    if (object->reference) {
        HandleRefObject* ref = &object->reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
    BSTArray_dtor(object->member);
    AimModel_Component_dtor(object);
}
}   // namespace f4m_1408458a0

// @f4 0x140845930
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96> >::`scalar deleting destructor'
namespace f4m_140845940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140845940

// @f4 0x140845980
// AimModelPlayerComponent::ActorTarget::`scalar deleting destructor'
namespace f4m_140845990 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* AimModelPlayerComponent_ActorTarget_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140845990

// @f4 0x140845a00
// AimModelPlayerComponent::`scalar deleting destructor'
namespace f4m_140845a10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xcf];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* AimModel_Component_dtor(void*);
void* BSTArray_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AimModelPlayerComponent_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->me0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->me0->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    BSTArray_dtor(&apArg1->m10);
    AimModel_Component_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140845a10

// @f4 0x140845a90
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96> >::Allocate   bstarray.h:838
namespace f4m_140845aa0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 96); }
}   // namespace f4m_140845aa0

// @f4 0x140845aa0
// BSTSmallArrayHeapAllocator<96>::Allocate   bstsmallarray.inl:36
namespace f4m_140845ab0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x60);
}
}   // namespace f4m_140845ab0

// @f4 0x140845ab0
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::Clear   bstarray.inl:1188
namespace f4m_140845ac0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct RefCounted_140845ac0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140845ac0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

extern "C" void BSTArray_Clear(Cls_140845ac0* self, uint8_t flag)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx == nullptr) {
        return;
    }
    uint32_t ecx = self->count;
    if (eax == 0) {
        rbx = static_cast<void**>(*rbx);
    }
    if (ecx != 0) {
        uint64_t rdi = ecx;
        do {
            void* p = *rbx;
            if (p != nullptr) {
                RefCounted_140845ac0* rc = reinterpret_cast<RefCounted_140845ac0*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long old = _InterlockedExchangeAdd(&rc->refCount, -1);
                long val = old - 1;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            rbx += 3;
            --rdi;
        } while (rdi != 0);
    }
    if (flag != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    }
    self->count = 0;
}
}   // namespace f4m_140845ac0

// @f4 0x140845b50
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96> >::Deallocate   bstarray.h:847
namespace f4m_140845b60 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140845b60

// @f4 0x140845b60
// BSTSmallArrayHeapAllocator<96>::Deallocate   bstsmallarray.inl:59
namespace f4m_140845b70 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140845b70

// @f4 0x140845b70
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::DestructItems   bstarray.inl:1452
namespace f4m_140845b80 {
template <class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

class AimModelPlayerComponent {
public:
    class ActorTarget {
        NiPointer<Actor> target;
        unsigned char targetState[16];
    };
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>
    : public BSTSmallArrayHeapAllocator<96>, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140845b80
void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef AimModelPlayerComponent::ActorTarget Item;
    void* data = (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_140845b80

// @f4 0x140845c00
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::InitialReserve   bstarray.inl:1486
namespace f4m_140845c10 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts60 {
    BSTSmallArrayHeapAllocator<0x60> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x18
// bytes through the small-array allocator's functor.
void BSTArray_InitialReserve(SmallArrayParts60* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60>>(&array->allocator), count, 0x18);
}
}   // namespace f4m_140845c10

// @f4 0x140845c40
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::Insert   bstarray.inl:745
namespace f4m_140845c50 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Shared_140845c50
{
    char pad00[0x28];
    volatile long refCount;     // 0x28
};

struct Element_140845c50
{
    Element_140845c50(const Element_140845c50& other)
    {
        shared = other.shared;
        Shared_140845c50* p = other.shared;
        if (p)
            _InterlockedIncrement(&p->refCount);
        shared = p;
        second = other.second;
        third = other.third;
        flagA = other.flagA;
        flagB = other.flagB;
    }

    Shared_140845c50* shared;   // 0x00
    void* second;               // 0x08
    uint32_t third;             // 0x10
    uint8_t flagA;              // 0x14
    uint8_t flagB;              // 0x15
};

struct ElementArray_140845c50 : public BSTSmallArrayHeapAllocator<0x60>
{
    BSTArrayBase base;          // 0x68

    bool BSTArray_Insert(uint32_t index, const Element_140845c50* element);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ElementArray_140845c50::BSTArray_Insert(uint32_t index, const Element_140845c50* element)
{
    uint32_t capacity = GetCapacity();
    void* data = GetData();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    bool ok = BSTArrayBase_InsertUninitialized(&base, &functor, data, capacity, index, sizeof(Element_140845c50));
    if (ok)
    {
        Element_140845c50* slot = &((Element_140845c50*)GetData())[index];
        if (slot)
            new (slot) Element_140845c50(*element);
    }
    return ok;
}
}   // namespace f4m_140845c50

// @f4 0x140845d20
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_140845d30 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void BSTArray_InsertUninitialized(SmallArray60* array, uint32_t count)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > allocator(array);
    BSTArrayBase_InsertUninitialized(array, allocator, data, capacity, count, 0x18);
}
}   // namespace f4m_140845d30

// @f4 0x140845df0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96> >::Reallocate   bstarray.h:844
namespace f4m_140845e00 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void BSTArrayAllocatorFunctor_Reallocate(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x60);
}
}   // namespace f4m_140845e00

// @f4 0x140845e20
// BSTSmallArrayHeapAllocator<96>::Reallocate   bstsmallarray.inl:50
namespace f4m_140845e30 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x60);
}
}   // namespace f4m_140845e30

// @f4 0x140845e50
// BSTArray<AimModelPlayerComponent::ActorTarget,BSTSmallArrayHeapAllocator<96> >::RemoveLast   bstarray.inl:1173
namespace f4m_140845e60 {
struct Cls_140845e60 {
    uint32_t flags;
    uint8_t unk04[0x4];
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

struct Ref_140845e60 {
    void* vtable;
    volatile long refCount;
};

extern "C" void BSTArray_RemoveLast(Cls_140845e60* self)
{
    uint32_t idx = self->count - 1;
    void** table;
    if (self->flags & 0x80000000U) {
        table = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        table = static_cast<void**>(self->data);
    }
    uint64_t slot = static_cast<uint64_t>(idx) * 3;
    Ref_140845e60* obj = static_cast<Ref_140845e60*>(table[slot]);
    if (obj != nullptr) {
        obj = reinterpret_cast<Ref_140845e60*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vt = static_cast<void**>(obj->vtable);
            reinterpret_cast<void(*)(Ref_140845e60*)>(vt[1])(obj);
        }
    }
    --self->count;
}
}   // namespace f4m_140845e60

// @f4 0x142a70ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a70ad0 {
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
}   // namespace f4m_142a70ad0

// @f4 0x142a70af0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a70b00 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a70b00

// @f4 0x142a70b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a70b10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a70b10

// @f4 0x142a70b10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a70b20 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a70b20

// @f4 0x142a70b20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a70b30 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a70b30

// @f4 0x142a70b30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a70b40 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a70b40

// @f4 0x142a70b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a70b50 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a70b50

// @f4 0x142a70b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a70b60 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a70b60

// @f4 0x142a70b60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a70b70 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a70b70

// @f4 0x142a70b80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a70b90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a70b90

// @f4 0x142a70ba0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a70bb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a70bb0

// @f4 0x142a70de0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a70df0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a70df0

// @f4 0x142a70e00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a70e10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a70e10

// @f4 0x142a70e20
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a70e30 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a70e30

// @f4 0x142a70e40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a70e50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a70e50

// @f4 0x142a70e60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a70e70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a70e70

// @f4 0x142a70e80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a70e90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a593e4;
extern float DAT_145a593e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a593e4 = fBS2HkScaleSC_f;
	DAT_145a593e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a70e90

// @f4 0x142a70eb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a70ec0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a593d4;
extern float DAT_145a593d8;
void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f = value;
    DAT_145a593d4 = value;
    DAT_145a593d8 = value;
}
}   // namespace f4m_142a70ec0

// @f4 0x142bc4b00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc4b10 {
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
void DestroyNiPtrArray_142bc4b10() {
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
}   // namespace f4m_142bc4b10

// @f4 0x142bc4b60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc4b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc4b70

// @f4 0x142bc4b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc4b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc4b80

// @f4 0x142bc4b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc4b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc4b90

// @f4 0x142bc4b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc4ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4ba0

// @f4 0x142bc4ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc4bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc4bb0

// @f4 0x142bc4bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc4bc0
