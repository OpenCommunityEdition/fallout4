#include "f4_common.h"
#include <math.h>

// @f4 0x14286d940
// BSShadowDirectionalLight_Compute::InitSDM   bsshadowdirectionallight_compute.cpp:47
namespace f4m_14286d950 {
class BSIStream;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();

public:
  void *Allocate(unsigned __int64, unsigned, bool) throw();
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};

class BSComputeShader {
public:
  BSComputeShader(const char *) throw();
  unsigned int LoadTechniquesFromStream(BSIStream *) throw();
  static void *operator new(unsigned __int64 size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
  }
  static void operator delete(void *) {}
  char data[0x50];
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned int, unsigned int, bool,
                                           bool, const void *, bool, bool) throw();
};
} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int DAT_14384fd50;
extern unsigned int DAT_14384fd54;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern BSGraphics::StructuredBuffer *BSShadowDirectionalLight_Compute_pSBPartition;
extern BSGraphics::StructuredBuffer *BSShadowDirectionalLight_Compute_pSBBound;
extern BSComputeShader *BSShadowDirectionalLight_Compute_pSDSMCS;
extern unsigned int BSShadowDirectionalLight_Compute_uitechniquebase;

namespace BSShadowDirectionalLight_Compute {
void InitSDM(BSIStream *apStream);
}

// src: PC_PDB_2019 0x14286d950
void BSShadowDirectionalLight_Compute::InitSDM(BSIStream *apStream) {
  BSShadowDirectionalLight_Compute_pSBPartition = BSGraphics_gRenderer.CreateStructuredBuffer(0x20, 2, true, true, 0, false, false);
  BSShadowDirectionalLight_Compute_pSBBound = BSGraphics_gRenderer.CreateStructuredBuffer(0x20, 2, true, true, 0, false, false);
  BSShadowDirectionalLight_Compute_pSDSMCS = new BSComputeShader("SDSM");
  BSShadowDirectionalLight_Compute_pSDSMCS->LoadTechniquesFromStream(apStream);
  unsigned int uiWidth = (unsigned int)(DAT_14384fd50 * DAT_143850cb8);
  unsigned int uiHeight = (unsigned int)(DAT_14384fd54 * DAT_143850cbc);
  float fAspect = (float)uiWidth / (float)uiHeight;
  if (fabsf(fAspect - 1.7777778f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 &&
      uiHeight / 36 == (uiHeight + 35) / 36)
    BSShadowDirectionalLight_Compute_uitechniquebase = 3;
  else if (fabsf(fAspect - 1.6f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 &&
           uiHeight / 40 == (uiHeight + 39) / 40)
    BSShadowDirectionalLight_Compute_uitechniquebase = 7;
}
}   // namespace f4m_14286d950
