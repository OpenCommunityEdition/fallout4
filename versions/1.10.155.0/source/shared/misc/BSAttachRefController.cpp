#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1401c8f70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401c8f80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401c8f80

// @f4 0x1401c8f90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401c8fa0 {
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
}   // namespace f4m_1401c8fa0

// @f4 0x1401c8fd0
// BSAttachRefController::BSAttachRefController   bsattachrefcontroller.cpp:33
namespace f4m_1401c8fe0 {
extern "C" void NiTimeController_ctor(void* self);
extern "C" void NiTransform_MakeIdentity(void* self);
extern "C" void* DAT_142c5dc58;

struct BSAttachRefController_1401c8fe0 {
    void* vtable;
    uint64_t unk08;
    uint16_t flags10;
    uint8_t unk12[0x36];
    uint16_t field48;
    uint8_t unk4a[0x42];
    float field8c;
    void* field90;
    void* field98;
};

extern "C" BSAttachRefController_1401c8fe0* BSAttachRefController_ctor(BSAttachRefController_1401c8fe0* self)
{
    void* vtable = &DAT_142c5dc58;
    uint16_t zero = 0;
    NiTimeController_ctor(self);
    uint16_t* pfield48 = &self->field48;
    void** pfield90 = &self->field90;
    void** pfield98 = &self->field98;
    float* pfield8c = &self->field8c;
    self->vtable = vtable;
    *pfield48 = zero;
    *pfield90 = nullptr;
    *pfield98 = nullptr;
    *pfield8c = 1.0f;
    NiTransform_MakeIdentity(&self->field48 + 4);
    self->field48 = zero;
    self->flags10 &= 0xffbf;
    return self;
}
}   // namespace f4m_1401c8fe0

// @f4 0x1401c9040
// BSAttachRefController::Update   bsattachrefcontroller.cpp:43
namespace f4m_1401c9050 {
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T flags;
};

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];
};

class NiTransform
{
public:
    void MakeIdentity();
    NiTransform operator*(const NiTransform& rhs) const;

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiUpdateData
{
public:
    bool RecomputeWorldTransform() const { return ((Flags >> 1) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject
{
public:
    virtual ~NiObject();

private:
    unsigned int refCount;
};

class NiObjectNET : public NiObject
{
private:
    const char* name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET
{
public:
    bool GetSelectiveUpdateTransforms() const
    {
        return ((flags.flags >> 2) & 1) != 0;
    }
    void SetLocalTransform(const NiTransform& transform);

    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    NiTFlags<unsigned __int64, NiAVObject> flags;
};

class NiTimeController : public NiObject
{
public:
    virtual void Update(NiUpdateData& UpdateData) = 0;

protected:
    NiTFlags<unsigned short, NiTimeController> flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiObjectNET* target;
    NiPointer<NiTimeController> next;
};

class BSAttachRefController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

protected:
    void ComputeWorldTransform(NiAVObject* node, NiTransform& transform);

private:
    NiTFlags<unsigned short, BSAttachRefController> m_uFlags;
    NiTransform Offset;
    NiPointer<TESObjectREFR> spParentRef;
    NiPointer<NiAVObject> spParentNode;
};

// src: PC_PDB_2019 0x1401c9050
void BSAttachRefController::Update(NiUpdateData& UpdateData)
{
    NiAVObject* object = static_cast<NiAVObject*>(target);
    if (object && spParentNode.ptr && object->GetSelectiveUpdateTransforms())
    {
        NiTransform transform;
        const NiTransform* parentWorld;
        if (UpdateData.RecomputeWorldTransform())
        {
            transform.scale = 1.0f;
            transform.MakeIdentity();
            ComputeWorldTransform(spParentNode.ptr, transform);
            parentWorld = &transform;
        }
        else
        {
            parentWorld = &spParentNode.ptr->world;
        }
        object->SetLocalTransform(*parentWorld * Offset);
    }
}
}   // namespace f4m_1401c9050

// @f4 0x1401c90f0
// BSAttachRefController::SetParent   bsattachrefcontroller.cpp:74
namespace f4m_1401c9100 {
struct RefCounted_1401c9100 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2_1401c9100 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Cls_1401c9100 {
    uint8_t unk00[0x90];
    RefCounted2_1401c9100* unk90;
    RefCounted_1401c9100* unk98;
};

extern "C" void BSAttachRefController_SetParent(Cls_1401c9100* self, RefCounted2_1401c9100* a, RefCounted_1401c9100* b)
{
    RefCounted_1401c9100* rcx = self->unk98;
    if (rcx != b) {
        if (b != nullptr) {
            _InterlockedIncrement(&b->refCount);
        }
        self->unk98 = b;
        if (rcx != nullptr) {
            long count28 = _InterlockedDecrement(&rcx->refCount);
            if (count28 == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    RefCounted2_1401c9100* rcx2 = self->unk90;
    if (rcx2 != a) {
        if (a != nullptr) {
            _InterlockedIncrement(&a->refCount);
        }
        self->unk90 = a;
        if (rcx2 != nullptr) {
            RefCounted_1401c9100* rc = reinterpret_cast<RefCounted_1401c9100*>(reinterpret_cast<uint8_t*>(rcx2) + 0x20);
            long old = _InterlockedDecrement(&rc->refCount);
            long val = old;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_1401c9100

// @f4 0x1401c9190
// BSAttachRefController::SetOffset   bsattachrefcontroller.cpp:83
namespace f4m_1401c91a0 {
// addr: 0x1401c91a0
// src: reasoned name

struct G1401c91a0 { int a; float b,c,d; };
struct S1401c91a0 { G1401c91a0 g[3]; int m,n,o,p; };

struct D1401c91a0 {
    char pad[0x50];
    G1401c91a0 g[3];
    int m,n,o,p;
    void BSAttachRefController_SetOffset(const S1401c91a0* src);
};

static inline void SetG1401c91a0(G1401c91a0* dst, int a, float b, float c, float dd) { dst->a=a; dst->b=b; dst->c=c; dst->d=dd; }

void D1401c91a0::BSAttachRefController_SetOffset(const S1401c91a0* src)
{
    for(int i=0;i<3;++i){ const G1401c91a0& s=src->g[i]; G1401c91a0& d=g[i]; SetG1401c91a0(&d,s.a,s.b,s.c,s.d); }

    m = src->m; n = src->n; o = src->o; p = src->p;
}
}   // namespace f4m_1401c91a0

// @f4 0x1401c9230
// BSAttachRefController::TargetIsRequiredType   bsattachrefcontroller.cpp:112
namespace f4m_1401c9240 {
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

bool BSAttachRefController_TargetIsRequiredType(Object* object)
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
}   // namespace f4m_1401c9240

// @f4 0x1401c9280
// BSAttachRefController::ComputeWorldTransform   bsattachrefcontroller.cpp:91
namespace f4m_1401c9290 {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform NiTransform_op_times(const NiTransform &arxform) const;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiNode;
struct BSFadeNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
  char rest[0x108 - 0x70];
  unsigned long long flags;
  bool GetFlag(unsigned int uiBit) const { return ((flags >> uiBit) & 1) != 0; }
};

class TESObjectREFR;
class BSAttachRefController {
public:
  void *vtable;
  char timeController[0x40];
  unsigned short m_uFlags;
  NiTransform Offset;
  TESObjectREFR *spParentRef;
  NiAVObject *spParentNode;

protected:
  void ComputeWorldTransform(NiAVObject *apNode, NiTransform &arTransform);
};

// src: PC_PDB_2019 0x1401c9290
void BSAttachRefController::ComputeWorldTransform(NiAVObject *apNode,
                                                  NiTransform &arTransform) {
  if (apNode) {
    if (!apNode->GetFlag(14) || !apNode->IsFadeNode())
      ComputeWorldTransform((NiAVObject *)apNode->parent, arTransform);
    if (!apNode->GetFlag(45))
      arTransform = arTransform.NiTransform_op_times(apNode->local);
  } else {
    arTransform = NiTransform_IDENTITY;
  }
}
}   // namespace f4m_1401c9290

// @f4 0x1401c9490
// <lambda_3317954f470f6ef28bdd3dbd0b2c5a03>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c94a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3317954f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c94a0

// @f4 0x1401c9510
// <lambda_ffe574b2a387e582668c9066919e5557>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401c9520 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ffe574b2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c9520

// @f4 0x1401c95a0
// <lambda_d0e237ef3bf4921563235b2f5695db67>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c95b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d0e237ef_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c95b0

// @f4 0x1401c95f0
// <lambda_d0e237ef3bf4921563235b2f5695db67>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c9600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d0e237ef(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c9600

// @f4 0x1401c9670
// <lambda_0475693178e3cd9ed88bd113c006f8c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401c9680 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_04756931_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401c9680

// @f4 0x1401c9690
// <lambda_0475693178e3cd9ed88bd113c006f8c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401c96a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_04756931(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401c96a0

// @f4 0x1401c96d0
// BSAttachRefController::~BSAttachRefController
namespace f4m_1401c96e0 {
// A reference-counted engine object: vtable pointer at offset 0, count at offset 8.
struct RefCounted {
    virtual void deconstruct() = 0;   // vtable slot 0
    virtual void release() = 0;       // vtable slot 1
    long refCount;                    // offset 8
};

struct Owner {
    char before[0x90];
    RefCounted* weakRef;              // offset 0x90
    RefCounted* strongRef;            // offset 0x98
};

extern "C" void NiTimeController_dtor(Owner* self);

// Small wrappers around the interlocked primitives, as used by the engine's
// refcount helpers.
inline long decRefCount(volatile long* count) {
    long result = _InterlockedDecrement(count);
    return result;
}

inline long addRefCount(volatile long* count, long amount) {
    long previous = amount;
    return _InterlockedExchangeAdd(count, previous);
}

void BSAttachRefController_dtor(Owner* self) {
    long adjustment = -1;
    RefCounted* strong = self->strongRef;
    if (strong) {
        if (decRefCount(&strong->refCount) == 0)
            strong->release();
    }
    RefCounted* weak = self->weakRef;
    if (weak) {
        RefCounted* object = (RefCounted*)((char*)weak + 0x20);
        if (((addRefCount(&object->refCount, adjustment) - 1) & 0x3ff) == 0)
            object->release();
    }
    NiTimeController_dtor(self);
}
}   // namespace f4m_1401c96e0

// @f4 0x1401c9740
// BSAttachRefController::`scalar deleting destructor'
namespace f4m_1401c9750 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x90];
    Object3* m90; // +0x90
    Object2* m98; // +0x98
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiTimeController_dtor(void*);

void* BSAttachRefController_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m98 != 0)
    {
        Object2* value = apArg1->m98;
        long count0 = _InterlockedDecrement((long*)&apArg1->m98->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    int value6 = -1;
    if (apArg1->m90 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m90->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value6 = result2;
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace f4m_1401c9750

// @f4 0x1401c9800
// BSAttachRefController::GetRTTI   bsattachrefcontroller.h:51
namespace f4m_1401c9810 {
class NiRTTI;
extern const NiRTTI BSAttachRefController_ms_RTTI;

class BSAttachRefController {
public:
    virtual const NiRTTI* BSAttachRefController_GetRTTI() const;
};

const NiRTTI* BSAttachRefController::BSAttachRefController_GetRTTI() const
{
    return &BSAttachRefController_ms_RTTI;
}
}   // namespace f4m_1401c9810

// @f4 0x1401c9810
// NiAVObject::GetSelectiveUpdateTransforms   niavobject.inl:44
namespace f4m_1401c9820 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_GetSelectiveUpdateTransforms() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::NiAVObject_GetSelectiveUpdateTransforms() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_1401c9820

// @f4 0x1401c9820
// NiAVObject::GetTransIsIdentity   niavobject.inl:85
namespace f4m_1401c9830 {
struct Flags
{
	char pad00[0x108];
	unsigned __int64 uiFlags;
};

unsigned int NiAVObject_GetTransIsIdentity(const Flags* apThis)
{
	return static_cast<unsigned int>((apThis->uiFlags >> 45) & 0x1);
}
}   // namespace f4m_1401c9830

// @f4 0x1401c9830
// NiTimeController::SetComputeScaledTime   nitimecontroller.inl:206
namespace f4m_1401c9840 {
// An object with 16-bit flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    void NiTimeController_SetComputeScaledTime(bool on);
};

// Turns flag 0x40 on or off.
void Flags::NiTimeController_SetComputeScaledTime(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace f4m_1401c9840

// @f4 0x1429af8d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429af8e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429af8e0

// @f4 0x1429af8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429af8f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429af8f0

// @f4 0x1429af8f0
// `dynamic initializer for 'BSAttachRefController::ms_RTTI''   bsattachrefcontroller.cpp:25
namespace f4m_1429af900 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSAttachRefController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSAttachRefController; registers this Gamebryo type.
void RegisterType_BSAttachRefController()
{
    NiRTTI_ctor(&BSAttachRefController_ms_RTTI, "BSAttachRefController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_1429af900

// @f4 0x1429af910
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429af920 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429af920

// @f4 0x142b59b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b59b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b59b60

// @f4 0x142b59b60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b59b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b59b70
