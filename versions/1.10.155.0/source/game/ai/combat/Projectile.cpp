#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "NiMatrix3.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <stddef.h>
#include <atomic>
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include <new>
#include <utility>
#include "MemoryManager.h"

// @f4 0x140fc80d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc80e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc80e0

// @f4 0x140fc8120
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc8130 {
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
}   // namespace f4m_140fc8130

// @f4 0x140fc81a0
// InventoryKill::RegisterSink   projectile.cpp:185
namespace f4m_140fc81b0 {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(InventoryKill_QEventSource(object), object);
}
}   // namespace f4m_140fc81b0

// @f4 0x140fc81d0
// InventoryKill::UnregisterSink   projectile.cpp:190
namespace f4m_140fc81e0 {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(InventoryKill_QEventSource(object), object);
}
}   // namespace f4m_140fc81e0

// @f4 0x140fc8200
// Projectile::ImpactCreation::ImpactCreation   projectile.cpp:222
namespace f4m_140fc8210 {
// Minimal stand-ins for engine types not yet modelled in the shared headers.
// src: Havok Content Tools 2012.1.0
struct hkVector4f {
    __m128 v;
};

struct hknpBodyId {
    unsigned int m_id;
};

struct hknpCollisionResult {
    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    float m_fraction;                            // 0x20
    unsigned char m_pad0[4];                     // 0x24
    struct BodyInfo {
        hknpBodyId m_bodyId;                     // 0x00
        unsigned short m_triggerBodyIndex;       // 0x04
        unsigned short m_pad0;                   // 0x06
        unsigned int m_shapeKey;                 // 0x08
        unsigned int m_collisionFilter;          // 0x0c
        unsigned int m_pad1[2];                  // 0x10
    };
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58
    unsigned int m_hitResult;                    // 0x5c
};

struct hknpRayCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpShapeCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();                    // 0x1414b2500
    void releaseReadAccess();                    // 0x1414b2640
    unsigned char m_pad[8];
};

struct hknpBodyTagEntry {
    unsigned char m_pad[0x10];
    bool m_isTrigger;
    unsigned char m_pad2[80 - 0x11];
};

struct hknpDispatchTable {
    unsigned char m_pad[0x28];
    hknpBodyTagEntry* m_bodyTags;                // 0x28
};

struct hknpWorld {
    unsigned char m_pad0[0x5c8];
    hknpDispatchTable* m_dispatchTable;          // 0x5c8
    unsigned char m_pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class bhkWorld {
public:
    unsigned char m_pad0[0x60];
    hknpWorld* m_pWorld;                         // 0x60
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();                   // 0x1403b49a0
};

class TESObjectREFR {
public:
    unsigned char m_pad0[0xb8];
    TESObjectCELL* pParentCell;                  // 0xb8
};

namespace bhkUtilFunctions {
bool IsRaycastResultBackfaceHit(hknpRayCastQueryResult const& aResult, bhkWorld const& aWorld);    // 0x141d8d220
bool IsShapecastResultBackfaceHit(hknpShapeCastQueryResult const& aResult, bhkWorld const& aWorld); // 0x141d8d5e0
}

extern __m128 vHk2BSScaleSC_f;                     // __m128 vHk2BSScaleSC

struct NiPoint3A {
    __m128 v;
};

namespace Projectile {
struct ImpactCreation {
    NiPoint3A ContactPoint;                      // 0x00
    NiPoint3A ContactNormal;                     // 0x10
    TESObjectREFR* pCollidee;                    // 0x20
    unsigned int CollisionFilter;                // 0x28
    hknpBodyId CollisionBodyId;                  // 0x2c
    unsigned int iCollisionShapeKey;             // 0x30
    volatile bool bSpellCast;                    // 0x34
    bool bBackface;                              // 0x35
    unsigned char bTrigger;                      // 0x36

    ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast);
};
} // namespace Projectile

// src: PC_PDB_2019 0x140fc8210
Projectile::ImpactCreation::ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast)
{
    int bTriggerHit = 0;
    bhkWorld* pWorld;

    pCollidee = apCollidee;
    CollisionFilter = 0;
    bSpellCast = abSpellCast;
    ContactPoint.v = _mm_mul_ps(arResult.m_position.v, vHk2BSScaleSC_f);
    ContactNormal.v = arResult.m_normal.v;

    if (apCollidee != nullptr && apCollidee->pParentCell != nullptr) {
        pWorld = apCollidee->pParentCell->GetHavokWorld();
        if (pWorld != nullptr) {
            hknpWorld* pInternalWorld = pWorld->m_pWorld;
            if (pInternalWorld != nullptr) {
                hknpThreadSafetyCheck& check = pInternalWorld->m_threadSafetyCheck;
                check.acquireReadAccess();
                hknpDispatchTable* pTable = pInternalWorld->m_dispatchTable;
                check.releaseReadAccess();
                unsigned short bodyIndex = arResult.m_hitBodyInfo.m_triggerBodyIndex;
                if (pTable->m_bodyTags[bodyIndex].m_isTrigger)
                    bTriggerHit = 1;
            }
        }
    } else {
        pWorld = nullptr;
    }

    bTrigger = bTriggerHit;

    if (pWorld != nullptr) {
        if (arResult.m_queryType == 1)
            bBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(
                reinterpret_cast<hknpRayCastQueryResult const&>(arResult), *pWorld);
        else if (arResult.m_queryType == 2)
            bBackface = bhkUtilFunctions::IsShapecastResultBackfaceHit(
                reinterpret_cast<hknpShapeCastQueryResult const&>(arResult), *pWorld);
    }

    CollisionFilter = arResult.m_hitBodyInfo.m_collisionFilter;
    iCollisionShapeKey = arResult.m_hitBodyInfo.m_shapeKey;
    CollisionBodyId = arResult.m_hitBodyInfo.m_bodyId;
}
}   // namespace f4m_140fc8210

// @f4 0x140fc8310
// Projectile::ImpactData::~ImpactData   projectile.cpp:4964
namespace f4m_140fc8320 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fc8320_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140fc8320_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkCollisionQuery_CancelQuery(uint64_t);

struct ObservedLayout1 {
    uint8_t unknown0[40];
    uint64_t field28;
    uint8_t unknown30[16];
    uint64_t field40;
};

void Projectile_ImpactData_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    if (!(value171 == 0xffffffffffffffffULL)) {
        bhkCollisionQuery_CancelQuery((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    }
    const uint64_t value281 = typed1->field40;
    if (!(value281 == 0)) {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue371 != 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface140fc8320_2e*>(value281)->Invoke();
        }
    }
    const uint64_t value491 = typed1->field28;
    if (!(value491 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value491);
            reinterpret_cast<DispatchInterface140fc8320_43*>(value491)->Invoke();
        }
    }
}
}   // namespace f4m_140fc8320

// @f4 0x140fc8670
// Projectile::ImpactData::LoadGame   projectile.cpp:5017
namespace f4m_140fc8680 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ImpactData;

struct ImpactData
{
    void LoadGame(void* apLoadGameBuffer);
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
    uint8_t padd[0x13];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x3];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x3];
    unsigned char m50; // +0x50
    uint8_t pad51[0x3];
    unsigned char m54; // +0x54
    uint8_t pad55[0x1];
    unsigned char m56; // +0x56
    uint8_t pad57[0x1];
    unsigned char m58; // +0x58
    unsigned char m59; // +0x59
    unsigned char m5a; // +0x5a
    unsigned char m5b; // +0x5b
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436eafa0[];
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* TESForm_GetFormByNumericID(int);
void* BGSLoadGameBuffer_LoadFormID_2(void*, void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x140fc8680
void ImpactData::LoadGame(void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, this, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->mc, 4 + 8, 4);
    void* result4;
    {
        int tmp;
        tmp = 0;
        BGSLoadGameBuffer_LoadFormID_2(apLoadGameBuffer, &tmp);
        result4 = TESForm_GetFormByNumericID(tmp);
    }
    void* result5 = RTDynamicCast(result4, 0, DAT_1436cb140, DAT_1436eafa0, 0);
    this->m30 = result5;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m38, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m58, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m54, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m56, 2, 2);
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &this->m20);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m3c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m48, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m59, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m4c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5a, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5b, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m50, 4, 4);
}
}   // namespace f4m_140fc8680

// @f4 0x140fc8b40
// Projectile::WobbleControl::WobbleControl   projectile.cpp:588
namespace f4m_140fc8b50 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct TESObjectREFR;

// Handle naming a reference; created through the handle table.
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() {}
    explicit ReferenceHandle(TESObjectREFR* reference);
};

void BSPointerHandleManagerInterface_CreateHandle(ReferenceHandle* handle, TESObjectREFR* reference);

// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

// One tracked point: an id and a position.
struct TrackedPoint
{
    uint32_t id;
    Point3 position;  // 0x04

    void Set(uint32_t newId, float x, float y, float z)
    {
        id = newId;
        position.x = x;
        position.y = y;
        position.z = z;
    }

    TrackedPoint& operator=(const TrackedPoint& other)
    {
        Set(other.id, other.position.x, other.position.y, other.position.z);
        return *this;
    }
};

// The reference's tracked points.
struct TrackedPoints
{
    uint8_t pad00[0x30];
    TrackedPoint points[3];  // 0x30
};

// Placed reference; slot 140 returns its tracked points, and the handle count sits at 0x28.
struct TESObjectREFR
{
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual TrackedPoints* GetTrackedPoints();  // slot 140

    uint8_t pad08[0x20];
    uint32_t handleRefCount;  // 0x28
};

// Creates a handle for the reference; a reference no handle points at gets the invalid handle.
inline ReferenceHandle::ReferenceHandle(TESObjectREFR* reference)
{
    if (reference && (reference->handleRefCount & 0x3ff) == 0)
        value = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(this, reference);
}

class TrackedPointsCache
{
public:
    TrackedPoint points[3];
    ReferenceHandle reference;  // 0x30
    uint32_t pad34;

    TrackedPointsCache* Projectile_WobbleControl_ctor(TESObjectREFR* source);
};

// Constructor: records a handle to the source and copies its tracked points.
TrackedPointsCache* TrackedPointsCache::Projectile_WobbleControl_ctor(TESObjectREFR* source)
{
    reference.value = 0;
    pad34 = 0;
    reference = ReferenceHandle(source);
    TrackedPoints* tracked = source->GetTrackedPoints();
    if (tracked)
    {
        for (int i = 0; i < 3; ++i)
            points[i] = tracked->points[i];
    }
    return this;
}
}   // namespace f4m_140fc8b50

// @f4 0x140fc8c10
// Projectile::WobbleControl::Update   projectile.cpp:598
namespace f4m_140fc8c20 {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMNegateY;
extern const __m128 DirectX_g_XMIdentityR3;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        __m128 yAxis = _mm_shuffle_ps(c, s, 0xc3);
        matrix.x = DirectX_g_XMIdentityR0;
        matrix.y = yAxis;
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(yAxis, yAxis, 0xd8), DirectX_g_XMNegateY);
        matrix.w = DirectX_g_XMIdentityR3;
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct PackedBasis {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        _mm_store_ps(x.lanes.m128_f32, basis.x);
        _mm_store_ps(y.lanes.m128_f32, basis.y);
        _mm_store_ps(z.lanes.m128_f32, basis.z);
    }
    NiMatrix3 operator*(const NiMatrix3 &base) const {
        NiMatrix3 result;
        PackedRow basex = _mm_load_ps(base.m_pEntry[0].m_pt);
        PackedRow basey = _mm_load_ps(base.m_pEntry[1].m_pt);
        PackedRow basez = _mm_load_ps(base.m_pEntry[2].m_pt);
        PackedRow xx = basex * x.splat<0>();
        _mm_store_ps(result.m_pEntry[0].m_pt, (basey * x.splat<1>() + xx + basez * x.splat<2>()).lanes);
        PackedRow yx = basex * y.splat<0>();
        _mm_store_ps(result.m_pEntry[1].m_pt, (basey * y.splat<1>() + yx + basez * y.splat<2>()).lanes);
        PackedRow zx = basex * z.splat<0>();
        _mm_store_ps(result.m_pEntry[2].m_pt, (zx + basey * z.splat<1>() + basez * z.splat<2>()).lanes);
        return result;
    }
};

static inline void StoreRow(NiPoint4 &dest, const NiPoint4 &row) {
    dest.v.x = row.v.x;
    dest.v.y = row.v.y;
    dest.v.z = row.v.z;
    dest.v.w = row.v.w;
}

static inline void StoreRotation(NiMatrix3 &rotation, const NiMatrix3 &basis) {
    for (int i = 0; i < 3; ++i)
        StoreRow(rotation.m_pEntry[i], basis.m_pEntry[i]);
}

struct ProjectileNode {
    char sceneState[0x30];
    NiTransform m_kLocal;
};
class Projectile;
// The scene node getter is virtual slot 140.
struct ProjectileMethods {
    void *referenceMethods[140];
    ProjectileNode *(*Get3D)(Projectile *);
};
class Projectile {
  public:
    ProjectileMethods *methods;
    char formData[0x18];
    BSHandleRefObject references;
    char projectileState[0x1e8];
    float fPower;
    class WobbleControl;
};
extern float DAT_145b5b6d0;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
template <class T> class NiPointer {
  public:
    T *m_pObject;
};
// The resolver writes one pointer. Update releases the acquired reference at the common exit.
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ProjectileHandle &, NiPointer<Projectile> &);
class Projectile::WobbleControl {
  public:
    bool Update();
    NiMatrix3 OriginalRotation;
    ProjectileHandle hProjectile;
    float fElapsedTime;
    bool CalcWobble(float afPower, float &arfWobbleOut) const;
};

// src: PC_PDB_2019 0x140fc8c20
bool Projectile::WobbleControl::Update() {
    NiPointer<Projectile> spprojectile = {0};
    BSPointerHandleManagerInterface_GetSmartPointer(hProjectile, spprojectile);
    bool rotated = false;
    if (spprojectile.m_pObject) {
        Projectile *target = spprojectile.m_pObject;
        fElapsedTime += DAT_145b5b6d0;
        ProjectileMethods *methods = target->methods;
        float fwobbleX = 0;
        ProjectileNode *node = methods->Get3D(target);
        if (node) {
            if (CalcWobble(target->fPower, fwobbleX)) {
                rotated = true;
                PackedBasis rot;
                rot.set(RotationMatrix::aroundX(-fwobbleX));
                StoreRotation(node->m_kLocal.m_Rotate, rot * OriginalRotation);
            } else {
                rotated = false;
            }
        } else {
            rotated = false;
        }
        target->references.DecRefCount();
    }
    return rotated;
}
}   // namespace f4m_140fc8c20

// @f4 0x140fc8ec0
// Projectile::WobbleControl::CalcWobble   projectile.cpp:629
namespace f4m_140fc8ed0 {
extern const float DAT_1436e2478;
extern const float DAT_1436e2460;
extern const float DAT_1436e2490;
extern const float DAT_1436e24a8;
extern const float TWOPI;   // 2*pi

class Projectile;
struct NiMatrix3 { float entry[3][4]; };
class Projectile {
public:
    class WobbleControl {
    public:
        bool CalcWobble(float afPower, float& arfWobbleOut) const;
        NiMatrix3 OriginalRotation;   // 00
        uint32_t hProjectile;         // 30
        float fElapsedTime;           // 34
        uint64_t unk38;
    };
};

// src: PC_PDB_2019 0x140fc8ed0
bool Projectile::WobbleControl::CalcWobble(float afPower, float& arfWobbleOut) const {
    float fT;
    if (afPower > 0.0f)
        fT = fElapsedTime / (DAT_1436e2478 * afPower);
    else
        fT = 1.0f;
    float fAmp = (1.0f - fT) / (DAT_1436e2460 + fT) * (DAT_1436e2490 * afPower) * DAT_1436e2460;
    bool bWobble = fAmp > 0.0f;
    arfWobbleOut = bWobble ? sinf(fElapsedTime / DAT_1436e24a8 * TWOPI) * fAmp : 0.0f;
    return bWobble;
}
}   // namespace f4m_140fc8ed0

// @f4 0x140fc9110
// Projectile::Manager::~Manager   projectile.cpp:337
namespace f4m_140fc9120 {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
void BSTArray_dtor(void*) throw();
void BSTEventSource_dtor(void*) throw();
void BSClonePools_dtor(void*) throw();
void Projectile_FreeCachedCollisionShapes() throw();

extern void* DAT_1458d4bf0;
extern void* DAT_1458d32f0;

struct StoredArray_140fc9120 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_140fc9120() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Part_140fc9120 {
    unsigned char data[0x18];
    ~Part_140fc9120() throw() { BSTArray_dtor(this); }
};

struct Tail_140fc9120 {
    unsigned char data[0x10];
    ~Tail_140fc9120() throw() { BSTEventSource_dtor(this); }
};

struct Owner_140fc9120 {
    unsigned char pad[8];
    Part_140fc9120 a;               // 0x08
    Part_140fc9120 b;               // 0x20
    Part_140fc9120 c;               // 0x38
    unsigned char pad50[8];
    StoredArray_140fc9120 array;    // 0x58
    Tail_140fc9120 tail;            // 0x70

    void Projectile_Manager_dtor();
};

void Owner_140fc9120::Projectile_Manager_dtor()
{
    if (DAT_1458d4bf0) {
        BSClonePools_dtor(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
    Projectile_FreeCachedCollisionShapes();
    tail.~Tail_140fc9120();
    array.~StoredArray_140fc9120();
    c.~Part_140fc9120();
    b.~Part_140fc9120();
    a.~Part_140fc9120();
    DAT_1458d32f0 = 0;
}
}   // namespace f4m_140fc9120

// @f4 0x140fc91b0
// Projectile::Manager::IsProjectileCellAttached   projectile.cpp:345
namespace f4m_140fc91c0 {
struct Object;
struct Type1_0;
struct Type2_b8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xb8];
	Type2_b8* pb8;
};

struct Type2_b8
{
	char pad00[0x44];
	unsigned char u44;
};



unsigned char Projectile_Manager_IsProjectileCellAttached(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	Type2_b8* v1 = v0->pb8;
	if (v1)
	{
	if (v1->u44 == 8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140fc91c0

// @f4 0x140fc92e0
// Projectile::Manager::Update   projectile.cpp:411
namespace f4m_140fc92f0 {
struct Params { float value; float extra; void* p1; void* p2; };
void Projectile_Manager_Update(void*, Params*);
void Projectile_Manager_Update_2(void* self, float value) {
    Params p;
    p.value = value;
    p.extra = 0.0f;
    p.p1 = 0;
    p.p2 = 0;
    Projectile_Manager_Update(self, &p);
}
}   // namespace f4m_140fc92f0

// @f4 0x140fc96f0
// Projectile::Manager::AddWobbleControl   projectile.cpp:578
namespace f4m_140fc9700 {
struct Object_1427dad70 {
    char pad00[0x58];
    char member[1];  // 58
};
void BSTArray_Add(void* member, void* argument);

// Calls BSTArray_Add on the member at +0x58 when an argument is given.
void Projectile_Manager_AddWobbleControl(Object_1427dad70* object, void* argument)
{
    if (argument) {
        BSTArray_Add(object->member, argument);
    }
}
}   // namespace f4m_140fc9700

// @f4 0x140fc9710
// Projectile::Manager::RegisterForProjectileCreated   projectile.cpp:533
namespace f4m_140fc9720 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void BSTEventSource_RegisterSink_2(void*);

void Projectile_Manager_RegisterForProjectileCreated(Object* apArg1)
{
    BSTEventSource_RegisterSink_2(&apArg1->m70);
}
}   // namespace f4m_140fc9720

// @f4 0x140fc9720
// Projectile::Manager::UnregisterForProjectileCreated   projectile.cpp:539
namespace f4m_140fc9730 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void BSTEventSource_UnregisterSink_2(void*);

void Projectile_Manager_UnregisterForProjectileCreated(Object* apArg1)
{
    BSTEventSource_UnregisterSink_2(&apArg1->m70);
}
}   // namespace f4m_140fc9730

// @f4 0x140fc9890
// Projectile::Manager::DeleteProjectile   projectile.cpp:396
namespace f4m_140fc98a0 {
struct Mgr_140fc98a0;
struct Tmp_140fc98a0 { void* p; };

struct Obj_140fc98a0
{
    char pad00[0x14];
    uint32_t id;            // 0x14
    char pad18[0xb8 - 0x18];
    void* child;            // 0xb8
};

extern Mgr_140fc98a0* DAT_1458cf080;
extern void* TaskQueueInterface_pInstance;

bool TESDataHandler_IsFormIDCreated(Mgr_140fc98a0* mgr, uint32_t id);
bool TESObjectREFR_GetRefPersists(Obj_140fc98a0* obj);
void TESObjectCELL_RemoveReference(void* child, Obj_140fc98a0* obj);
void TaskQueueInterface_QueueSet3DNull(void* mgr, Obj_140fc98a0* obj);
void* TESObjectREFR_GetHandle(Obj_140fc98a0* obj, Tmp_140fc98a0* tmp);
void DeferredDeleter_Add(void* p);

void Projectile_Manager_DeleteProjectile(void* unused, Obj_140fc98a0* obj)
{
    if (TESDataHandler_IsFormIDCreated(DAT_1458cf080, obj->id) && !TESObjectREFR_GetRefPersists(obj))
    {
        if (obj->child)
            TESObjectCELL_RemoveReference(obj->child, obj);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, obj);
        Tmp_140fc98a0 tmp;
        DeferredDeleter_Add(TESObjectREFR_GetHandle(obj, &tmp));
    }
}
}   // namespace f4m_140fc98a0

// @f4 0x140fc9900
// Projectile::KillAllFunctor::operator()   projectile.cpp:5139
namespace f4m_140fc9910 {
void Projectile_Kill(void* ptr);

int32_t Projectile_KillAllFunctor_op_call(void* unused, const void** value)
{
    if (*value != nullptr)
        Projectile_Kill(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_140fc9910

// @f4 0x140fc9930
// operator==   projectile.cpp:688
namespace f4m_140fc9940 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool op_equals(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140fc9940

// @f4 0x140fca1f0
// Projectile::IsMissileProjectile   projectile.cpp:652
namespace f4m_140fca200 {
class BarrierProjectile;

bool Projectile_IsMissileProjectile(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fca200

// @f4 0x140fca200
// Projectile::IsGrenadeProjectile   projectile.cpp:653
namespace f4m_140fca210 {
class ArrowProjectile;

bool Projectile_IsGrenadeProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fca210

// @f4 0x140fca210
// Projectile::IsFlameProjectile   projectile.cpp:654
namespace f4m_140fca220 {
class ArrowProjectile;

bool Projectile_IsFlameProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fca220

// @f4 0x140fca220
// Projectile::IsBeamProjectile   projectile.cpp:655
namespace f4m_140fca230 {
class ArrowProjectile;

bool Projectile_IsBeamProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fca230

// @f4 0x140fca230
// Projectile::IsFogProjectile   projectile.cpp:656
namespace f4m_140fca240 {
class ArrowProjectile;

bool Projectile_IsFogProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fca240

// @f4 0x140fca240
// Projectile::IsBarrierProjectile   projectile.cpp:657
namespace f4m_140fca250 {
class ArrowProjectile;

bool Projectile_IsBarrierProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fca250

// @f4 0x140fcb5f0
// Projectile::Kill   projectile.cpp:971
namespace f4m_140fcb600 {
struct Node { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };
struct Inner { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };

void BSSoundHandle_ClearFollowedObject(void* p);
bool TESObjectREFR_HasAddonFlags(Node* n);
void TESObjectREFR_RemoveMasterParticleAddonNodes(Node* n);
bool TESDataHandler_IsFormIDCreated(void* mgr, uint32_t id);
extern void* DAT_1458cf080;

struct Obj
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void Func140(bool b);
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual Inner* Get460();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V580();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void Fin660();
    char pad[0x14 - 8];
    uint32_t id;
    char pad18[0x1b0 - 0x18];
    char sub[0xb0];
    uint64_t flags;
};

void Projectile_Kill(Obj* self)
{
    bool b = (self->flags >> 25) & 1;
    if (!b)
    {
        BSSoundHandle_ClearFollowedObject(self->sub);
        Inner* inner = self->Get460();
        if (inner)
        {
            Node* n = inner->Get20();
            if (n && TESObjectREFR_HasAddonFlags(n))
                TESObjectREFR_RemoveMasterParticleAddonNodes(n);
        }
        self->Func140(true);
        if (!TESDataHandler_IsFormIDCreated(DAT_1458cf080, self->id))
            self->V580();
        self->flags |= 0x2000000;
        self->Fin660();
    }
}
}   // namespace f4m_140fcb600

// @f4 0x140fcb6b0
// Projectile::OnKill   projectile.cpp:992
namespace f4m_140fcb6c0 {
class ArrowProjectile;

// src: RTTI (slot 204 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnKill(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcb6c0

// @f4 0x140fcbe80
// Projectile::MoveHavok   projectile.cpp:4670
namespace f4m_140fcbe90 {
class ArrowProjectile;

// src: RTTI (slot 171 of ArrowProjectile's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_MoveHavok(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcbe90

// @f4 0x140fcbe90
// Projectile::DetachHavok   projectile.cpp:1800
namespace f4m_140fcbea0 {
struct Object;
class Type1_170;

struct Object
{
	char pad00[0x170];
	Type1_170* p170;
	unsigned __int64 u178;
};

class Type1_170
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
};

void Projectile_DropRef();
void TESObjectREFR_DetachHavok(Object*, unsigned __int64);

void Projectile_DetachHavok(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->p170)
	{
	if (apThis->u178)
	{
	Projectile_DropRef();
	}
	}
	Type1_170* v0 = apThis->p170;
	if (v0)
	{
	v0->V47();
	}
	TESObjectREFR_DetachHavok(apThis, auiArg1);
}
}   // namespace f4m_140fcbea0

// @f4 0x140fcc0f0
// Projectile::IsProjectile   projectile.cpp:659
namespace f4m_140fcc100 {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile(ArrowProjectile* self)
{
    return self;
}
}   // namespace f4m_140fcc100

// @f4 0x140fcc100
// Projectile::IsProjectile   projectile.cpp:660
namespace f4m_140fcc110 {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile_2(ArrowProjectile* self)
{
    return self;
}
}   // namespace f4m_140fcc110

// @f4 0x140fcc110
// Projectile::OnAddCellPerformQueueReference   projectile.cpp:5326
namespace f4m_140fcc120 {
class ArrowProjectile;

bool Projectile_OnAddCellPerformQueueReference(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcc120

// @f4 0x140fcc120
// Projectile::GetAllowPromoteToPersistent   projectile.cpp:5320
namespace f4m_140fcc130 {
class ArrowProjectile;

bool Projectile_GetAllowPromoteToPersistent(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcc130

// @f4 0x140fcc130
// Projectile::HasKeyword   projectile.cpp:1000
namespace f4m_140fcc140 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(uint32_t value, void* pointer);
};

struct Node
{
    uint8_t unknown000[0x80];
    Interface unknown080;
};

struct Object
{
    uint8_t unknown000[0x178];
    Node* unknown178;
};

bool Projectile_HasKeyword(Object* object, uint32_t value)
{
    Node* node = object->unknown178;
    if (node != NULL && node->unknown080.unknown008(value, NULL))
        return true;
    return false;
}
}   // namespace f4m_140fcc140

// @f4 0x140fcc170
// Projectile::GetTESModel   projectile.cpp:5833
namespace f4m_140fcc180 {
struct Object;
class Type1_178;

struct Object
{
	char pad00[0x178];
	Type1_178* p178;
};

class Type1_178
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
};

void TESObjectREFR_GetTESModel(Object*);

void Projectile_GetTESModel(Object* apThis)
{
	Type1_178* v0 = apThis->p178;
	if (v0)
	{
	v0->V144();
	return;
	}
	TESObjectREFR_GetTESModel(apThis);
}
}   // namespace f4m_140fcc180

// @f4 0x140fcc1a0
// Projectile::HavokDetached   projectile.cpp:1816
namespace f4m_140fcc1b0 {
__int64 TESObjectCELL_GetbhkWorld(__int64);
unsigned char bhkWorld_IsBodyAdded(__int64, int);
__int64 bhkNPCollisionObject_GetBody(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);

unsigned char Projectile_HavokDetached(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value = *(__int64*)((char*)obj + 0x170);
    if (value != 0) {
        if (*(__int64*)((char*)obj + 0xb8) != 0) {
            bhkNPCollisionObject_GetBodyId(value, (__int64)&value2);
            if ((int)value2 != 2147483647) {
                value3 = bhkNPCollisionObject_GetBody(*(__int64*)((char*)obj + 0x170));
            } else {
                value3 = 0;
            }
            value4 = TESObjectCELL_GetbhkWorld(*(__int64*)((char*)obj + 0xb8));
            value5 = value4;
            if (value3 != 0) {
                if (value4 != 0) {
                    value4 = bhkWorld_IsBodyAdded(value5, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(*(__int64*)((char*)obj + 0x170), (__int64)&value6));
                    if ((unsigned char)value4 == 0) goto done;
                }
                return 0;
            }
            done:
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_140fcc1b0

// @f4 0x140fcc260
// Projectile::Process3D   projectile.cpp:658
namespace f4m_140fcc270 {
class BarrierProjectile;

// src: RTTI (slot 205 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Process3D(BarrierProjectile* object)
{
}
}   // namespace f4m_140fcc270

// @f4 0x140fcc270
// Projectile::PostLoad3D   projectile.cpp:5309
namespace f4m_140fcc280 {
class NiPoint4
{
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o)
    {
        x = o.x; y = o.y; z = o.z; w = o.w;
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    __declspec(noalias) void FromEulerAnglesZXY(float fZ, float fX, float fY);
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3  m_Translate;
    float     m_fScale;
};

class NiAVObject
{
public:
    uint8_t     pad00[0x30];
    NiTransform m_kLocal;
};

class BGSExplosion;
class TESBoundObject
{
public:
    uint8_t       pad00[0xe8];
    BGSExplosion* pExplosion;
};

struct OBJ_REFR
{
    NiPoint3        Angle;
    uint32_t        pad0C;
    NiPoint3        Location;
    uint32_t        pad1C;
    TESBoundObject* pObjectReference;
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
    virtual void Vf141();
    virtual void Vf142();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146();
    virtual void Vf147();
    virtual void Vf148();
    virtual void Vf149();
    virtual void Vf150();
    virtual void Vf151();
    virtual void Vf152();
    virtual void Vf153();
    virtual void Vf154();
    virtual void Vf155();
    virtual void Vf156();
    virtual void Vf157();
    virtual void Vf158();
    virtual void Vf159();
    virtual void Vf160();
    virtual void Vf161();
    virtual void Vf162();
    virtual void Vf163();
    virtual void Vf164();
    virtual void Vf165();
    virtual void Vf166();
    virtual void Vf167();
    virtual void Vf168();
    virtual void Vf169();
    virtual void Vf170();
    virtual void Vf171();
    virtual void Vf172();
    virtual void Vf173();
    virtual void Vf174();
    virtual void Vf175();
    virtual void Vf176();
    virtual void Vf177();
    virtual void Vf178();
    virtual void Vf179();
    virtual void Vf180();
    virtual void Vf181();
    virtual void Vf182();
    virtual void Vf183();
    virtual void Vf184();
    virtual void Vf185();
    virtual void Vf186();
    virtual void Vf187();
    virtual void Vf188();
    virtual void Vf189();
    virtual void Vf190();
    virtual void Vf191();
    virtual void Vf192();
    virtual void Vf193();
    virtual void Vf194();
    virtual void Vf195();
    virtual void Vf196();
    virtual void Vf197();
    virtual void Vf198();
    virtual void Vf199();
    virtual void Vf200();
    virtual void Vf201();
    virtual void Vf202();
    virtual void Vf203();
    virtual void Vf204();
    virtual void Vf205();
    virtual void Vf206();
    virtual void Vf207();
    virtual void Vf208();
    virtual void Vf209();
    virtual void Vf210();
    virtual void Vf211();
    virtual void Vf212();
    virtual void Vf213();
    virtual void Vf214();
    virtual void Vf215();
    virtual bool IsExplosionUpdatable() const;   // 0x6c0

    uint8_t  pad08[0xc0 - 8];
    OBJ_REFR data;
};

class Projectile : public TESObjectREFR
{
public:
    void PostLoad3D(NiAVObject* ap3D);

    uint8_t       padE8[0x1c0 - 0xe8];
    BGSExplosion* pExplosion;
};

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

// src: PC_PDB_2019 0x140fcc280
void Projectile::PostLoad3D(NiAVObject* ap3D)
{
    if (IsExplosionUpdatable())
        pExplosion = data.pObjectReference->pExplosion;
    NiAVObject* p3D = ap3D ? ap3D : Get3D();
    if (!p3D)
        return;
    p3D->m_kLocal.m_Translate = data.Location;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    p3D->m_kLocal.m_Rotate = kRotate;
}
}   // namespace f4m_140fcc280

// @f4 0x140fcd320
// Projectile::UpdateInstant   projectile.cpp:1857
namespace f4m_140fcd330 {
struct Vtable_140fcd330 {
    void* pad0[219];
    void (*unk6d8)(void* self);
};

struct Object_140fcd330 {
    Vtable_140fcd330* vtable;
    uint8_t pad1[0x258];
    uint8_t flag;
};

void Projectile_UpdateInstant(Object_140fcd330* self) {
    if (self->flag & 1)
        self->vtable->unk6d8(self);
}
}   // namespace f4m_140fcd330

// @f4 0x140fcd490
// Projectile::Update3D   projectile.cpp:1948
namespace f4m_140fcd4a0 {
class NiCamera;

// Gamebryo's update parameters.  src: PC_PDB_2019 (class key); field names from the modding community
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                          // 0x00
    NiCamera* pCamera;                    // 0x08
    unsigned int uiFlags;                 // 0x10
    unsigned int uiRenderObjects;         // 0x14
    unsigned int uiFadeNodeDepth;         // 0x18
};

// src: PC_PDB_2019 (class key); only what this function needs
class NiAVObject {
public:
    void Update(NiUpdateData& arData);                                                    // 0x141ba3be0
    void UpdateSelected(NiUpdateData& arData);                                            // 0x141ba3c40
};

NiCamera* Main_WorldRootCamera();                                                                // Main::MenuRootCamera

namespace CELLJobs {
    // src: PC_PDB_2019 (class key); only what this function needs
    struct AnimatedRefJobData {
        char acUnknown[0x10];
        unsigned int uiUpdateFlags;       // 0x10
        bool bSelectedOnly;               // 0x14 (reasoned)
    };
}

extern float fCellAppTime;       // the current update time

// src: RTTI; the slots after TESForm's are placeholders up to Get3D (slot 140, +0x460)
class Projectile : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
};

// src: PC_PDB_2019 0x140fcd4a0
void Projectile::Update3D(CELLJobs::AnimatedRefJobData& arData)
{
    NiAVObject* p3D = Get3D();
    if (p3D) {
        if (arData.bSelectedOnly) {
            NiUpdateData updatedata(fCellAppTime, 0x203);
            p3D->UpdateSelected(updatedata);
            arData.uiUpdateFlags = updatedata.uiFlags & 0x30000;
        } else {
            NiUpdateData updatedata(fCellAppTime, 0x201);
            updatedata.pCamera = Main_WorldRootCamera();
            p3D->Update(updatedata);
        }
    }
}
}   // namespace f4m_140fcd4a0

// @f4 0x140fcd530
// Projectile::Reset   projectile.cpp:5839
namespace f4m_140fcd540 {
struct Obj { uint8_t unknown0[0x230]; uint32_t f230; uint8_t unknown234[0x2c]; uint64_t f260; };
// Clears the flag bits and resets the limit field.
void Projectile_Reset(Obj* self)
{
    self->f260 &= 0xfffffffffdfffdffULL;
    self->f230 = 0x7f7fffff;
}
}   // namespace f4m_140fcd540

// @f4 0x140fcd550
// Projectile::IsMine   projectile.cpp:661
namespace f4m_140fcd560 {
class ArrowProjectile;

bool Projectile_IsMine(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcd560

// @f4 0x140fcd560
// Projectile::Load   projectile.cpp:1283
namespace f4m_140fcd570 {
void TESObjectREFR_Load();

void Projectile_Load(void)
{
    TESObjectREFR_Load();
    return;
}
}   // namespace f4m_140fcd570

// @f4 0x140fcdf00
// Projectile::InitLoadGame   projectile.cpp:4424
namespace f4m_140fcdf10 {
struct Object;
struct Type1_f0;

struct Object
{
	char pad00[0xf0];
	Type1_f0* pf0;
	char padf8[0xd0];
	unsigned __int64 u1c8;
	char pad1d0[0x8];
	unsigned __int64 u1d8;
};

struct Type1_f0
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned __int64 TESObjectREFR_InitLoadGame(Object*);
unsigned __int64 MagicItem_GetAVEffect(unsigned __int64);

void Projectile_InitLoadGame(Object* apThis)
{
	Type1_f0* v0 = apThis->pf0;
	if (v0)
	{
	v0->u20 = v0->u20 & 0xfffe;
	}
	unsigned __int64 r0 = TESObjectREFR_InitLoadGame(apThis);
	unsigned __int64 v1 = apThis->u1c8;
	if (v1)
	{
	unsigned __int64 r1 = MagicItem_GetAVEffect(v1);
	unsigned __int64 v2 = r1;
	apThis->u1d8 = v2;
	return;
	}
	unsigned __int64 v3 = r0;
	apThis->u1d8 = 0;
}
}   // namespace f4m_140fcdf10

// @f4 0x140fcdf60
// Projectile::FinishLoadGame   projectile.cpp:4437
namespace f4m_140fcdf70 {
struct Entry_140fcdf70 { char pad[0x60]; };
struct Manager_140fcdf70;

class Projectile;
void TESObjectREFR_FinishLoadGame(Projectile* self, void* arg);
void Projectile_ImpactData_FinishLoadGame(Entry_140fcdf70* entry, void* arg);
bool Projectile_Manager_ContainsProjectile(Manager_140fcdf70* mgr, Projectile* p);
void Projectile_Manager_Add(Manager_140fcdf70* mgr, Projectile* p);
extern Manager_140fcdf70* DAT_1458d32f0;

class Projectile
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void Projectile_FinishLoadGame(void* arg);
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* Slot140();

    char pad08[0x110 - 0x08];
    Entry_140fcdf70* entries;   // 0x110
    char pad118[8];
    uint32_t count;             // 0x120
    char pad124[0x260 - 0x124];
    uint64_t flags;             // 0x260
    Entry_140fcdf70* begin() const { return count == 0 ? 0 : entries; }
    Entry_140fcdf70* end() const { return count == 0 ? 0 : entries + count; }
    bool IsBit16() const { return (flags >> 16) & 1; }
};

void Projectile::Projectile_FinishLoadGame(void* arg)
{
    TESObjectREFR_FinishLoadGame(this, arg);
    Entry_140fcdf70* it = begin();
    Entry_140fcdf70* last = end();
    for (; it != last; ++it)
        Projectile_ImpactData_FinishLoadGame(it, arg);
    if (!Slot140())
        flags &= ~0x100ull;
    if (!IsBit16()) {
        Manager_140fcdf70* mgr = DAT_1458d32f0;
        if (!Projectile_Manager_ContainsProjectile(mgr, this))
            Projectile_Manager_Add(mgr, this);
    }
}
}   // namespace f4m_140fcdf70

// @f4 0x140fce270
// Projectile::GetProjectileBase   projectile.cpp:5798
namespace f4m_140fce280 {
// Projectile_GetProjectileBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetProjectileBase(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace f4m_140fce280

// @f4 0x140fce5d0
// Projectile::GetTotalDamage   projectile.cpp:5554
namespace f4m_140fce5e0 {
class TESDamageType;

struct DamageTypeEntry_140fce5e0 {
    TESDamageType* type;
    uint32_t amount;
    uint32_t unk0c;
};

template <class T>
class BSTArray_140fce5e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct Iterator {
        T* ptr;
        Iterator(T* p) : ptr(p) {}
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };
    Iterator begin() const { T* p = 0; if (size) p = (T*)data; return Iterator(p); }
    Iterator end() const { T* p = 0; if (size) p = (T*)data + size; return Iterator(p); }
};

struct TBO_InstanceData_140fce5e0 {
    uint64_t unk00[22];
    BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>* pDamageTypes;
};

class TESObjectWEAP_140fce5e0 {
public:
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
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual TBO_InstanceData_140fce5e0* GetBaseInstanceData() const;
};

struct WeaponSource_140fce5e0 {
    TESObjectWEAP_140fce5e0* weapon;
    TBO_InstanceData_140fce5e0* instanceData;
};

class Projectile {
public:
    uint64_t unk00[67];
    float fPower;
    uint32_t unk21c;
    uint64_t unk220;
    float fDamage;
    uint32_t unk22c;
    uint64_t unk230;
    WeaponSource_140fce5e0 WeaponSource;

    float GetTotalDamage() const;
};

// src: PC_PDB_2019 0x140fce5e0
float Projectile::GetTotalDamage() const
{
    TBO_InstanceData_140fce5e0* instanceData = WeaponSource.instanceData;
    float total = fDamage;
    if (!instanceData) {
        TESObjectWEAP_140fce5e0* weapon = WeaponSource.weapon;
        if (weapon) {
            instanceData = weapon->GetBaseInstanceData();
        }
    }
    if (instanceData) {
        BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>* damageTypes = instanceData->pDamageTypes;
        if (damageTypes) {
            BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>::Iterator it = damageTypes->begin();
            BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>::Iterator end = damageTypes->end();
            for (; it != end; ++it) {
                total += (float)it->amount;
            }
        }
    }
    return total * fPower;
}
}   // namespace f4m_140fce5e0

// @f4 0x140fce7c0
// Projectile::GetSpeed   projectile.cpp:964
namespace f4m_140fce7d0 {
struct ScaleSource_140fce7d0
{
    uint8_t unk00[0xc8];     
    float scale;             
};

struct ScaledObject_140fce7d0
{
    void** vtable;           
    uint8_t unk08[0xe0 - 0x08];  
    ScaleSource_140fce7d0* source;     
    uint8_t unkE8[0x21c - 0xe8]; 
    float multiplier;        
};

float Projectile_GetSpeed(ScaledObject_140fce7d0* object)
{
    float sourceScale = object->source->scale;
    typedef float (*GetBaseScaleFn)(ScaledObject_140fce7d0*);
    float baseScale = ((GetBaseScaleFn)object->vtable[0x6a0 / sizeof(void*)])(object);
    return baseScale * sourceScale * object->multiplier;
}
}   // namespace f4m_140fce7d0

// @f4 0x140fce810
// Projectile::GetPowerSpeedMult   projectile.cpp:662
namespace f4m_140fce820 {
// The speed multiplier a projectile's power gives: a spell's projectile always flies at full speed (1.0), any other
// takes its power.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class MagicItem;

// Private stand-in until include/ has the type; fields after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float Projectile_GetPowerSpeedMult() const;

    unsigned char unknown008[0x1C0];
    MagicItem* spell;
    unsigned char unknown1D0[0x48];
    float power;
};

float Projectile::Projectile_GetPowerSpeedMult() const
{
    if (spell)
        return 1.0f;
    return power;
}
}   // namespace f4m_140fce820

// @f4 0x140fce840
// Projectile::GetWeaponSpeedMult   projectile.cpp:663
namespace f4m_140fce850 {
extern "C" float DAT_142c48d60;

// src: reasoned - getter for a global float
float Projectile_GetWeaponSpeedMult()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140fce850

// @f4 0x140fce850
// Projectile::SetCollisionController   projectile.cpp:641
namespace f4m_140fce860 {
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;
    
    void* unk168;
    void* next; 
};

extern "C" void FUN_140fce860_VirtualMethod(RefCountedObject* self);

extern "C" void Projectile_SetCollisionController(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject**)((uint8_t*)self + 0x170);

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}
}   // namespace f4m_140fce860

// @f4 0x140fce890
// Projectile::QCollisionController   projectile.cpp:647
namespace f4m_140fce8a0 {
// Projectile_QCollisionController: qword field getter at far offset 0x170.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_QCollisionController(void* self) { return *(long long*)((char*)self + 0x170); }
}   // namespace f4m_140fce8a0

// @f4 0x140fce8a0
// Projectile::SetActorCause   projectile.cpp:664
namespace f4m_140fce8b0 {
// Sets the projectile's actor cause: takes a reference to the new cause, stores it and releases the old one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActorCause); the reference count is named in our own words
class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void ActorCause_DecRefCount();   // releases a reference

    unsigned char unknown000[0x14];
    long refCount;   // 014
};

// src: RTTI (Projectile); actorCause after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();
    void Projectile_SetActorCause(ActorCause* cause);   // Projectile's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)

    unsigned char unknown008[0x198];
    ActorCause* actorCause;   // 1A0
};

void Projectile::Projectile_SetActorCause(ActorCause* cause)
{
    ActorCause* previous = actorCause;
    if (previous != cause)
    {
        if (cause)
            cause->IncRefCount();
        actorCause = cause;
        if (previous)
            previous->ActorCause_DecRefCount();
    }
}
}   // namespace f4m_140fce8b0

// @f4 0x140fce8d0
// Projectile::GetActorCause   projectile.cpp:665
namespace f4m_140fce8e0 {
// Projectile_GetActorCause: qword field getter at far offset 0x1a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetActorCause(void* self) { return *(long long*)((char*)self + 0x1a0); }
}   // namespace f4m_140fce8e0

// @f4 0x140fce8e0
// Projectile::GetImpactData   projectile.cpp:4186
namespace f4m_140fce8f0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern const ObjectRefHandle BSUntypedPointerHandle_hNull;   // the invalid reference handle

class bhkNPCollisionObject;
class BGSMaterialType;
class NiNode;

// src: Gamebryo (NiPointer; only its layout is needed here)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes; GetHandle)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();

    char cReferenceData[0x110];
};

// src: PC_PDB_2019 (Projectile, 624 bytes: ImpactsA at 0x110; Projectile::ImpactData, 96 bytes)
class Projectile : public TESObjectREFR
{
public:
    struct ImpactData
    {
        NiPoint3 kLocation;                       // 0x00
        NiPoint3 kNormal;                         // 0x0c
        uint64_t hImpactDecalQuery;               // 0x18 bhkCollisionQueryResultHandle
        ObjectRefHandle hCollidee;                // 0x20
        NiPointer<bhkNPCollisionObject> spColObj; // 0x28
        BGSMaterialType* pMaterialType;           // 0x30
        int eDamageLimb;                          // 0x38 BGSBodyPartDefs::LIMB_ENUM
        int eCollisionLayer;                      // 0x3c COL_LAYER
        NiPointer<NiNode> spClosestBone;          // 0x40
        int eResultOverride;                      // 0x48 ImpactResult
        float fDecalSize;                         // 0x4c
        unsigned int iCollisionShapeKey;          // 0x50
        char cImpactData[0x60 - 0x54];
    };

    ImpactData* GetImpactData(TESObjectREFR* apRef);

    BSTArray<ImpactData> ImpactsA;   // 0x110
};

// The impact recorded against a reference (the one this projectile hit), or null.
// src: PC_PDB_2019 0x140fce8f0
Projectile::ImpactData* Projectile::GetImpactData(TESObjectREFR* apRef)
{
    const ObjectRefHandle hRef = apRef ? ObjectRefHandle(apRef->GetHandle()) : BSUntypedPointerHandle_hNull;
    const BSTArray<ImpactData>& rImpacts = ImpactsA;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < rImpacts.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (rImpacts[i].hCollidee == hRef)
            uiIndex = i;
    }
    return uiIndex != (uint32_t)-1 ? &ImpactsA[uiIndex] : 0;
}
}   // namespace f4m_140fce8f0

// @f4 0x140fce980
// Projectile::GetStopMainSoundAfterImpact   projectile.cpp:5364
namespace f4m_140fce990 {
class BarrierProjectile;

bool Projectile_GetStopMainSoundAfterImpact(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fce990

// @f4 0x140fce990
// Projectile::AttachLight   projectile.cpp:4143
namespace f4m_140fce9a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject;
class BSLight;
template <class T> class NiPointer;

class NiLight
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0xd0];
    TESObjectLIGH* pLight;          // 0xd0
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();    // 0x460

    bool IsDeleted() const { return (flags >> 5) & 1; }

    char pad08[8];
    uint32_t flags;                 // 0x10
};

class Projectile : public TESObjectREFR
{
public:
    void AttachLight();

    char pad18[0xe0 - 0x18];
    TESBoundObject* pBaseObject;    // 0xe0
    char padE8[0x198 - 0xe8];
    NiLight* spLight;               // 0x198
};

// src: PC_PDB_2019 0x140fce9a0
void Projectile::AttachLight()
{
    if (Get3D())
    {
        TESObjectLIGH* light = pBaseObject->pLight;
        if (light && !IsDeleted())
        {
            NiLight* newLight = light->GenDynamic(this, Get3D(), true, false, false, 0, 0.0f, false);
            NiLight* old = spLight;
            if (old != newLight)
            {
                if (newLight)
                    _InterlockedIncrement(&newLight->refCount);
                spLight = newLight;
                if (old && AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fce9a0

// @f4 0x140fceaa0
// Projectile::DetachLight   projectile.cpp:4155
namespace f4m_140fceab0 {
uint64_t ShadowSceneNode_RemoveLight(uint64_t, uint64_t);
class DispatchInterface140fceab0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void Projectile_DetachLight(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140fceab0_46*>(value4)->Invoke();
    return;
}
}   // namespace f4m_140fceab0

// @f4 0x140fceb00
// Projectile::TurnOffTracer   projectile.cpp:5096
namespace f4m_140fceb10 {
// Stand-in for the flag-bearing object with virtual dispatch at slot 0x668.
class FlagOwner {
public:
    virtual void vm000();
    virtual void vm001();
    virtual void vm002();
    virtual void vm003();
    virtual void vm004();
    virtual void vm005();
    virtual void vm006();
    virtual void vm007();
    virtual void vm008();
    virtual void vm009();
    virtual void vm010();
    virtual void vm011();
    virtual void vm012();
    virtual void vm013();
    virtual void vm014();
    virtual void vm015();
    virtual void vm016();
    virtual void vm017();
    virtual void vm018();
    virtual void vm019();
    virtual void vm020();
    virtual void vm021();
    virtual void vm022();
    virtual void vm023();
    virtual void vm024();
    virtual void vm025();
    virtual void vm026();
    virtual void vm027();
    virtual void vm028();
    virtual void vm029();
    virtual void vm030();
    virtual void vm031();
    virtual void vm032();
    virtual void vm033();
    virtual void vm034();
    virtual void vm035();
    virtual void vm036();
    virtual void vm037();
    virtual void vm038();
    virtual void vm039();
    virtual void vm040();
    virtual void vm041();
    virtual void vm042();
    virtual void vm043();
    virtual void vm044();
    virtual void vm045();
    virtual void vm046();
    virtual void vm047();
    virtual void vm048();
    virtual void vm049();
    virtual void vm050();
    virtual void vm051();
    virtual void vm052();
    virtual void vm053();
    virtual void vm054();
    virtual void vm055();
    virtual void vm056();
    virtual void vm057();
    virtual void vm058();
    virtual void vm059();
    virtual void vm060();
    virtual void vm061();
    virtual void vm062();
    virtual void vm063();
    virtual void vm064();
    virtual void vm065();
    virtual void vm066();
    virtual void vm067();
    virtual void vm068();
    virtual void vm069();
    virtual void vm070();
    virtual void vm071();
    virtual void vm072();
    virtual void vm073();
    virtual void vm074();
    virtual void vm075();
    virtual void vm076();
    virtual void vm077();
    virtual void vm078();
    virtual void vm079();
    virtual void vm080();
    virtual void vm081();
    virtual void vm082();
    virtual void vm083();
    virtual void vm084();
    virtual void vm085();
    virtual void vm086();
    virtual void vm087();
    virtual void vm088();
    virtual void vm089();
    virtual void vm090();
    virtual void vm091();
    virtual void vm092();
    virtual void vm093();
    virtual void vm094();
    virtual void vm095();
    virtual void vm096();
    virtual void vm097();
    virtual void vm098();
    virtual void vm099();
    virtual void vm100();
    virtual void vm101();
    virtual void vm102();
    virtual void vm103();
    virtual void vm104();
    virtual void vm105();
    virtual void vm106();
    virtual void vm107();
    virtual void vm108();
    virtual void vm109();
    virtual void vm110();
    virtual void vm111();
    virtual void vm112();
    virtual void vm113();
    virtual void vm114();
    virtual void vm115();
    virtual void vm116();
    virtual void vm117();
    virtual void vm118();
    virtual void vm119();
    virtual void vm120();
    virtual void vm121();
    virtual void vm122();
    virtual void vm123();
    virtual void vm124();
    virtual void vm125();
    virtual void vm126();
    virtual void vm127();
    virtual void vm128();
    virtual void vm129();
    virtual void vm130();
    virtual void vm131();
    virtual void vm132();
    virtual void vm133();
    virtual void vm134();
    virtual void vm135();
    virtual void vm136();
    virtual void vm137();
    virtual void vm138();
    virtual void vm139();
    virtual void vm140();
    virtual void vm141();
    virtual void vm142();
    virtual void vm143();
    virtual void vm144();
    virtual void vm145();
    virtual void vm146();
    virtual void vm147();
    virtual void vm148();
    virtual void vm149();
    virtual void vm150();
    virtual void vm151();
    virtual void vm152();
    virtual void vm153();
    virtual void vm154();
    virtual void vm155();
    virtual void vm156();
    virtual void vm157();
    virtual void vm158();
    virtual void vm159();
    virtual void vm160();
    virtual void vm161();
    virtual void vm162();
    virtual void vm163();
    virtual void vm164();
    virtual void vm165();
    virtual void vm166();
    virtual void vm167();
    virtual void vm168();
    virtual void vm169();
    virtual void vm170();
    virtual void vm171();
    virtual void vm172();
    virtual void vm173();
    virtual void vm174();
    virtual void vm175();
    virtual void vm176();
    virtual void vm177();
    virtual void vm178();
    virtual void vm179();
    virtual void vm180();
    virtual void vm181();
    virtual void vm182();
    virtual void vm183();
    virtual void vm184();
    virtual void vm185();
    virtual void vm186();
    virtual void vm187();
    virtual void vm188();
    virtual void vm189();
    virtual void vm190();
    virtual void vm191();
    virtual void vm192();
    virtual void vm193();
    virtual void vm194();
    virtual void vm195();
    virtual void vm196();
    virtual void vm197();
    virtual void vm198();
    virtual void vm199();
    virtual void vm200();
    virtual void vm201();
    virtual void vm202();
    virtual void vm203();
    virtual void vm204();
    virtual void vm205();
    unsigned char reserved[600];
    unsigned long long flags;
};

// Clears the flag bit tested by the low-byte nibble and forwards through the virtual slot.
void Projectile_TurnOffTracer(FlagOwner* self)
{
    unsigned long long f = self->flags;
    unsigned char c = static_cast<unsigned char>(f >> 4);
    if ((c & 1) != 0) {
        self->flags = f & ~0x10ULL;
        self->vm205();
    }
}
}   // namespace f4m_140fceb10

// @f4 0x140fceb30
// Projectile::TurnOffParticles   projectile.cpp:5107
namespace f4m_140fceb40 {
struct Inner_140fceb40;

struct Outer_140fceb40
{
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
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual Inner_140fceb40* unk460(); 
};

struct Inner_140fceb40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Inner_140fceb40* unk20();
};

bool TESObjectREFR_HasAddonFlags(Inner_140fceb40* object);
void TESObjectREFR_DetachAddonNodes(Inner_140fceb40* object);
void TESObjectREFR_RemoveMasterParticleAddonNodes(Inner_140fceb40* object);

void Projectile_TurnOffParticles(Outer_140fceb40* owner, bool flag)
{
    Inner_140fceb40* outer = owner->unk460();
    if (outer)
    {
        Inner_140fceb40* inner = outer->unk20();
        if (inner && TESObjectREFR_HasAddonFlags(inner))
        {
            if (flag)
                TESObjectREFR_DetachAddonNodes(inner);
            else
                TESObjectREFR_RemoveMasterParticleAddonNodes(inner);
        }
    }
}
}   // namespace f4m_140fceb40

// @f4 0x140fceba0
// Projectile::ReportHavokDeactivation   projectile.cpp:666
namespace f4m_140fcebb0 {
class ArrowProjectile;

// src: RTTI (slot 214 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_ReportHavokDeactivation(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcebb0

// @f4 0x140fcebb0
// Projectile::TurnOff   projectile.cpp:4226
namespace f4m_140fcebc0 {
struct Data_140fcebc0 {
	uint8_t unk00[0xc0];
	uint32_t flags; // c0
	uint8_t unkc4[0x4c];
	void* target;   // 110
};

struct Object_140fcebc0 {
	uint8_t unk000[0xd0];
	uint8_t unkd0[0x10];
	Data_140fcebc0* data; // e0
	uint8_t unke8[0xd0];
	uint8_t unk1b8[0xa8];
	uint64_t state;       // 260
};

extern void* TESObjectREFR_pPlayerRefr;

void BSSoundHandle_Stop(void* member);
void BGSAudio_PlayOneShot(void* target, uint32_t a, void* b, uint32_t c);
void TESObjectREFR_SetOwner(Object_140fcebc0* object, uint32_t arg);
void MineDisarmed_NotifyOfMineDisarmed();

bool Projectile_TurnOff(Object_140fcebc0* self, void* other, uint8_t skip)
{
	uint8_t deathBit = (uint8_t)(self->data->flags >> 5);
	uint8_t stateBit = (uint8_t)(self->state >> 9);
	if ((deathBit & 1) && !(stateBit & 1)) {
		BSSoundHandle_Stop(self->unk1b8);
		if (!skip) {
			void* target = self->data->target;
			if (target)
				BGSAudio_PlayOneShot(target, 0, self->unkd0, 0);
		}
		self->state |= 0x200;
		TESObjectREFR_SetOwner(self, 0);
		if (other && other == TESObjectREFR_pPlayerRefr)
			MineDisarmed_NotifyOfMineDisarmed();
		return true;
	}
	return false;
}
}   // namespace f4m_140fcebc0

// @f4 0x140fcec80
// Projectile::IsEditorCreated   projectile.cpp:5147
namespace f4m_140fcec90 {
extern uint64_t DAT_1458cf080;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Projectile_IsEditorCreated(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fcec90

// @f4 0x140fcecb0
// Projectile::IsPermanent   projectile.cpp:5153
namespace f4m_140fcecc0 {
// True when the projectile's form ID is not one the data handler hands out for temporary forms.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return DAT_1458cf080; }   // src: CommonLibF4 TESDataHandler.h
    bool TESDataHandler_IsFormIDCreated(uint32_t formID);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    bool Projectile_IsPermanent() const;

    unsigned char unknown000[0x14];
    uint32_t formID;                     // src: CommonLibF4 TESForms.h
};

bool Projectile::Projectile_IsPermanent() const
{
    return !TESDataHandler::GetSingleton()->TESDataHandler_IsFormIDCreated(formID);
}
}   // namespace f4m_140fcecc0

// @f4 0x140fcece0
// Projectile::GetConeEndpoints   projectile.cpp:4201
namespace f4m_140fcecf0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator*(float afScale) const { return NiPoint3(x * afScale, y * afScale, z * afScale); }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    float x, y, z;
};

extern const float TWOPI;

class Projectile {
public:
    static void GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset);
};

// src: PC_PDB_2019 0x140fcecf0
void Projectile::GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset) {
    for (int i = 0; i < aiNumPoints; ++i) {
        float fStep = 1.0f / aiNumPoints;
        float fAngle = i * fStep * TWOPI + afAngleOffset;
        float fPitch = sinf(fAngle) * afSpread + afLooking;
        float fYaw = cosf(fAngle) * afSpread + afHeading;
        float fCosPitch = cosf(fPitch);
        NiPoint3 kDirection(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, -sinf(fPitch));
        NiPoint3 kPoint = kDirection * afRange + arOrigin;
        apPoints[i].x = kPoint.x;
        apPoints[i].y = kPoint.y;
        apPoints[i].z = kPoint.z;
    }
}
}   // namespace f4m_140fcecf0

// @f4 0x140fceeb0
// Projectile::GetGravity   projectile.cpp:4846
namespace f4m_140fceec0 {
// The projectile's gravity: 1 when bit 17 of its base object's flags is set, otherwise the base object's gravity.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BGSProjectileData after CommonLibF4 TESBoundObjects.h, with a bit test of our own.
struct BGSProjectileData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 00
    float gravity;    // 04
};

// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI (BGSProjectile); data after CommonLibF4 TESBoundObjects.h
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;   // 0C0
};

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

// src: RTTI (Projectile)
class Projectile : public TESObjectREFR
{
public:
    float Projectile_GetGravity() const;   // Projectile's GetGravity (src: CommonLibF4 Projectiles.h, slot D9)
};

float Projectile::Projectile_GetGravity() const
{
    BGSProjectile* projectile = static_cast<BGSProjectile*>(objectReference);
    if (projectile->data.IsFlagSet(17))
        return 1.0f;
    return projectile->data.gravity;
}
}   // namespace f4m_140fceec0

// @f4 0x140fceee0
// Projectile::PickSceneGraph   projectile.cpp:4504
namespace f4m_140fceef0 {
struct SceneNode;

struct VisitContext {
    bool* force;
    SceneNode* node;
    bool* changed;
};

struct NodeList;
void BSVisit_TraverseScenegraphNPCollision(NodeList* list, VisitContext* context);
void bhkPickData_SortAllCollectorHits(SceneNode* node);

struct SceneNode {
    bool Projectile_PickSceneGraph(NodeList* list, bool force, bool update);
};

// Visits the list with this node; updates afterwards when asked. Returns whether anything changed.
bool SceneNode::Projectile_PickSceneGraph(NodeList* list, bool force, bool update) {
    bool changed = false;
    VisitContext context = { &force, this, &changed };
    BSVisit_TraverseScenegraphNPCollision(list, &context);
    if (update) {
        bhkPickData_SortAllCollectorHits(this);
    }
    return changed;
}
}   // namespace f4m_140fceef0

// @f4 0x140fcf590
// Projectile::FindBlastNodes   projectile.cpp:4758
namespace f4m_140fcf5a0 {
// src: PC_PDB_2019 0x140fcf5a0

struct NiPoint3 {
	float x, y, z;
	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};

struct NiMatrix3 {
	float m_pEntry[3][3];
};

struct NiTransform {
	NiMatrix3 m_Rotate;
	char _pad24[12];
	NiPoint3 m_Translate;
	float m_fScale;
};

struct NiRTTI {
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

class NiAVObject;
class NiNode;

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
	void* __vftable;
	T* m_pBase;
	unsigned short m_usAlloced;
	unsigned short m_usSize;
	unsigned short m_usGrowDelta;
	unsigned short _pad;
};

class NiObject {
public:
	virtual void* DeleteThis(unsigned int);
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI() const;
	virtual void Unk03();
	virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
	char _pad08[40 - 8];
};

class NiAVObject : public NiObjectNET {
public:
	NiNode* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	char _pad_rest[288 - 176];
};

class NiNode : public NiAVObject {
public:
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
	char _pad[320 - 312];
};

extern const NiRTTI g_146098ca8;

class Projectile {
public:
	bool FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition);
};

bool Projectile::FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition)
{
	if (!apRoot) {
		return false;
	}

	bool bblastNodeFound = false;
	const NiRTTI* pk = apRoot->GetRTTI();
	while (pk) {
		if (pk == &g_146098ca8) {
			bblastNodeFound = true;
			arBlastPosition.x = apRoot->m_kWorld.m_Translate.x;
			arBlastPosition.y = apRoot->m_kWorld.m_Translate.y;
			arBlastPosition.z = apRoot->m_kWorld.m_Translate.z;
			break;
		}
		pk = pk->m_pkBaseRTTI;
	}

	NiNode* pnode = apRoot->IsNode();
	if (pnode) {
		for (unsigned int i = 0; !bblastNodeFound && i < pnode->m_kChildren.m_usSize; ++i) {
			NiAVObject* pChild = pnode->m_kChildren.m_pBase[i].m_pObject;
			bblastNodeFound |= FindBlastNodes(pChild, arBlastPosition);
		}
	}

	return bblastNodeFound;
}
}   // namespace f4m_140fcf5a0

// @f4 0x140fcf7d0
// Projectile::CleanUpPointersOnDisable   projectile.cpp:4261
namespace f4m_140fcf7e0 {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_hNull;  // BSUntypedPointerHandle::hNull.iBits

// Thread-local marker at .tls + 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

void Projectile_RemoveImpacts(void* self);  // Projectile::RemoveImpacts  // src: PDB 1.10.155
void ActorCause_DecRefCount(void* cause);  // ActorCause::DecRefCount  // src: PDB 1.10.155

// src: PDB 1.10.155
struct Projectile
{
    char pad0[0x1a0];
    void* actorCause;       // 0x1a0
    unsigned shooter;       // 0x1a8
    unsigned desiredTarget; // 0x1ac
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x6a; }
};

// Projectile::CleanUpPointersOnDisable  // src: PDB 1.10.155
void Projectile_CleanUpPointersOnDisable(Projectile* self)
{
    Marker marker;

    Projectile_RemoveImpacts(self);

    void* cause = self->actorCause;
    if (cause)
    {
        self->actorCause = nullptr;
        ActorCause_DecRefCount(cause);
    }

    self->desiredTarget = BSUntypedPointerHandle_hNull;
    etMemContextS = marker.saved;
}
}   // namespace f4m_140fcf7e0

// @f4 0x140fd0830
// Projectile::GetMagicCaster   projectile.cpp:667
namespace f4m_140fd0840 {
void Projectile_DetermineMagicCaster();

void Projectile_GetMagicCaster(void)
{
    Projectile_DetermineMagicCaster();
    return;
}
}   // namespace f4m_140fd0840

// @f4 0x140fd0a00
// Projectile::GetPosition   projectile.cpp:4800
namespace f4m_140fd0a10 {
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" __m128 vHk2BSScaleSC_f;

struct Cls_140fd0a10 {
    uint8_t unk00[0x170];
    void* ptr170;
};

extern "C" void Projectile_GetPosition(Cls_140fd0a10* self, __m128* out)
{
    void* p = self->ptr170;
    if (p != nullptr) {
        void* r = bhkNPCollisionObject_GetBody(p);
        if (r != nullptr) {
            void* r2 = bhkNPCollisionObject_GetBody(self->ptr170);
            __m128 v = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(r2) + 0x30));
            v = _mm_mul_ps(v, vHk2BSScaleSC_f);
            _mm_store_ps(reinterpret_cast<float*>(out), v);
        }
    }
}
}   // namespace f4m_140fd0a10

// @f4 0x140fd0a60
// Projectile::SetHeading   projectile.cpp:4839
namespace f4m_140fd0a70 {
void TESObjectREFR_SetAngleOnReferenceZ();

void Projectile_SetHeading(void)
{
    TESObjectREFR_SetAngleOnReferenceZ();
    return;
}
}   // namespace f4m_140fd0a70

// @f4 0x140fd0c10
// Projectile::HandleNew3D   projectile.cpp:4811
namespace f4m_140fd0c20 {
class DispatchInterface140fd0c20_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkWorld_EnableCollision(uint64_t, uint32_t, uint8_t, uint32_t);
uint64_t bhkWorld_SetMotion(uint64_t, uint32_t, uint8_t, uint32_t, uint8_t);

uint64_t Projectile_HandleNew3D(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    reinterpret_cast<DispatchInterface140fd0c20_13*>(value1)->Invoke();
    bhkWorld_EnableCollision(arg2, 0, 1, 0);
    const uint64_t callResult3 = bhkWorld_SetMotion(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), 1, 0, 1);
    return callResult3;
}
}   // namespace f4m_140fd0c20

// @f4 0x140fd0c60
// Projectile::GetKillOnCollision   projectile.cpp:668
namespace f4m_140fd0c70 {
class FlameProjectile;

bool Projectile_GetKillOnCollision(const FlameProjectile*)
{
    return true;
}
}   // namespace f4m_140fd0c70

// @f4 0x140fd0c70
// Projectile::ShouldBeLimited   projectile.cpp:669
namespace f4m_140fd0c80 {
class BarrierProjectile;

bool Projectile_ShouldBeLimited(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fd0c80

// @f4 0x140fd0c80
// Projectile::TargetsWholeBody   projectile.cpp:670
namespace f4m_140fd0c90 {
class ArrowProjectile;

bool Projectile_TargetsWholeBody(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fd0c90

// @f4 0x140fd0c90
// Projectile::GetAllowMovement   projectile.cpp:671
namespace f4m_140fd0ca0 {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
};



unsigned char Projectile_GetAllowMovement(Object* apThis)
{
	unsigned int v0 = apThis->u120;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v1) & 1) || v0 >= 3)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140fd0ca0

// @f4 0x140fd0cc0
// Projectile::ShouldBeRemoved   projectile.cpp:675
namespace f4m_140fd0cd0 {
struct Object_140fd0cd0
{
    bool Projectile_ShouldBeRemoved();

    uint8_t  unk000[0xb8];
    void*    unkB8; // 0xb8
    uint8_t  unkC0[0x60];
    uint32_t unk120; // 0x120
    uint8_t  unk124[0x13c];
    uint64_t flags; // 0x260
};

bool Object_140fd0cd0::Projectile_ShouldBeRemoved()
{
    uint64_t f;
    return !unkB8 || ((f = flags, (uint8_t)(f >> 25) & 1) && (!unk120 || ((uint8_t)(f >> 22) & 1)));
}
}   // namespace f4m_140fd0cd0

// @f4 0x140fd0d00
// Projectile::GetLinearVelocity   projectile.cpp:4898
namespace f4m_140fd0d10 {
// src: REASONED copies the observed fields in order.
void CopyDword18CTo0And190To4And194To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[99];
    dest[1] = src[100];
    dest[2] = src[101];
}
}   // namespace f4m_140fd0d10

// @f4 0x140fd0d30
// Projectile::CalcVelocityVector   projectile.cpp:4902
namespace f4m_140fd0d40 {
extern "C" float cosf_f(float x);
extern "C" float sinf_f(float x);
extern "C" const __m128 DAT_142c49190;

struct Cls_140fd0d40 {
    uint8_t unk00[0xc0];
    float unk_c0;
    uint8_t unk_c4[4];
    float unk_c8;
    uint8_t unk_cc[0xc0];
    float unk_18c;
    float unk_190;
    float unk_194;
    uint8_t unk_198[0x84];
    float unk_21c;
};

extern "C" void Projectile_CalcVelocityVector(Cls_140fd0d40* self)
{
    float* p = *reinterpret_cast<float**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    float f6 = p[0x32];
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*)>(vtbl[0xd4])(self);
    __m128 x8 = _mm_load_ss(&self->unk_c0);
    x8 = _mm_xor_ps(x8, DAT_142c49190);
    float x9 = v * f6;
    x9 = x9 * self->unk_21c;
    float c = cosf_f(_mm_cvtss_f32(x8));
    float f6b = self->unk_c8;
    float x7 = c * x9;
    float s = sinf_f(f6b);
    self->unk_18c = s * x7;
    float c2 = cosf_f(f6b);
    self->unk_190 = c2 * x7;
    float s2 = sinf_f(_mm_cvtss_f32(x8));
    self->unk_194 = s2 * x9;
}
}   // namespace f4m_140fd0d40

// @f4 0x140fd1d50
// Projectile::GetMaterialAtImpact   projectile.cpp:2402
namespace f4m_140fd1d60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSMaterialType;
class Projectile;
class TESObjectREFR;
class NiPoint3;
class NiNode;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

struct hknpCollisionResult {
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044[0x4];
    uint32_t unknown048;
    uint32_t unknown04c;
};

BGSMaterialType* Projectile_GetMaterialAtImpact(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    uint32_t firstValue,
    uint32_t secondValue,
    uint32_t thirdValue,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb);

BGSMaterialType* Projectile_GetMaterialAtImpact_2(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    const hknpCollisionResult& collisionResult,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb)
{
    uint32_t thirdValue = collisionResult.unknown048;
    return Projectile_GetMaterialAtImpact(
        projectile,
        target,
        point,
        collisionResult.unknown04c,
        collisionResult.unknown040,
        thirdValue,
        node,
        limb);
}
}   // namespace f4m_140fd1d60

// @f4 0x140fd2220
// Projectile::GetCollisionFilter   projectile.cpp:1683
namespace f4m_140fd2230 {
extern "C" uint32_t BGSProjectile_GetCollisionLayer(void* self);

struct Cls_140fd2230 {
    uint8_t unk00[0xe0];
    void* ptr0e0;
};

extern "C" void Projectile_GetCollisionFilter(Cls_140fd2230* self, uint32_t* out)
{
    *out = 0;
    uint32_t v = BGSProjectile_GetCollisionLayer(self->ptr0e0);
    *out = (*out & 0xffffff80U) | (v & 0x7fU);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef uint32_t (__fastcall *Fn)(Cls_140fd2230*);
    uint32_t r = reinterpret_cast<Fn>(vtable[0xe0])(self);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(out) + 2) = 0;
    *out |= r << 16;
}
}   // namespace f4m_140fd2230

// @f4 0x140fd2280
// Projectile::GetCollisionLayer   projectile.cpp:5803
namespace f4m_140fd2290 {
// Projectile_GetCollisionLayer: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_140fd2290 {
    uint64_t unk00;  // 00

    void BGSProjectile_GetCollisionLayer();
};

struct Object_140fd2290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_140fd2290* inner;  // E0

    void Projectile_GetCollisionLayer();
};

void Object_140fd2290::Projectile_GetCollisionLayer()
{
    inner->BGSProjectile_GetCollisionLayer();
}
}   // namespace f4m_140fd2290

// @f4 0x140fd24d0
// Projectile::Move   projectile.cpp:2016
namespace f4m_140fd24e0 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
    float x, y, z;
};

inline NiPoint3 operator*(const NiPoint3& v, float s) { return NiPoint3(v.x * s, v.y * s, v.z * s); }

class Projectile
{
public:
    virtual void v0();
    virtual void v1();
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 172

    void Move(float afDeltaTime);
    void Move(const NiPoint3& arDeltaMove);
    bool ApplyGravity(const NiPoint3& arDeltaMove, float afDeltaTime);

    char pad08[0x258];
    uint64_t uiFlags;               // 0x260
};

// src: PC_PDB_2019 0x140fd24e0
void Projectile::Move(float afDeltaTime)
{
    if (afDeltaTime > 0.0f)
    {
        bool noFlag = !((uiFlags >> 32) & 1);
        NiPoint3 velocity;
        GetVelocity(velocity);
        NiPoint3 rdeltaMove = velocity * afDeltaTime;
        ApplyGravity(rdeltaMove, afDeltaTime);
        if (noFlag)
            uiFlags |= 0x100000000ULL;
        Move(rdeltaMove);
    }
}
}   // namespace f4m_140fd24e0

// @f4 0x140fd2590
// Projectile::Move   projectile.cpp:2043
namespace f4m_140fd25a0 {
// src: PC_PDB_2019 0x140fd25a0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter, local and function names, layouts)

// src: PDB 1.10.155 (members, the default constructor and the sum with their parameters); a private stand-in until
// include/ has it
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the union's array member, SetXMVector and its parameter, with the body of the game's own copy
// 0x14000b180); the union's other member is not used here
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, with the body of the game's own copy 0x14000b170)
class NiMatrix3
{
public:
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the default constructor, QTranslateScale and SetTranslateScale with its parameter, with
// the bodies of the game's own copies 0x14001f640, 0x14000b060 and 0x14000b160: the translation and the scale are read
// and written as one vector); a private stand-in until include/ has it
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// vHk2BSScaleSC (src: PDB 1.10.155): the Havok-to-game scale as a vector, a header's file-static variable that each
// unit holds a copy of; this unit's copy, which the shared map does not name
extern __m128 vHk2BSScaleSC_f;

// src: PDB 1.10.155 (the function and its parameter names), with the body of the game's own copy 0x140243b30: the
// Havok rotation's columns are the matrix's rows without their fourth lane, and the translation is scaled to game
// units while the transform keeps its scale in the fourth lane
inline NiTransform& HK2NI(NiTransform& arNiTran, const hkTransformf& arhkTran)
{
    arNiTran.m_Rotate.SetXMCol(0, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(0).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(1, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(1).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(2, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(2).m_quad, DirectX::g_XMMask3));
    arNiTran.SetTranslateScale(
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(arNiTran.QTranslateScale(), DirectX::g_XMMaskW),
                               DirectX::XMVectorMultiply(arhkTran.getTranslation().m_quad, vHk2BSScaleSC_f)));
    return arNiTran;
}

// src: PDB 1.10.155 (member); hknp's headers are not in the Havok 2014.1.0 SDK; a private stand-in until include/ has
// it
class hknpBody
{
public:
    hkTransformf m_transform;

private:
    uint8_t unknown040[0x50];
};

// src: PDB 1.10.155 (GetBody); a private stand-in until include/ has it
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

// src: PDB 1.10.155 (member, the conversion and the member access)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, both Move overloads and their parameters); a private stand-in until include/ has it
class Projectile : public TESObjectREFR
{
public:
    void Move(const NiPoint3& arDeltaMove);
    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);

private:
    uint8_t unknown110[0x60];
    NiPointer<bhkNPCollisionObject> spCollisionObject;
};

// Moves the projectile by the given offset from where its collision body is now.
void Projectile::Move(const NiPoint3& arDeltaMove)
{
    if (spCollisionObject)
    {
        NiTransform transform;
        HK2NI(transform, spCollisionObject->GetBody()->m_transform);
        NiPoint3 ptfrom = transform.m_Translate;
        NiPoint3 ptto = ptfrom + arDeltaMove;
        Move(ptfrom, ptto);
    }
}
}   // namespace f4m_140fd25a0

// @f4 0x140fd2f20
// Projectile::CombatHit   projectile.cpp:3801
namespace f4m_140fd2f30 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
            DeleteThis();
    }
};

struct Reference;
struct Event;
struct Action;

struct ReferenceDispatch
{
    void (*referenceOperations[0x7a0 / sizeof(void*)])();
    bool (*acceptsEvent)(Reference*, Event*);
    void (*actorOperations[(0x7f0 - 0x7a8) / sizeof(void*)])();
    bool (*canPerformAction)(Reference*);
};

struct Reference
{
    ReferenceDispatch* dispatch;
    uint8_t formState[0x12];
    uint8_t type;
    HandleRefCount handle;
};

struct Actor : Reference {};

struct Action
{
    uint8_t actionState[0x1a8];
    uint32_t targetHandle;
    uint8_t eventState[0xa4];
    uint32_t eventId;
    uint32_t eventArguments[3];
    uint64_t flags : 32;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
            object->handle.Release();
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, Reference*& result);
void Actor_CombatHit(Actor* actor, Event* event, uint32_t eventId, Action* action);

void Projectile_CombatHit(Action* action, Event* event)
{
    uint32_t target = action->targetHandle;
    ReferencePointer resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_2(target, resolved.object);
    ReferencePointer reference = resolved;
    if (reference.object) {
        Actor* actor = reference.object->type == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor && actor->dispatch->acceptsEvent(actor, event) &&
            (!(static_cast<uint8_t>(action->flags >> 19) & 1) ||
             actor->dispatch->canPerformAction(actor))) {
            Actor_CombatHit(actor, event, action->eventId, action);
        }
    }
    reference.Release();
}
}   // namespace f4m_140fd2f30

// @f4 0x140fd2fe0
// Projectile::Do3DLoaded   projectile.cpp:1486
namespace f4m_140fd2ff0 {
struct GlobalSettings_140fd2ff0
{
    uint8_t unk00[0x360];                     
    uint32_t flags360;                        
};

struct NiPoint3_140fd2ff0
{
    float x;                                  
    float y;                                  
    float z;                                  
};

struct RefCounted_140fd2ff0
{
    virtual void Release(int flags) = 0;
    long refCount;                            
};

struct BGSObjectInstance_140fd2ff0
{
    void* unk00;                              
    RefCounted_140fd2ff0* reference;          
};

struct TESForm_140fd2ff0
{
    uint8_t unk00[0xc0];                      
    uint32_t flagsC0;                         
    uint8_t unkc4[0x1c];                      
    float floatE0;                            
    uint32_t unkE4;                           
    uint8_t unke8[8];                         
    void* unkF0;                              
    uint8_t unkF8[0x20];                      
    void* unk118;                             
};

struct NiAVObject_140fd2ff0
{
    void** vtable;                            
    uint8_t unk08[0x98];                      
    NiPoint3_140fd2ff0 positionA0;            
    uint8_t unka8[0x5c];                      
    uint64_t flags108;                        
    uint8_t unk110[0x90];                     
    float float1a0;                           
    float float1a4;                           
    uint8_t unk1a8[0xc];                      
    float float1b4;                           
};

struct CasterObject_140fd2ff0
{
    void** vtable;                            
    uint8_t unk08[0x98];                      
    NiPoint3_140fd2ff0 positionA0;            
};

struct MagicCaster_140fd2ff0
{
    void** vtable;                            
};

struct ProjectileFlags_140fd2ff0
{
    uint64_t low : 8;
    uint64_t bit8 : 1;
    uint64_t middle : 33;
    uint64_t bit42 : 1;
    uint64_t high : 21;
};

struct Projectile
{
    void Do3DLoaded();
    void** vtable;                            
    uint8_t unk08[8];                         
    uint32_t flags10;                         
    uint8_t unk14[0xa4];                      
    void* queuedReference;                    
    uint8_t unkc0[0x10];                      
    float positionX;                          
    float positionY;                          
    float positionZ;                          
    TESForm_140fd2ff0* form;                  
    uint8_t unke8[0xc0];                      
    uint32_t unk1a8;                          
    uint8_t unk1ac[4];                        
    uint8_t unk1b0[0x80];                     
    uint32_t unk230;                          
    uint8_t unk234[4];                        
    BGSObjectInstance_140fd2ff0 object238;    
    uint8_t unk248[0x18];                     
    union
    {
        uint64_t flags260;
        ProjectileFlags_140fd2ff0 flagBits260;
    };
};

struct ModelAttachArgs_140fd2ff0
{
    float value;                              
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint32_t unk18;                           
};

extern GlobalSettings_140fd2ff0* pSaveLoadGame;
extern void* tes_f;
extern float fCellAppTime;
extern uint32_t hPlayer;
extern void* DAT_1458d3478;

void BGSObjectInstance_ctor(BGSObjectInstance_140fd2ff0* object, void* form, void* data);
void BGSObjectInstance_op_assign(BGSObjectInstance_140fd2ff0* destination, const BGSObjectInstance_140fd2ff0* source);
bool BGSDestructibleObjectForm_IsDestructible(TESForm_140fd2ff0* form);
void TESForm_SetDestructible(Projectile* self, bool destructible);
void TESForm_SetInitialized(unsigned int* value, bool set);
void Projectile_Init3D(Projectile* self);
void Projectile_AttachLight(Projectile* self);
void TES_AttachModel(void* cell, void* refr, void* queued, void* unused, bool flag, void* model);
MagicCaster_140fd2ff0* Projectile_DetermineMagicCaster(Projectile* self);
void TESObjectREFR_SetLocationOnReference(Projectile* self, const NiPoint3_140fd2ff0& position);
void Projectile_Sync3DWithReference(Projectile* self, bool flag, int mode, void* model);
void NiAVObject_UpdateSelected(void* node, const ModelAttachArgs_140fd2ff0& args);
void Projectile_SpawnMuzzleFlash(Projectile* self);
void Projectile_TestProjectileInTriggerZone(Projectile* self);
void Projectile_AimProjectile(Projectile* self);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, const NiPoint3_140fd2ff0* position);
void SetupActiveSound_f(void* state, void* source, float value);
void BSSoundHandle_SetObjectToFollow(void* state, void* model);
void BSSoundHandle_Play(void* state);
void Projectile_CalcVelocityVector(Projectile* self);
void CombatThreatMap_AddThreat(void* manager, Projectile* self);

inline bool Bit2_140fd2ff0(uint32_t f) { return (f >> 2) & 1; }
inline bool Bit64_140fd2ff0(uint64_t f, int n) { return (f >> n) & 1; }
typedef void (*VoidFn_140fd2ff0)(void*);
typedef bool (*BoolFn_140fd2ff0)(void*);
typedef void* (*PtrFn_140fd2ff0)(void*);

// src: PC_PDB_2019 0x140fd2ff0 (Game/Ai/Combat/Projectile.cpp)
void Projectile::Do3DLoaded()
{
    bool special = ((static_cast<uint8_t>(pSaveLoadGame->flags360 >> 1) & 1) != 0)
                || ((static_cast<uint8_t>(this->flags10 >> 0x15) & 1) != 0);

    if (this->object238.unk00 == 0)
    {
        BGSObjectInstance_140fd2ff0 instance;
        BGSObjectInstance_ctor(&instance, this->form->unk118, 0);
        BGSObjectInstance_op_assign(&this->object238, &instance);
        RefCounted_140fd2ff0* reference = (&instance)[0].reference;
        if (reference)
        {
            if (_InterlockedDecrement(&reference->refCount) == 0)
                reference->Release(1);
        }
    }

    if (BGSDestructibleObjectForm_IsDestructible(this->form))
        TESForm_SetDestructible(this, true);
    TESForm_SetInitialized(reinterpret_cast<unsigned int*>(this), true);

    this->flagBits260.bit8 = 1;
    this->flagBits260.bit42 = 0;
    Projectile_Init3D(this);

    reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x428 / 8])(this);
    NiAVObject_140fd2ff0* model = static_cast<NiAVObject_140fd2ff0*>(
        reinterpret_cast<PtrFn_140fd2ff0>(this->vtable[0x460 / 8])(this));

    if (model)
    {
        if ((static_cast<uint8_t>(model->flags108 >> 0xe) & 1) != 0)
        {
            NiAVObject_140fd2ff0* effect = static_cast<NiAVObject_140fd2ff0*>(
                reinterpret_cast<PtrFn_140fd2ff0>(model->vtable[0x30 / 8])(model));
            if (effect)
            {
                effect->float1b4 = 1.0f;
                effect->float1a4 = 1.0f;
                effect->float1a0 = 1.0f;
                (&effect->flags108)[0] |= 0x2000000000ULL;
            }
        }
    }

    Projectile_AttachLight(this);

    if (!Bit64_140fd2ff0(this->flags260, 1))
    {
        TES_AttachModel(tes_f, this, this->queuedReference, 0, false, model);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x740 / 8])(this);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x668 / 8])(this);
    }

    float zero = 0.0f;

    if (model)
    {
        MagicCaster_140fd2ff0* caster = Projectile_DetermineMagicCaster(this);
        if (caster)
        {
            uint64_t casterFlags = this->flags260;
            uint8_t bit28 = static_cast<uint8_t>(casterFlags >> 0x1c);
            uint8_t bit29 = static_cast<uint8_t>(casterFlags >> 0x1d);
            if ((bit28 & 1) == 0 && (bit29 & 1) == 0)
            {
                if (!reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x638 / 8])(this))
                {
                    CasterObject_140fd2ff0* casterObject = static_cast<CasterObject_140fd2ff0*>(
                        reinterpret_cast<PtrFn_140fd2ff0>(caster->vtable[0x78 / 8])(caster));
                    if (casterObject)
                    {
                        NiPoint3_140fd2ff0* point = &casterObject->positionA0;
                        float dx = point->x - this->positionX;
                        float dy = point->y - this->positionY;
                        float dz = point->z - this->positionZ;
                        float distanceSquared = dy * dy + dx * dx + dz * dz;
                        if (distanceSquared > zero)
                        {
                            TESObjectREFR_SetLocationOnReference(this, *point);
                            Projectile_Sync3DWithReference(this, true, 0, model);
                        }
                    }
                }
            }
        }

        ModelAttachArgs_140fd2ff0 args;
        args.value = fCellAppTime;
        args.unk08 = 0;
        args.unk10 = 0x201;
        args.unk18 = 0;
        NiAVObject_UpdateSelected(model, args);
    }

    if (!special)
        Projectile_SpawnMuzzleFlash(this);

    TESForm_140fd2ff0* form = this->form;
    if (!Bit2_140fd2ff0(form->flagsC0) || form->floatE0 <= zero )
        this->unk230 = form->unkE4;

    if (!special)
    {
        Projectile_TestProjectileInTriggerZone(this);
        if (this->unk1a8 == hPlayer && ((static_cast<uint8_t>(this->flags260 >> 0x15) & 1) != 0))
            Projectile_AimProjectile(this);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x738 / 8])(this);
        if (this->flags260 & 1)
            reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x6d8 / 8])(this);
    }

    void* child = this->form->unkF0;
    if (child)
    {
        if (reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x630 / 8])(this)
         || reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x638 / 8])(this))
        {
            if ((static_cast<uint8_t>(this->flags260 >> 0x16) & 1) == 0
             || !reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x6a8 / 8])(this))
            {
                float value = zero;
                if (model)
                {
                    void* context = BSAudioManager_QInstance();
                    value = BSAudioManager_GetListenerDistance(context, &model->positionA0);
                }
                SetupActiveSound_f(&this->unk1b0, child, value);
                BSSoundHandle_SetObjectToFollow(&this->unk1b0, model);
                BSSoundHandle_Play(&this->unk1b0);
            }
        }
    }

    Projectile_CalcVelocityVector(this);
    return CombatThreatMap_AddThreat(DAT_1458d3478, this);
}
}   // namespace f4m_140fd2ff0

// @f4 0x140fd33d0
// Projectile::InitializeImpl   projectile.cpp:1411
namespace f4m_140fd33e0 {
class BarrierProjectile;

// src: RTTI (slot 226 of BarrierProjectile's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_InitializeImpl(BarrierProjectile* object)
{
}
}   // namespace f4m_140fd33e0

// @f4 0x140fd33e0
// Projectile::InitializeFromLaunch   projectile.cpp:852
namespace f4m_140fd33f0 {
// src: PC_PDB_2019
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class TESObjectREFR;

// src: PC_PDB_2019 CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiValue;
};

template <class T, class Storage>
class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PC_PDB_2019
class __declspec(align(16)) NiTransform {
public:
    void MakeIdentity();
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

// src: RTTI
class EffectSetting;
// src: RTTI
class TESBoundObject;
// src: RTTI
class TESAmmo;
class ProjectileLaunchData;

// src: RTTI
class MagicItem {
public:
    EffectSetting* GetAVEffect();
};

// src: reasoned from the weapon projectile-count lookup
struct RangedWeaponData {
    std::aligned_storage<0x2c, 4>::type firingParameters;
    unsigned char cNumProjectiles;
};

// src: RTTI
class TESForm {
public:
    virtual void UnmappedVirtual000();

    enum { kActorReference = 0x41 }; // src: modding community
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char cFormType;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetHandleRefCount() const { return GetRefCount() & 0x3ff; }
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004(); virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009(); virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014(); virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019(); virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024(); virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029(); virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034(); virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039(); virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044(); virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049(); virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054(); virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059(); virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064(); virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069(); virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074(); virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079(); virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084(); virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086(); virtual void UnmappedVirtual087(); virtual void UnmappedVirtual088(); virtual void UnmappedVirtual089(); virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091(); virtual void UnmappedVirtual092(); virtual void UnmappedVirtual093(); virtual void UnmappedVirtual094(); virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096(); virtual void UnmappedVirtual097(); virtual void UnmappedVirtual098(); virtual void UnmappedVirtual099(); virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101(); virtual void UnmappedVirtual102(); virtual void UnmappedVirtual103(); virtual void UnmappedVirtual104(); virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106(); virtual void UnmappedVirtual107(); virtual void UnmappedVirtual108(); virtual void UnmappedVirtual109(); virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111(); virtual void UnmappedVirtual112(); virtual void UnmappedVirtual113(); virtual void UnmappedVirtual114(); virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116(); virtual void UnmappedVirtual117(); virtual void UnmappedVirtual118(); virtual void UnmappedVirtual119(); virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121(); virtual void UnmappedVirtual122(); virtual void UnmappedVirtual123(); virtual void UnmappedVirtual124(); virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126(); virtual void UnmappedVirtual127(); virtual void UnmappedVirtual128(); virtual void UnmappedVirtual129(); virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131(); virtual void UnmappedVirtual132(); virtual void UnmappedVirtual133(); virtual void UnmappedVirtual134(); virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136(); virtual void UnmappedVirtual137(); virtual void UnmappedVirtual138(); virtual void UnmappedVirtual139(); virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141(); virtual void UnmappedVirtual142(); virtual void UnmappedVirtual143(); virtual void UnmappedVirtual144(); virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146(); virtual void UnmappedVirtual147(); virtual void UnmappedVirtual148(); virtual void UnmappedVirtual149(); virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151(); virtual void UnmappedVirtual152(); virtual void UnmappedVirtual153(); virtual void UnmappedVirtual154(); virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156(); virtual void UnmappedVirtual157(); virtual void UnmappedVirtual158(); virtual void UnmappedVirtual159(); virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161(); virtual void UnmappedVirtual162(); virtual void UnmappedVirtual163(); virtual void UnmappedVirtual164(); virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166(); virtual void UnmappedVirtual167(); virtual void UnmappedVirtual168(); virtual void UnmappedVirtual169();
    virtual void SetObjectReference(TESBoundObject* apObject); // src: PC_PDB_2019 0x14040bd40

    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);

    std::aligned_storage<0xe0, 8>::type referenceFields;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apReference);
};
extern ReferenceHandle BSUntypedPointerHandle_hNull;

inline ReferenceHandle GetProjectileShooterHandle(TESObjectREFR* apReference)
{
    if (apReference && apReference->GetHandleRefCount() == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apReference);
}

// src: RTTI
class Actor : public TESObjectREFR {
public:
    virtual void UnmappedVirtual171(); virtual void UnmappedVirtual172(); virtual void UnmappedVirtual173(); virtual void UnmappedVirtual174(); virtual void UnmappedVirtual175();
    virtual void UnmappedVirtual176(); virtual void UnmappedVirtual177(); virtual void UnmappedVirtual178(); virtual void UnmappedVirtual179(); virtual void UnmappedVirtual180();
    virtual void UnmappedVirtual181(); virtual void UnmappedVirtual182(); virtual void UnmappedVirtual183(); virtual void UnmappedVirtual184(); virtual void UnmappedVirtual185();
    virtual void UnmappedVirtual186(); virtual void UnmappedVirtual187(); virtual void UnmappedVirtual188(); virtual void UnmappedVirtual189(); virtual void UnmappedVirtual190();
    virtual void UnmappedVirtual191(); virtual void UnmappedVirtual192(); virtual void UnmappedVirtual193(); virtual void UnmappedVirtual194(); virtual void UnmappedVirtual195();
    virtual void UnmappedVirtual196(); virtual void UnmappedVirtual197(); virtual void UnmappedVirtual198(); virtual void UnmappedVirtual199(); virtual void UnmappedVirtual200();
    virtual void UnmappedVirtual201(); virtual void UnmappedVirtual202(); virtual void UnmappedVirtual203(); virtual void UnmappedVirtual204(); virtual void UnmappedVirtual205();
    virtual void UnmappedVirtual206(); virtual void UnmappedVirtual207(); virtual void UnmappedVirtual208(); virtual void UnmappedVirtual209(); virtual void UnmappedVirtual210();
    virtual void UnmappedVirtual211(); virtual void UnmappedVirtual212(); virtual void UnmappedVirtual213(); virtual void UnmappedVirtual214(); virtual void UnmappedVirtual215();
    virtual void UnmappedVirtual216(); virtual void UnmappedVirtual217(); virtual void UnmappedVirtual218(); virtual void UnmappedVirtual219(); virtual void UnmappedVirtual220();
    virtual void UnmappedVirtual221(); virtual void UnmappedVirtual222(); virtual void UnmappedVirtual223(); virtual void UnmappedVirtual224(); virtual void UnmappedVirtual225();
    virtual void UnmappedVirtual226(); virtual void UnmappedVirtual227(); virtual void UnmappedVirtual228(); virtual void UnmappedVirtual229(); virtual void UnmappedVirtual230();
    virtual void UnmappedVirtual231(); virtual void UnmappedVirtual232(); virtual void UnmappedVirtual233(); virtual void UnmappedVirtual234(); virtual void UnmappedVirtual235();
    virtual void UnmappedVirtual236(); virtual void UnmappedVirtual237(); virtual void UnmappedVirtual238(); virtual void UnmappedVirtual239(); virtual void UnmappedVirtual240();
    virtual void UnmappedVirtual241(); virtual void UnmappedVirtual242(); virtual void UnmappedVirtual243(); virtual void UnmappedVirtual244(); virtual void UnmappedVirtual245();
    virtual void UnmappedVirtual246(); virtual void UnmappedVirtual247(); virtual void UnmappedVirtual248(); virtual void UnmappedVirtual249(); virtual void UnmappedVirtual250();
    virtual void UnmappedVirtual251(); virtual void UnmappedVirtual252(); virtual void UnmappedVirtual253();
    virtual bool IsInCombat() const; // src: reasoned from the launch flag condition

    float GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI
class TESObjectWEAP {
public:
    struct InstanceData {
        std::aligned_storage<0x98, 8>::type instanceProperties;
        RangedWeaponData* pRangedData;
    };
    virtual void UnmappedVirtual000(); virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005(); virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010(); virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015(); virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020(); virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025(); virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030(); virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035(); virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040(); virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045(); virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050(); virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055(); virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060(); virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065(); virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070(); virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075(); virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080(); virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085(); virtual void UnmappedVirtual086();
    virtual InstanceData* GetBaseInstanceData(); // src: reasoned from the weapon instance fallback

    std::aligned_storage<0x228, 8>::type weaponProperties;
    RangedWeaponData* pRangedData;
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESObjectWEAP* pObject;
    TESObjectWEAP::InstanceData* pInstanceData;
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
    static float CalcWeaponDamage(const TESForm* apActor, const TESObjectWEAP::InstanceData* apData,
        const TESAmmo* apAmmo, float afCondition, float afMult);
};

// src: RTTI and range access during initialization
class BGSProjectile {
public:
    std::aligned_storage<0xcc, 4>::type projectileProperties;
    float fRange;
};

class CombatController;
class TESObjectCELL;
class AlchemyItem;

namespace MagicSystem {
enum CastingSource : int; // src: PC_PDB_2019
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int; // src: PC_PDB_2019
}

// src: PC_PDB_2019
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESAmmo* DAT_1458e3258;

class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;

// src: PC_PDB_2019 layout
struct BSSoundHandle {
    unsigned int soundID;
    unsigned int state;
};

// src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019
class Projectile : public TESObjectREFR {
public:
    struct ImpactData;
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    NiTransform kFollowOffset;
    bhkNPCollisionObject* spCollisionObject;
    TESObjectREFR* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiLight* spLight;
    ActorCause* spActorCause;
    ReferenceHandle hShooter;
    ReferenceHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    QueuedFile* spProjectileDBFiles;
    void* hMuzzleFlashDBHandle;
    NiNode* spMuzzleFlashArt;
    BSMagicShaderParticles* pParticles;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    NiAVObject* spTargetLimbObj;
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
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    // src: reasoned from the conditions that set these flags
    enum Flag : unsigned __int64 {
        kNonPlayerCombatShooter = 0x80000,
        kUseOrigin = 0x20000000
    };
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;

protected:
    void InitializeFromLaunch(const ProjectileLaunchData& arData);
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
};

// src: reasoned from the weapon and instance data used to select ranged data
struct WeaponDataView {
    WeaponDataView(const BGSObjectInstance& arWeapon)
        : pInstanceData(arWeapon.pInstanceData), pObject(arWeapon.pObject) {}
    const TESObjectWEAP::InstanceData* pInstanceData;
    const TESObjectWEAP* pObject;
};

// src: reasoned from the instance override and base-weapon fallback
inline unsigned char GetWeaponProjectileCount(const TESObjectWEAP::InstanceData* instance,
                                               const TESObjectWEAP* weapon)
{
    unsigned char count = TESObjectWEAP_ucDefaultNumProjectiles;
    if (instance) {
        const RangedWeaponData* overrideData = instance->pRangedData;
        if (overrideData) {
            return overrideData->cNumProjectiles;
        }
    }
    const RangedWeaponData* baseData = weapon->pRangedData;
    if (baseData) {
        count = baseData->cNumProjectiles;
    }
    return count;
}

// src: PC_PDB_2019 0x140fd33f0
void Projectile::InitializeFromLaunch(const ProjectileLaunchData& arData)
{
    Actor* actor = 0;
    if (arData.pShooter && arData.pShooter->cFormType == TESForm::kActorReference) {
        actor = static_cast<Actor*>(arData.pShooter);
    }
    SetLocationOnReference(arData.Origin);
    SetAngleOnReferenceZ(arData.fZAngle);
    SetAngleOnReferenceX(arData.fXAngle);
    SetAngleOnReferenceY(arData.fYAngle);
    fRange = arData.pProjectileBase ? arData.pProjectileBase->fRange : 0.0f;
    fPower = arData.fPower;
    if (pSpell) {
        pAVEffect = pSpell->GetAVEffect();
    }
    hShooter = GetProjectileShooterHandle(arData.pShooter);
    SetObjectReference(reinterpret_cast<TESBoundObject*>(arData.pProjectileBase));
    if (arData.FromWeapon.pObject) {
        WeaponSource = arData.FromWeapon;
        pAmmoSource = arData.pFromAmmo;
        EquipIndex = arData.EquipIndex;
        float condition = actor ? actor->GetCurrentWeaponHealthPct(arData.EquipIndex) : 1.0f;
        TESObjectWEAP::InstanceData* instance = WeaponSource.pInstanceData ? WeaponSource.pInstanceData
            : WeaponSource.pObject ? WeaponSource.pObject->GetBaseInstanceData() : 0;
        float damage = CombatFormulas::CalcWeaponDamage(actor, instance, arData.pFromAmmo, condition, 1.0f);
        // Q14: Take the ranged-data view before storing the damage.
        WeaponDataView weapon(WeaponSource);
        fDamage = damage;
        unsigned char count = GetWeaponProjectileCount(weapon.pInstanceData, weapon.pObject);
        if (count > 1) {
            fPower /= count;
        }
    }
    kFollowOffset.MakeIdentity();
    if (actor && actor->IsInCombat() && actor != TESObjectREFR_pPlayerRefr) {
        uiFlags |= kNonPlayerCombatShooter;
    }
    if (arData.bUseOrigin) {
        uiFlags |= kUseOrigin;
    } else {
        uiFlags &= ~static_cast<unsigned __int64>(kUseOrigin);
    }
    eTargetLimb = arData.eTargetLimb;
    if (arData.pShooter && arData.pShooter == TESObjectREFR_pPlayerRefr && arData.pFromAmmo && arData.pFromAmmo == DAT_1458e3258) {
        HandleAmmoRefLaunch(arData);
    }
}
}   // namespace f4m_140fd33f0

// @f4 0x140fd3a00
// Projectile::Relaunch   projectile.cpp:5809
namespace f4m_140fd3a10 {
class ArrowProjectile;

// src: RTTI (slot 227 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Relaunch(ArrowProjectile* object)
{
}
}   // namespace f4m_140fd3a10

// @f4 0x140fd3a10
// Projectile::DropRef   projectile.cpp:5814
namespace f4m_140fd3a20 {
struct Tag {};
struct Object_140fd3a20;
struct Object2_140fd3a20;
struct Object3_140fd3a20;
struct Object4_140fd3a20;
struct Object5_140fd3a20;

struct Object_140fd3a20
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0xf];
    unsigned char md0; // +0xd0
    uint8_t padd1[0xa7];
    Object2_140fd3a20* m178; // +0x178
    uint8_t pad180[0x28];
    unsigned char m1a8; // +0x1a8
};

struct Object2_140fd3a20
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

struct Object3_140fd3a20
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object4_140fd3a20
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5_140fd3a20
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_3(void*, void*);
void* TESObjectREFR_SetAngleOnReference(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_Enable(void*, unsigned char);
void* TESObjectREFR_SetOwner(void*, void*);

// src: PC_PDB_2019 0x140fd3a20
void Projectile_DropRef(Object_140fd3a20* apArg1, Tag)
{
    void* tmp;
    if (apArg1->m178 != 0)
    {
        TESObjectREFR_Enable(apArg1->m178, 1);
        TESObjectREFR_SetLocationOnReference(apArg1->m178, &apArg1->md0);
        TESObjectREFR_SetAngleOnReference(apArg1->m178, &apArg1->mc0);
        Object2_140fd3a20* value4 = apArg1->m178;
        apArg1->m178->m10 |= 0x8000000;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_3(&apArg1->m1a8, &tmp);
        void* value8 = tmp;
        if (tmp != 0)
        {
            void* value6 = tmp;
            TESObjectREFR_SetOwner(apArg1->m178, tmp);
            value8 = value6;
        }
        Object4_140fd3a20* value12 = (Object4_140fd3a20*)value8;
        Object2_140fd3a20* value9 = apArg1->m178;
        if (value9 != 0)
        {
            apArg1->m178 = 0;
            Object3_140fd3a20* sub = (Object3_140fd3a20*)((char*)value9 + 0x20);
            long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result6 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value12 = (Object4_140fd3a20*)tmp;
        }
        int value16 = -1;
        if (value12 != 0)
        {
            Object5_140fd3a20* sub2 = (Object5_140fd3a20*)&value12->m20;
            long result8 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result8) & 0x3ff) == 0)
            {
                sub2->unk8();
            }
            value16 = result8;
        }
    }
}
}   // namespace f4m_140fd3a20

// @f4 0x140fd51f0
// Projectile::OnEnterTrigger   projectile.cpp:5360
namespace f4m_140fd5200 {
class ArrowProjectile;

// src: RTTI (slot 230 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnEnterTrigger(ArrowProjectile* object)
{
}
}   // namespace f4m_140fd5200

// @f4 0x140fd5200
// Projectile::AddInitialVelocity   projectile.cpp:1830
namespace f4m_140fd5210 {
struct TESDataHandler {
};
extern "C" bool TESDataHandler_IsFormIDCreated(TESDataHandler* handler, unsigned int formID);
extern "C" TESDataHandler* DAT_1458cf080;

struct NiUpdateData {
    float fTime;
    char pad0[4];
    char pCamera[20];
};

struct NiAVObject {
    void** vftable;
    char pad0[0x80 - 8];
    NiPoint3 worldAxis;  // 0x80
    char pad1[0x100];
};

struct Projectile {
    void** vftable;
    char pad0[0x14 - 8];
    unsigned int iFormID;  // 0x14
    char pad1[0x260 - 0x18];
    unsigned __int64 uiFlags;  // 0x260
    char pad2[0x40];
    void AddInitialVelocity();  // src: PC_PDB_2019 0x140fd5210
    bool TestFlag(unsigned int bit) const {
        return ((uiFlags >> bit) & 1) != 0;
    }
};
extern "C" float Projectile_GetSpeed(Projectile* self);

extern "C" bool bhkWorld_Enable(NiAVObject* obj, bool first, bool second, bool third);
extern "C" void bhkUtilFunctions_AddVelocity(NiAVObject* obj, const NiPoint3& velocity, bool first);

typedef NiAVObject* (*FnGet3D)(Projectile*);
typedef void (*FnUpdateWorld)(NiAVObject*, NiUpdateData*);
typedef void (*FnAddChange)(Projectile*, unsigned int);

void Projectile::AddInitialVelocity()
{
    if (!TestFlag(3) && TestFlag(2)
        && TESDataHandler_IsFormIDCreated(DAT_1458cf080, iFormID))
    {
        NiAVObject* obj = ((FnGet3D)vftable[0x460 / 8])(this);
        if (obj != nullptr)
        {
            bhkWorld_Enable(obj, false, true, true);

            NiUpdateData updateData;
            memset(&updateData.pCamera, 0, 20);
            updateData.fTime = 0.0f;
            ((FnUpdateWorld)obj->vftable[0x1a0 / 8])(obj, &updateData);

            bhkWorld_Enable(obj, true, true, true);

            NiPoint3 velocity;
            float y = obj->worldAxis.y;
            velocity.x = obj->worldAxis.x;
            float z = obj->worldAxis.z;
            velocity.y = y;
            velocity.z = z;

            float speed = Projectile_GetSpeed(this);
            velocity.x = velocity.x * speed;
            velocity.y = velocity.y * speed;
            velocity.z = velocity.z * speed;

            bhkUtilFunctions_AddVelocity(obj, velocity, true);
            ((FnAddChange)vftable[0x68 / 8])(this, 4);
        }
    }
}
}   // namespace f4m_140fd5210

// @f4 0x140fd5340
// Projectile::SetMovementDelta   projectile.cpp:4275
namespace f4m_140fd5350 {
// A three-component float vector.  src: reasoned name
struct Vector3 {
    float x;
    float y;
    float z;
};

// The object the vector is stored in.  src: reasoned name
struct VectorOwner {
    char pad00[0x180];
    Vector3 direction;  // +0x180
    char pad18c[0xc8];
    float f254;         // +0x254
    float f258;         // +0x258
};

float NiPoint3_UnitizeGetLength(Vector3* vector);

// Stores the vector, its length, and optionally accumulates the length.  src: reasoned name
void Projectile_SetMovementDelta(VectorOwner* self, const Vector3* vector, bool accumulate)
{
    Vector3* direction = &self->direction;
    direction->x = vector->x;
    direction->y = vector->y;
    direction->z = vector->z;

    float length = NiPoint3_UnitizeGetLength(&self->direction);
    self->f258 = length;

    if (accumulate) {
        length += self->f254;
        self->f254 = length;
    }
}
}   // namespace f4m_140fd5350

// @f4 0x140fd60a0
// Projectile::SpawnMuzzleFlash   projectile.cpp:3780
namespace f4m_140fd60b0 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, void** out);
extern "C" bool Actor_IsKnockedOut(void* self);
extern "C" void MuzzleFlash_SpawnMuzzleFlash(void* self, void* owner);

struct Cls_140fd60b0 {
    uint8_t unk00[0x1a8];
    uint32_t unk_1a8;
    uint8_t unk_1ac[0x44];
    void* unk_1f0;
};

struct RefCounted_140fd60b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Projectile_SpawnMuzzleFlash(Cls_140fd60b0* self)
{
    if (self->unk_1f0 == nullptr) {
        return;
    }

    uint32_t handle = self->unk_1a8;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rdi = nullptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x1a) == 0x41) {
            rdi = ptr;
        }
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            if (rdi == nullptr || !Actor_IsKnockedOut(rdi)) {
                MuzzleFlash_SpawnMuzzleFlash(ptr, self);
            }
        }
        RefCounted_140fd60b0* rc = reinterpret_cast<RefCounted_140fd60b0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140fd60b0

// @f4 0x140fd75e0
// Projectile::Check3DLoaded   projectile.cpp:1466
namespace f4m_140fd75f0 {
// Reports whether the object's sound handle is still valid.  src: traced callee
extern "C" bool Projectile_GetProjectileArtReady(void* pObject);
// Reports whether the object may play its sound.  src: traced callee
extern "C" bool Projectile_GetMuzzleFlashReady(void* pObject);
// Reports whether the attached object is ready.  src: traced callee
extern "C" bool BSMagicShaderParticles_QReady(void* pObject);
// Reports whether the object may start its sound.  src: traced callee
extern "C" bool TES_IsCellLoaded(void* pManager, void* pObject, bool bFlag);
// Starts the object's sound.  src: traced callee
extern "C" void TaskQueueInterface_QueueProjectile3DLoaded(void* pManager, void* pObject);

// The sound manager.  src: data in the executable
extern "C" void* tes_f;
// The sound starter.  src: data in the executable
extern "C" void* TaskQueueInterface_pInstance;

// The object that owns the sound state.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    uint32_t m_uFlags10;        // +0x10
    uint8_t m_pad14[0xa4];
    void* m_pFieldB8;           // +0xb8
    uint8_t m_padC0[0x20];
    void* m_pFieldE0;           // +0xe0
    uint8_t m_padE8[0x110];
    void* m_pField1F8;          // +0x1f8
    uint8_t m_pad200[0x60];
    uint64_t m_uFlags260;       // +0x260
};

// Tells whether the object's sound should start now.  src: reasoned name
bool Projectile_Check3DLoaded(Object* self)
{
    uint8_t bit8 = (uint8_t)(self->m_uFlags260 >> 8) & 1;
    if (bit8 != 0)
        return true;

    uint8_t bit0b = (uint8_t)(self->m_uFlags10 >> 0xb) & 1;
    if (bit0b != 0)
        return false;

    if (self->m_pFieldE0 == NULL)
        return false;

    if (!Projectile_GetProjectileArtReady(self))
        return false;

    if (!Projectile_GetMuzzleFlashReady(self))
        return false;

    if (self->m_pField1F8 != NULL && !BSMagicShaderParticles_QReady(self->m_pField1F8))
        return false;

    if (!TES_IsCellLoaded(tes_f, self->m_pFieldB8, true))
        return false;

    uint8_t bit2a = (uint8_t)(self->m_uFlags260 >> 0x2a) & 1;
    if (bit2a != 0)
        return false;

    TaskQueueInterface_QueueProjectile3DLoaded(TaskQueueInterface_pInstance, self);
    self->m_uFlags260 |= 0x40000000000;

    return false;
}
}   // namespace f4m_140fd75f0

// @f4 0x140fd76a0
// Projectile::GetProjectileArtReady   projectile.cpp:1417
namespace f4m_140fd76b0 {
class NiAVObject;
class QueuedFile;

class Projectile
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
    virtual NiAVObject* Vf134(bool abArg);
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;
    uint8_t pad008[0x1e0 - 8];
    QueuedFile* spProjectileDBFiles;
    uint8_t pad1e8[0x268 - 0x1e8];
    bool bArtRequested;
    bool bAnimationsLoaded;
    uint8_t pad26a[6];
protected:
    bool GetProjectileArtReady();
private:
    void RequestArt();
};

// src: PC_PDB_2019 0x140fd76b0
bool Projectile::GetProjectileArtReady()
{
    bool bReady = (!spProjectileDBFiles && bArtRequested) || Get3D();
    if (!bReady)
    {
        if (!bArtRequested)
            RequestArt();
        else if (spProjectileDBFiles && bAnimationsLoaded && Vf134(false))
            bReady = true;
    }
    return bReady;
}
}   // namespace f4m_140fd76b0

// @f4 0x140fd7740
// Projectile::HasMuzzleFlash   projectile.cpp:1440
namespace f4m_140fd7750 {
struct Name { int BSFixedString_QLength(); };
struct Data { char pad[0xc0]; unsigned int flags; char pad2[0x94]; Name name; };
struct Obj {
    char pad[0xe0]; Data* data;
    bool Projectile_HasMuzzleFlash();
};
bool Obj::Projectile_HasMuzzleFlash() {
    Data* d = data;
    return (static_cast<unsigned char>(d->flags >> 3) & 1) && d->name.BSFixedString_QLength() != 0;
}
}   // namespace f4m_140fd7750

// @f4 0x140fd7780
// Projectile::GetMuzzleFlashReady   projectile.cpp:1447
namespace f4m_140fd7790 {
// src: PC_PDB_2019 0x140fd7790 (declaration types; members are read and written at byte offsets)

uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* NiObject_Clone(uint8_t*);

struct Vol140fd7790_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

bool Projectile_GetMuzzleFlashReady(uint8_t* self)
{
    uint8_t* v0;
    uint64_t t0;
    uint32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    int32_t r6;
    t0 = *(uint64_t*)(self + 0xe0);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc0) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
        r1 = BSFixedString_QLength((uint8_t*)(t0 + (uint64_t)0x158));
        if ((r1 != 0)) {
            if ((*(uint64_t*)(self + 0x1e8) != (uint64_t)0)) {
                if ((*(uint64_t*)(self + 0x1f0) == (uint64_t)0)) {
                    uint32_t tt = ((Vol140fd7790_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x1e8)))->f & 0x70000000;
                    if (((tt - 0x30000000) & 0xefffffff) == 0) {
                        t2 = *(uint64_t*)(self + 0x1e8);
                        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
                        r4 = NiObject_Clone((uint8_t*)t3);
                        t5 = *(uint64_t*)(self + 0x1f0);
                        if ((t5 != (uint64_t)r4)) {
                            if (((uint64_t)r4 != (uint64_t)0)) {
                                _InterlockedIncrement((long*)(r4 + 0x8));
                                v0 = r4;
                            } else {
                                v0 = 0;
                            }
                            *(uint64_t*)(self + 0x1f0) = (uint64_t)v0;
                            if ((t5 != (uint64_t)0)) {
                                r6 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t5 + 0x8), -1);
                                if ((((uint32_t)r6 - 1) == 0)) {
                                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
                                }
                            }
                        }
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace f4m_140fd7790

// @f4 0x140fd7830
// Projectile::ShouldUseDesiredTarget   projectile.cpp:5410
namespace f4m_140fd7840 {
class ArrowProjectile;

bool Projectile_ShouldUseDesiredTarget(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fd7840

// @f4 0x140fd7ac0
// Projectile::AnimationsLoadedCallback   projectile.cpp:1364
namespace f4m_140fd7ad0 {
struct Record_140fd7ad0 { unsigned char unknown[0x269]; bool enabled; };

void Projectile_AnimationsLoadedCallback(Record_140fd7ad0* self)
{
    if (self)
        self->enabled = true;
}
}   // namespace f4m_140fd7ad0

// @f4 0x140fd7ae0
// HealthDamageFunctor::operator()   projectile.cpp:5334
namespace f4m_140fd7af0 {
extern "C" {
bool EffectItem_IsHostile(const void*);
void* BSTSingletonImplicit_QInstance();
bool EffectSetting_CheckConditions(void*, void*, void*);
float EffectItem_GetMagnitude(const void*);
}

struct ActorValueSingleton {
    uint8_t pad0[0xd8];
    void* healthAV;
};

struct EffectSetting {
    uint8_t pad0[0x70];
    uint32_t flags70;
    uint8_t pad74[0x58];
    float weightCC;
    uint8_t padD0[8];
    void* primaryAV;
    uint8_t padE0[0x18];
    void* secondaryAV;
    bool IsDetrimental() const { return (flags70 >> 2) & 1; }
};

struct EffectItem {
    uint8_t pad0[0x10];
    EffectSetting* setting;
};

struct DamageVisitor {
    uint64_t pad0;
    float total;
    uint32_t padC;
    void* target;
    void* caster;
};

extern "C" int32_t HealthDamageFunctor_op_call(DamageVisitor* self, EffectItem* eff) {
    if (EffectItem_IsHostile(eff)) {
        EffectSetting* es = eff->setting;
        if (es->IsDetrimental()) {
            void* av = es->primaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_QInstance())->healthAV == av &&
                EffectSetting_CheckConditions(eff->setting, self->caster, self->target)) {
                float cur1 = self->total;
                self->total = EffectItem_GetMagnitude(eff) + cur1;
            }
            void* av2 = eff->setting->secondaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_QInstance())->healthAV == av2 &&
                EffectSetting_CheckConditions(eff->setting, self->caster, self->target)) {
                float cur = self->total;
                EffectSetting* es2 = eff->setting;
                float weight = es2->secondaryAV ? es2->weightCC : 0.0f;
                self->total = EffectItem_GetMagnitude(eff) * weight + cur;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fd7af0

// @f4 0x140fd7c30
// <lambda_32d8f2827361fddcb1849419d6d99de2>::operator()   aiprocess.h:1380
namespace f4m_140fd7c40 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_32d8f282_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140fd7c40

// @f4 0x140fd7c60
// <lambda_2837d0a94a1a20bf962095726b661801>::operator()   aiprocess.h:1395
namespace f4m_140fd7c70 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2837d0a9_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140fd7c70

// @f4 0x140fd7cc0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_140fd7cd0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140fd7cd0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140fd7cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140fd7cd0
}   // namespace f4m_140fd7cd0

// @f4 0x140fd8720
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_140fd8730 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_140fd8730
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_140fd8730
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_140fd8730
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_140fd8730* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_140fd8730
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_140fd8730
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_140fd8730
{
    Context_140fd8730(const Context_140fd8730& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_140fd8730 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_140fd8730
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_140fd8730
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_140fd8730* shape,
                         unsigned int key, ChildShape_140fd8730* child, void** queryData);
};

struct Walker_140fd8730
{
    void* dispatcher;                       // 0x00
    ChildListener_140fd8730* listener;      // 0x08
    ChildShape_140fd8730* childShape;       // 0x10
};

struct ChildData_140fd8730
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_140fd8730
{
    ChildData_140fd8730 lower;
    ChildData_140fd8730 upper;
};

void hknpTriangleShape_setVertices(ChildShape_140fd8730* child, ChildData_140fd8730* data, ChildData_140fd8730* out0,
                   ChildData_140fd8730* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_140fd8730* walker, Query_140fd8730* query, Context_140fd8730* context,
                   const Filter_140fd8730* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_140fd8730* walker, const Query_140fd8730* query, const Context_140fd8730* context,
                   const Filter_140fd8730* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_140fd8730* shape = (Shape_140fd8730*)query->shape;
    ChildCollection_140fd8730* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_140fd8730 data;
        children->GetChild(i, &data);
        ChildShape_140fd8730* child = walker->childShape;
        ChildBounds_140fd8730 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_140fd8730 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_140fd8730 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_140fd8730

// @f4 0x140fd8960
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_140fd8970 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_140fd8970

// @f4 0x140fd8ca0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_140fd8cb0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_140fd8cb0

// @f4 0x140fd98e0
// InventoryKill::`anonymous namespace'::QEventSource   projectile.cpp:178
namespace f4m_140fd98f0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad6fc8;
extern EventSource evtSource_f;
void QEventSource_2_destroy_evtSource();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* InventoryKill_QEventSource()
{
	if (!(DAT_145ad6fc8 & 1))
	{
		DAT_145ad6fc8 |= 1;
		evtSource_f.kLock.owningThread = 0;
		evtSource_f.kLock.lockCount = 0;
		(void)evtSource_f.kLock;
		InitArray(&evtSource_f.kSinks);
		InitArray(&evtSource_f.kPendingRegister);
		InitArray(&evtSource_f.kPendingUnregister);
		evtSource_f.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource);
	}
	return &evtSource_f;
}
}   // namespace f4m_140fd98f0

// @f4 0x140fd9980
// InventoryKill::NotifyOfInventoryKill   projectile.cpp:195
namespace f4m_140fd9990 {
uint64_t InventoryKill_QEventSource();
void BSTEventSource_Notify(uint64_t object, uint64_t* values);

void InventoryKill_NotifyOfInventoryKill(uint64_t first, uint64_t second, uint64_t third)
{
    uint64_t values[3] = { first, second, third };
    uint64_t object = InventoryKill_QEventSource();
    BSTEventSource_Notify(object, values);
}
}   // namespace f4m_140fd9990

// @f4 0x140fd99b0
// `anonymous namespace'::SetupActiveSound   projectile.cpp:207
namespace f4m_140fd99c0 {
struct AudioSource;
struct AudioListener {
    uint64_t unk00;
};
struct AudioEmitterBase {
    uint8_t unk00[0x20];
};
struct AudioEmitter : public AudioEmitterBase, public AudioListener {
};

struct AudioManager;
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(AudioManager* manager, AudioSource* source, AudioListener* listener, float volume, uint32_t flags, void* callback);
bool BSSoundHandle_IsValid(AudioSource* source);

// Plays the source for the emitter unless it is muted.
void SetupActiveSound_f(AudioSource* source, AudioEmitter* emitter, float volume) {
    if (BSSoundHandle_IsValid(source)) {
        return;
    }
    AudioListener* listener = emitter;
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), source, listener, volume, 0x10, 0);
}
}   // namespace f4m_140fd99c0

// @f4 0x140fd9a20
// `anonymous namespace'::UpdateJob   projectile.cpp:267
namespace f4m_140fd9a30 {
extern "C" void* CELLJobs_GetJobData();
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_3(void* self, void** out);
extern "C" void Projectile_Update(void* a, void* b);

struct RefCounted_140fd9a30 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void UpdateJob_f()
{
    void* rax = CELLJobs_GetJobData();
    void* rdi = rax;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_3(reinterpret_cast<uint8_t*>(rax) + 8, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        Projectile_Update(rbx, rdi);
        RefCounted_140fd9a30* rc = reinterpret_cast<RefCounted_140fd9a30*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140fd9a30

// @f4 0x140fd9a90
// `anonymous namespace'::DoUpdate   projectile.cpp:286
namespace f4m_140fd9aa0 {
struct Ref_140fd9aa0 {
    int refCount;
    virtual void v0();
    virtual void Destroy();
};

struct RefHolder_140fd9aa0 {
    Ref_140fd9aa0* ref;
    void* unknown[3];       // remaining fields of the 0x20-byte result record
};
struct Param_140fd9aa0 {
    uint32_t pad0;
    float scale;
    void* first;
    void* second;
};

class Owner_140fd9aa0 {
public:
    virtual void v0();
    virtual void v1();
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* GetContext();
    void DoUpdate_f(Param_140fd9aa0* p);
};

void* TESObjectREFR_GetHandle(Owner_140fd9aa0* owner, void** tmp) throw();
int CELLJobs_AddJobData(float f, void* a, void* b, bool flag) throw();
void CELLJobs_AnimatedRefJobData_ctor(RefHolder_140fd9aa0* out, float f, void* a, void* b, bool flag) throw();
void Projectile_Update(Owner_140fd9aa0* self, RefHolder_140fd9aa0* ref) throw();
void BSJobs_JobList_AddJob(void* target, void* fn, int arg, void* extra) throw();
void UpdateJob_f();
void CELLJobs_PostRenderUpdateJob();

void Owner_140fd9aa0::DoUpdate_f(Param_140fd9aa0* p)
{
    if (p->first) {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        int id = CELLJobs_AddJobData(p->scale, a, ctx, true);
        BSJobs_JobList_AddJob(p->first, (void*)UpdateJob_f, id, 0);
        BSJobs_JobList_AddJob(p->second, (void*)CELLJobs_PostRenderUpdateJob, id, 0);
    } else {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        RefHolder_140fd9aa0 refHolder;
        CELLJobs_AnimatedRefJobData_ctor(&refHolder, p->scale, a, ctx, false);
        Projectile_Update(this, &refHolder);
        Ref_140fd9aa0* r = refHolder.ref;
        if (r) {
            if (_InterlockedDecrement((long*)&r->refCount) == 0) r->Destroy();
        }
    }
}
}   // namespace f4m_140fd9aa0

// @f4 0x140fd9b90
// <lambda_18394d3d1f885d14bf03714a86260bdf>::operator()   projectile.cpp:435
namespace f4m_140fd9ba0 {
class HandleManager;

struct ProjectileCheckLoadedLambda;

class Projectile {
public:
    uint64_t vtablePtr;
    uint64_t headerData;
    uint32_t formFlags;
    uint32_t pad14;
    uint64_t fields18[20];
    void* parentCell;
    uint64_t fieldsC0[12];
    uint32_t someState;
    uint32_t pad124;
    uint64_t fields128[39];
    uint64_t projectileFlags;

protected:
    bool Check3DLoaded();
    friend struct ProjectileCheckLoadedLambda;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {};

template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& item);
};

class ProjectileBeginUpdateEvent {
public:
    Projectile* pProjectile;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

struct ProjectileManager {
    uint64_t header;
    BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> activeProjectiles;
    uint64_t middleFields[12];
    BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateSource;
};

struct ProjectileCheckLoadedLambda {
    ProjectileManager* pManager;

    uint32_t operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9ba0
uint32_t ProjectileCheckLoadedLambda::operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const {
    arRemove = true;
    Projectile* proj = arProjectile.pObject;
    if (proj) {
        if (((uint8_t)(proj->formFlags >> 21) & 1) == 0 && proj->Check3DLoaded()) {
            pManager->activeProjectiles.Add(arProjectile);
            ProjectileBeginUpdateEvent ev;
            ev.pProjectile = arProjectile.pObject;
            pManager->beginUpdateSource.Notify(ev);
        } else {
            Projectile* p = arProjectile.pObject;
            if (p->parentCell) {
                uint64_t flags = p->projectileFlags;
                if (((uint8_t)(flags >> 25) & 1) == 0 || (p->someState != 0 && ((uint8_t)(flags >> 22) & 1) == 0)) {
                    arRemove = false;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fd9ba0

// @f4 0x140fd9c60
// <lambda_d5e3f59cd69cc32662d089f97067228f>::operator()   projectile.cpp:459
namespace f4m_140fd9c70 {
// A live projectile, as far as the update predicate looks at it.
struct Projectile_140fd9c70
{
    char pad00[0xb8];
    void* pParentCell;              // 0xb8  // src: PDB 1.10.155
    char padc0[0x120 - 0xc0];
    int impactsSize;                // 0x120  // src: PDB 1.10.155 (ImpactsA.iSize)
    char pad124[0x260 - 0x124];
    unsigned long long uiFlags;     // 0x260  // src: PDB 1.10.155
};

struct ProjectileManager_140fd9c70
{
    void* firstField;
};

// src: PDB 1.10.155 `anonymous namespace'::DoUpdate
void DoUpdate_f(Projectile_140fd9c70* projectile, void* params);
// src: PDB 1.10.155 Projectile::Manager::DeleteProjectile
void Projectile_Manager_DeleteProjectile(ProjectileManager_140fd9c70* manager, Projectile_140fd9c70* projectile);

// The functor run over the active projectiles; it keeps the manager that owns
// them and the parameters of the animation update.
// src: PC_PDB_2019 0x140fd9c70
struct Lambda_140fd9c70
{
    ProjectileManager_140fd9c70* manager;   // 0x00
    void* params;                           // 0x08

    int operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const;
};

int Lambda_140fd9c70::operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const
{
    Projectile_140fd9c70* projectile = *arProjectile;

    if (!projectile)
    {
        *arRemove = true;
        return 1;
    }
    // A projectile in a cell is updated unless it is being torn down; a
    // projectile that already hit something updates only while it has impacts
    // left.
    if (projectile->pParentCell
        && (((unsigned char)(projectile->uiFlags >> 25) & 1) == 0
            || (projectile->impactsSize != 0
                && ((unsigned char)(projectile->uiFlags >> 22) & 1) == 0)))
    {
        DoUpdate_f(projectile, this->params);
        return 1;
    }
    Projectile_Manager_DeleteProjectile(this->manager, projectile);
    *arRemove = true;
    return 1;
}
}   // namespace f4m_140fd9c70

// @f4 0x140fd9d00
// <lambda_8640bcf29092e8cce29e12c037e11fd3>::operator()   projectile.cpp:481
namespace f4m_140fd9d10 {
// addr: 0x140fd9d10
// src: public symbol name, PC_PDB_2019 0x140fd9d10

extern "C" {
void Projectile_Manager_DeleteProjectile(void* manager, void* projectile);
void Projectile_Kill(void* projectile);
void DoUpdate_f(void* projectile, void* context);
void BSTArray_Add_4(void* array, void* element);
void BSTArray_Remove(void* array, unsigned int index, unsigned int count);
extern unsigned int DAT_143727830;
}

struct ProjectileVTable_140fd9d10 {
    char pad[0x6e8];
    bool (*isAvailable)(void* self);
};

struct RefObjVTable_140fd9d10 {
    char pad[8];
    void (*release)(void* self);
};

struct RefObj_140fd9d10 {
    RefObjVTable_140fd9d10* vtable;           // 0x00
    unsigned int count;             // 0x08
};

union ProjectileFlags_140fd9d10 {
    unsigned long long value;
    struct {
        unsigned long long unused0 : 22;
        unsigned long long bit22 : 1;
        unsigned long long unused23 : 2;
        unsigned long long bit25 : 1;
        unsigned long long unused26 : 38;
    } bits;
};

struct Projectile_140fd9d10 {
    ProjectileVTable_140fd9d10* vtable;       // 0x000
    char pad0[0x18];                // 0x008
    RefObj_140fd9d10 ref;                     // 0x020
    char pad1[0x88];                // 0x028
    void* field_B8;                 // 0x0b8
    char pad2[0x60];                // 0x0c0
    unsigned int field_120;         // 0x120
    char pad3[0x13c];               // 0x124
    ProjectileFlags_140fd9d10 flags;          // 0x260
};

struct Manager_140fd9d10 {
    char pad0[0x20];
    void** arrayData;               // 0x20
    char pad1[0x8];                 // 0x28
    unsigned int arraySize;         // 0x30
};

struct LambdaCtx_140fd9d10 {
    Manager_140fd9d10* manager;               // 0x00
    void* context;                  // 0x08
};

// src: public symbol name, PC_PDB_2019 0x140fd9d10
int lambda_8640bcf2_op_call(LambdaCtx_140fd9d10* self, Projectile_140fd9d10** projectileHandle, bool* remove)
{
    Manager_140fd9d10* mgr = self->manager;
    Projectile_140fd9d10* projectile = *projectileHandle;
    if (projectile) {
        if (!projectile->field_B8 ||
            (((unsigned char)(projectile->flags.value >> 25) & 1) && (projectile->field_120 == 0 || ((unsigned char)(projectile->flags.value >> 22) & 1)))) {
            Projectile_Manager_DeleteProjectile(mgr, projectile);
            *remove = true;
        } else if (projectile->vtable->isAvailable(projectile)) {
            BSTArray_Add_4(&self->manager->arrayData, projectileHandle);
            if (self->manager->arraySize > DAT_143727830) {
                Projectile_140fd9d10* front = (Projectile_140fd9d10*)self->manager->arrayData[0];
                if (front) {
                    _InterlockedIncrement((long*)&front->ref.count);
                    Projectile_Kill(front);
                    BSTArray_Remove(&self->manager->arrayData, 0, 1);
                    RefObj_140fd9d10* ref = &front->ref;
                    long previous = _InterlockedExchangeAdd((long*)&ref->count, -1);
                    if (((previous - 1) & 0x3ff) == 0) {
                        ref->vtable->release(ref);
                    }
                }
            }
            *remove = true;
        } else {
            DoUpdate_f(*projectileHandle, self->context);
        }
    } else {
        *remove = true;
    }
    return 1;
}
}   // namespace f4m_140fd9d10

// @f4 0x140fd9e10
// <lambda_e7cf0c67979b6e5b29ec3e3569559a62>::operator()   projectile.cpp:524
namespace f4m_140fd9e20 {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update(second argument) through the third and
// returns 1.
uint32_t lambda_e7cf0c67_op_call(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !Projectile_WobbleControl_Update(source);
    return 1;
}
}   // namespace f4m_140fd9e20

// @f4 0x140fd9e40
// <lambda_e7cf0c67979b6e5b29ec3e3569559a62>::<helper_func_cdecl>   projectile.cpp:528
namespace f4m_140fd9e50 {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update through the second argument and returns 1.
uint32_t lambda_e7cf0c67(NegatedResultSource* source, bool* result)
{
    *result = !Projectile_WobbleControl_Update(source, result);
    return 1;
}
}   // namespace f4m_140fd9e50

// @f4 0x140fd9f50
// <lambda_b505f105c4c5b4c01c8fd5c41f7cca49>::operator()   projectile.cpp:555
namespace f4m_140fd9f60 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct ProjectileRemoveLambda;

class Projectile {
public:
    class Manager {
    private:
        friend struct ProjectileRemoveLambda;
        void DeleteProjectile(Projectile& arProjectile);
    };

    Block64 m_blk0;
    Block64 m_blk1;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    void* pParentCell;
    Block64 m_blk2;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
    uint32_t uiShooterHandle;
    uint32_t m_field124;
    uint64_t m_field128;
    uint64_t m_field130;
    uint64_t m_field138;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field240;
    uint64_t m_field248;
    uint64_t m_field250;
    uint64_t m_field258;
    uint64_t uiFlags;

    bool HasFlag25() const {
        return (static_cast<uint8_t>(uiFlags >> 25) & 1) != 0;
    }

    bool HasFlag22() const {
        return (static_cast<uint8_t>(uiFlags >> 22) & 1) != 0;
    }

    bool ShouldDelete() const {
        return !pParentCell || (HasFlag25() && (!uiShooterHandle || HasFlag22()));
    }
};

template <class T>
struct NiPointer {
    T* m_pObject;

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

struct ProjectileRemoveLambda {
    Projectile::Manager* pManager;

    BSContainer::ForEachResult lambda_b505f105_op_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9f60
BSContainer::ForEachResult ProjectileRemoveLambda::lambda_b505f105_op_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const {
    arRemove = (arProjectile == 0);
    if (arProjectile) {
        arRemove = arProjectile->ShouldDelete();
        if (arRemove) {
            pManager->DeleteProjectile(*arProjectile);
        }
    } else {
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140fd9f60

// @f4 0x140fda000
// <lambda_e1a4d50e37f4b1d048ed608bccb1cdbd>::operator()   projectile.cpp:912
namespace f4m_140fda010 {
extern "C" void BSTArray_Add_5(void* self, void* arg);

struct FUN_140fda010_Struct {
    uint32_t* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int lambda_e1a4d50e_op_call(FUN_140fda010_Struct* self, void** param)
{
    void* p = *param;
    if (p != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1A);
        if (value == *self->unk00) {
            BSTArray_Add_5(reinterpret_cast<void*>(self->unk08), reinterpret_cast<void*>(self->unk10));
        }
    }
    ++*reinterpret_cast<uint32_t*>(self->unk10);
    return 1;
}
}   // namespace f4m_140fda010

// @f4 0x140fda050
// <lambda_f005533745bda49f0d64832494e459fe>::operator()   projectile.cpp:2168
namespace f4m_140fda060 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual int vf105();
    virtual void vf106();
    virtual int vf107();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual Object5* vf124(int);
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int, void*, float, unsigned char, float, __int64);
};


int lambda_f0055337_op_call(Object2* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        int result = apArg2->vf105();
        if (result == 1)
        {
            int result2 = apArg2->vf107();
            if (result2 == 1)
            {
                Object5* result3 = (Object5*)apArg1->m0->m0->vf124(3);
                result3->vf2(apArg2, 0, apArg1->m0->m0, 1.0f, 0, 0.0f, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fda060

// @f4 0x140fda110
// <lambda_00d81bc3fe289646378285bf5f1397f7>::operator()   projectile.cpp:3014
namespace f4m_140fda120 {
// Callee from the shared symbol map; result is unused by this function.
void TESObjectREFR_QuickRelease(void* a, void* b, void* c, int d);

// Stand-in vtable layout for the object passed as the second argument.
// Unknown slots are declared by name at their byte offsets.  src: vtable offsets
struct ObjectVTable {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    int (*fn348)(void*);   // 0x348
    void* unk350;          // 0x350
    int (*fn358)(void*);   // 0x358
};

struct Object {
    ObjectVTable* vtable;  // 0x0
};

struct Pair {
    void** first;   // 0x0, dereferenced for the call
    void** second;  // 0x8, dereferenced for the call
};

// Returns 1 when the object satisfies both virtual checks.
int lambda_00d81bc3_op_call(Pair* a1, Object* a2)
{
    if (a2 != 0) {
        if (a2->vtable->fn348(a2) == 1) {
            if (a2->vtable->fn358(a2) == 1) {
                TESObjectREFR_QuickRelease(*a1->first, a2, *a1->second, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fda120

// @f4 0x140fda180
// `anonymous namespace'::NodeHasGeometry   projectile.cpp:3175
namespace f4m_140fda190 {
void BSVisit_TraverseScenegraphGeometries(void* apThis, bool** appResult);

bool NodeHasGeometry_f(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphGeometries(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_140fda190

// @f4 0x140fda230
// <lambda_cbc23d4a0d119f971dcdec548f443ba5>::operator()   projectile.cpp:3382
namespace f4m_140fda240 {
class NiAVObject;
class BGSDecalGroup;

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject() throw();
    virtual void DeleteThis() throw();
    volatile long lRefCount;
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject) throw();
    void Reset() throw()
    {
        IntrusiveSharedObject* pOld = m_pObject;
        if (pOld) {
            m_pObject = 0;
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                pOld->DeleteThis();
        }
    }
    IntrusiveSharedObject* m_pObject;
};

class DECAL_CREATION_DATA {
public:
    uint8_t pad00[0x68];
    IntrusiveObjectPtr spNode;
    uint8_t pad70[0xe0 - 0x70];
    bool bFlag;
};

class BGSDecalManager {
public:
    void AddDecal(DECAL_CREATION_DATA& arData, bool abFlag, BGSDecalGroup* apGroup) throw();
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apNode) throw();
    bool IsBodyStatic() const throw();
};

extern BGSDecalManager* DAT_1458d4660;

struct GeometryProbe {
    bool* pFound;
};

void BSVisit_TraverseScenegraphGeometries(NiAVObject* apNode, GeometryProbe& arProbe) throw();

struct DecalLambda {
    bhkNPCollisionObject** ppCollision;
    NiAVObject** ppRoot;
    bool* pbRootHasGeometry;
    bool* pbKeepStatic;
    bool* pbDoneDynamic;
    DECAL_CREATION_DATA* pData;
    bool* pbFlag;
    BGSDecalGroup** ppGroup;
    bool* pbDoneStatic;
};

// src: PC_PDB_2019 0x140fda240
int lambda_cbc23d4a_op_call(DecalLambda* self, NiAVObject* apNode) throw()
{
    int iResult = 0;
    bool bDynamic = false;
    *self->ppCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (*self->ppCollision) {
        bool bHasGeometry;
        if (apNode == *self->ppRoot) {
            bHasGeometry = *self->pbRootHasGeometry;
        } else {
            bool bFound = false;
            GeometryProbe kProbe;
            kProbe.pFound = &bFound;
            BSVisit_TraverseScenegraphGeometries(apNode, kProbe);
            bHasGeometry = bFound;
        }

        if (bHasGeometry) {
            if ((*self->ppCollision)->IsBodyStatic() && !*self->pbKeepStatic)
                bDynamic = false;
            else
                bDynamic = true;

            if (!*self->pbDoneDynamic && bDynamic) {
                self->pData->spNode = reinterpret_cast<IntrusiveSharedObject*>(apNode);
                self->pData->bFlag = true;
                DAT_1458d4660->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
                *self->pbDoneDynamic = true;
            } else if (!*self->pbDoneStatic && !bDynamic) {
                *self->pbDoneStatic = true;
                self->pData->spNode.Reset();
                self->pData->bFlag = false;
                DAT_1458d4660->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
            }
        } else {
            iResult = 2;
        }

        if (*self->pbDoneStatic && *self->pbDoneDynamic)
            iResult = 1;
        else if (*self->pbDoneDynamic) {
            bool bDoneDynamic = *self->pbDoneDynamic;
            if (bDoneDynamic && bDynamic)
                iResult = 2;
        }
    }
    return iResult;
}
}   // namespace f4m_140fda240

// @f4 0x140fda960
// <lambda_198dabe5cc32e6a9696aa80a0bad0f4e>::operator()   projectile.cpp:5055
namespace f4m_140fda970 {
struct RefCounted_140fda970 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140fda970 {
    void* unk00;
    uint16_t* unk08;
    RefCounted_140fda970** unk10;
};

extern "C" uint32_t lambda_198dabe5_op_call(Cls_140fda970* self, RefCounted_140fda970* ptr)
{
    uint16_t* counter = self->unk08;
    void* head = self->unk00;
    uint16_t val = *counter;
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(head) + 0x56) == val) {
        RefCounted_140fda970** slot = self->unk10;
        RefCounted_140fda970* old = *slot;
        if (old != ptr) {
            if (ptr != nullptr) {
                _InterlockedIncrement(&ptr->refCount);
            }
            *slot = ptr;
            if (old != nullptr) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(RefCounted_140fda970*)>(vtbl[1])(old);
                }
            }
        }
    }
    ++*self->unk08;
    return 0;
}
}   // namespace f4m_140fda970

// @f4 0x140fdaa10
// <lambda_123b9b57bd1a7ed5a6c7a583d46a3b38>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fdaa20 {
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
bool lambda_123b9b57_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fdaa20

// @f4 0x140fdaa90
// <lambda_1960066f9d46cd33da55893b55ca490e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fdaaa0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1960066f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdaaa0

// @f4 0x140fdab10
// <lambda_802bcb618df3292a510499aa1024a9d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fdab20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_802bcb61_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdab20

// @f4 0x140fdaba0
// <lambda_52b130d03906f8214c579739ac081aa6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fdabb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fdabb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fdabb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fdabb0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140fdabb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_52b130d0_op_call(void* context, Entry140fdabb0** item)
{
    EntryManager140fdabb0* manager = DAT_1438ccfd0;
    Entry140fdabb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fdabb0

// @f4 0x140fdabf0
// <lambda_52b130d03906f8214c579739ac081aa6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fdac00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52b130d0(ManagedObject* const& object)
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
}   // namespace f4m_140fdac00

// @f4 0x140fdac70
// <lambda_f4504bd45d375a5604e5f9d20ddfef72>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fdac80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f4504bd4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fdac80

// @f4 0x140fdac90
// <lambda_f4504bd45d375a5604e5f9d20ddfef72>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fdaca0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f4504bd4(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fdaca0

// @f4 0x140fdace0
// <lambda_3c86ea2e7e9328fecf9a3bf759509fa4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fdacf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c86ea2e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fdacf0

// @f4 0x140fdad30
// <lambda_3c86ea2e7e9328fecf9a3bf759509fa4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fdad40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c86ea2e(ManagedObject* const& object)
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
}   // namespace f4m_140fdad40

// @f4 0x140fdadf0
// <lambda_cf24051fed8caaa0c6478a97b199ccb5>::operator()   aiprocess.h:1441
namespace f4m_140fdae00 {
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

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_cf24051f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fdae00

// @f4 0x140fdae30
// <lambda_f60ee4b552d6041024e87d3c6d0da6eb>::operator()   aiprocess.h:1453
namespace f4m_140fdae40 {
void BSTArray_Add_3(void* apArg1);

int lambda_f60ee4b5_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140fdae40

// @f4 0x140fdae70
// <lambda_b4aa06fdd08527d0d21e06abeb69e49e>::operator()   tesobjectrefr.h:1042
namespace f4m_140fdae80 {
void BSTArray_Add_5(void* list, uint32_t* index);

// The part of a form this visitor reads.
struct StackVisitForm {
    uint8_t header[0x1a];
    uint8_t formType;
};

// The part of the stack's extra data this visitor writes.
struct StackVisitCountData {
    uint8_t header[0x20];
    uint32_t count;
};

// An inventory stack: its count and its object.
struct StackVisitEntry {
    uint32_t count;
    StackVisitForm* object;
};

// The object currently being visited and the data that receives its count.
struct StackVisitTarget {
    StackVisitForm* object;
    StackVisitCountData* countData;
};

// What the visitor adds matching objects to.
struct StackVisitOutput {
    uint32_t* formType;
    void* list;
    uint32_t* index;
};

struct StackVisitor {
    StackVisitTarget* target;
    StackVisitOutput* output;
};

// src: reasoned name: per-stack callback that records a stack's object and count and collects objects of one form type
uint32_t StackVisitorVisit(StackVisitor* visitor, StackVisitEntry* entry)
{
    if (entry) {
        StackVisitTarget* target = visitor->target;
        uint32_t count = entry->count;
        target->object = entry->object;
        StackVisitCountData* countData = target->countData;
        if (countData) {
            countData->count = count < 1 ? 1 : count;
        }
        StackVisitOutput* output = visitor->output;
        StackVisitForm* object = visitor->target->object;
        if (object && object->formType == *output->formType) {
            BSTArray_Add_5(output->list, output->index);
        }
        ++*output->index;
    }
    return 1;
}
}   // namespace f4m_140fdae80

// @f4 0x140fdaf20
// <lambda_05db31bbddb2d932a88cc83719252cb9>::operator()   aiprocess.h:1441
namespace f4m_140fdaf30 {
struct Form_140fdaf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fdaf30
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140fdaf30** form);

struct Functor_140fdaf30
{
    const uint8_t* formType;
    Collector_140fdaf30** collector;

    uint32_t operator()(Form_140fdaf30** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_05db31bb_op_call(Functor_140fdaf30* self, Form_140fdaf30** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fdaf30

// @f4 0x140fdaf50
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::Add<Projectile *>   bstarray.inl:629
namespace f4m_140fdaf60 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140fdaf60

// @f4 0x140fdafc0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::Add<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5> > >   bstarray.inl:629
namespace f4m_140fdafd0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* a1, uint64_t* a2);

struct Functor_140fdafd0 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_6(void* pThis, uint32_t* a2) {
    Functor_140fdafd0 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 8);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint32_t tmp = *a2;
        uint64_t* elem = *reinterpret_cast<uint64_t**>(pThis) + idx;
        if (elem) {
            *elem = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp, elem);
        }
    }
    return idx;
}
}   // namespace f4m_140fdafd0

// @f4 0x140fdb700
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e7cf0c67979b6e5b29ec3e3569559a62> >   bstarray.h:614
namespace f4m_140fdb710 {
struct Elem_140fdb710 {
    uint64_t words[8];
};

extern "C" bool Projectile_WobbleControl_Update(Elem_140fdb710* item);

struct Array_140fdb710 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140fdb710* Data() const { return static_cast<Elem_140fdb710*>(data); }

    Elem_140fdb710* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_140fdb710));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_140fdb710* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140fdb710));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_140fdb710 {
    Elem_140fdb710* ptr;
    EndIter_140fdb710(const Array_140fdb710* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_140fdb710() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140fdb710
void Array_140fdb710::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem_140fdb710* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140fdb710(this).ptr && result == 1) {
        bool removeItem = !Projectile_WobbleControl_Update(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140fdb710

// @f4 0x140fdba10
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5> > >   bstarray.inl:1352
namespace f4m_140fdba20 {
void BSPointerHandleManagerInterface_GetSmartPointer(void* context, void** slot);

struct SlotTable_140fdba20
{
    void** items;
};

void BSTArray_ConstructItems_2(SlotTable_140fdba20* table, uint32_t index, uint32_t count, void* context)
{
    void** slot = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
        {
            *slot = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(context, slot);
        }
        ++slot;
    }
}
}   // namespace f4m_140fdba20

// @f4 0x140fdba80
// Find<BSTEventSink<InventoryKill::Event> *,ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *,BSTEventSink<InventoryKill::Event> *>,BSTArrayHeapAllocator,BSTEventSink<InventoryKill::Event> *>   bstarrayalg.h:197
namespace f4m_140fdba90 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fdba90

// @f4 0x140fdbad0
// Find<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator,BSTEventSink<InventoryKill::Event> *>   bstarrayalg.h:220
namespace f4m_140fdbae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbae0

// @f4 0x140fdbb20
// Find<BSTEventSink<ProjectileBeginUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTEventSink<ProjectileBeginUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ProjectileBe   bstarrayalg.h:197
namespace f4m_140fdbb30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbb30

// @f4 0x140fdbb70
// Find<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ProjectileBeginUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140fdbb80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbb80

// @f4 0x140fdbbc0
// Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,P   bstarrayalg.h:197
namespace f4m_140fdbbd0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_5(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fdbbd0

// @f4 0x140fdbc10
// Find<Projectile::ImpactData,<lambda_e7f9581a2421831cddc468aed14d4a0d>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_140fdbc20 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex_140fdbc20(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fdbc20

// @f4 0x140fdbc60
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_00d81bc3fe289646378285bf5f1397f7> >   bstarray.h:712
namespace f4m_140fdbc70 {
// addr: 0x140fdbc70
// src: public symbol name, PC_PDB_2019 0x140fdbc70
// BSTArray of enchantments, ForEach with the lambda that releases every
// enchantment of the matching casting type and delivery on the reference.

namespace BSContainer
{
    enum ForEachResult_140fdbc70 : int
    {
        kStop_140fdbc70 = 0,
        kContinue_140fdbc70 = 1
    };
}

class MagicItem;
class TESBoundObject;

class TESObjectREFR_140fdbc70
{
public:
    void TESObjectREFR_QuickRelease(MagicItem* apItem, TESObjectREFR_140fdbc70* apOther, TESBoundObject* apBound);
};

class EnchantmentItem_140fdbc70
{
public:
    virtual void Unk_000(); virtual void Unk_001(); virtual void Unk_002(); virtual void Unk_003();
    virtual void Unk_004(); virtual void Unk_005(); virtual void Unk_006(); virtual void Unk_007();
    virtual void Unk_008(); virtual void Unk_009(); virtual void Unk_00A(); virtual void Unk_00B();
    virtual void Unk_00C(); virtual void Unk_00D(); virtual void Unk_00E(); virtual void Unk_00F();
    virtual void Unk_010(); virtual void Unk_011(); virtual void Unk_012(); virtual void Unk_013();
    virtual void Unk_014(); virtual void Unk_015(); virtual void Unk_016(); virtual void Unk_017();
    virtual void Unk_018(); virtual void Unk_019(); virtual void Unk_01A(); virtual void Unk_01B();
    virtual void Unk_01C(); virtual void Unk_01D(); virtual void Unk_01E(); virtual void Unk_01F();
    virtual void Unk_020(); virtual void Unk_021(); virtual void Unk_022(); virtual void Unk_023();
    virtual void Unk_024(); virtual void Unk_025(); virtual void Unk_026(); virtual void Unk_027();
    virtual void Unk_028(); virtual void Unk_029(); virtual void Unk_02A(); virtual void Unk_02B();
    virtual void Unk_02C(); virtual void Unk_02D(); virtual void Unk_02E(); virtual void Unk_02F();
    virtual void Unk_030(); virtual void Unk_031(); virtual void Unk_032(); virtual void Unk_033();
    virtual void Unk_034(); virtual void Unk_035(); virtual void Unk_036(); virtual void Unk_037();
    virtual void Unk_038(); virtual void Unk_039(); virtual void Unk_03A(); virtual void Unk_03B();
    virtual void Unk_03C(); virtual void Unk_03D(); virtual void Unk_03E(); virtual void Unk_03F();
    virtual void Unk_040(); virtual void Unk_041(); virtual void Unk_042(); virtual void Unk_043();
    virtual void Unk_044(); virtual void Unk_045(); virtual void Unk_046(); virtual void Unk_047();
    virtual void Unk_048(); virtual void Unk_049(); virtual void Unk_04A(); virtual void Unk_04B();
    virtual void Unk_04C(); virtual void Unk_04D(); virtual void Unk_04E(); virtual void Unk_04F();
    virtual void Unk_050(); virtual void Unk_051(); virtual void Unk_052(); virtual void Unk_053();
    virtual void Unk_054(); virtual void Unk_055(); virtual void Unk_056(); virtual void Unk_057();
    virtual void Unk_058(); virtual void Unk_059(); virtual void Unk_05A(); virtual void Unk_05B();
    virtual void Unk_05C(); virtual void Unk_05D(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void Unk_060(); virtual void Unk_061(); virtual void Unk_062(); virtual void Unk_063();
    virtual void Unk_064(); virtual void Unk_065(); virtual void Unk_066(); virtual void Unk_067();
    virtual void Unk_068();
    virtual int GetCastingType() const;
    virtual void Unk_06A();
    virtual int GetDelivery() const;
};

struct QuickReleaseLambda_140fdbc70
{
    TESObjectREFR_140fdbc70** m_ppRef;
    TESObjectREFR_140fdbc70** m_ppOther;

    BSContainer::ForEachResult_140fdbc70 operator()(EnchantmentItem_140fdbc70* apItem) const
    {
        if (apItem && apItem->GetCastingType() == 1 && apItem->GetDelivery() == 1)
            (*m_ppRef)->TESObjectREFR_QuickRelease((MagicItem*)apItem, *m_ppOther, 0);
        return BSContainer::kContinue_140fdbc70;
    }
};

struct EnchantmentIterator_140fdbc70
{
    EnchantmentItem_140fdbc70** m_pCurrent;

    EnchantmentIterator_140fdbc70(EnchantmentItem_140fdbc70** apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const EnchantmentIterator_140fdbc70& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    EnchantmentIterator_140fdbc70& operator++() { ++m_pCurrent; return *this; }
    EnchantmentItem_140fdbc70*& operator*() const { return *m_pCurrent; }
};

struct EnchantmentArray_140fdbc70
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EnchantmentIterator_140fdbc70 begin() const
    {
        EnchantmentItem_140fdbc70** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem_140fdbc70**)allocator.data;
        return EnchantmentIterator_140fdbc70(pResult);
    }

    EnchantmentIterator_140fdbc70 end() const
    {
        EnchantmentItem_140fdbc70** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem_140fdbc70**)allocator.data + base.size;
        return EnchantmentIterator_140fdbc70(pResult);
    }

    BSContainer::ForEachResult_140fdbc70 BSTArray_ForEach(const QuickReleaseLambda_140fdbc70& arFunctor) const;
};

BSContainer::ForEachResult_140fdbc70 EnchantmentArray_140fdbc70::BSTArray_ForEach(const QuickReleaseLambda_140fdbc70& arFunctor) const
{
    EnchantmentIterator_140fdbc70 kIter = begin();
    EnchantmentIterator_140fdbc70 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (arFunctor(*kIter) == BSContainer::kStop_140fdbc70)
            return BSContainer::kStop_140fdbc70;
    }
    return BSContainer::kContinue_140fdbc70;
}
}   // namespace f4m_140fdbc70

// @f4 0x140fdbd00
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e1a4d50e37f4b1d048ed608bccb1cdbd> >   bstarray.h:712
namespace f4m_140fdbd10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An item of an inventory.  src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
struct Unknown140fdbd10InventoryItem {
    TESForm* pObject;
    void* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140fdbd10Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140fdbd10Functor {
    const void* const* vtable;
    Unknown140fdbd10Allocator* allocator;
};

// A BSScrapArray<uint32_t>.
struct Unknown140fdbd10IndexArray {
    void Add(const uint32_t& item)
    {
        Unknown140fdbd10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown140fdbd10Allocator allocator;
    BSTArrayBase base;
};

// The lambda's captures, all by reference: the form type looked for, the indices found and the running index.
struct Unknown140fdbd10Lambda {
    const uint32_t* formType;
    Unknown140fdbd10IndexArray* indices;
    uint32_t* index;
};

// A position in a BSTArray.
template <class T>
class Unknown140fdbd10Iterator {
public:
    explicit Unknown140fdbd10Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140fdbd10Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140fdbd10Iterator& other) const { return item != other.item; }

    T* item;
};

// BSContainer::ForEachResult
enum Unknown140fdbd10Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140fdbd10
class Unknown140fdbd10Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem> begin()
    {
        Unknown140fdbd10InventoryItem* first = nullptr;
        if (size) {
            first = static_cast<Unknown140fdbd10InventoryItem*>(data);
        }
        return Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem>(first);
    }
    Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem> end()
    {
        Unknown140fdbd10InventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140fdbd10InventoryItem*>(data) + size;
        }
        return Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem>(last);
    }

    // BSTArray<BGSInventoryItem>::ForEach<lambda>  src: PC_PDB_2019 0x140fdbd10
    Unknown140fdbd10Result BSTArray_ForEach_2(const Unknown140fdbd10Lambda& functor);
};

// Collects the index of every item whose form has the type looked for.
Unknown140fdbd10Result Unknown140fdbd10Array::BSTArray_ForEach_2(const Unknown140fdbd10Lambda& functor)
{
    for (auto& item : *this) {
        if (item.pObject && item.pObject->formType == *functor.formType) {
            functor.indices->Add(*functor.index);
        }
        ++*functor.index;
    }
    return kContinue;
}
}   // namespace f4m_140fdbd10

// @f4 0x140fdbde0
// BGSInventoryList::ForEach<<lambda_e1a4d50e37f4b1d048ed608bccb1cdbd> >   bgsinventorylist.h:151
namespace f4m_140fdbdf0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140fdbdf0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140fdbdf0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140fdbdf0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140fdbdf0 {
    explicit ReadLockGuard140fdbdf0(ReadWriteLock140fdbdf0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140fdbdf0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140fdbdf0* lock;
};

struct Collection140fdbdf0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140fdbdf0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140fdbdf0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140fdbdf0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140fdbdf0

// @f4 0x140fdbe30
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_f005533745bda49f0d64832494e459fe> >   bstarray.h:712
namespace f4m_140fdbe40 {
struct Item;
struct Context;

uint32_t lambda_f0055337_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_3(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_f0055337_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fdbe40

// @f4 0x140fdbea0
// TESContainer::ForEachContainerObject<<lambda_b4aa06fdd08527d0d21e06abeb69e49e> >   tescontainer.h:183
namespace f4m_140fdbeb0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A form; its type sits at 0x1a.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140fdbeb0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140fdbeb0Functor {
    const void* const* vtable;
    Unknown140fdbeb0Allocator* allocator;
};

// A BSScrapArray of indices.
struct Unknown140fdbeb0Indices {
    void Add(const uint32_t& value)
    {
        Unknown140fdbeb0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(value);
        }
    }

    Unknown140fdbeb0Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Unknown140fdbeb0Stack {
    void* vtable;
    uint32_t refCount;
    void* next;
    void* extra;
    uint32_t count;
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Unknown140fdbeb0Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// What the inner visit captures: the form type looked for, the array collecting the indices and the running index.
struct Unknown140fdbeb0Match {
    const uint32_t& formType;
    Unknown140fdbeb0Indices& indices;
    uint32_t& index;
};

// Records the index of the item when its object has the form type; counts the item either way.
inline void Visit(const BGSInventoryItem& item, Unknown140fdbeb0Match& match)
{
    if (item.pObject && item.pObject->cFormType == match.formType) {
        match.indices.Add(match.index);
    }
    ++match.index;
}

// What the visit captures: the item to fill and the inner visit.
struct Unknown140fdbeb0Visit {
    BGSInventoryItem& item;
    Unknown140fdbeb0Match& match;
};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult TESContainer_ForEachContainerObject(const Unknown140fdbeb0Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and records the
// index of each entry whose object has the form type.  src: PC_PDB_2019 0x140fdbeb0
BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject(const Unknown140fdbeb0Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Visit(arFunc.item, arFunc.match);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140fdbeb0

// @f4 0x140fdc020
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_00d81bc3fe289646378285bf5f1397f7> >   tesenchantableform.h:84
namespace f4m_140fdc030 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void TESObjectREFR_QuickRelease(uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSTArray_ForEach(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d61f8), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    BSTArray_ForEach((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 1) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 1)) {
    TESObjectREFR_QuickRelease((uint64_t)(*(uint64_t *)*argument4), (uint64_t)(value4), (uint64_t)(*(uint64_t *)argument4[1]), (uint64_t)(0));
  }
  return;
}
}   // namespace f4m_140fdc030

// @f4 0x140fdc110
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_f005533745bda49f0d64832494e459fe> >   tesenchantableform.h:84
namespace f4m_140fdc120 {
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
void BSTArray_ForEach_3(void* target, Output* output);
void lambda_f0055337_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_2(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_3(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_f0055337_op_call(output, value);
    }
}
}   // namespace f4m_140fdc120

// @f4 0x140fdc1c0
// TESObjectREFR::ForEachInventoryItem<<lambda_e1a4d50e37f4b1d048ed608bccb1cdbd> >   tesobjectrefr.h:1031
namespace f4m_140fdc1d0 {
struct BSReadWriteLock_140fdc1d0
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140fdc1d0
{
    ReadLocker_140fdc1d0(BSReadWriteLock_140fdc1d0* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_140fdc1d0()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock_140fdc1d0* lock;
};

struct Table_140fdc1d0
{
    void BSTArray_ForEach_2(void* item) throw(); // adds the item
};

struct Process_140fdc1d0
{
    uint8_t                   unk00[0x58];
    Table_140fdc1d0           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_140fdc1d0 lock;  // 0x78
};

// A queued request for an actor without a process.
struct Request_140fdc1d0
{
    void* source; // 0x00
    void* item;   // 0x08
};

struct Queue_140fdc1d0
{
    void TESContainer_ForEachContainerObject(Request_140fdc1d0* request); // queues the request
};

Queue_140fdc1d0* TESObjectREFR_HasContainer(); // the queue, if it exists
void*            BGSInventoryItem_GetScratchItem(); // the current source

struct Actor_140fdc1d0
{
    void TESObjectREFR_ForEachInventoryItem(void* item, bool immediateOnly);

    uint8_t            unk00[0xF8];
    Process_140fdc1d0* process; // 0xF8
};

// Adds the item to the actor's process, or queues it when the actor has none (unless only immediate adds are wanted).
void Actor_140fdc1d0::TESObjectREFR_ForEachInventoryItem(void* item, bool immediateOnly)
{
    Process_140fdc1d0* p = process;
    if (p)
    {
        ReadLocker_140fdc1d0 locker(&p->lock);
        p->table.BSTArray_ForEach_2(item);
        return;
    }
    if (!immediateOnly)
    {
        Queue_140fdc1d0* queue = TESObjectREFR_HasContainer();
        if (queue)
        {
            Request_140fdc1d0 request;
            request.source = BGSInventoryItem_GetScratchItem();
            request.item = item;
            queue->TESContainer_ForEachContainerObject(&request);
        }
    }
}
}   // namespace f4m_140fdc1d0

// @f4 0x140fdc2a0
// IsInArray<BSTEventSink<InventoryKill::Event> *,ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *,BSTEventSink<InventoryKill::Event> *>,BSTArrayHeapAllocator,BSTEventSink<InventoryKill::Event> *>   bstarrayalg.h:305
namespace f4m_140fdc2b0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc2b0

// @f4 0x140fdc300
// IsInArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator,BSTEventSink<InventoryKill::Event> *>   bstarrayalg.h:310
namespace f4m_140fdc310 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryKill_EventPtrArray& array, BSTEventSinkInventoryKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc310

// @f4 0x140fdc360
// IsInArray<BSTEventSink<ProjectileBeginUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTEventSink<ProjectileBeginUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Project   bstarrayalg.h:305
namespace f4m_140fdc370 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTEventSink<ProjectileBeginUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkProjectileBeginUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkProjectileBeginUpdateEvent* a, const BSTEventSinkProjectileBeginUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key, BSTEventSinkProjectileBeginUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc370

// @f4 0x140fdc3c0
// IsInArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ProjectileBeginUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140fdc3d0 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fdc3d0

// @f4 0x140fdc420
// IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager   bstarrayalg.h:305
namespace f4m_140fdc430 {
// Private type for IsInArray_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140fdc430

// @f4 0x140fdc480
// IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator,Projectile *>   bstarrayalg.h:310
namespace f4m_140fdc490 {
struct SceneObject;

struct ObjectArray
{
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool IsInArray_3(const ObjectArray* array, SceneObject* const& object)
{
    const uint32_t count = array->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (array->objects[index] == object)
            found = index;
    }
    return found != uint32_t(-1);
}
}   // namespace f4m_140fdc490

// @f4 0x140fdc4e0
// BGSLoadGameBuffer::LoadFormID<BGSExplosion>   bgsloadgamebuffer.h:123
namespace f4m_140fdc4f0 {
// src: RTTI
class BGSExplosion : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSExplosion; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, BGSExplosion** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID_2(reader, &formID);
    *out = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140fdc4f0

// @f4 0x140fdc540
// BGSLoadGameBuffer::LoadFormID<BGSMaterialType>   bgsloadgamebuffer.h:123
namespace f4m_140fdc550 {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMaterialType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_4(Reader* reader, BGSMaterialType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID_2(reader, &formID);
    *out = dynamic_cast<BGSMaterialType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140fdc550

// @f4 0x140fdc5a0
// BSVisit::TraverseScenegraphGeometries<<lambda_e365d7fef2ea466c17a36eb7cc8b5328> >   bsnodevisitation.h:165
namespace f4m_140fdc5b0 {
struct Node_140fdc5b0;
struct Leaf_140fdc5b0;

class Object_140fdc5b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140fdc5b0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_140fdc5b0* unk40();
};

struct Node_140fdc5b0 {
    uint8_t field00[0x128];
    Object_140fdc5b0** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Visitor_140fdc5b0 {
    uint8_t* flag;                  
};

int BSVisit_TraverseScenegraphGeometries(Object_140fdc5b0* object, Visitor_140fdc5b0* visitor)
{
    int result = 0;
    if (object)
    {
        if (object->unk40() != 0)
        {
            *visitor->flag = 1;
            result = 1;
        }
        else
        {
            Node_140fdc5b0* node = object->unk20();
            if (node != 0)
            {
                uint32_t count = node->count;
                uint32_t index = 0;
                while (index < count)
                {
                    if (result == 1)
                        break;
                    Object_140fdc5b0* child = node->children[index];
                    result = BSVisit_TraverseScenegraphGeometries(child, visitor);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc5b0

// @f4 0x140fdc660
// BSVisit::TraverseScenegraphNPCollision<<lambda_198dabe5cc32e6a9696aa80a0bad0f4e> >   bsnodevisitation.h:241
namespace f4m_140fdc670 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_198dabe5_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_198dabe5_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc670

// @f4 0x140fdc740
// BSVisit::TraverseScenegraphNPCollision<<lambda_3951ba7e7d986ceb1a09e2341f400625> >   bsnodevisitation.h:241
namespace f4m_140fdc750 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_3951ba7e_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_3951ba7e_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc750

// @f4 0x140fdc820
// BSVisit::TraverseScenegraphNPCollision<<lambda_515f487838d9bf3d9c19022d0b1ea5cd> >   bsnodevisitation.h:241
namespace f4m_140fdc830 {
struct Target_140fdc830 { uint8_t pad00[0x28]; void* match; uint8_t pad30[0x24]; uint16_t cur; uint16_t found; };

struct NiNode_140fdc830;
struct ColObj_140fdc830 {
    virtual void v0();
    virtual void v1();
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();

};
struct NiAVObject_140fdc830 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140fdc830* IsNode();
    uint8_t pad08[0xf8];
    ColObj_140fdc830* colObj;
};
struct NiNode_140fdc830 : public NiAVObject_140fdc830 {
    uint8_t pad108[0x20];
    NiAVObject_140fdc830** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140fdc830 {
    Target_140fdc830* tgt;
    uint32_t operator()(ColObj_140fdc830* c) const {
        if (c == tgt->match) {
            tgt->found = tgt->cur;
        }
        ++tgt->cur;
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140fdc830
uint32_t Traverse_140fdc830(NiAVObject_140fdc830* obj, Functor_140fdc830& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_140fdc830* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_140fdc830* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_140fdc830* child = node->children[i];
                res = Traverse_140fdc830(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_140fdc830

// @f4 0x140fdc8f0
// BSVisit::TraverseScenegraphNodes<<lambda_cbc23d4a0d119f971dcdec548f443ba5> >   bsnodevisitation.h:92
namespace f4m_140fdc900 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_cbc23d4a_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_cbc23d4a_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_cbc23d4a_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fdc900

// @f4 0x140fdc9b0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_140fdc9c0 {
struct hkVector4_140fdc9c0
{
    __m128 m_quad;
};

struct hkTransform_140fdc9c0
{
    hkVector4_140fdc9c0 m_col0;
    hkVector4_140fdc9c0 m_col1;
    hkVector4_140fdc9c0 m_col2;
    hkVector4_140fdc9c0 m_translation;
};

struct QueryFilterData_140fdc9c0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140fdc9c0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140fdc9c0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140fdc9c0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140fdc9c0* queryFilterData, void* targetShape, hkTransform_140fdc9c0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140fdc9c0* targetFilterData, void* queryInfo, const hkTransform_140fdc9c0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140fdc9c0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140fdc9c0

// @f4 0x140fdcb30
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fdcb40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fdcb40

// @f4 0x140fdcb50
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fdcb60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fdcb60

// @f4 0x140fdcb70
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile   bstarray.inl:43
namespace f4m_140fdcb80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fdcb80

// @f4 0x140fdcb90
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fdcba0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fdcba0

// @f4 0x140fdcbb0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fdcbc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fdcbc0

// @f4 0x140fdcc70
// BSTEventSource<InventoryKill::Event>::BSTEventSource<InventoryKill::Event>   bstevent.h:126
namespace f4m_140fdcc80 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCC80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCC80();
};

// Starts unlocked with empty lists.
LockedLists140FDCC80::LockedLists140FDCC80() : flag(false)
{
}
}   // namespace f4m_140fdcc80

// @f4 0x140fdcce0
// BSTEventSource<ProjectileBeginUpdateEvent>::BSTEventSource<ProjectileBeginUpdateEvent>   bstevent.h:126
namespace f4m_140fdccf0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCCF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCCF0();
};

// Starts unlocked with empty lists.
LockedLists140FDCCF0::LockedLists140FDCCF0() : flag(false)
{
}
}   // namespace f4m_140fdccf0

// @f4 0x140fdced0
// hknpShapeCastQuery::hknpShapeCastQuery   hknpcollisionquery.inl:224
namespace f4m_140fdcee0 {
struct hknpShape;

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpBody
{
public:
    hkTransformf m_transform;               // 00
    uint32_t m_flags;                       // 40
    uint32_t m_collisionFilterInfo;         // 44
    const hknpShape* m_shape;               // 48
    uint64_t m_aabbLow;                     // 50 (hkAabb16, first half)
    uint64_t m_aabbHigh;                    // 58 (hkAabb16, second half)
    uint32_t m_id;                          // 60
    uint32_t m_nextAttachedBodyId;          // 64
    uint32_t m_motionId;                    // 68
    uint32_t m_broadPhaseId;                // 6c
    uint16_t m_materialId;                  // 70
    uint8_t m_qualityId;                    // 72
    uint8_t m_timAngle;                     // 73
    uint16_t m_maxTimDistance;              // 74
    uint16_t m_maxContactDistance;          // 76
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId; // 78
    uint16_t m_radiusOfComCenteredBoundingSphere; // 7c
    uint8_t m_spuFlags;                     // 7e
    uint8_t m_shapeSizeDiv16;               // 7f
    uint64_t m_motionToBodyRotation;        // 80
    uint64_t m_userData;                    // 88
};

class hknpCollisionQuery
{
public:
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        m_materialId = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;                   // meaning unknown
    uint16_t m_materialId;                  // 08 (guess: filter data, copied from hknpBody)
    uint32_t m_collisionFilterInfo;         // 0c (guess: filter data, copied from hknpBody)
    uint64_t m_userData;                    // 10 (guess: filter data, copied from hknpBody)
    uint8_t ucUnknown18;                    // meaning unknown
    const hknpShape* m_shape;               // 20
    uint64_t uiUnknown28;                   // meaning unknown
};

class hknpShapeCastQuery : public hknpCollisionQuery
{
public:
    hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end);

    hkcdRay m_ray;                          // 30
    float m_accuracy;                       // 60
    float m_startTolerance;                 // 64
    float m_hitTolerance;                   // 68
    const hknpBody* m_body;                 // 70
};

// src: PC_PDB_2019 0x140fdcee0
hknpShapeCastQuery::hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
    m_shape = body.m_shape;
    m_body = &body;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(end, body.m_transform.getTranslation());
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_ray.m_direction = direction;
    m_ray.m_invDirection = inverse;
    m_ray.m_origin = body.m_transform.getTranslation();
}
}   // namespace f4m_140fdcee0

// @f4 0x140fdcfc0
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fdcfd0 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryKill_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fdcfd0

// @f4 0x140fdd000
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fdd010 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fdd010

// @f4 0x140fdd040
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectil   bstarray.inl:155
namespace f4m_140fdd050 {
// src: reasoned name unknown; kept as the placeholder.

// The handle reference count of a projectile.
class HandleRefObject140fdd050 {
public:
    virtual ~HandleRefObject140fdd050();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

struct Projectile140fdd050 {
    uint8_t unk00[0x20];
    HandleRefObject140fdd050 HandleRefs;
};

// A counted reference to a projectile.
struct ProjectilePointer140fdd050 {
    Projectile140fdd050* pObject;

    ~ProjectilePointer140fdd050()
    {
        if (pObject)
            pObject->HandleRefs.DecRefCount();
    }
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// An array of projectile references.
struct ProjectileArray140fdd050 : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();
};

// Releases every reference, frees the block and destroys the bases.
void ProjectileArray140fdd050::BSTArray_dtor()
{
    ProjectilePointer140fdd050* pItems = static_cast<ProjectilePointer140fdd050*>(data);
    if (pItems) {
        if (size) {
            for (size_t i = size; i; --i, ++pItems)
                pItems->~ProjectilePointer140fdd050();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fdd050

// @f4 0x140fdd0c0
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::~BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fdd0d0 {
// An intrusively reference-counted object; slot 1 is the deleting virtual.
// src: reasoned name
struct RefCounted {
    virtual void Unknown00();
    virtual void DeleteThis();
    long count;  // +0x08
};

// One stored element of the array.  src: reasoned name
struct StoredElement {
    intptr_t key;         // +0x00
    char pad08[8];
    RefCounted* first;    // +0x10
    char pad18[0x10];
    RefCounted* second;   // +0x28
    char pad30[0x30];
};

// The array that owns the elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
    uint32_t pad14;
};

// Destroys the element's payload.  src: reasoned name
extern "C" void bhkCollisionQuery_CancelQuery(StoredElement* element);

// Rewinds the array's element count.  src: BSTArray
extern "C" void BSTArrayBase_dtor(uint32_t* size);

// Destroys the allocator part.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Releases every stored element and frees the array's block.  src: reasoned name
void BSTArray_dtor_4(ElementArray* self)
{
    if (self->allocator.data != NULL)
    {
        uint32_t count = self->size;
        if (count != 0)
        {
            StoredElement* element = reinterpret_cast<StoredElement*>(
                static_cast<char*>(self->allocator.data) + 0x18);

            size_t remaining = count;
            do
            {
                if (element->key != -1)
                    bhkCollisionQuery_CancelQuery(element);

                RefCounted* second = element->second;
                if (second != NULL)
                {
                    long refs = _InterlockedDecrement(&second->count);
                    if (refs == 0)
                        second->DeleteThis();
                }

                RefCounted* first = element->first;
                if (first != NULL)
                {
                    long refs = _InterlockedDecrement(&first->count);
                    if (refs == 0)
                        first->DeleteThis();
                }

                element = reinterpret_cast<StoredElement*>(
                    reinterpret_cast<char*>(element) + 0x60);
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(&self->allocator);
}
}   // namespace f4m_140fdd0d0

// @f4 0x140fdd160
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::~BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140fdd170 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Projectile_WobbleControlArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140fdd170

// @f4 0x140fdd200
// BSTEventSource<InventoryKill::Event>::~BSTEventSource<InventoryKill::Event>
namespace f4m_140fdd210 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140fdd210

// @f4 0x140fdd2a0
// BSTEventSource<ProjectileBeginUpdateEvent>::~BSTEventSource<ProjectileBeginUpdateEvent>
namespace f4m_140fdd2b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140fdd2b0

// @f4 0x140fdd5a0
// `anonymous namespace'::ApplyTypedDamageFunctor::operator()   projectile.cpp:2876
namespace f4m_140fdd5b0 {
extern "C" float EffectItem_GetMagnitude(void* self);
extern "C" void TESObjectREFR_DamageObject(void* self, void* a, float f, int c);

struct Cls_140fdd5b0 {
    uint8_t unk00[0x10];
    void* f10;
};

struct Cls_140fdd5b0_arg {
    uint8_t unk00[0x10];
    uint8_t* f10;
};

extern "C" int ApplyTypedDamageFunctor_op_call(Cls_140fdd5b0* self, Cls_140fdd5b0_arg* arg)
{
    if (arg != nullptr) {
        uint8_t* p = arg->f10;
        if (*reinterpret_cast<int*>(p + 0xd0) == 0x2d) {
            void* rbx = *reinterpret_cast<void**>(p + 0x78);
            float f = EffectItem_GetMagnitude(arg);
            TESObjectREFR_DamageObject(self->f10, rbx, f, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140fdd5b0

// @f4 0x140fdd670
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >::`scalar deleting destructor'
namespace f4m_140fdd680 {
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

extern "C" FUN_140108ae0_Struct* BSPointerHandleSmartPointer_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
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
}   // namespace f4m_140fdd680

// @f4 0x140fdd6f0
// `anonymous namespace'::ApplyTypedDamageFunctor::`scalar deleting destructor'
namespace f4m_140fdd700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVApplyTypedDamageFunctor@?A0x3b4f66ec@@; in an anonymous namespace in the original)
class ApplyTypedDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~ApplyTypedDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ApplyTypedDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ApplyTypedDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ApplyTypedDamageFunctor::~ApplyTypedDamageFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140fdd700

// @f4 0x140fdd740
// BSClonePools::`scalar deleting destructor'
namespace f4m_140fdd750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSClonePools_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSClonePools_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSClonePools_dtor(apArg1, apArg2);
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
}   // namespace f4m_140fdd750

// @f4 0x140fdd7a0
// HealthDamageFunctor::`scalar deleting destructor'
namespace f4m_140fdd7b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVHealthDamageFunctor@@)
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~HealthDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HealthDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HealthDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HealthDamageFunctor::~HealthDamageFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140fdd7b0

// @f4 0x140fdd7f0
// Projectile::`scalar deleting destructor'
namespace f4m_140fdd800 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Projectile;

void Projectile_dtor(Projectile* object);  // Projectile's destructor

// src: RTTI (slot 0 of Projectile's vtable, .?AVProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Projectile* object, unsigned int flags)
{
    Projectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fdd800

// @f4 0x140fdd850
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fdd860 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInventoryKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::Add(BSTEventSinkInventoryKill_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryKill_Event**>(data)[index]) BSTEventSinkInventoryKill_Event*(item);
    }
    return index;
}
}   // namespace f4m_140fdd860

// @f4 0x140fdd8b0
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fdd8c0 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkProjectileBeginUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::Add(BSTEventSinkProjectileBeginUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(data)[index]) BSTEventSinkProjectileBeginUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_140fdd8c0

// @f4 0x140fdd910
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fdd920 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_Add_4(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_140fdd920

// @f4 0x140fdd980
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_140fdd990 {
extern const void* const DAT_142c4a948[];
extern void BSTArray_ConstructDefaultItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSize60(uint8_t* fields) {
    const void* callback[] = {DAT_142c4a948, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_140fdd990

// @f4 0x140fdd9e0
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fdd9f0 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace f4m_140fdd9f0

// @f4 0x140fdda20
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fdda30 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace f4m_140fdda30

// @f4 0x140fdda60
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fdda70 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace f4m_140fdda70

// @f4 0x140fddaa0
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fddab0 {
struct Projectile_ImpactData;  // Projectile::ImpactData

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_ImpactDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(Projectile::ImpactData) */);
}
}   // namespace f4m_140fddab0

// @f4 0x140fddae0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140fddaf0 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_WobbleControlArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace f4m_140fddaf0

// @f4 0x140fddb20
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fddb30 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddb30

// @f4 0x140fddb50
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fddb60 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddb60

// @f4 0x140fddb80
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fddb90 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_Clear(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_Clear(bool a_freeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_140fddb90

// @f4 0x140fddc10
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140fddc20 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Projectile_WobbleControlArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddc20

// @f4 0x140fddc40
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140fddc50 {
extern "C" const float NiPoint3_ZERO;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;
extern "C" const uint32_t BSUntypedPointerHandle_hNull;

namespace bst_cdi_140fddc50 {
struct Vec3 {
    float x, y, z;
    __forceinline Vec3() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
};
struct HandleVal {
    uint32_t v;
    __forceinline HandleVal() : v(BSUntypedPointerHandle_hNull) {}
};
struct Elem {
    Vec3 v00;
    Vec3 v0c;
    uint64_t f18;
    HandleVal f20;
    uint32_t f24;
    uint64_t f28;
    uint64_t f30;
    uint32_t f38;
    uint32_t f3c;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    __forceinline Elem()
        : f18(static_cast<uint64_t>(-1))
        , f20()
        , f28(0)
        , f30(0)
        , f38(0xffffffffu)
        , f3c(0)
        , f40(0)
        , f48(0)
        , f50(0xffffffffu)
        , f54(0)
        , f58(0) {}
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_140fddc50

extern "C" void BSTArray_ConstructDefaultItems(bst_cdi_140fddc50::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_140fddc50;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_140fddc50

// @f4 0x140fddd00
// Projectile::Manager::ContainsProjectile   projectile.h:376
namespace f4m_140fddd10 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }

    // The index of the first element equal to the item, or 0xFFFFFFFF.
    uint32_t Find(void* const& item)
    {
        uint32_t result = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }
};

// Three lists of the same kind of item.
struct TripleList {
    bool Projectile_Manager_ContainsProjectile(void* item);

    uint64_t unk00;
    PointerArray first;
    PointerArray second;
    PointerArray third;
};

// Whether the item is in any of the three lists.
bool TripleList::Projectile_Manager_ContainsProjectile(void* item)
{
    return first.Find(item) != 0xFFFFFFFF || second.Find(item) != 0xFFFFFFFF || third.Find(item) != 0xFFFFFFFF;
}
}   // namespace f4m_140fddd10

// @f4 0x140fdddb0
// BSTSingletonSDMOpStaticBuffer<BSClonePools>::Create   bstsingleton.h:217
namespace f4m_140fdddc0 {
extern uint8_t DAT_145ad6fe0;
void* BSClonePools_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create(void) {
    return BSClonePools_ctor(&DAT_145ad6fe0);
}
}   // namespace f4m_140fdddc0

// @f4 0x140fdddc0
// BSTSingletonSDMOpStaticBuffer<BSClonePools>::Destroy   bstsingleton.h:225
namespace f4m_140fdddd0 {
void BSClonePools_dtor();

void BSTSingletonSDMOpStaticBuffer_Destroy(void)
{
    BSClonePools_dtor();
    return;
}
}   // namespace f4m_140fdddd0

// @f4 0x140fdddd0
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140fddde0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140fddde0

// @f4 0x140fddde0
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140fdddf0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140fdddf0

// @f4 0x140fdddf0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140fdde00 {
// BSTArray_DestructItems_3: destroys a_count reference pointers starting at a_first (dropping each
// reference).

struct RangeHandleRef
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct RangeReference
{
    unsigned char pad00[0x20];
    RangeHandleRef handleRef;
};

struct ReferencePtrArray
{
    void BSTArray_DestructItems_3(unsigned int a_first, unsigned int a_count);

    RangeReference** data;
};

void ReferencePtrArray::BSTArray_DestructItems_3(unsigned int a_first, unsigned int a_count)
{
    RangeReference** entry = &data[a_first];
    for (unsigned int i = 0; i < a_count; ++i, ++entry) {
        RangeReference* reference = *entry;
        if (reference) {
            RangeHandleRef* ref = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fdde00

// @f4 0x140fddf40
// BSTSingletonSDM<BSClonePools,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140fddf50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bf0;
extern SingletonSource DAT_145ad6fe0;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = BSClonePools_ctor(&DAT_145ad6fe0);
}
}   // namespace f4m_140fddf50

// @f4 0x140fddf70
// BSTSingletonSDMBase<BSTSDMTraits<BSClonePools,BSTSingletonSDMOpStaticBuffer<BSClonePools> > >::InitSDM   bstsingleton.h:101
namespace f4m_140fddf80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bf0;
extern SingletonSource DAT_145ad6fe0;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = BSClonePools_ctor(&DAT_145ad6fe0);
}
}   // namespace f4m_140fddf80

// @f4 0x140fddfa0
// BSTSingletonSDM<BSClonePools,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140fddfb0 {
extern void* DAT_1458d4bf0;

void BSClonePools_dtor(void* object);

// Releases DAT_1458d4bf0 through BSClonePools_dtor and clears it.
void BSTSingletonSDM_KillSDM()
{
    if (DAT_1458d4bf0)
    {
        BSClonePools_dtor(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
}
}   // namespace f4m_140fddfb0

// @f4 0x140fddfd0
// BSTSingletonSDMBase<BSTSDMTraits<BSClonePools,BSTSingletonSDMOpStaticBuffer<BSClonePools> > >::KillSDM   bstsingleton.h:128
namespace f4m_140fddfe0 {
extern void* DAT_1458d4bf0;
void BSClonePools_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1458d4bf0 != 0)
    {
        BSClonePools_dtor(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
}
}   // namespace f4m_140fddfe0

// @f4 0x140fde000
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fde010 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryKill_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace f4m_140fde010

// @f4 0x140fde030
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fde040 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace f4m_140fde040

// @f4 0x140fde060
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fde070 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace f4m_140fde070

// @f4 0x140fde090
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fde0a0 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Projectile_WobbleControlArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace f4m_140fde0a0

// @f4 0x140fde0c0
// BSTEventSource<InventoryKill::Event>::Notify   bstevent.h:207
namespace f4m_140fde0d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140fde0d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140fde0d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140fde0d0;
class Unknown140fde0d0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140fde0d0 {
public:
    virtual ~UnknownSink140fde0d0();
    virtual int ProcessEvent(const UnknownEvent140fde0d0* event, Unknown140fde0d0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140fde0d0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140fde0d0*> sinks;
    BSTArray<UnknownSink140fde0d0*> pendingRegisters;
    BSTArray<UnknownSink140fde0d0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140fde0d0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140fde0d0::BSTEventSource_Notify(const UnknownEvent140fde0d0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140fde0d0

// @f4 0x140fde3c0
// BSTEventSource<ProjectileBeginUpdateEvent>::Notify   bstevent.h:207
namespace f4m_140fde3d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140fde3d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140fde3d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140fde3d0;
class Unknown140fde3d0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140fde3d0 {
public:
    virtual ~UnknownSink140fde3d0();
    virtual int ProcessEvent(const UnknownEvent140fde3d0* event, Unknown140fde3d0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140fde3d0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140fde3d0*> sinks;
    BSTArray<UnknownSink140fde3d0*> pendingRegisters;
    BSTArray<UnknownSink140fde3d0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140fde3d0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140fde3d0::BSTEventSource_Notify_2(const UnknownEvent140fde3d0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140fde3d0

// @f4 0x140fde770
// BSTEventSource<InventoryKill::Event>::RegisterSink   bstevent.h:131
namespace f4m_140fde780 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140fde780

// @f4 0x140fde920
// BSTEventSource<ProjectileBeginUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140fde930 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140fde930

// @f4 0x140fdead0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140fdeae0 {
struct RefInner_140fdeae0 {
    virtual void V0();
    virtual void DeleteThis();
    long refCount;
};

struct Ref_140fdeae0 {
    uint8_t unk00[0x20];
    RefInner_140fdeae0 inner;
};

struct Arr_140fdeae0 {
    Ref_140fdeae0** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140fdeae0
void BSTArray_Remove(Arr_140fdeae0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Ref_140fdeae0** it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    Ref_140fdeae0* p = *it;
                    if (p) {
                        RefInner_140fdeae0* r = &p->inner;
                        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
                            r->DeleteThis();
                        }
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref_140fdeae0** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_140fdeae0* p = *it;
            if (p) {
                RefInner_140fdeae0* r = &p->inner;
                if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
                    r->DeleteThis();
                }
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Ref_140fdeae0*));
    arr->base.size -= count;
}
}   // namespace f4m_140fdeae0

// @f4 0x140fdebd0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140fdebe0 {
// A dynamic array of 64-byte elements: the heap block followed by the element count.
struct LargeArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_Remove_2(LargeArray* array, uint32_t first, uint32_t count)
{
    if (count == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, first, first + count,
                              array->base.size - first - count, 0x40);
        array->base.size -= count;
    }
}
}   // namespace f4m_140fdebe0

// @f4 0x140fdec30
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140fdec40 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_Remove(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveAt(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveAt(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140fdec40

// @f4 0x140fdeca0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140fdecb0 {
namespace Projectile {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class WobbleControl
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
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fdecb0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Projectile::WobbleControl>);
}   // namespace f4m_140fdecb0

// @f4 0x140fded40
// BSTArray<BSTEventSink<InventoryKill::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fded50 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fded50

// @f4 0x140fdeda0
// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fdedb0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fdedb0

// @f4 0x140fdee00
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140fdee10 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_3(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_4(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_4(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_3(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140fdee10

// @f4 0x140fdee70
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fdee80 {
// BSTArray_RemoveFast_3: removes a run of counted reference pointers from an array without keeping the order: each pointer
// in the run is destroyed (releasing its reference), the gap is filled from the end of the array (as many elements
// as the run has, or the tail after it when that is shorter), and the size drops by the run's length. References keep
// their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the count in the low 10 bits). The array uses
// include/BSTArray.h; the pointer and the reference are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

// A pointer that holds one reference to a reference object.
class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

struct ReferencePointerArray
{
    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);

    ReferencePointer* data() { return static_cast<ReferencePointer*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ReferencePointerArray::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    ReferencePointer* elements = data() + index;
    for (uint32_t i = 0; i < count; ++i)
        elements[i].~ReferencePointer();
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(ReferencePointer));
    base.size -= count;
}
}   // namespace f4m_140fdee80

// @f4 0x140fdef30
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140fdef40 {
typedef std::aligned_storage<0x40, 8>::type ArrayEntry;

struct ArrayIterator {
    ArrayEntry* entry;

    explicit ArrayIterator(ArrayEntry* value) : entry(value) {}
    ArrayIterator(const ArrayIterator& other) : entry(other.entry) {}
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t IndexOf(ArrayIterator position)
    {
        return static_cast<uint32_t>(position.entry - entries);
    }

    ArrayIterator BSTArray_RemoveFast_5(const ArrayIterator& position);
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

ArrayIterator EntryArray::BSTArray_RemoveFast_5(const ArrayIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t removed = 1;
    const uint32_t trailingCount = count - index - removed;
    const uint32_t moveCount = trailingCount < removed ? trailingCount : removed;
    BSTArrayBase_MoveItems(&count, entries, index, count - moveCount, moveCount, sizeof(ArrayEntry));
    if (!--count)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace f4m_140fdef40

// @f4 0x140fdefc0
// BSTArray<Projectile::WobbleControl,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fdefd0 {
void BSTArray_RemoveFast_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 64);
    array->elements.size -= count;
}
}   // namespace f4m_140fdefd0

// @f4 0x140fdf030
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140fdf040 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140fdf040

// @f4 0x140fdf0e0
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140fdf0f0 {
// A collision query result handle; -1 means "no query".  // src: CommonLibF4
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 data;  // 0x00
};

// An object held by a refcounted pointer: vtable, refcount at 0x08.  // src: CommonLibF4
class NiRefCounted
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08, frees the object once the last reference is gone

    long refCount;              // 0x08
};

// BSTArray<T, Allocator>: the allocator's block, then the element count.  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

namespace Projectile
{
    // One impact recorded by a projectile.  // src: CommonLibF4
    struct ImpactData
    {
        float location[3];                               // 0x00
        float normal[3];                                 // 0x0C
        bhkCollisionQueryResultHandle impactDecalQuery;  // 0x18
        unsigned int collidee;                           // 0x20
        NiRefCounted* collisionObject;                   // 0x28
        void* materialType;                              // 0x30
        int damageLimb;                                  // 0x38
        int collisionLayer;                              // 0x3C
        NiRefCounted* closestBone;                       // 0x40
        int resultOverride;                              // 0x48
        float decalSize;                                 // 0x4C
        unsigned int collisionShapeKey;                  // 0x50
        short targetWorldObjectCount;                    // 0x54
        short targetWorldObjectIndex;                    // 0x56
        bool processed;                                  // 0x58
        bool spellCast;                                  // 0x59
        bool effectSpawned;                              // 0x5A
        bool backface;                                   // 0x5B
    };
}

// What Projectile::ImpactData releases when it is destroyed, seen from its collision query handle:
// the handle itself, then the two refcounted pointers. One element is 0x60 bytes.
// src: CommonLibF4
struct ImpactDataRelease
{
    bhkCollisionQueryResultHandle impactDecalQuery;  // ImpactData + 0x18
    unsigned int collidee;                           // ImpactData + 0x20
    unsigned int pad0C;                              // ImpactData + 0x24
    NiRefCounted* collisionObject;                   // ImpactData + 0x28
    unsigned __int64 pad18[2];                        // ImpactData + 0x30
    NiRefCounted* closestBone;                       // ImpactData + 0x40
    unsigned __int64 pad30[6];                        // ImpactData + 0x48
};

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int count, unsigned int itemSize);

// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int minCount, unsigned int frontCount,
                              unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PC_PDB_2019
extern "C" void BSTArray_ConstructDefaultItems(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
extern "C" void BSTArray_DestructItems_4(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// bhkCollisionQuery::CancelQuery  // src: PC_PDB_2019
extern "C" void bhkCollisionQuery_CancelQuery(bhkCollisionQueryResultHandle* handle);

// src: PC_PDB_2019 0x140fdf0f0
template <>
bool BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    BSTArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                ImpactDataRelease* release = reinterpret_cast<ImpactDataRelease*>(
                    &static_cast<Projectile::ImpactData*>(array->data)->impactDecalQuery);
                __int64 remaining = existingSize;
                do
                {
                    if (release->impactDecalQuery.data != 0xFFFFFFFFFFFFFFFFui64)
                        bhkCollisionQuery_CancelQuery(&release->impactDecalQuery);

                    NiRefCounted* closestBone = release->closestBone;
                    if (closestBone != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&closestBone->refCount);
                        if (newRefCount == 0)
                            closestBone->DeleteThis();
                    }

                    NiRefCounted* collisionObject = release->collisionObject;
                    if (collisionObject != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&collisionObject->refCount);
                        if (newRefCount == 0)
                            collisionObject->DeleteThis();
                    }

                    ++release;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x60);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x60);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_ConstructDefaultItems(array, current, aiNewSize - current);
            }
            else if (aiNewSize < current)
            {
                BSTArray_DestructItems_4(array, aiNewSize, current - aiNewSize);
            }
            else
            {
                BSTArray_ConstructDefaultItems(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_140fdf0f0

// @f4 0x140fdf220
// BSTEventSource<InventoryKill::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140fdf230 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fdf230

// @f4 0x140fdf3c0
// BSTEventSource<ProjectileBeginUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140fdf3d0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_2(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_2(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fdf3d0

// @f4 0x142ab5b70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab5b80 {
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
}   // namespace f4m_142ab5b80

// @f4 0x142ab5ba0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab5bb0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab5bb0

// @f4 0x142ab5bb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab5bc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab5bc0

// @f4 0x142ab5bc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab5bd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab5bd0

// @f4 0x142ab5bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab5be0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab5be0

// @f4 0x142ab5be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab5bf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab5bf0

// @f4 0x142ab5bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab5c00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab5c00

// @f4 0x142ab5c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5c10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab5c10

// @f4 0x142ab5d60
// `dynamic initializer for 'Projectile::spAtLargeCachedShapeS''   projectile.cpp:165
namespace f4m_142ab5d70 {
void atexit_f(void (*)());
void destroy_spAtLargeCachedShapeS();

void init_spAtLargeCachedShapeS()
{
    atexit_f(destroy_spAtLargeCachedShapeS);
}
}   // namespace f4m_142ab5d70

// @f4 0x142ab5d70
// `dynamic initializer for 'Projectile::spPreCachedShape1S''   projectile.cpp:162
namespace f4m_142ab5d80 {
void atexit_f(void (*)());
void destroy_spPreCachedShape1S();

void init_spPreCachedShape1S()
{
    atexit_f(destroy_spPreCachedShape1S);
}
}   // namespace f4m_142ab5d80

// @f4 0x142ab5d80
// `dynamic initializer for 'Projectile::spPreCachedShape2S''   projectile.cpp:163
namespace f4m_142ab5d90 {
void atexit_f(void (*)());
void destroy_spPreCachedShape2S();

void init_spPreCachedShape2S()
{
    atexit_f(destroy_spPreCachedShape2S);
}
}   // namespace f4m_142ab5d90

// @f4 0x142ab5d90
// `dynamic initializer for 'Projectile::spPreCachedShape3S''   projectile.cpp:164
namespace f4m_142ab5da0 {
void atexit_f(void (*)());
void destroy_spPreCachedShape3S();

void init_spPreCachedShape3S()
{
    atexit_f(destroy_spPreCachedShape3S);
}
}   // namespace f4m_142ab5da0

// @f4 0x142ab5da0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5db0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5db0

// @f4 0x142ab5dc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab5dd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab5dd0

// @f4 0x142ab5de0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ab5df0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142ab5df0

// @f4 0x142ab5e00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab5e10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab5e10

// @f4 0x142ab5e10
// `anonymous namespace'::`dynamic initializer for 'ProjectilePowerStr''   projectile.cpp:216
namespace f4m_142ab5e20 {
class BSFixedString;

extern BSFixedString DAT_145ad6f38;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ProjectilePowerStr();

// src: The initializer's string literal supplies the name.
void InitializeIProjectilePowerFixedString()
{
    BSFixedString_ctor(&DAT_145ad6f38, "iProjectilePower");
    atexit_f(destroy_ProjectilePowerStr);
}
}   // namespace f4m_142ab5e20

// @f4 0x142ab5e40
// `anonymous namespace'::`dynamic initializer for 'ProjectilePowerStrFloat''   projectile.cpp:217
namespace f4m_142ab5e50 {
class BSFixedString;

extern BSFixedString DAT_145ad6f40;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ProjectilePowerStrFloat();

// src: The initializer's string literal supplies the name.
void InitializeFProjectilePowerFixedString()
{
    BSFixedString_ctor(&DAT_145ad6f40, "fProjectilePower");
    atexit_f(destroy_ProjectilePowerStrFloat);
}
}   // namespace f4m_142ab5e50

// @f4 0x142ab5f30
// `anonymous namespace'::`dynamic initializer for 'cImpactDecalMaxResults''   projectile.cpp:213
namespace f4m_142ab5f40 {
struct RegistrationEntry;

struct Registry
{
    virtual void Reset();
    virtual void Register(const RegistrationEntry* entry);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_pCollection;
extern RegistrationEntry DAT_1437b2f80;

void SettingT_InitCollection();
void destroy_cImpactDecalMaxResults();
int atexit_f(void (*cleanup)());

struct AllocationContext
{
    int32_t* active;
    int32_t previous;

    void Enter(int32_t selected)
    {
        active = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = selected;
    }

    void Leave()
    {
        *active = previous;
    }
};

void init_cImpactDecalMaxResults()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Register(&DAT_1437b2f80);
    context.Leave();
    atexit_f(destroy_cImpactDecalMaxResults);
}
}   // namespace f4m_142ab5f40

// @f4 0x142ab5f90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab5fa0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab5fa0

// @f4 0x142ab5fb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab5fc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab5fc0

// @f4 0x142ab5fd0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab5fe0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab5fe0

// @f4 0x142ab61b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab61c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab61c0

// @f4 0x142ab61d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab61e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab61e0

// @f4 0x142ab61f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab6200 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6f64;
extern float DAT_145ad6f68;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6f64 = fBS2HkScaleSC_f;
    DAT_145ad6f68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab6200

// @f4 0x142ab6220
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab6230 {
extern const float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f[3];

// Fills a static three-float vector with the same value in every component.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f[0] = fHk2BSScaleSC;
    vHk2BSScaleSC_f[1] = fHk2BSScaleSC;
    vHk2BSScaleSC_f[2] = fHk2BSScaleSC;
}
}   // namespace f4m_142ab6230

// @f4 0x142be8ba0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8bb0 {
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
}   // namespace f4m_142be8bb0

// @f4 0x142be8c00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8c10

// @f4 0x142be8c10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8c20

// @f4 0x142be8c20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8c30

// @f4 0x142be8c30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be8c40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8c40

// @f4 0x142be8c40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8c50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8c50

// @f4 0x142be8c50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be8c60

// @f4 0x142be8c60
// `dynamic atexit destructor for 'Projectile::fMostCommonRadius1S''
namespace f4m_142be8c70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* Projectile_fMostCommonRadius1S;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius1:Combat" (the key of the setting at Projectile_fMostCommonRadius1S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius1_Combat()
{
	Projectile_fMostCommonRadius1S = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius1S));
	Setting_dtor(&Projectile_fMostCommonRadius1S);
}
}   // namespace f4m_142be8c70

// @f4 0x142be8ca0
// `dynamic atexit destructor for 'Projectile::fMostCommonRadius2S''
namespace f4m_142be8cb0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* Projectile_fMostCommonRadius2S;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius2:Combat" (the key of the setting at Projectile_fMostCommonRadius2S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius2_Combat()
{
	Projectile_fMostCommonRadius2S = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius2S));
	Setting_dtor(&Projectile_fMostCommonRadius2S);
}
}   // namespace f4m_142be8cb0

// @f4 0x142be8ce0
// `dynamic atexit destructor for 'Projectile::fMostCommonRadius3S''
namespace f4m_142be8cf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* Projectile_fMostCommonRadius3S;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius3:Combat" (the key of the setting at Projectile_fMostCommonRadius3S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius3_Combat()
{
	Projectile_fMostCommonRadius3S = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius3S));
	Setting_dtor(&Projectile_fMostCommonRadius3S);
}
}   // namespace f4m_142be8cf0

// @f4 0x142be8d20
// `dynamic atexit destructor for 'Projectile::spAtLargeCachedShapeS''
namespace f4m_142be8d30 {
class RefObject_142be8d30 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8d30* Projectile_spAtLargeCachedShapeS;

// Releases the reference held at 0x145ad6f30 and clears it.
void destroy_spAtLargeCachedShapeS()
{
    if (Projectile_spAtLargeCachedShapeS) {
        Projectile_spAtLargeCachedShapeS->RemoveReference();
    }
    Projectile_spAtLargeCachedShapeS = 0;
}
}   // namespace f4m_142be8d30

// @f4 0x142be8d80
// `dynamic atexit destructor for 'Projectile::spPreCachedShape1S''
namespace f4m_142be8d90 {
class RefObject_142be8d90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8d90* Projectile_spPreCachedShape1S;

// Releases the reference held at 0x145ad6f18 and clears it.
void destroy_spPreCachedShape1S()
{
    if (Projectile_spPreCachedShape1S) {
        Projectile_spPreCachedShape1S->RemoveReference();
    }
    Projectile_spPreCachedShape1S = 0;
}
}   // namespace f4m_142be8d90

// @f4 0x142be8de0
// `dynamic atexit destructor for 'Projectile::spPreCachedShape2S''
namespace f4m_142be8df0 {
class RefObject_142be8df0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8df0* Projectile_spPreCachedShape2S;

// Releases the reference held at 0x145ad6f20 and clears it.
void destroy_spPreCachedShape2S()
{
    if (Projectile_spPreCachedShape2S) {
        Projectile_spPreCachedShape2S->RemoveReference();
    }
    Projectile_spPreCachedShape2S = 0;
}
}   // namespace f4m_142be8df0

// @f4 0x142be8e40
// `dynamic atexit destructor for 'Projectile::spPreCachedShape3S''
namespace f4m_142be8e50 {
class RefObject_142be8e50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8e50* Projectile_spPreCachedShape3S;

// Releases the reference held at 0x145ad6f28 and clears it.
void destroy_spPreCachedShape3S()
{
    if (Projectile_spPreCachedShape3S) {
        Projectile_spPreCachedShape3S->RemoveReference();
    }
    Projectile_spPreCachedShape3S = 0;
}
}   // namespace f4m_142be8e50

// @f4 0x142be8ea0
// `anonymous namespace'::`dynamic atexit destructor for 'ProjectilePowerStr''
namespace f4m_142be8eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6f38;
void BSFixedString_dtor(void *object);

void destroy_ProjectilePowerStr() { BSFixedString_dtor(&DAT_145ad6f38); }
}   // namespace f4m_142be8eb0

// @f4 0x142be8eb0
// `anonymous namespace'::`dynamic atexit destructor for 'ProjectilePowerStrFloat''
namespace f4m_142be8ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6f40;
void BSFixedString_dtor(void *object);

void destroy_ProjectilePowerStrFloat() { BSFixedString_dtor(&DAT_145ad6f40); }
}   // namespace f4m_142be8ec0

// @f4 0x142be8f40
// `anonymous namespace'::`dynamic atexit destructor for 'cImpactDecalMaxResults''
namespace f4m_142be8f50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1437b2f80;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "cImpactDecalMaxResults:Combat" (the key of the setting at DAT_1437b2f80)
void DestroyINISetting_cImpactDecalMaxResults_Combat()
{
	DAT_1437b2f80 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1437b2f80));
	Setting_dtor(&DAT_1437b2f80);
}
}   // namespace f4m_142be8f50

// @f4 0x142be8f80
// `InventoryKill::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142be8f90 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad6fa8;
extern ElementArray DAT_145ad6f90;
extern ElementArray DAT_145ad6f78;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145ad6fa8);
    DestroyArray(&DAT_145ad6f90);
    DestroyArray(&DAT_145ad6f78);
}
}   // namespace f4m_142be8f90
