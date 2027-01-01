#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x141c51b80
// NiStepRotKey::CreateFromStream   nisteprotkey.cpp:119
namespace f4m_141c51b90 {
// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct NiQuaternion;
void NiQuaternion_ctor(NiQuaternion* quaternion, float w, float x, float y, float z);

// A rotation.  src: modding community (NiQuaternion)
struct NiQuaternion {
    NiQuaternion(float w, float x, float y, float z) { NiQuaternion_ctor(this, w, x, y, z); }

    float w;
    float x;
    float y;
    float z;
};

struct BoneOwner;

struct BoneWeight {
    BoneWeight() : weight(-1.0f), rotation(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~BoneWeight();

    void NiRotKey_LoadBinary(BoneOwner* owner);

    float weight;
    NiQuaternion rotation;
};

// Allocates count bone weights and binds each to owner.
BoneWeight* NiStepRotKey_CreateFromStream(BoneOwner* owner, uint32_t count) {
    BoneWeight* weights = new BoneWeight[count];
    for (uint32_t i = 0; i < count; ++i) {
        weights[i].NiRotKey_LoadBinary(owner);
    }
    return weights;
}
}   // namespace f4m_141c51b90

// @f4 0x141c51d20
// NiStepRotKey::CreateArray   nisteprotkey.cpp:52
namespace f4m_141c51d30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void NiQuaternion_ctor(void* self, float a, float b, float c, float d) throw();

struct Inner_141c51d30
{
    float v[4];
    Inner_141c51d30() throw() { NiQuaternion_ctor(this, 0.0f, 0.0f, 0.0f, 0.0f); }
};

struct Entry_141c51d30
{
    float value;
    Inner_141c51d30 inner;
    Entry_141c51d30() throw() : value(-1.0f) {}
    ~Entry_141c51d30() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

Entry_141c51d30* NiStepRotKey_CreateArray(uint32_t count) throw()
{
    return new Entry_141c51d30[count];
}
}   // namespace f4m_141c51d30

// @f4 0x141c51e50
// NiStepRotKey::Insert   nisteprotkey.cpp:75
namespace f4m_141c51e60 {
class MemoryManager;
class NiAnimationKey;

extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern bool NiAnimationKey_OkayToInsert(float fTime, class NiAnimationKey const *pkKeys,
                          unsigned int uiNumKeys, unsigned int &uiInsertAt,
                          unsigned char ucSize);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
inline MemoryManager *KeyMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
class NiAnimationKey {
public:
  float m_fTime;
  NiAnimationKey() : m_fTime(-1.0f) {}
  ~NiAnimationKey() {}
  static void *operator new[](size_t size) throw() {
    return MemoryManager_Allocate(KeyMemoryManager(), size, 0, false);
  }
  static void operator delete[](void *block) {
    MemoryManager_Deallocate(KeyMemoryManager(), block, false);
  }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  NiQuaternion(float w, float x, float y, float z);
};
class NiRotKey : public NiAnimationKey {
public:
  NiQuaternion m_kQuat;
  NiRotKey() : m_kQuat(0, 0, 0, 0) {}
};
extern NiQuaternion NiRotKey_GenInterpDefault(float, NiRotKey *, int, unsigned,
                                  unsigned char);
extern void NiRotKey_FillDerivedVals(NiAnimationKey *, unsigned, unsigned char);
class NiStepRotKey : public NiRotKey {

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c51e60
bool NiStepRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                          unsigned &uiNumKeys) {
  NiStepRotKey *keys = static_cast<NiStepRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (NiAnimationKey_OkayToInsert(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiStepRotKey))) {
    NiStepRotKey *newKeys = new NiStepRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiStepRotKey)), keys,
             uiInsertAt * sizeof(NiStepRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiStepRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        NiRotKey_GenInterpDefault(fTime, keys, 5, uiNumKeys, sizeof(NiStepRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    NiRotKey_FillDerivedVals(newKeys, uiNumKeys, sizeof(NiStepRotKey));
    return true;
  }
  return false;
}
}   // namespace f4m_141c51e60
