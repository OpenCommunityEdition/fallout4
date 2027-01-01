#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140734360
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140734370 {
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
}   // namespace f4m_140734370

// @f4 0x1407343b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407343c0 {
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
}   // namespace f4m_1407343c0

// @f4 0x140734550
// BSTempEffectParticle::Spawn   bstempeffectparticle.cpp:192
namespace f4m_140734560 {
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
  __m128 rows[4];
  static RotationAxes aroundZ(float radians) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, radians);
    __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationAxes a;
    a.rows[0] = x;
    a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX);
    a.rows[2] = DirectX_g_XMIdentityR2;
    a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return a;
  }
};
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 operator*(NiMatrix3 const &rhs) const {
    NiMatrix3 product;
    AxisValue xAxis = AxisValue(static_cast<__m128>(row[0]));
    AxisValue yAxis = AxisValue(static_cast<__m128>(row[1]));
    AxisValue zAxis = AxisValue(static_cast<__m128>(row[2]));
    AxisValue first(static_cast<__m128>(rhs.row[0]));
    AxisValue firstX = first.splat<0>() * xAxis;
    product.row[0] =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    AxisValue second(static_cast<__m128>(rhs.row[1]));
    product.row[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
                     second.splat<2>() * zAxis;
    AxisValue third(static_cast<__m128>(rhs.row[2]));
    product.row[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
                     third.splat<2>() * zAxis;
    return product;
  }
};

class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
  NiPoint3A(const NiPoint3 &point) : x(point.x), y(point.y), z(point.z) {}
};
class BSUtilities {
public:
  static void GetRotationZToVectorTranspose(const NiPoint3A &apVector,
                                            NiMatrix3 &arResult);
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle {
public:
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiMatrix3 &aRotation,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int auiFlags,
                                     NiAVObject *apFollowObject);
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiPoint3 &aVector,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int aiFlags,
                                     NiAVObject *apFollowObject);
};
// src: PC_PDB_2019 0x140734560
BSTempEffectParticle *
BSTempEffectParticle::Spawn(TESObjectCELL *apCell, float afLifetime,
                            const char *apParticleFilename,
                            const NiPoint3 &aVector, const NiPoint3 &aPosition,
                            float afScale, unsigned int aiFlags,
                            NiAVObject *apFollowObject) {
  RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
  NiMatrix3 rotation;
  rotation.row[0] = spin.rows[0];
  rotation.row[1] = spin.rows[1];
  rotation.row[2] = spin.rows[2];
  NiPoint3A aligned(aVector);
  NiMatrix3 particleRot;
  BSUtilities::GetRotationZToVectorTranspose(aligned, particleRot);
  particleRot = particleRot * rotation;
  return Spawn(apCell, afLifetime, apParticleFilename, particleRot, aPosition,
               afScale, aiFlags, apFollowObject);
}
}   // namespace f4m_140734560

// @f4 0x140734cb0
// BSTempEffectParticle::SetDecalImpactData   bstempeffectparticle.cpp:519
namespace f4m_140734cc0 {
void BSTempEffectParticle_StartSounds(void *object);

void BSTempEffectParticle_SetDecalImpactData(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0xe0) = value;
  BSTempEffectParticle_StartSounds(object);
}
}   // namespace f4m_140734cc0

// @f4 0x140734cd0
// BSTempEffectParticle::StartSounds   bstempeffectparticle.cpp:477
namespace f4m_140734ce0 {
struct Inner_140734ce0 {
    uint8_t unk00[0xa0];
    uint8_t unkA0[8];
};

struct Owner_140734ce0 {
    uint8_t unk00[0x30];
    Inner_140734ce0* inner;
    uint8_t unk38[0xa8];
    void* unkE0;
    uint8_t unkE8[8];
    uint8_t unkF0[8];
    uint8_t unkF8[8];
};

struct Request_140734ce0 {
    void* unkE0;
    void* innerData;
    Inner_140734ce0* inner;
    void* dataF0;
    void* dataF8;
    bool enabled;
    bool visible;
    bool unk4a;
    uint64_t unk50;
};

struct Manager_140734ce0;
extern Manager_140734ce0* DAT_1459da120;

void BSTempEffectParticle_StopSounds(Owner_140734ce0* owner);
void BGSImpactManager_PlayImpactDataSounds(Manager_140734ce0* manager, Request_140734ce0* request, uint32_t* result);

void BSTempEffectParticle_StartSounds(Owner_140734ce0* owner)
{
    uint32_t result;
    BSTempEffectParticle_StopSounds(owner);
    Inner_140734ce0* inner = owner->inner;
    if (inner && owner->unkE0)
    {
        Request_140734ce0 request;
        request.unkE0 = owner->unkE0;
        request.innerData = inner->unkA0;
        request.inner = inner;
        request.dataF0 = owner->unkF0;
        request.dataF8 = owner->unkF8;
        request.enabled = true;
        request.visible = true;
        request.unk4a = false;
        request.unk50 = 0;
        BGSImpactManager_PlayImpactDataSounds(DAT_1459da120, &request, &result);
    }
}
}   // namespace f4m_140734ce0

// @f4 0x140734d60
// BSTempEffectParticle::StopSounds   bstempeffectparticle.cpp:494
namespace f4m_140734d70 {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
	Memberf8_Object kf8;
};

unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Stop(void*);
void BSSoundHandle_Release(void*, unsigned char);

void BSTempEffectParticle_StopSounds(Object* apThis)
{
	unsigned char r0 = BSSoundHandle_IsValid(&apThis->kf0);
	if ((unsigned char)r0)
	{
	BSSoundHandle_Stop(&apThis->kf0);
	unsigned char r2 = BSSoundHandle_IsValid(&apThis->kf0);
	if ((unsigned char)r2)
	{
	BSSoundHandle_Release(&apThis->kf0, 1);
	}
	}
	unsigned char r4 = BSSoundHandle_IsValid(&apThis->kf8);
	if ((unsigned char)r4)
	{
	BSSoundHandle_Stop(&apThis->kf8);
	unsigned char r6 = BSSoundHandle_IsValid(&apThis->kf8);
	if ((unsigned char)r6)
	{
	BSSoundHandle_Release(&apThis->kf8, 1);
	}
	}
}
}   // namespace f4m_140734d70

// @f4 0x140734e00
// BSTempEffectParticle::Detach   bstempeffectparticle.cpp:356
namespace f4m_140734e10 {
class ParticleEffectNode;
struct ParticleSystem;
struct ParticleEffectRegistry;

class ParticleEffectParent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Detach(ParticleEffectNode* child);
};

class ParticleEffectNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ParticleSystem* AsParticleSystem();

    char base[0x20];
    ParticleEffectParent* parent;
};

struct TempParticleEffect {
    char base[0x30];
    ParticleEffectNode* node;
};

extern ParticleEffectRegistry* DAT_1458d0aa8;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(ParticleEffectRegistry*, ParticleEffectNode*);
extern void TESObjectREFR_RemoveMasterParticleAddonNodes(ParticleSystem*);

void BSTempEffectParticle_Detach(TempParticleEffect* effect)
{
    if (!effect->node)
        return;

    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, effect->node);
    if (effect->node->parent)
        effect->node->parent->Detach(effect->node);

    ParticleSystem* particles = effect->node->AsParticleSystem();
    if (particles)
        TESObjectREFR_RemoveMasterParticleAddonNodes(particles);
}
}   // namespace f4m_140734e10

// @f4 0x140734e60
// BSTempEffectParticle::Update   bstempeffectparticle.cpp:444
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140734e70 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

class NiMatrix3
{
public:
    struct Row
    {
        float cells[4];
        Row& operator=(const Row& rhs)
        {
            cells[0] = rhs.cells[0];
            cells[1] = rhs.cells[1];
            cells[2] = rhs.cells[2];
            cells[3] = rhs.cells[3];
            return *this;
        }
        operator __m128() const { return _mm_load_ps(cells); }
        Row& operator=(__m128 v)
        {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    union
    {
        float packed[4];
        struct
        {
            NiPoint3 m_Translate;
            float m_fScale;
        };
    };

    NiTransform() : m_fScale(1.0f) {}

    NiTransform operator*(const NiTransform& rhs) const
    {
        NiTransform res;
        for (int r = 0; r < 3; ++r)
        {
            __m128 v = rhs.m_Rotate.row[r];
            __m128 p0 = _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(v, v, 0x00));
            __m128 p1 = _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(v, v, 0x55));
            __m128 p2 = _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(v, v, 0xaa));
            res.m_Rotate.row[r] = _mm_add_ps(_mm_add_ps(p0, p1), p2);
        }
        __m128 tv = _mm_load_ps(rhs.packed);
        __m128 tp = _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(tv, tv, 0x00)),
                _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(tv, tv, 0x55))),
            _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(tv, tv, 0xaa)));
        __m128 selfV = _mm_load_ps(packed);
        _mm_store_ps(res.packed, _mm_add_ps(_mm_mul_ps(tp, _mm_shuffle_ps(selfV, selfV, 0xff)), selfV));
        res.m_fScale = m_fScale * rhs.m_fScale;
        return res;
    }
};

struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), f08(0), f10(0), f18(0) {}

    float fTime;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

class NiAVObject : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52();
    virtual void Update(NiUpdateData& arData);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    NiTransform m_local;
    NiTransform m_world;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSParticleObjectCloneTask;
class NiNode;

class BSTempEffect : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42();
    virtual bool Update(float afTimeDelta);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
};

class BSTempEffectParticle : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
    bool CheckAttachParticleObject();

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    uint64_t ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    uint32_t uiUnused94;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
};

bool BSTempEffectParticle::Update(float afTimeDelta)
{
    if (CheckAttachParticleObject())
    {
        bool bResult = BSTempEffect::Update(afTimeDelta);

        if (spFollowObject && spFollowObject->m_uiRefCount == 1)
            spFollowObject = 0;

        if (spParticleObject && spFollowObject)
        {
            NiTransform newTransform = spFollowObject->m_world * kFollowOffset;
            spParticleObject->m_local.m_Translate = newTransform.m_Translate;
            spParticleObject->m_local.m_Rotate = newTransform.m_Rotate;
            spParticleObject->m_local.m_fScale = AbsFloat(newTransform.m_fScale);

            NiUpdateData updateData;
            spParticleObject->Update(updateData);
        }

        return bResult;
    }
    return true;
}
}   // namespace f4m_140734e70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140735030
// BSTempEffectParticle::CheckAttachParticleObject   bstempeffectparticle.cpp:316
namespace f4m_140735040 {
// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        T* pNew = arOther.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // Lets go of the object.
    void Clear()
    {
        T* pOld = m_pObject;
        if (pOld)
        {
            m_pObject = 0;
            pOld->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile; with a plain
        // member the task pointer is not read again after the state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };
}

// Handle to a model in the model database.
class ModelDBHandle
{
public:
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }

    BSResource::EntryBase* pEntry;   // 0x0
};

// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned char pad_08[0x28];
    unsigned int  uiRefCount;   // 0x30
    int           eState;       // 0x34
};

// Clones a particle object from its model on a background thread once the model is loaded.
class BGSParticleObjectCloneTask : public IOTask
{
public:
    enum
    {
        STATE_DONE = 5
    };

    unsigned char         pad_38[0x8];
    ModelDBHandle         hModel;     // 0x40
    unsigned char         pad_48[0x8];
    NiPointer<NiAVObject> spClone;    // 0x50
    int                   iQueued;    // 0x58
};

class BackgroundProcessThread
{
public:
    void AddTask(IOTask* apTask);
};

class ModelLoader
{
public:
    unsigned char            pad_0000[0x1300];
    BackgroundProcessThread* pBackgroundThread;   // 0x1300
};

// ModelLoader* pinstanceS
extern ModelLoader* DAT_1458cee90;

class BGSDecalEmitter;

class TaskQueueInterface
{
public:
    void QueueAddDecalEmitter(BGSDecalEmitter* apEmitter);
};

// The task queue interface singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class BSTempEffectParticle
{
public:
    bool CheckAttachParticleObject();

protected:
    void Init();

public:
    unsigned char                         pad_00[0x30];       // BSTempEffect
    NiPointer<NiAVObject>                 spParticleObject;   // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;        // 0x38
    ModelDBHandle                         ModelHandle;        // 0x40
    NiPointer<NiNode>                     spParentNode;       // 0x48
    unsigned char                         pad_50[0x98];
    BGSDecalEmitter*                      pDecalEmitter;      // 0xe8
};

// src: PC_PDB_2019 0x140735040
// Answers whether the effect has its particle object. While a clone task is outstanding it first queues the
// task once the model has loaded, then waits for it to finish, takes the clone, initialises the effect and
// drops the task and the parent node.
bool BSTempEffectParticle::CheckAttachParticleObject()
{
    bool bResult = false;
    if (spCloneTask)
    {
        if (spCloneTask->iQueued == 0)
        {
            if (spCloneTask->hModel.IsLoaded())
            {
                spCloneTask->iQueued = 1;
                DAT_1458cee90->pBackgroundThread->AddTask(spCloneTask);
            }
        }
        else if (spCloneTask->eState == BGSParticleObjectCloneTask::STATE_DONE)
        {
            spParticleObject = spCloneTask->spClone;
            Init();
            if (pDecalEmitter)
                TaskQueueInterface_pInstance->QueueAddDecalEmitter(pDecalEmitter);
            spCloneTask.Clear();
            spParentNode.Clear();
            bResult = true;
        }
    }
    else
        bResult = true;
    return bResult;
}
}   // namespace f4m_140735040

// @f4 0x140735150
// BSTempEffectParticle::BSTempEffectParticle   bstempeffectparticle.cpp:184
namespace f4m_140735160 {
struct BSTempEffectParticle;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct NiAVObject;

struct Object6
{
    float m0[4];
    float m10[4];
    float m20[4];
};

struct Object7
{
    float m0;
    float m4;
    float m8;
    Object7& operator=(const Object7& o)
    {
        m0 = o.m0;
        m4 = o.m4;
        m8 = o.m8;
        return *this;
    }
};

struct BSTempEffectParticle
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    float m50[4];
    float m60[4];
    float m70[4];
    Object7 Position;
    float fScale;
    unsigned int uiFlags;
    uint8_t pad94[0x4];
    void* m98;
    unsigned char ma0;
    uint8_t pada1[0x3b];
    int mdc;
    void* pDecalImpactData;
    void* pDecalEmitter;
    unsigned int mf0;
    unsigned short mf4;
    uint8_t padf6[0x2];
    unsigned int mf8;
    unsigned short mfc;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x128];
    Object4* m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiAVObject
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char DAT_142cfd8a8[];
Object3* TESObjectCELL_Get3D(void*);
void* BSTempEffect_ctor(void*, void*, float);
void* NiTransform_MakeIdentity(void*);

void* BSTempEffectParticle_ctor(BSTempEffectParticle* apThis, void* apCell, float afLifetime, Object2* arModelHandle, NiAVObject* apFollowObject, const Object6& arRotation, const Object7& arPosition, float afScale, unsigned int auiFlags)
{
    BSTempEffect_ctor(apThis, apCell, afLifetime);
    apThis->m0 = DAT_142cfd8a8;
    (&apThis->m30)[0] = 0;
    apThis->m38 = 0;
    void* value2 = arModelHandle->m0;
    arModelHandle->m0 = 0;
    apThis->m40 = value2;
    Object3* result2 = (Object3*)TESObjectCELL_Get3D(apCell);
    Object5* value5;
    if (result2 != 0 && 4 < result2->m132)
    {
        value5 = (Object5*)result2->m128->m20;
    }
    else
    {
        value5 = 0;
    }
    apThis->m48 = value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m8);
    }
    _mm_store_ps(apThis->m50, _mm_load_ps(arRotation.m0));
    _mm_store_ps(apThis->m60, _mm_load_ps(arRotation.m10));
    _mm_store_ps(apThis->m70, _mm_load_ps(arRotation.m20));
    apThis->Position = arPosition;
    apThis->fScale = afScale;
    apThis->uiFlags = auiFlags;
    apThis->m98 = apFollowObject;
    if (apFollowObject != 0)
    {
        _InterlockedIncrement((long*)&apFollowObject->m8);
    }
    apThis->mdc = 0x3f800000;
    apThis->pDecalImpactData = 0;
    apThis->pDecalEmitter = 0;
    apThis->mf0 = 0xffffffff;
    (&apThis->mf4)[0] = 0;
    apThis->mf8 = 0xffffffff;
    apThis->mfc = 0;
    NiTransform_MakeIdentity(&apThis->ma0);
    return apThis;
}
}   // namespace f4m_140735160

// @f4 0x1407354b0
// BSTempEffectParticle::ResetGravity   bstempeffectparticle.cpp:563
namespace f4m_1407354c0 {
class NiAVObject;
extern __declspec(thread) unsigned int etMemContextS;
extern const __m128 DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value) throw();

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  unsigned int saved;
};

struct XMMATRIX {
  __m128 r[4];
};
static __forceinline XMMATRIX XMMatrixRotationY(float Angle) {
  float SinAngle, CosAngle;
  DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
  __m128 vSin = _mm_set_ss(SinAngle);
  __m128 vCos = _mm_set_ss(CosAngle);
  vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
  XMMATRIX M;
  M.r[2] = vSin;
  M.r[1] = DirectX_g_XMIdentityR1;
  vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
  vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
  M.r[0] = vSin;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

struct NiMatrix3 {
  __m128 entry[3];
  void MakeYRotation(float fAngle) throw() {
    XMMATRIX m = XMMatrixRotationY(-fAngle);
    entry[0] = m.r[0];
    entry[1] = m.r[1];
    entry[2] = m.r[2];
  }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const throw();
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<NiAVObject *>::Entry Entry;
  enum { Capacity = 6 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() throw() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy() throw();

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapSet;

struct GravityFunctor {
  NiMatrix3 *pMat;
  NiMatrix3 *pMatPI;
  int lambda_1b931a86_op_call(NiAVObject *apObject) const throw();
};

struct GravityVisitor {
  GravityFunctor *pFunctor;
};

extern int BSTBTreePolicy_IterateNode(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) throw();
extern void ResetGravityRecursive_f(NiAVObject *apObject, NiAVObjectScrapSet &arSet) throw();

static __forceinline int VisitNode(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) {
  unsigned int n = apNode->size;
  if (!n)
    return 1;
  NiAVObjectScrapSet::Entry *pEntry = apNode->keys;
  NiAVObjectScrapSet::Node **ppChild = apNode->children;
  do {
    if (*ppChild && BSTBTreePolicy_IterateNode(*ppChild, arVisitor) != 1)
      return 0;
    if (arVisitor.pFunctor->lambda_1b931a86_op_call(pEntry->key) != 1)
      return 0;
    ++pEntry;
    ++ppChild;
  } while (--n);
  if (*ppChild)
    return BSTBTreePolicy_IterateNode(*ppChild, arVisitor);
  return 1;
}

static __forceinline void ForEach(NiAVObjectScrapSet &arSet, GravityFunctor &arFunctor) {
  GravityVisitor visitor = {&arFunctor};
  if (arSet.pRoot)
    VisitNode(arSet.pRoot, visitor);
}

class BSTempEffectParticle {
protected:
  static void ResetGravity(NiAVObject *apObject);
};

// src: PC_PDB_2019 0x1407354c0
void BSTempEffectParticle::ResetGravity(NiAVObject *apObject) {
  ScopedMemoryContext context(0x3e);
  NiAVObjectScrapSet set;
  ResetGravityRecursive_f(apObject, set);
  NiMatrix3 matPI;
  matPI.MakeYRotation(3.1415927f);
  NiMatrix3 mat;
  GravityFunctor functor = {&mat, &matPI};
  ForEach(set, functor);
}
}   // namespace f4m_1407354c0

// @f4 0x140735640
// `anonymous namespace'::CloneFromModelHandle   bstempeffectparticle.cpp:65
namespace f4m_140735650 {
extern "C" unsigned char appMain[];
extern "C" unsigned char DAT_1436d8c98[];
extern "C" unsigned char DAT_1436d8c9c[];
extern "C" unsigned char NiExtraData_ms_RTTI[];
extern "C" unsigned char DAT_1438488ec[];


struct SharedObject_140735650 : public NiRefObject
{
};

struct IntrusivePtr_140735650
{
    SharedObject_140735650* object;         
};

struct Holder_140735650
{
    uint8_t unk00[0x20];                    
    SharedObject_140735650* object;         
};

struct Source_140735650
{
    Holder_140735650* holder;               
};

uint32_t TES_GetUnusedCachedParticleObject(void* tes, SharedObject_140735650* object, IntrusivePtr_140735650* ptr);

struct MapTable_140735650
{
    uint8_t unk00[4];                       
    uint32_t unk04;                         
    uint32_t unk08;                         
    uint32_t unk0c;                         
    void* unk10;                            
    uint8_t unk18[8];                       
    void* unk20;                            
    uint8_t unk28[8];                       
};

struct SetTable_140735650
{
    uint8_t unk00[4];                       
    uint32_t unk04;                         
    uint32_t unk08;                         
    uint32_t unk0c;                         
    void* unk10;                            
    uint8_t unk18[8];                       
    void* unk20;                            
    uint32_t unk28;                         
    uint8_t unk2c;                          
    uint8_t unk2d[3];                       
};

struct CloningProcess_140735650
{
    uint8_t unk00[8];                       
    MapTable_140735650 mapTable;            
    SetTable_140735650 setTable;            
    float unk68;                            
    float unk6c;                            
    float unk70;                            
};

SharedObject_140735650* NiObject_Clone(SharedObject_140735650* object, CloningProcess_140735650* process);
extern "C" IntrusivePtr_140735650* NiPointer_op_assign(IntrusivePtr_140735650* self, SharedObject_140735650* object);
void BSTScatterTableBase_dtor(SetTable_140735650* table);
void BSTScatterTableBase_dtor_2(MapTable_140735650* table);

// src: PC_PDB_2019 0x140735650
// `anonymous namespace'::CloneFromModelHandle (PDB name; defined at file scope so the checker can bind it)
void CloneFromModelHandle(IntrusivePtr_140735650* self, Source_140735650* source, uint32_t flags)
{
    SharedObject_140735650* object = source->holder->object;
    if (!object) return;

    object->IncRefCount();

    if ((flags & 1) == 0 || (*(void**)(appMain + 0x10)) == 0 ||
        TES_GetUnusedCachedParticleObject((*(void**)(appMain + 0x10)), object, self) == 0)
    {
        long previous = _InterlockedExchangeAdd((long*)&object->m_uiRefCount, 1);
        bool assignDirectly = static_cast<uint32_t>(previous + 1) <= 3;
        if (assignDirectly)
        {
            SharedObject_140735650* old = self->object;
            if (old != object)
            {
                object->IncRefCount();
                self->object = object;
                if (old)
                    old->DecRefCount();
            }
        }
        if (!assignDirectly && (flags & 2) != 0)
        {
            CloningProcess_140735650 process;
            process.mapTable.unk10 = (DAT_1436d8c98 + 0x10);
            process.mapTable.unk04 = 0;
            process.mapTable.unk08 = 0;
            process.setTable.unk10 = (DAT_1436d8c9c + 0x10);
            process.mapTable.unk0c = 0;
            process.setTable.unk28 = (*(uint32_t*)(NiExtraData_ms_RTTI + 0x10));
            process.mapTable.unk20 = 0;
            process.setTable.unk04 = 0;
            process.setTable.unk08 = 0;
            process.setTable.unk0c = 0;
            process.setTable.unk20 = 0;
            process.setTable.unk2c = (*(uint8_t*)(DAT_1438488ec + 0x10));
            process.unk70 = 1.0f;
            process.unk6c = 1.0f;
            process.unk68 = 1.0f;

            SharedObject_140735650* clone = NiObject_Clone(object, &process);
            NiPointer_op_assign(self, clone);
            BSTScatterTableBase_dtor(&process.setTable);
            BSTScatterTableBase_dtor_2(&process.mapTable);
        }
        object->DecRefCount();
    }
    object->DecRefCount();
}
}   // namespace f4m_140735650

// @f4 0x1407357d0
// `anonymous namespace'::ResetGravityRecursive   bstempeffectparticle.cpp:531
namespace f4m_1407357e0 {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI NiParticleSystem_ms_RTTI; // NiParticleSystem
extern const NiRTTI NiPSysGravityModifier_ms_RTTI; // NiPSysGravityModifier
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Shader and alpha properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData; // Inferred renderer data pointer.
    uint64_t vertexDesc;
    uint16_t uiUnknown158; // meaning unknown
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<class NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};

class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysGravityModifier : public NiPSysModifier
{
public:
    NiAVObject* m_pkGravityObj;
    NiAVObject* GetGravityObject() const { return m_pkGravityObj; }
};

template<class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T> class NiTPointerList
{
public:
    typedef NiTListItem<T> Node;

    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;

    const T& GetNext(Node*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    NiPSysModifier* GetModifierAt(unsigned int index) const
    {
        if (index < m_kModifierList.m_uiCount)
        {
            unsigned int i = 0;
            for (ModifierList::Node* pos = m_kModifierList.m_pkHead; pos;)
            {
                NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
                if (i++ == index)
                    return modifier;
            }
        }
        return 0;
    }
};

struct BSTObjectArenaScrapAlloc;
template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const K&, const V&);
};
template<class T> class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree; // Inferred member name.
    void SetAt(const T& value) { kTree.SetAtImpl(value, value); }
};

namespace
{
// src: PC_PDB_2019 0x1407357e0
void ResetGravityRecursive(NiAVObject* apObject, BSTScrapSet<NiAVObject*>& arSet)
{
    if (!apObject)
        return;
    NiParticleSystem* particles = apObject->IsKindOf(&NiParticleSystem_ms_RTTI) ?
        static_cast<NiParticleSystem*>(apObject) : 0;
    if (particles)
    {
        for (unsigned int i = 0; i < particles->m_kModifierList.m_uiCount; ++i)
        {
            NiPSysModifier* modifier = particles->GetModifierAt(i);
            if (modifier)
            {
                NiPSysGravityModifier* gravity = modifier->IsKindOf(&NiPSysGravityModifier_ms_RTTI) ?
                    static_cast<NiPSysGravityModifier*>(modifier) : 0;
                if (gravity)
                    arSet.SetAt(gravity->GetGravityObject());
            }
        }
    }
    else if (NiNode* node = apObject->IsNode())
    {
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
            ResetGravityRecursive(node->m_kChildren.m_pBase[i], arSet);
    }
}
}
}   // namespace f4m_1407357e0

// @f4 0x140735af0
// <lambda_a1a555972aa8c8e0e6f7ec377514ee54>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140735b00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a1a55597_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140735b00

// @f4 0x140735b70
// <lambda_12f2ec8007d8727a937cd04991c64c85>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140735b80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_12f2ec80_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140735b80

// @f4 0x140735c00
// <lambda_459409f59178872b6aec65fb0fcbffdf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140735c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_459409f5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140735c10

// @f4 0x140735c50
// <lambda_459409f59178872b6aec65fb0fcbffdf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140735c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_459409f5(ManagedObject* const& object)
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
}   // namespace f4m_140735c60

// @f4 0x140735cd0
// <lambda_b708568040b418c947d48f0797af1bc8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140735ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b7085680_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140735ce0

// @f4 0x140735cf0
// <lambda_b708568040b418c947d48f0797af1bc8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140735d00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b7085680(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140735d00

// @f4 0x140735d60
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTOb   bstbtree.h:359
namespace f4m_140735d70 {
// Stand-in for the linked-list node owned by the container.  src: reasoned name
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode* next;  // +0x30
};

struct Owner {  // src: reasoned name
    uint64_t unk00;
    uint32_t count;  // +0x08
    uint32_t unk0c;
    void* slot;      // +0x10
    ListNode* head;  // +0x18
};

void BSTBTreePolicy_ClearNode(Owner* owner, void** slot, void* data, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* owner, ListNode* node);

// Clears the owner's storage, optionally releasing every node in its list.  src: reasoned name
void ClearOwnerContents(Owner* owner, void* data, bool releaseNodes) {
    BSTBTreePolicy_ClearNode(owner, &owner->slot, data, releaseNodes);
    if (releaseNodes) {
        ListNode* node = owner->head;
        while (node) {
            ListNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(owner, current);
        }
    }
    owner->count = 0;
}
}   // namespace f4m_140735d70

// @f4 0x140735dc0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObject   bstbtree.h:1145
namespace f4m_140735dd0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140735dd0

// @f4 0x140735ea0
// BSTScrapSet<NiAVObject *>::ForEach<<lambda_1b931a86bab5ae2777a1a22085aba727> >   bstscrapset.h:82
namespace f4m_140735eb0 {
// BSTScrapSet_ForEach: in-order walk of a B-tree root: visits each child subtree and key in turn,
// stopping as soon as a visit asks to stop (returns anything but 1), then the last child.

struct TreeVisitor;

struct TreeNode
{
    int BSTBTreePolicy_IterateNode(TreeVisitor** a_visitor);

    void* keys[6];
    TreeNode* children[7];
    unsigned int count;
};

int lambda_1b931a86_op_call(TreeVisitor* a_visitor, void* a_key);

struct KeyTree
{
    void BSTScrapSet_ForEach(TreeVisitor* a_visitor);

    unsigned char pad00[0x10];
    TreeNode* root;
};

void KeyTree::BSTScrapSet_ForEach(TreeVisitor* a_visitor)
{
    TreeVisitor* visitor = a_visitor;
    TreeNode* node = root;
    if (node) {
        unsigned int count = node->count;
        if (count) {
            TreeNode** child = node->children;
            void** key = node->keys;
            do {
                if (*child && (*child)->BSTBTreePolicy_IterateNode(&visitor) != 1) {
                    return;
                }
                if (lambda_1b931a86_op_call(visitor, *key) != 1) {
                    return;
                }
                ++child;
                ++key;
            } while (--count);
            TreeNode* last = *child;
            if (last) {
                last->BSTBTreePolicy_IterateNode(&visitor);
            }
        }
    }
}
}   // namespace f4m_140735eb0

// @f4 0x140735f50
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObje   bstbtree.h:531
namespace f4m_140735f60 {
class NiAVObject;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *,
                       BSTScrapSet<NiAVObject *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapTree;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *,
                     BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef NiAVObject *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the NiAVObject * scrap set.
template <>
bool NiAVObjectScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140735f60

// @f4 0x140736230
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObje   bstbtree.h:461
namespace f4m_140736240 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140736240 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140736240* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140736240 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140736240* f18;   // +0x18
};

struct A140736240 {
    void* f0;
    void* f8;
};

struct S140736240 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls140736240*, Node140736240*, int*, A140736240*, void*, void*, S140736240*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls140736240*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls140736240* self, Node140736240** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140736240* cur = *pp;
    A140736240 a;
    a.f8 = 0;
    int status = 0;
    S140736240 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140736240* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140736240*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140736240

// @f4 0x140736310
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,B   bstbtree.h:507
namespace f4m_140736320 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140736320

// @f4 0x1407363b0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<NiAVObject *>::SetForEachConstShimFunctor<<lambda_1b931a86bab5ae2777a   bstbtree.h:1018
namespace f4m_1407363c0 {
struct Visitor_1407363c0;

int lambda_1b931a86_op_call(Visitor_1407363c0* v, void* key);

struct Node_1407363c0
{
    void* keys[6];
    Node_1407363c0* children[7];
    uint32_t count;

    int BSTBTreePolicy_IterateNode(Visitor_1407363c0** v);
};

int Node_1407363c0::BSTBTreePolicy_IterateNode(Visitor_1407363c0** v)
{
    uint32_t n = count;
    int result;
    if (n != 0)
    {
    void** k = keys;
    Node_1407363c0** c = children;
    do
    {
        if (*c)
        {
            result = (*c)->BSTBTreePolicy_IterateNode(v);
            if (result != 1) return result;
        }
        result = lambda_1b931a86_op_call(*v, *k);
        if (result != 1) return result;
        ++c; ++k;
    } while (--n);
    if (*c)
        result = (*c)->BSTBTreePolicy_IterateNode(v);
    return result;
    }
    return 1;
}
}   // namespace f4m_1407363c0

// @f4 0x140736540
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObject   bstbtree.h:251
namespace f4m_140736550 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_140736550

// @f4 0x140736560
// BSTBTree<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1212
namespace f4m_140736570 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140736570

// @f4 0x1407365b0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrap   bstbtree.h:212
namespace f4m_1407365c0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1407365c0

// @f4 0x140736600
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,NiAVObject *,BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits   bsthashmap.h:151
namespace f4m_140736610 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140736610

// @f4 0x140736650
// BSTScrapSet<NiAVObject *>::BSTScrapSet<NiAVObject *>   bstscrapset.h:48
namespace f4m_140736660 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140736660

// @f4 0x1407366d0
// BGSParticleObjectCloneTask::BGSParticleObjectCloneTask   bstempeffectparticle.cpp:110
namespace f4m_1407366e0 {
extern uint8_t DAT_142cfda98[];
void IOTask_ctor(uint64_t, uint64_t, uint8_t);

uint64_t * BGSParticleObjectCloneTask_ctor(uint64_t *argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;
  
  IOTask_ctor((uint64_t)(argument1),(uint64_t)(1),(uint8_t)(1));
  *argument1 = (uint64_t)DAT_142cfda98;
  value1 = *argument2;
  *argument2 = 0;
  argument1[8] = value1;
  *(uint32_t *)(argument1 + 9) = argument3;
  argument1[10] = 0;
  *(uint32_t *)(argument1 + 0xb) = 0;
  return argument1;
}
}   // namespace f4m_1407366e0

// @f4 0x1407367d0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScra   bstbtree.h:237
namespace f4m_1407367e0 {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t count;
};

struct ReleaseVisitor {
};

struct NodeTree {
    void* unk00;
    uint32_t size;
    int32_t nodeBudget;
    TreeNode* root;
    TreeNode* freeNodes;

    void BSTBTreePolicy_ClearNode(TreeNode** slot, ReleaseVisitor& visitor, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTBTreePolicy_dtor();
};

// Releases every node of the tree and of the free list, then resets the tree.
void NodeTree::BSTBTreePolicy_dtor()
{
    TreeNode* node = root;
    if (node) {
        ReleaseVisitor visitor;
        uint32_t count = node->count;
        if (count) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode(child, visitor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(node);
        nodeBudget -= 6;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* entry = freeNodes;
    while (entry) {
        TreeNode* current = entry;
        entry = entry->children[0];
        BSTObjectArenaScrapAlloc_Deallocate(current);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace f4m_1407367e0

// @f4 0x140736980
// NiPointer<BGSParticleObjectCloneTask>::operator=   nismartpointer.h:155
namespace f4m_140736990 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140736990

// @f4 0x140736a50
// BGSParticleObjectCloneTask::`scalar deleting destructor'
namespace f4m_140736a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSParticleObjectCloneTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSParticleObjectCloneTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSParticleObjectCloneTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_140736a60

// @f4 0x140736ab0
// BSTempEffectParticle::`scalar deleting destructor'
namespace f4m_140736ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTempEffectParticle_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectParticle_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTempEffectParticle_dtor(apArg1, apArg2);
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
}   // namespace f4m_140736ac0

// @f4 0x140736b10
// BSTScrapSet<NiAVObject *>::Entry::`scalar deleting destructor'
namespace f4m_140736b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140736b20

// @f4 0x140736b80
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140736b90 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140736b90

// @f4 0x140736bd0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140736be0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140736be0

// @f4 0x140736c30
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140736c40 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140736c40

// @f4 0x140736c70
// BGSParticleObjectCloneTask::Finish   bstempeffectparticle.cpp:128
namespace f4m_140736c80 {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void BGSParticleObjectCloneTask_Run();  // vtable slot 2
    virtual void BGSParticleObjectCloneTask_Finish();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::BGSParticleObjectCloneTask_Finish()
{
}
}   // namespace f4m_140736c80

// @f4 0x140736c80
// NiTimeController::GetBeginKeyTime   nitimecontroller.inl:84
namespace f4m_140736c90 {
// src: reasoned name - the owner of the float this accessor returns.
class RateHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
    float unk1C;
};

float NiTimeController_GetBeginKeyTime(RateHolder* object)
{
    return object->unk1C;
}
}   // namespace f4m_140736c90

// @f4 0x140736c90
// NiTimeController::GetEndKeyTime   nitimecontroller.inl:94
namespace f4m_140736ca0 {
// Returns the float at offset 0x20 of the object, the ninth float slot.
float NiTimeController_GetEndKeyTime(float* fields)
{
    return fields[8];
}
}   // namespace f4m_140736ca0

// @f4 0x140736ca0
// NiPSysGravityModifier::GetGravityObj   nipsysgravitymodifier.inl:16
namespace f4m_140736cb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* NiPSysGravityModifier_GetGravityObj(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140736cb0

// @f4 0x140736cb0
// NiParticleSystem::GetModifierAt   niparticlesystem.inl:59
namespace f4m_140736cc0 {
struct Node_140736cc0 {
    Node_140736cc0* next;
    void* prev;
    void* item;
};

struct Owner_140736cc0 {
    char unk000[0x170];
    Node_140736cc0* head;
    Node_140736cc0* tail;
    uint32_t count;
};

// Returns the item at the given position in the owner's list, or null.
void* NiParticleSystem_GetModifierAt(Owner_140736cc0* owner, uint32_t index)
{
    if (index >= owner->count) {
        return 0;
    }
    uint32_t i = 0;
    for (Node_140736cc0* node = owner->head; node;) {
        void* const& item = (&node->item)[0];
        node = node->next;
        void* value = item;
        if (i++ == index) {
            return value;
        }
    }
    return 0;
}
}   // namespace f4m_140736cc0

// @f4 0x140736cf0
// NiParticleSystem::GetModifierCount   niparticlesystem.inl:54
namespace f4m_140736d00 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int NiParticleSystem_GetModifierCount(C* self)
{
    return self->unk180;
}
}   // namespace f4m_140736d00

// @f4 0x140736d00
// BSTempEffectParticle::GetRTTI   bstempeffectparticle.h:62
namespace f4m_140736d10 {
struct NiRTTI;
extern const NiRTTI BSTempEffectParticle_ms_RTTI;

class BSTempEffectParticle {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectParticle::GetRTTI() const
{
    return &BSTempEffectParticle_ms_RTTI;
}
}   // namespace f4m_140736d10

// @f4 0x140736d10
// NiTListBase<NiTPointerAllocator<unsigned __int64>,NiPointer<NiPSysModifier> >::GetSize   nitlistbase.inl:36
namespace f4m_140736d20 {
struct Object_140736d20
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t NiTListBase_GetSize(const Object_140736d20* object)
{
    return object->value;
}
}   // namespace f4m_140736d20

// @f4 0x140736d20
// BSTempEffectParticle::GetType   bstempeffectparticle.h:87
namespace f4m_140736d30 {
// src: RTTI .?AVBSTempEffectParticle@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectParticle {
public:
    virtual uint32_t BSTempEffectParticle_GetType();  // vtable slot 47
};

// Returns the constant 4 for this class.
uint32_t BSTempEffectParticle::BSTempEffectParticle_GetType()
{
    return 4;
}
}   // namespace f4m_140736d30

// @f4 0x140736d30
// BGSParticleObjectCloneTask::MarkAsAddedToBackgroundProcess   bstempeffectparticle.cpp:146
namespace f4m_140736d40 {
struct Object_140736d40
{
    void BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess();

    uint8_t unk00[0x58];
    uint32_t value; // 0x58
};

// Sets the field at 0x58 to 1.
void Object_140736d40::BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess()
{
    value = 1;
}
}   // namespace f4m_140736d40

// @f4 0x140736d40
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_140736d50 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140736d50

// @f4 0x140736dc0
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_140736dd0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140736dd0

// @f4 0x140736e10
// BGSParticleObjectCloneTask::Process   bstempeffectparticle.cpp:119
namespace f4m_140736e20 {
// src: reasoned name
struct Source {
    char unknown000[1];
};

struct Target {
    char unknown000[1];
};

struct Object {
    char unknown000[0x40];
    Source source;
    char unknown041[7];
    uint32_t count;
    char unknown04c[4];
    Target target;

    bool BGSParticleObjectCloneTask_Process();
};

void CloneFromModelHandle_f(Target* target, Source* source, uint32_t count);

// Copies the source into the target; reports false.
bool Object::BGSParticleObjectCloneTask_Process()
{
    CloneFromModelHandle_f(&target, &source, count);
    return false;
}
}   // namespace f4m_140736e20

// @f4 0x140736ee0
// BGSParticleObjectCloneTask::Run   bstempeffectparticle.cpp:125
namespace f4m_140736ef0 {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void BGSParticleObjectCloneTask_Run();  // vtable slot 2
    virtual void BGSParticleObjectCloneTask_Finish();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::BGSParticleObjectCloneTask_Run()
{
}
}   // namespace f4m_140736ef0

// @f4 0x140736ef0
// BSTScrapSet<NiAVObject *>::Entry::Set   bstscrapset.h:35
namespace f4m_140736f00 {
// Copies the leading pointer-sized value from src into dst.
void BSTScrapSet_Entry_Set(void** dst, void** src) {
    *dst = *src;
}
}   // namespace f4m_140736f00

// @f4 0x140736f00
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,NiAVObject *,BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::SetAt   bsthashmap.h:182
namespace f4m_140736f10 {
void BSTBTreePolicy_SetAtImpl_2();

void BSTHashMapBase_SetAt(void)
{
    BSTBTreePolicy_SetAtImpl_2();
    return;
}
}   // namespace f4m_140736f10

// @f4 0x140736f10
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140736f20 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_2(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_140736f20

// @f4 0x140737080
// BSTBTreePolicy<NiAVObject *,NiAVObject *,BSTScrapSet<NiAVObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140737090 {
struct Slot;

void BSTBTreePolicy_ShiftRight(Slot** slots, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*slots);
        Slot** source = slots + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(slots + (index + 8), bytes, slots + (index + 7), bytes);
    }
}
}   // namespace f4m_140737090

// @f4 0x142a64060
// `dynamic initializer for 'BSTempEffectParticle::ms_RTTI''   bstempeffectparticle.cpp:56
namespace f4m_142a64070 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectParticle_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectParticle type by name.  src: STRING "BSTempEffectParticle"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectParticle_ms_RTTI, "BSTempEffectParticle", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_142a64070

// @f4 0x142a64080
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64090 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64090
