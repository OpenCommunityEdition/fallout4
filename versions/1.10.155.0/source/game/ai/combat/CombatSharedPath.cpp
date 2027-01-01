#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409b3f50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b3f60 {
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
}   // namespace f4m_1409b3f60

// @f4 0x1409b3fa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b3fb0 {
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
}   // namespace f4m_1409b3fb0

// @f4 0x1409b3ff0
// CombatSharedPath::FindPartner   combatsharedpath.cpp:27
namespace f4m_1409b4000 {
struct Actor;  // src: PDB 1.10.155

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>, the candidate partner list.
struct PartnerArray;  // src: reasoned

// CombatTacticalUtilities::FindPartner  // src: PDB 1.10.155
extern "C" bool CombatTacticalUtilities_FindPartner(Actor* arActor, float range, uint32_t flags, PartnerArray* arPartnerArray);

// Packed movement request: the high word carries the search range, bits 32/33 the partner options.
struct CombatRequestFlags
{
    int64_t Flags;
};

// CombatSharedPath::FindPartner  // src: PDB 1.10.155
extern "C" bool CombatSharedPath_FindPartner(Actor* arActor, CombatRequestFlags aParameters, PartnerArray* arPartnerArray)
{
    const float range = static_cast<float>(static_cast<unsigned int>((aParameters.Flags >> 48) & 0xFFFF));
    const uint32_t lowOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 32) & 1) * 2;
    const uint32_t highOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 33) & 1);
    const uint32_t options = (2 * (lowOption | highOption)) | 1;
    return CombatTacticalUtilities_FindPartner(arActor, range, options, arPartnerArray);
}
}   // namespace f4m_1409b4000

// @f4 0x1409b40e0
// CombatSharedPath::CreatePartnerPath   combatsharedpath.cpp:51
namespace f4m_1409b40f0 {
class BSPathingLockData;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount> class BSTSmartPointer {
public:
    T *pObject;
};

class BSPathingLocation {
public:
    BSPathingLocation &operator=(const BSPathingLocation &arLoc);
    char pad00[0x2b];
    unsigned char uiClientData;
    char pad2c[4];
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    char pad0c[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    char pad18[8];
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
    char pad0c[4];
    BSPathingStart Start;
    char padGoal[0xc0 - 0x48];
    BSPathingActorAttributes ActorAttributes;
    char padAvoidance[0x140 - 0xe0];
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID);
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &aspLockData);
};

class CombatPathingSearchArea;
class CombatPathingRequest : public BSPathingRequest {
public:
    char pad140[0x10];
    float fSearchDistance;
    char pad154[4];
    const CombatPathingSearchArea *pSearchArea;
    void AddSearchArea(const CombatPathingSearchArea *apSearchArea, unsigned short ausSearchAreaID);
};

class CombatArea {
public:
    static unsigned short GetShapeID();
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x14 - 8];
    unsigned int formID;
};
class Actor : public TESForm {};

class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    long refCount;
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual CombatPathingRequest *GetRequest();
};

template <class T> class CombatFlagsT {
public:
    template <class F>
    CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
    T Flags;
};
struct CombatPathFlag {
    CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
    __int64 iFlags;
};

class CombatPathUtilities {
public:
    static CombatPath *CreatePath(Actor *apActor, const BSPathingLocation &arLocation, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

namespace CombatSharedPath {
CombatPath *CreatePartnerPath(const Actor &arActor, Actor &arPartner, const CombatPathingRequest &arRequest,
                              const BSPathingLocation &arStart, const BSPathingLocation &arDestination,
                              float afSearchDistance);
}

static __forceinline void AssignLocation(BSPathingLocation &arDst, const BSPathingLocation &arSrc) {
    unsigned char uiClientData = arDst.uiClientData;
    arDst = arSrc;
    arDst.uiClientData = uiClientData;
}

// src: PC_PDB_2019 0x1409b40f0
CombatPath *CombatSharedPath::CreatePartnerPath(const Actor &arActor, Actor &arPartner,
                                                const CombatPathingRequest &arRequest,
                                                const BSPathingLocation &arStart,
                                                const BSPathingLocation &arDestination, float afSearchDistance) {
    CombatPath *pPath = CombatPathUtilities::CreatePath(&arPartner, arDestination, -1.0f, CombatPathFlag(0x400415));
    AssignLocation(pPath->GetRequest()->Start.Location, arStart);
    float fRadius = arRequest.ActorAttributes.fRadius;
    float fPathRadius = pPath->GetRequest()->ActorAttributes.fRadius;
    pPath->GetRequest()->ActorAttributes.fRadius = fPathRadius > fRadius ? fPathRadius : fRadius;
    unsigned int uiActorID = arActor.formID;
    pPath->GetRequest()->SetActorAvoidanceParametersIgnoreOneActor(uiActorID);
    pPath->GetRequest()->SetActorLockData(arRequest.ActorAttributes.spLockData);
    pPath->GetRequest()->fSearchDistance = afSearchDistance;
    const CombatPathingSearchArea *pSearchArea = arRequest.pSearchArea;
    unsigned short usShapeID = CombatArea::GetShapeID();
    pPath->GetRequest()->AddSearchArea(pSearchArea, usShapeID);
    return pPath;
}
}   // namespace f4m_1409b40f0

// @f4 0x1409b4340
// CombatSharedPath::GetPartner   combatsharedpath.cpp:82
namespace f4m_1409b4350 {
class Actor;
template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    uint32_t id;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->id = o.id; }
    BSPointerHandle& operator=(const BSPointerHandle& o) { this->id = o.id; return *this; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_hNull;    // invalid handle

struct HandleArray_1409b4350
{
    ActorHandle* data;      // allocator data
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    const ActorHandle& First() const { return size ? data[0] : BSUntypedPointerHandle_hNull; }
    ActorHandle FirstValue() const { return size ? data[0] : BSUntypedPointerHandle_hNull; }
};

class CombatPath
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual unsigned int GetObjectClassType() const;
    char pad08[0x68 - 8];
    HandleArray_1409b4350 partners;     // 0x68
};

class CombatCoveredPath : public CombatPath
{
public:
    char pad80[0xa0 - 0x80];
    HandleArray_1409b4350 coveredPartners;   // 0xa0
};

template <class P>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

namespace CombatSharedPath {
ActorHandle GetPartner(const CombatPath& arPath);
}

// src: PC_PDB_2019 0x1409b4350
ActorHandle CombatSharedPath::GetPartner(const CombatPath& arPath)
{
    return arPath.GetObjectClassType() == CombatSharedPathT<CombatPath>::GetClassType() ? arPath.partners.First()
        : (arPath.GetObjectClassType() == CombatSharedPathT<CombatCoveredPath>::GetClassType() ? static_cast<const CombatCoveredPath&>(arPath).coveredPartners.FirstValue() : ActorHandle(BSUntypedPointerHandle_hNull));
}
}   // namespace f4m_1409b4350

// @f4 0x1409b4430
// <lambda_dedc33298e683536f7f3bbc8e6f32584>::operator()   combatpathingrequest.h:70
namespace f4m_1409b4440 {
struct Node_1409b4440
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b4440* a_node, Node_1409b4440* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1409b4440
{
    Node_1409b4440* node;
};

uint32_t lambda_dedc3329_op_call(NodeRef_1409b4440* a_this, Node_1409b4440* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b4440

// @f4 0x1409b44a0
// <lambda_39ded4a7c5fc34ab6b4ebb3695e8dcea>::operator()   combatpathingrequest.h:71
namespace f4m_1409b44b0 {
struct CombatCondition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

struct CombatConditionInput
{
    const CombatCondition* condition;
};

typedef bool (*CompareCondition)(const CombatCondition* actual, const CombatCondition* expected);
extern CompareCondition** CombatMathUtilities_pCheckIntersectionFunctionArray;

int lambda_39ded4a7_op_call(const CombatConditionInput* input, const CombatCondition* condition)
{
    const uint8_t unconditional = 0x80;
    const uint8_t expectedResult = 1;
    if (!(condition->flags & unconditional))
    {
        const CombatCondition* expected = input->condition;
        const size_t expectedType = expected->type;
        const size_t type = condition->type;
        CompareCondition* comparisons = CombatMathUtilities_pCheckIntersectionFunctionArray[type];
        if (comparisons[expectedType](condition, expected) == (condition->flags & expectedResult))
            return 0;
    }

    return 1;
}
}   // namespace f4m_1409b44b0

// @f4 0x1409b4510
// <lambda_b55866cfb1b4569c432cd17287d41b18>::operator()   combatpathingrequest.h:72
namespace f4m_1409b4520 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_b55866cf_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409b4520

// @f4 0x1409b4580
// <lambda_64e8f24507fc4da6b14939e219c0647d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b4590 {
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
bool lambda_64e8f245_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4590

// @f4 0x1409b4600
// <lambda_a4bf5501a3d8a6be83d7c3f1ef51dc7c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b4610 {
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
bool lambda_a4bf5501_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4610

// @f4 0x1409b4690
// <lambda_16a96f1cbd2c75b76619068359d97488>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b46a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_16a96f1c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b46a0

// @f4 0x1409b46b0
// <lambda_16a96f1cbd2c75b76619068359d97488>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b46c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_16a96f1c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b46c0

// @f4 0x1409b4700
// <lambda_41e2b80d4778215b9e91e0fef05926fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b4710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41e2b80d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b4710

// @f4 0x1409b4750
// <lambda_41e2b80d4778215b9e91e0fef05926fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b4760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41e2b80d(ManagedObject* const& object)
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
}   // namespace f4m_1409b4760

// @f4 0x1409b47c0
// <lambda_7592e58a87a128bfba72adffe7dea1b7>::operator()   combatsharedpath.inl:260
namespace f4m_1409b47d0 {
struct Object_1409b47d0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1409b47d0 handleRef;
};

struct PathSource_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1409b47d0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1409b47d0 {
    Params_1409b47d0* params;
};

struct __declspec(align(16)) ReferenceHolder_1409b47d0 {
    Reference_1409b47d0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1409b47d0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1409b47d0* reference, const void* points);

static inline const void* PointsOrNull_1409b47d0(const PathSource_1409b47d0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1409b47d0(const Filter_1409b47d0* self, Reference_1409b47d0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1409b47d0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b47d0
int lambda_7592e58a_op_call(Filter_1409b47d0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1409b47d0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1409b47d0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1409b47d0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1409b47d0

// @f4 0x1409b4890
// <lambda_01ec114c00a7e0c60febad66d1174ea4>::operator()   combatsharedpath.inl:260
namespace f4m_1409b48a0 {
struct Reference_1409b47d0;
struct Reference_140853bf0;

struct Object_1409b48a0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b48a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1409b48a0 handleRef;
};

struct PathSource_1409b48a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1409b48a0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1409b48a0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1409b48a0 {
    Params_1409b48a0* params;
};

struct __declspec(align(16)) ReferenceHolder_1409b48a0 {
    Reference_1409b48a0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1409b47d0**);
float CombatUtilities_CalculateDistanceSquared(Reference_1409b47d0*,const void*);

static inline const void* PointsOrNull_1409b48a0(const PathSource_1409b48a0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1409b48a0(const Filter_1409b48a0* self, Reference_1409b48a0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1409b47d0*)((Reference_140853bf0*)reference), PointsOrNull_1409b48a0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b48a0
int lambda_01ec114c_op_call(Filter_1409b48a0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1409b48a0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1409b47d0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1409b48a0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1409b48a0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1409b48a0

// @f4 0x142a730a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a730b0 {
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
}   // namespace f4m_142a730b0

// @f4 0x142a730d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a730e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a730e0

// @f4 0x142a730e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a730f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a730f0

// @f4 0x142a730f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a73100 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a73100

// @f4 0x142a73100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a73110 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a73110

// @f4 0x142a73110
// `dynamic initializer for 'CombatEventT<CombatMovementRequestEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a73120 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a73120

// @f4 0x142a73130
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a73140 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a73140

// @f4 0x142a73150
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a73160 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a73160

// @f4 0x142a73170
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a73180 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a73180

// @f4 0x142a73180
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a73190 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a73190

// @f4 0x142a731a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a731b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a731b0

// @f4 0x142a731c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a731d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a731d0

// @f4 0x142a731e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a731f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a731f0

// @f4 0x142a73200
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a73210 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5d084;
extern float DAT_145a5d088;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5d084 = fBS2HkScaleSC_f;
	DAT_145a5d088 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a73210

// @f4 0x142a73230
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a73240 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5d074;
extern float DAT_145a5d078;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5d074 = fHk2BSScaleSC;
	DAT_145a5d078 = fHk2BSScaleSC;
}
}   // namespace f4m_142a73240

// @f4 0x142bc5d20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5d30 {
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
void DestroyNiPtrArray_142bc5d30() {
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
}   // namespace f4m_142bc5d30

// @f4 0x142bc5d80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5d90

// @f4 0x142bc5d90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5da0

// @f4 0x142bc5da0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5db0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5db0
