#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c4c720
// NiBezRotKey::CreateFromStream   nibezrotkey.cpp:154
namespace f4m_141c4c730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint8_t) throw();
void NiQuaternion_ctor(void*, float, float, float, float) throw();
void NiRotKey_LoadBinary(void*, void*) throw();

struct NiStream;

struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw()
    {
        NiQuaternion_ctor(this, fW, fX, fY, fZ);
    }
};

struct NiRotKey
{
    float m_fTime;
    NiQuaternion m_quat;
    NiRotKey() throw() : m_fTime(-1.0f), m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    void LoadBinary(NiStream& stream)
    {
        NiRotKey_LoadBinary(this, &stream);
    }
};

struct NiBezRotKey : NiRotKey
{
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}
    void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980[0], &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980[0], size, 0, 0);
    }
};

NiBezRotKey* NiBezRotKey_CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezRotKey* pkKeys = new NiBezRotKey[uiNumKeys];
    for (unsigned int uiI = 0; uiI < uiNumKeys; ++uiI)
    {
        pkKeys[uiI].LoadBinary(stream);
    }
    return pkKeys;
}
}   // namespace f4m_141c4c730

// @f4 0x141c4c8d0
// NiBezRotKey::CreateArray   nibezrotkey.cpp:59
namespace f4m_141c4c8e0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*) throw();

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw();
};

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() throw() : m_fTime(-1.0f) {}
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_Quat;
    NiRotKey() throw() : m_Quat(0.0f, 0.0f, 0.0f, 0.0f) {}
};

class NiBezRotKey : public NiRotKey
{
public:
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4c8e0
NiAnimationKey* NiBezRotKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiBezRotKey[uiNumKeys];
}
}   // namespace f4m_141c4c8e0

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
