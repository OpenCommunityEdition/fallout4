#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include <cmath>

// @f4 0x141ba1900
// BSFlattenedBoneTree::GetOrCreateBoneNode   bsflattenedbonetree.cpp:472
namespace f4m_141ba1910 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
struct __declspec(align(16)) NiRow {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiRow &operator=(const NiRow &o) {
    Set(o.x, o.y, o.z, o.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiRow row[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
};
class NiNode;
struct NiRefObject;
struct NiDispatch {
  void *deletingDestructor;
  void (*deleteThis)(NiRefObject *);
  void *objectMethods[43];
  void (*setAppCulled)(NiNode *, bool);
  void *updateMethods[12];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiRefObject {
  NiDispatch *methods;
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long remaining = _InterlockedDecrement(&references);
    if (remaining == 0)
      methods->deleteThis(this);
    return remaining;
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(T *object) {
    T *previous = ptr;
    if (previous != object) {
      if (object)
        object->IncRefCount();
      ptr = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return ptr; }
};
struct ChildArray {
  void *methods;
  NiNode **data;
  unsigned short capacity, freeIndex, size, growBy;
};
struct NiExtraData;
class NiNode : public NiRefObject {
public:
  void AttachChild(NiNode *child, bool firstAvailable) {
    methods->attachChild(this, child, firstAvailable);
  }
  const char *name;
  void *controller;
  void *extraData;
  NiNode *parent;
  NiTransform local, world;
  NiBound worldBound;
  NiTransform previousWorld;
  void *collisionObject;
  unsigned __int64 flags;
  void *userData;
  float fadeAmount;
  unsigned meshLOD;
  ChildArray children;
  long dirtyState;
  float meshLODFadeAmount;
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
struct MemoryManager {
  void *MemoryManager_Allocate(size_t size, unsigned alignment, bool aligned);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
  }
};
extern BSFixedString BSBoneMap_TagS;
extern NiNode *NiNode_ctor(void *, unsigned);
extern void NiObjectNET_SetName(NiNode *, BSFixedString &&);
extern NiExtraData *NiObjectNET_GetExtraData(NiNode *, const BSFixedString &);
extern void BSBoneMap_AddBone(NiExtraData *, NiNode *);

struct FlattenedBone {
  NiTransform Local, World;
  short iParent, iFirstChild;
  unsigned short uiChildCount;
  short iNextSibling;
  NiPointer<NiNode> spGBNode;
  BSFixedString Name;
  bool bDeferredAttach;
};

struct BSFlattenedBoneTree : NiNode {
  NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
  NiNode *GetBoneNode(int i) const {
    NiNode *node = 0;
    if (i >= 0) {
      const FlattenedBone *bone = &pBoneA[i];
      if (bone->spGBNode != 0)
        node = bone->spGBNode;
    } else
      return const_cast<BSFlattenedBoneTree *>(this);
    return node;
  }
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;
};

// src: PC_PDB_2019 0x141ba1910
NiNode *BSFlattenedBoneTree::GetOrCreateBoneNode(int aiBone, bool &arDefer) {
  NiNode *pCur = GetBoneNode(aiBone);
  if (!pCur) {
    NiNode *pNode = 0;
    FlattenedBone &rBone = pBoneA[aiBone];
    NiNode *pParent = GetOrCreateBoneNode(rBone.iParent, arDefer);
    void *storage =
        MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(NiNode), 16, true);
    if (storage)
      pNode = NiNode_ctor(storage, 0);
    if (arDefer) {
      rBone.bDeferredAttach = true;
      flags |= 1ULL << 50;
      arDefer = false;
    } else {
      pParent->AttachChild(pNode, true);
    }
    rBone.spGBNode = pNode;
    ++iExpandedBoneCount;
    NiObjectNET_SetName(pNode, static_cast<BSFixedString &&>(rBone.Name));
    pNode->local.rotate = rBone.Local.rotate;
    pNode->local.translate = rBone.Local.translate;
    pNode->local.scale = fabsf(rBone.Local.scale);
    pNode->world = rBone.World;
    if (parent) {
      NiExtraData *pData = NiObjectNET_GetExtraData(parent, BSBoneMap_TagS);
      if (pData)
        BSBoneMap_AddBone(pData, pNode);
    }
    return pNode;
  }
  return pCur;
}
}   // namespace f4m_141ba1910

// @f4 0x142aeeb60
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aeeb70 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    ISQRT_ADDITIVE_CONSTANT_f = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeeb70

// @f4 0x142aeeb80
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aeeb90 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aeeb90
