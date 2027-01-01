#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <limits.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x14073a8f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14073a900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073a900

// @f4 0x14073a940
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14073a950 {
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
}   // namespace f4m_14073a950

// @f4 0x14073aa30
// BSTerrainEffect::BoneAdjustment::SampleHeight   bsterraineffect.cpp:153
namespace f4m_14073aa40 {
extern "C" void* tes_f;
extern "C" void TES_GetLandHeight(void* a, void* b, float* out);

extern "C" void BSTerrainEffect_BoneAdjustment_SampleHeight(void* self, float value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rdx = *reinterpret_cast<void**>(p + 0x30);
    float result;
    TES_GetLandHeight(tes_f, reinterpret_cast<uint8_t*>(rdx) + 0xA0, &result);
    *reinterpret_cast<float*>(p + 0x38) = result - value;
}
}   // namespace f4m_14073aa40

// @f4 0x14073b2b0
// BSTerrainEffect::SetupTerrainEffect   bsterraineffect.cpp:394
namespace f4m_14073b2c0 {
// src: PC_PDB_2019 0x14073b2c0

class TESObjectREFR;
class TESObjectCELL;
class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class TES;
class HandleManager;

template <unsigned int BITS, unsigned int SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle {
public:
    H m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class NiMatrix3 {
public:
    float entry[3][3];
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiQuaternion {
public:
    float w, x, y, z;
    void FromRotation(const NiMatrix3& m) throw();
};

class TESObjectREFR {
public:
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
    char m_pad01[0xa0];
    NiPoint3 m_position;

    NiMatrix3& GetOrientation(NiMatrix3& out) const throw();
};

class TESObjectCELL {
};

class TES {
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 pt) throw();
};

extern "C" { extern TES* tes_f; }

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefrHandle& handle, NiPointer<TESObjectREFR>& out) throw();
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

class BSTerrainEffect {
public:
    char m_pad00[0x10];
    TESObjectCELL* pCell;
    char m_pad01[0x24 - 0x20];
    bool bInitialized;
    char m_pad02[0x38 - 0x25];
    NiQuaternion Orientation;
    NiPoint3 Position;
    char m_pad03[0x9c - 0x54];
    RefrHandle hTarget;
    char m_pad04[0xa8 - 0xa0];
    unsigned int uiPhysGroup;

    virtual bool SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw();
    void BeginEffect() throw();
private:
    bool InitializeModel(char const* apEffectName) throw();
};

// src: PC_PDB_2019 0x14073b2c0
bool BSTerrainEffect::SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw()
{
    if (!bInitialized)
    {
        if (InitializeModel(apEffectName))
        {
            hTarget = ahTarget;

            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            NiPointer<TESObjectREFR> localRefr(sptarget);
            if (localRefr.m_pObject)
            {
                NiMatrix3 rot;
                NiMatrix3& m = localRefr.m_pObject->GetOrientation(rot);
                Orientation.FromRotation(m);

                Position = localRefr.m_pObject->m_position;
                TESObjectCELL* cell = tes_f->GetCellForPoint(Position);
                uiPhysGroup = auiPhysWorldCollisionGroup;
                pCell = cell;
                BeginEffect();
                releaseRefr(localRefr.m_pObject);
            }
        }
    }
    return bInitialized;
}
}   // namespace f4m_14073b2c0

// @f4 0x14073b3e0
// BSTerrainEffect::Update   bsterraineffect.cpp:206
namespace f4m_14073b3f0 {
struct Object;
struct Result0;
struct Type2_50;
struct Localm38;
class Type4_88;

struct Member70_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x20];
	float f20;
	unsigned char u24;
	char pad25[0x4b];
	Member70_Object k70;
	Type4_88* p88;
};

struct Result0
{
	char pad00[0x50];
	Type2_50* p50;
};

struct Type2_50
{
	unsigned __int64 u0;
};

struct Localm38
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type4_88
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
	virtual void V40(void*);
};

extern float fCellAppTime;
Result0* NiControllerManager_GetNiControllerManager(Type4_88*);
void BSTerrainEffect_SampleAdjustments(Object*, void*);
void BSTerrainEffect_ApplyAdjustments(Object*);

unsigned int BSTerrainEffect_Update(Object* apThis, float afArg1)
{
	Localm38 kLocalm38;
	Type4_88* v0 = apThis->p88;
	if (v0)
	{
	Result0* r0 = NiControllerManager_GetNiControllerManager(v0);
	if (r0)
	{
	Type2_50* v1 = r0->p50;
	if (r0->p50->u0)
	{
	Type4_88* v2 = apThis->p88;
	float v3 = afArg1 + apThis->f20;
	kLocalm38.u10 = 1;
	kLocalm38.u8 = 0;
	kLocalm38.u18 = 0;
	apThis->f20 = v3;
	float v4 = fCellAppTime;
	kLocalm38.f0 = v4;
	v2->V40(&kLocalm38);
	BSTerrainEffect_SampleAdjustments(apThis, &apThis->k70);
	BSTerrainEffect_ApplyAdjustments(apThis);
	}
	}
	}
	return apThis->u24;
}
}   // namespace f4m_14073b3f0

// @f4 0x14073b7f0
// BSTerrainEffect::GetManagerHandlesSaveLoad   bsterraineffect.cpp:482
namespace f4m_14073b800 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int BSTerrainEffect_GetManagerHandlesSaveLoad(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_14073b800

// @f4 0x14073b800
// BSTerrainEffect::ProcessEvent   bsterraineffect.cpp:522
namespace f4m_14073b810 {
uint32_t BSTerrainEffect_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (value1 != 0) {
        return 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 - 0xc) = static_cast<uint8_t>(0);
    return 0;
}
}   // namespace f4m_14073b810

// @f4 0x14073b820
// BSTerrainEffect::SampleAdjustments   bsterraineffect.cpp:423
namespace f4m_14073b830 {
// src: shared symbol map (class keys and member functions come from the executable's RTTI)

// src: shared symbol map (NiMatrix3 const& in BoneAdjustment::SampleOrientation)
class NiMatrix3 {
public:
    __m128 row[3];
};

class TerrainTransform {
public:
    char pad00[0x70];
    NiMatrix3 rotate;
    NiPoint3 translate;
    char padAC[4];
};

class TES {
public:
    bool GetLandHeight(const NiPoint3& point, float& height);
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class BSTerrainEffect {
public:
    class BoneAdjustment {
    public:
        char pad00[0x30];
        TerrainTransform* object;
        float relativeHeight;
        char pad3C[4];

        void SampleOrientation(const NiMatrix3& rotation);
    };

    typedef BSTArray<BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

private:
    void SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA);

    char pad00[0x88];
    TerrainTransform* view;
};

extern const __m128 DirectX_g_XMIdentityR3;
extern void* tes_f;
void BSTerrainEffect::SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA)
{
    TerrainTransform* view = this->view;
    if (!view) {
        return;
    }
    BoneAdjustment* end = 0;
    BoneAdjustment* adjustment = 0;
    __m128 row0 = _mm_load_ps((const float*)&view->rotate.row[0]);
    __m128 row1 = _mm_load_ps((const float*)&view->rotate.row[1]);
    __m128 row2 = _mm_load_ps((const float*)&view->rotate.row[2]);
    __m128 row3 = DirectX_g_XMIdentityR3;
    float viewHeight = view->translate.z;
    NiMatrix3 rotation;
    NiMatrix3 rotation2 = {
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0x88),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0xDD),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0xEE), _mm_shuffle_ps(row2, row3, 0xEE), 0x88),
    };
    rotation = rotation2;

    if (arAdjustmentsA.size) {
        adjustment = static_cast<BoneAdjustment*>(arAdjustmentsA.data);
        end = adjustment + arAdjustmentsA.size;
    }
    for (BoneAdjustment* p = adjustment; p != end; ++p) {
        BoneAdjustment* adjustment = p;
        float height;
        static_cast<TES*>(tes_f)->GetLandHeight(adjustment->object->translate, height);
        adjustment->relativeHeight = height - viewHeight;
        adjustment->SampleOrientation(rotation);
    }
}
}   // namespace f4m_14073b830

// @f4 0x14073b930
// BSTerrainEffect::ApplyAdjustments   bsterraineffect.cpp:236
namespace f4m_14073b940 {
struct Point4_14073b940
{
    float x;
    float y;
    float z;
    float w;

    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }
    Point4_14073b940& operator=(const Point4_14073b940& o)
    {
        Set(o.x, o.y, o.z, o.w);
        return *this;
    }
};

struct Matrix3_14073b940
{
    Point4_14073b940 entry[3];
};

struct Point3_14073b940
{
    float x;
    float y;
    float z;

    Point3_14073b940() {}
    Point3_14073b940(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    Point3_14073b940& operator=(const Point3_14073b940& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Node_14073b940
{
    char pad00[0x30];
    Matrix3_14073b940 rotate;       // 0x30
    Point3_14073b940 translate;     // 0x60
};

struct Placement_14073b940
{
    Matrix3_14073b940 rotate;       // 0x00
    Node_14073b940* node;           // 0x30
    float zOffset;                  // 0x38
    char pad3c[4];
};

struct PlacementArray_14073b940
{
    Placement_14073b940* data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;

    Placement_14073b940* begin() { return size == 0 ? 0 : data; }
    Placement_14073b940* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_14073b940
{
    char pad00[0x58];
    PlacementArray_14073b940 first;     // 0x58
    PlacementArray_14073b940 second;    // 0x70

    void BSTerrainEffect_ApplyAdjustments();
};

static inline void Apply_14073b940(Placement_14073b940* p)
{
    Point3_14073b940 pos(p->node->translate.x, p->node->translate.y, p->node->translate.z + p->zOffset);
    p->node->translate = pos;
    p->node->rotate = p->rotate;
}

void Owner_14073b940::BSTerrainEffect_ApplyAdjustments()
{
    for (Placement_14073b940* it = first.begin(), *last = first.end(); it != last; ++it)
        Apply_14073b940(it);
    for (Placement_14073b940* it = second.begin(), *last = second.end(); it != last; ++it)
        Apply_14073b940(it);
}
}   // namespace f4m_14073b940

// @f4 0x14073bf00
// <lambda_905efc905177bf0e7fc9dd0361ad3994>::operator()   bsterraineffect.cpp:326
namespace f4m_14073bf10 {
extern "C" {
    void BSTArray_Add(void* param_rcx, void* param_rdx);
}

int32_t lambda_905efc90_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref_1 = *(void**)param_rcx;
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    BSTArray_Add(param_rcx_deref_2, param_rdx_deref);

    return 1;
}
}   // namespace f4m_14073bf10

// @f4 0x14073bf40
// <lambda_8b56bc8aa01b7f50106fb03256f9f5fa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14073bf50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8b56bc8a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073bf50

// @f4 0x14073bfc0
// <lambda_87bcb39cb2d60a74f3200bafee50c271>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14073bfd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_87bcb39c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073bfd0

// @f4 0x14073c090
// <lambda_8d6cb121e0ef20a95295c537f2962fb2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14073c0a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8d6cb121_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14073c0a0

// @f4 0x14073c0b0
// <lambda_8d6cb121e0ef20a95295c537f2962fb2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14073c0c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8d6cb121(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14073c0c0

// @f4 0x14073c100
// <lambda_ecf20a046802861c71f9cb3b437bdb0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14073c110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ecf20a04_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14073c110

// @f4 0x14073c150
// <lambda_ecf20a046802861c71f9cb3b437bdb0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14073c160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ecf20a04(ManagedObject* const& object)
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
}   // namespace f4m_14073c160

// @f4 0x14073c1d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<<l   bsresourceentrycache.h:415
namespace f4m_14073c1e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheKey {  // src: reasoned name from the hash and reference count
    uint32_t hash;
    uint32_t keyIndex;
    uint32_t keyFlags;
    volatile long refCount;
};

struct CacheValue;
struct CacheValueHandle {  // src: reasoned name from the value pointer
    const CacheValue* value;
};

struct CacheValueSource {  // src: reasoned name from the indirect value access
    const CacheValueHandle* handle;
};

struct CacheEntry {  // src: reasoned name from the table slots
    CacheKey key;
    CacheValue* value;
    void* firstLink;
    void* secondLink;
    uint32_t flags;
};

struct CacheAccessState {  // src: reasoned name from the reader count and writer bit
    volatile long nativeValue;

    long CompareExchange(const CacheAccessState& desired, const CacheAccessState& expected)
    {
        return _InterlockedCompareExchange(&nativeValue, desired.nativeValue, expected.nativeValue);
    }

    bool TryPromote()
    {
        CacheAccessState desired = { LONG_MIN };
        CacheAccessState expected = { 1 };
        return CompareExchange(desired, expected) == 1;
    }

    void ExchangeAfterFence(long replacement)
    {
        CacheAccessState desired = { replacement };
        _mm_mfence();
        _InterlockedExchange(&nativeValue, desired.nativeValue);
    }
};

struct CacheLockBackoff {  // src: reasoned name from the spin count and sleep intervals
    uint32_t retries;

    void Wait()
    {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct EntryCache {  // src: reasoned name from the hashed slots and retained entries
    CacheAccessState access;
    CacheEntry** slots;
    uint32_t capacity;
    uint32_t deletedCount;
    uint32_t entryCount;
    uint32_t growthThreshold;
    uint32_t revision;

    CacheEntry* GetOrInsert(const CacheKey& key, const CacheValueSource& source);
};

extern CacheEntry DAT_1436d4100;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

CacheEntry* BSResource_REntryCache_Create(EntryCache* cache, const CacheKey& key);
void BSResource_REntryCache_RemoveTombstones(EntryCache* cache);
CacheEntry** BSResource_REntryCache_Search(EntryCache* cache, const CacheKey& key, CacheEntry* deletedEntry);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void BSResource_EntryBase_ctor(CacheKey* destination, const CacheKey& key);
void BSResource_SDirectory2_Retrieve(const CacheValue* value, CacheValue** destination);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* block);

// src: reasoned name from looking up and inserting a reference-counted entry
CacheEntry* EntryCache::GetOrInsert(const CacheKey& key, const CacheValueSource& source)
{
    CacheEntry* const deletedEntry = &DAT_1436d4100;
    CacheEntry* entry = nullptr;
    CacheLockBackoff backoff = { 0 };
    do {
        long readers = access.nativeValue & LONG_MAX;
        CacheAccessState expected = { readers };
        CacheAccessState desired = { readers + 1 };
        long observed = access.CompareExchange(desired, expected);
        while (observed != readers) {
            if (observed < 0) {
                backoff.Wait();
                readers = access.nativeValue;
            } else {
                readers = observed;
            }
            readers &= LONG_MAX;
            expected.nativeValue = readers;
            desired.nativeValue = readers + 1;
            observed = access.CompareExchange(desired, expected);
        }

        CacheEntry** slot = BSResource_REntryCache_Search(this, key, deletedEntry);
        if (slot) {
            CacheEntry* current = *slot;
            unsigned int replacingDeleted = current == deletedEntry;
            if (!replacingDeleted && current) {
                _InterlockedIncrement(&current->key.refCount);
                entry = current;
                _mm_mfence();
                _InterlockedDecrement(&access.nativeValue);
                continue;
            }

            if (entryCount + 1 < growthThreshold) {
                bool promoted = access.TryPromote();
                if (!promoted) {
                    _InterlockedDecrement(&access.nativeValue);
                    backoff.Wait();
                    continue;
                }

                _mm_mfence();
                entry = BSResource_REntryCache_Create(this, key);
                BSResource_SDirectory2_Retrieve(source.handle->value, &entry->value);
                if (capacity > 32 && deletedCount > capacity / 2) {
                    BSResource_REntryCache_RemoveTombstones(this);
                    uint32_t mask = capacity - 1;
                    uint32_t index = entry->key.hash & mask;
                    CacheEntry** currentSlots = slots;
                    uint32_t remaining = mask;
                    do {
                        if (!currentSlots[index]) {
                            currentSlots[index] = entry;
                            remaining = 1;
                        } else {
                            index = (index * 5 + 1) & mask;
                        }
                    } while (--remaining);
                    ++entryCount;
                    ++revision;
                } else {
                    *slot = entry;
                    deletedCount -= replacingDeleted;
                    ++entryCount;
                    ++revision;
                }
                access.ExchangeAfterFence(0);
                continue;
            }
        }

        bool promoted = access.TryPromote();
        if (!promoted) {
            _InterlockedDecrement(&access.nativeValue);
            backoff.Wait();
            continue;
        }

        _mm_mfence();
        uint32_t newCapacity = capacity << 1;
        CacheEntry** newSlots = static_cast<CacheEntry**>(BSResource_DAP_Allocate(newCapacity * 8));
        memset(newSlots, 0, newCapacity * sizeof(*newSlots));
        for (uint32_t i = 0; i < capacity; ++i) {
            CacheEntry** currentSlots = slots;
            CacheEntry* current = currentSlots[i];
            if (current && current != &DAT_1436d4100) {
                uint32_t mask = newCapacity - 1;
                uint32_t index = mask & current->key.hash;
                uint32_t remaining = mask;
                do {
                    if (!newSlots[index]) {
                        newSlots[index] = current;
                        remaining = 1;
                    } else {
                        index = (index * 5 + 1) & mask;
                    }
                } while (--remaining);
            }
        }

        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        CacheEntry* storage = static_cast<CacheEntry*>(DAT_1438cc980.Allocate(sizeof(CacheEntry), 0, false));
        if (storage) {
            BSResource_EntryBase_ctor(&storage->key, key);
            storage->firstLink = nullptr;
            storage->secondLink = nullptr;
            storage->flags = 0;
            entry = storage;
        } else {
            entry = nullptr;
        }
        BSResource_SDirectory2_Retrieve(source.handle->value, &entry->value);

        uint32_t mask = newCapacity - 1;
        uint32_t index = entry->key.hash & mask;
        uint32_t remaining = mask;
        do {
            if (!newSlots[index]) {
                newSlots[index] = entry;
                remaining = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        } while (--remaining);

        BSResource_DAP_Deallocate(slots);
        uint32_t newThreshold = (newCapacity * 2) / 3;
        capacity = newCapacity;
        slots = newSlots;
        deletedCount = 0;
        if (newThreshold < 16) {
            newThreshold = 16;
        }
        ++entryCount;
        ++revision;
        growthThreshold = newThreshold;

        access.ExchangeAfterFence(0);
    } while (!entry);

    return entry;
}
}   // namespace f4m_14073c1e0

// @f4 0x14073c580
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_14073c590 {
struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(NiMatrix3_IDENTITY), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add(void* object);
};

uint32_t TargetEntryArray::BSTArray_Add(void* object)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(object);
    return index;
}
}   // namespace f4m_14073c590

// @f4 0x14073c600
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode *>   bstarray.inl:629
namespace f4m_14073c610 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(NiMatrix3_IDENTITY), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_2(void* object);
};

// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64> in the 2019 PC symbols; placeholder name kept (template: BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64>)
uint32_t TargetEntryArray::BSTArray_Add_2(void* object)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(object);
    return index;
}
}   // namespace f4m_14073c610

// @f4 0x14073c750
// Find<BSTEventSink<PositionPlayerEvent> *,ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *,BSTEventSink<PositionPlayerEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PositionPlayerEvent> *>   bstarrayalg.h:197
namespace f4m_14073c760 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14073c760

// @f4 0x14073c7a0
// Find<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator,BSTEventSink<PositionPlayerEvent> *>   bstarrayalg.h:220
namespace f4m_14073c7b0 {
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
}   // namespace f4m_14073c7b0

// @f4 0x14073c7f0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_905efc905177bf0e7fc9dd0361ad3994> >   bstarray.h:712
namespace f4m_14073c800 {
// src: PC_PDB_2019 0x14073c800

extern "C" const void* DAT_142c4a948;
extern "C" const void* DAT_142c496c8;
extern "C" const __m128 NiMatrix3_IDENTITY;
extern "C" const __m128 DAT_143848820;
extern "C" const __m128 DAT_143848830;

class NiAVObject;

struct TargetArray {
    char* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t itemSize);

struct AllocatorFunctor {
    const void* vtable;
    TargetArray* allocator;
    AllocatorFunctor(TargetArray* a) : vtable(&DAT_142c4a948), allocator(a) {}
    ~AllocatorFunctor() { vtable = &DAT_142c496c8; }
};

struct FunctorCapture {
    TargetArray* array;
};

struct FunctorClosure {
    FunctorCapture* capture;
};

struct SourceArray {
    const NiAVObject** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

uint32_t BSTArray_ForEach(const SourceArray* self, const FunctorClosure* functor) {
    const NiAVObject* const* cur = self->size == 0 ? nullptr : self->data;
    const NiAVObject* const* end = self->size == 0 ? nullptr : self->data + self->size;
    for (; cur != end; ++cur) {
        const NiAVObject* obj = *cur;
        TargetArray* target = functor->capture->array;
        uint32_t idx = BSTArrayBase_AddUninitialized(&target->size, &AllocatorFunctor(target), target->capacity, 0x40);
        if (idx != (uint32_t)-1) {
            char* elem = target->data + ((size_t)idx << 6);
            if (elem) {
                _mm_store_ps((float*)elem, _mm_load_ps((const float*)&NiMatrix3_IDENTITY));
                _mm_store_ps((float*)elem + 4, _mm_load_ps((const float*)&DAT_143848820));
                _mm_store_ps((float*)elem + 8, _mm_load_ps((const float*)&DAT_143848830));
                *(const NiAVObject**)(elem + 0x30) = obj;
                *(uint32_t*)(elem + 0x38) = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14073c800

// @f4 0x14073c900
// IsInArray<BSTEventSink<PositionPlayerEvent> *,ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *,BSTEventSink<PositionPlayerEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PositionPlayerEvent> *>   bstarrayalg.h:305
namespace f4m_14073c910 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_14073c910

// @f4 0x14073c960
// IsInArray<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator,BSTEventSink<PositionPlayerEvent> *>   bstarrayalg.h:310
namespace f4m_14073c970 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_14073c970

// @f4 0x14073c9c0
// BSVisit::TraverseScenegraphGeometries<EffectBoneFunctor>   bsnodevisitation.h:130
namespace f4m_14073c9d0 {
struct Node_14073c9d0;
struct Leaf_14073c9d0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14073c9d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14073c9d0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14073c9d0* AsLeaf();
};

struct Node_14073c9d0 {
    uint8_t unk00[0x128];
    Object_14073c9d0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int EffectBoneFunctor_op_call(void* visitor, Leaf_14073c9d0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_14073c9d0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14073c9d0* leaf = object->AsLeaf()) {
            result = EffectBoneFunctor_op_call(visitor, leaf);
        } else if (Node_14073c9d0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14073c9d0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14073c9d0

// @f4 0x14073ca80
// BSVisit::TraverseScenegraphGeometries<`anonymous namespace'::InstallPhysHandlerFunctor>   bsnodevisitation.h:130
namespace f4m_14073ca90 {
struct Node_14073ca90;
struct Leaf_14073ca90;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14073ca90 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14073ca90* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14073ca90* AsLeaf();
};

struct Node_14073ca90 {
    uint8_t unk00[0x128];
    Object_14073ca90** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int InstallPhysHandlerFunctor_op_call(void* visitor, Leaf_14073ca90* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_14073ca90* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14073ca90* leaf = object->AsLeaf()) {
            result = InstallPhysHandlerFunctor_op_call(visitor, leaf);
        } else if (Node_14073ca90* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14073ca90* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14073ca90

// @f4 0x14073cb40
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14073cb50 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

Array* BSTArray_ctor(Array* array)
{
    BSTArrayHeapAllocator_ctor(&array->storage);
    BSTArrayBase_ctor(&array->count);
    return array;
}
}   // namespace f4m_14073cb50

// @f4 0x14073cb80
// ConcreteTempEffectFactory<BSTerrainEffect,0>::ConcreteTempEffectFactory<BSTerrainEffect,0>   bstempeffect.h:89
namespace f4m_14073cb90 {
// ConcreteTempEffectFactory<BSTerrainEffect, 0>
struct BSTerrainEffectFactory
{
    const void* vtable;
};

extern const void* const DAT_142cfe3c0[];  // ConcreteTempEffectFactory<BSTerrainEffect, 0> vftable

void ITempEffectFactory_RegisterFactory(uint32_t functorType, BSTerrainEffectFactory* factory);  // TempEffectFactory registry: register type

// src: RTTI ConcreteTempEffectFactory<BSTerrainEffect,0> (constructor: vtable store, then registers the factory)
BSTerrainEffectFactory* BSTerrainEffectFactory_Construct(BSTerrainEffectFactory* factory)
{
    factory->vtable = DAT_142cfe3c0;
    ITempEffectFactory_RegisterFactory(0x0, factory);
    return factory;
}
}   // namespace f4m_14073cb90

// @f4 0x14073cc50
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::~BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14073cc60 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTerrainEffect_BoneAdjustmentArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14073cc60

// @f4 0x14073ccb0
// ConcreteTempEffectFactory<BSTerrainEffect,0>::~ConcreteTempEffectFactory<BSTerrainEffect,0>   bstempeffect.h:96
namespace f4m_14073ccc0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142cfe3c0[];
extern void* DAT_142c5afb8[];
void ITempEffectFactory_UnregisterFactory(unsigned int);

void ConcreteTempEffectFactory_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cfe3c0;
	ITempEffectFactory_UnregisterFactory(0);
	apThis->pVtable = DAT_142c5afb8;
}
}   // namespace f4m_14073ccc0

// @f4 0x14073cd10
// `anonymous namespace'::PhysicsWorldHandler::~PhysicsWorldHandler
namespace f4m_14073cd20 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142cfe3a0[];

void PhysicsWorldHandler_dtor(Object* apThis)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142cfe3a0;
}
}   // namespace f4m_14073cd20

// @f4 0x14073cda0
// EffectBoneFunctor::operator()   bsterraineffect.cpp:315
namespace f4m_14073cdb0 {
// src: PC_PDB_2019 0x14073cdb0

class NiNode;

class NiAVObject
{
public:
    char pad00[0x28];
    NiNode* pParent;   // +0x28
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(Allocator::data); }
    void SetCapacity(uint32_t auiNewCapacity)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiNewCapacity, sizeof(T));
    }
};

namespace BSSkin
{
    class Instance
    {
    public:
        char pad00[0x10];
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> kBones;            // +0x10
        BSTArray<void*, BSTArrayHeapAllocator> kWorldTransforms;               // +0x28
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    NiPointer<BSSkin::Instance> spSkinInstance;   // +0x140
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

namespace BSTerrainEffect
{
    struct BoneAdjustment
    {
        char pad00[0x40];
    };
}

typedef BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

uint32_t BSTArray_Add_2(BoneAdjustmentArray& arArray, NiNode* apNode);

struct EffectBoneFunctor;

struct EffectBoneClosure
{
    EffectBoneFunctor* pThis;
};

void BSTArray_ForEach(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& arArray, const EffectBoneClosure& arFunctor);

struct EffectBoneFunctor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    BoneAdjustmentArray& rTerrainAdjustmentsA;
    BoneAdjustmentArray& rDynamicAdjustmentsA;
};

BSVisit::BSVisitControl EffectBoneFunctor::operator()(BSGeometry* apGeometry)
{
    BSSkin::Instance* pSkin = apGeometry->spSkinInstance;
    if (pSkin) {
        uint32_t uiBoneCount = pSkin->kWorldTransforms.size;
        if (uiBoneCount > 1) {
            rTerrainAdjustmentsA.SetCapacity(rTerrainAdjustmentsA.capacity + uiBoneCount);
            EffectBoneClosure kClosure = { this };
            BSTArray_ForEach(pSkin->kBones, kClosure);
            return BSVisit::BSVISIT_CONTINUE;
        } else if (uiBoneCount == 1) {
            NiNode* pNode = pSkin->kBones.GetData()[0]->pParent;
            if (pNode) {
                BSTArray_Add_2(rDynamicAdjustmentsA, pNode);
            }
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_14073cdb0

// @f4 0x14073ce40
// `anonymous namespace'::InstallPhysHandlerFunctor::operator()   bsterraineffect.cpp:110
namespace f4m_14073ce50 {
void* AllocateDefaultAlignedBytes(uint64_t auiBytes);

class NiRTTI;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        T* obj = rhs.m_pObject;
        if (obj)
        {
            obj->IncRefCount();
        }
        m_pObject = obj;
    }

    T* m_pObject;
};

class NiFixedString
{
public:
    bool operator==(const NiFixedString& rhs) const
    {
        return m_kHandle == rhs.m_kHandle;
    }

    const char* m_kHandle;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const
    {
        return m_pkHead;
    }

    T& GetNext(NiTListItem<T>*& pos) const
    {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
};

class NiPSysModifier : public NiObject
{
public:
    NiFixedString m_kName;
};

class BSPSysHavokUpdateModifier : public NiPSysModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        ICollisionObjectHandler(const void* apVftable) : vftable(apVftable) {}
        const void* vftable;
    };

    void SetCollisionObjectHandler(ICollisionObjectHandler* apHandler);
};

struct NiAVObjectBlock
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
};

class NiParticleSystem : public NiObject
{
public:
    NiPSysModifier* GetModifierByName(const NiFixedString& akName) const
    {
        NiTListItem<NiPSysModifier*>* pos = m_kModifierList.GetHeadPos();
        while (pos)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
            if (modifier && modifier->m_kName == akName)
            {
                return modifier;
            }
        }
        return 0;
    }

    NiAVObjectBlock block10;
    NiAVObjectBlock block50;
    NiAVObjectBlock block90;
    NiAVObjectBlock blockD0;
    NiAVObjectBlock block110;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    NiTPointerList<NiPSysModifier*> m_kModifierList;
};

class BSGeometry : public NiObject
{
public:
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual NiParticleSystem* IsParticleSystem();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

extern NiFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;
extern const NiRTTI NiMeshParticleSystem_ms_RTTI;
extern const NiRTTI BSPSysHavokUpdateModifier_ms_RTTI;
extern const void* DAT_142cfe3d8;

namespace
{
    class PhysicsWorldHandler : public BSPSysHavokUpdateModifier::ICollisionObjectHandler
    {
    public:
        PhysicsWorldHandler(const NiPointer<NiRefObject>& aspWorld, uint32_t auiLayer)
            : ICollisionObjectHandler(&DAT_142cfe3d8), spWorld(aspWorld), uiLayer(auiLayer)
        {
        }

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };

    struct InstallPhysHandlerFunctor
    {
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };
}

// src: PC_PDB_2019 0x14073ce50
BSVisit::BSVisitControl InstallPhysHandlerFunctor::operator()(BSGeometry* apGeometry)
{
    NiParticleSystem* particles = apGeometry->IsParticleSystem();
    if (particles && particles->GetRTTI() == &NiMeshParticleSystem_ms_RTTI)
    {
        NiPSysModifier* modifier = particles->GetModifierByName(BSPSysHavokUpdateModifier_HavokUpdateModTagS);
        if (modifier && modifier->GetRTTI() == &BSPSysHavokUpdateModifier_ms_RTTI)
        {
            BSPSysHavokUpdateModifier* havokModifier = static_cast<BSPSysHavokUpdateModifier*>(modifier);
            void* memory = AllocateDefaultAlignedBytes(sizeof(PhysicsWorldHandler));
            havokModifier->SetCollisionObjectHandler(
                memory ? new (memory) PhysicsWorldHandler(spWorld, uiLayer) : 0);
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_14073ce50

// @f4 0x14073cf40
// ConcreteTempEffectFactory<BSTerrainEffect,0>::`scalar deleting destructor'
namespace f4m_14073cf50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfe3c0[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfe3c0;
    ITempEffectFactory_UnregisterFactory(0, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_14073cf50

// @f4 0x14073cfb0
// BSTerrainEffect::`scalar deleting destructor'
namespace f4m_14073cfc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTerrainEffect_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTerrainEffect_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTerrainEffect_dtor(apArg1, apArg2);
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
}   // namespace f4m_14073cfc0

// @f4 0x14073d010
// BSPSysHavokUpdateModifier::ICollisionObjectHandler::`scalar deleting destructor'
namespace f4m_14073d020 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfe3a0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfe3a0;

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
}   // namespace f4m_14073d020

// @f4 0x14073d060
// `anonymous namespace'::PhysicsWorldHandler::`scalar deleting destructor'
namespace f4m_14073d070 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142cfe3a0[];

Object* PhysicsWorldHandler_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142cfe3a0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14073d070

// @f4 0x14073d0d0
// BSTArray<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14073d0e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14073d0e0

// @f4 0x14073d2b0
// BSTArray<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14073d2c0 {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPositionPlayerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace f4m_14073d2c0

// @f4 0x14073d2f0
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14073d300 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTerrainEffect_BoneAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTerrainEffect::BoneAdjustment) */);
}
}   // namespace f4m_14073d300

// @f4 0x14073d360
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14073d370 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTerrainEffect_BoneAdjustmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14073d370

// @f4 0x14073d390
// ConcreteTempEffectFactory<BSTerrainEffect,0>::Create   bstempeffect.h:104
namespace f4m_14073d3a0 {
class MemoryManager;
class BSTerrainEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTerrainEffect* BSTerrainEffect_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTerrainEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTerrainEffect* ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xb8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSTerrainEffect_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14073d3a0

// @f4 0x14073d440
// BSTerrainEffect::GetType   bsterraineffect.h:60
namespace f4m_14073d450 {
class BSTerrainEffect;

int BSTerrainEffect_GetType(const BSTerrainEffect*)
{
    return 0;
}
}   // namespace f4m_14073d450

// @f4 0x14073d450
// NiMatrix3::MakeRotation   nimatrix3.inl:137
namespace f4m_14073d460 {
struct Point{float x,y,z;};struct Matrix{void NiMatrix3_MakeRotation(float,float,float,float);void NiMatrix3_MakeRotation_2(float,const Point&);};void Matrix::NiMatrix3_MakeRotation_2(float angle,const Point& axis){NiMatrix3_MakeRotation(angle,axis.x,axis.y,axis.z);}
}   // namespace f4m_14073d460

// @f4 0x14073d480
// BSTArray<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14073d490 {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPositionPlayerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace f4m_14073d490

// @f4 0x14073d4d0
// BSTEventSource<PositionPlayerEvent>::RegisterSink   bstevent.h:131
namespace f4m_14073d4e0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14073d4e0

// @f4 0x14073d680
// BSTArray<BSTEventSink<PositionPlayerEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14073d690 {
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
}   // namespace f4m_14073d690

// @f4 0x14073d6e0
// `anonymous namespace'::PhysicsWorldHandler::RemoveFromWorld   bsterraineffect.cpp:83
namespace f4m_14073d6f0 {
void bhkWorld_RemoveObjects(void* target, bool flag, void* extra);

// Reasoned: when the object at 0x08 is set, runs bhkWorld_RemoveObjects on the target (flag set).
struct FUN_14073d6f0_Owner
{
    void PhysicsWorldHandler_RemoveFromWorld(void* target);

    uint64_t unk00;
    void*    object; // 0x08
};

void FUN_14073d6f0_Owner::PhysicsWorldHandler_RemoveFromWorld(void* target)
{
    if (object)
        bhkWorld_RemoveObjects(target, true, NULL);
}
}   // namespace f4m_14073d6f0

// @f4 0x14073d700
// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14073d710 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_14073d710

// @f4 0x14073d740
// BSTEventSource<PositionPlayerEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14073d750 {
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
}   // namespace f4m_14073d750

// @f4 0x142a64510
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a64520 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a64520

// @f4 0x142a64530
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a64540 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a64540

// @f4 0x142a64550
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64560 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64560

// @f4 0x142a64560
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a64570 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a64570

// @f4 0x142a64580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a64590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a64590

// @f4 0x142a645a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a645b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a645b0

// @f4 0x142a645c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a645d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a645d0

// @f4 0x142a645e0
// `anonymous namespace'::`dynamic initializer for 'sBSTerrainEffectFactory''   bsterraineffect.cpp:36
namespace f4m_142a645f0 {
extern unsigned char sBSTerrainEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void destroy_sBSTerrainEffectFactory();

void init_sBSTerrainEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0, sBSTerrainEffectFactory_f);
    atexit_f(destroy_sBSTerrainEffectFactory);
}
}   // namespace f4m_142a645f0

// @f4 0x142a64610
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a64620 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05f54;
extern float DAT_145a05f58;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05f54 = fBS2HkScaleSC_f;
    DAT_145a05f58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a64620

// @f4 0x142a64640
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a64650 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05f44;
extern float DAT_145a05f48;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05f44 = fHk2BSScaleSC;
    DAT_145a05f48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a64650

// @f4 0x142bbd6e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbd6f0 {
struct ReferenceObject {
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    volatile long referenceBits;
};

struct HandleEntry {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;

    ~HandleEntry() {
        ReferenceObject* held = object;
        if (held) {
            const long remaining = _InterlockedExchangeAdd(&held->referenceBits, -1) - 1;
            if ((remaining & 0x3ff) == 0) {
                held->DeleteThis();
            }
        }
    }
};

const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1458cd038[];

void destroy_HandleEntries() {
    // The global end marker follows the last handle entry.
    int32_t index = handleCount - 1;
    HandleEntry* entry = DAT_1458cd038;
    do {
        (--entry)->~HandleEntry();
    } while (--index >= 0);
}
}   // namespace f4m_142bbd6f0

// @f4 0x142bbd790
// `anonymous namespace'::`dynamic atexit destructor for 'sBSTerrainEffectFactory''
namespace f4m_142bbd7a0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfe3c0[];
extern void* sBSTerrainEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(int);

void* destroy_sBSTerrainEffectFactory()
{
    sBSTerrainEffectFactory_f = DAT_142cfe3c0;
    ITempEffectFactory_UnregisterFactory(0);
    sBSTerrainEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd7a0
