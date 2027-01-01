#include "f4_common.h"


// @f4 0x14289c630
// BSDFCompositeShaderEnvmapAccumulator::Init   bsdfcompositeshaderenvmapaccumulator.cpp:54
namespace f4m_14289c640 {
class MemoryManager;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);  // MemoryManager::UpdateInitState
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

struct HeapArray {
  static void *operator new[](size_t aSize) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
};

struct EnvmapSlot : HeapArray {
  void *pFirst;
  unsigned int a, b;
  EnvmapSlot() : pFirst(0), a(0), b(0) {}
};
struct EnvmapCounter : HeapArray {
  unsigned int uiValue;
  EnvmapCounter() : uiValue(0) {}
};
struct EnvmapValue : HeapArray {
  unsigned int uiValue;
};

extern unsigned int DAT_1438cad90;
extern EnvmapSlot *BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern EnvmapCounter *BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
extern EnvmapValue *BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;

namespace BSDFCompositeShaderEnvmapAccumulator {
// src: PC_PDB_2019 0x14289c640
void Init() {
  unsigned int uiCount = DAT_1438cad90;
  BSDFCompositeShaderEnvmapAccumulator_sliceInfo = new EnvmapSlot[uiCount];
  BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo = new EnvmapCounter[uiCount];
  BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd = new EnvmapValue[uiCount];
  for (unsigned int i = 0; i < uiCount; ++i) {
    BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i].uiValue = 0;
    BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[i].uiValue = 0;
  }
}
}  // namespace BSDFCompositeShaderEnvmapAccumulator
}   // namespace f4m_14289c640
