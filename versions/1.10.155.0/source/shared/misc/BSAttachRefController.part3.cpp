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
