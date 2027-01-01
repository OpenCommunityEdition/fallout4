#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c4ca00
// NiBezRotKey::Insert   nibezrotkey.cpp:110
namespace f4m_141c4ca10 {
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
extern void NiBezRotKey_FillDerivedVals(NiAnimationKey *, unsigned, unsigned char);
class NiBezRotKey : public NiRotKey {
  NiQuaternion m_IntQuat;

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c4ca10
bool NiBezRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                         unsigned &uiNumKeys) {
  NiBezRotKey *keys = static_cast<NiBezRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (NiAnimationKey_OkayToInsert(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiBezRotKey))) {
    NiBezRotKey *newKeys = new NiBezRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiBezRotKey)), keys,
             uiInsertAt * sizeof(NiBezRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiBezRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        NiRotKey_GenInterpDefault(fTime, keys, 2, uiNumKeys, sizeof(NiBezRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    NiBezRotKey_FillDerivedVals(newKeys, uiNumKeys, sizeof(NiBezRotKey));
    return true;
  }
  return false;
}
}   // namespace f4m_141c4ca10
