#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// @f4 0x14286dc80
// BSDFTiledLighting::InitSDM   bsdftiledlighting.cpp:74
namespace f4m_14286dc90 {
class BSIStream;
extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &);
}

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);

public:
  void *Allocate(unsigned __int64, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};

class BSComputeShader {
public:
  BSComputeShader(const char *);
  unsigned int LoadTechniquesFromStream(BSIStream *);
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
                                           bool, const void *, bool, bool);
};
} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int DAT_14384fd50;
extern unsigned int DAT_14384fd54;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern unsigned int BSDFTiledLighting_uiThreads;
extern unsigned int DAT_14673269c;
extern unsigned int BSDFTiledLighting_uiBuffer;
extern BSComputeShader *BSDFTiledLighting_pDFTLCS;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBLightData;
extern BSGraphics::StructuredBuffer *DAT_146723c08;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBLightIndices;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBDepthBound;
extern void *BSDFTiledLighting_uiNumLights;
extern char BSDFTiledLighting_pLightDataList[60000];

namespace BSDFTiledLighting {
void InitSDM(BSIStream *apStream);
}

// src: PC_PDB_2019 0x14286dc90
void BSDFTiledLighting::InitSDM(BSIStream *apStream) {
  unsigned int uiWidth = (unsigned int)(DAT_14384fd50 * DAT_143850cb8);
  unsigned int uiHeight = (unsigned int)(DAT_14384fd54 * DAT_143850cbc);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    bComputeShaderDeferredTiledLighting.uValue.b = true;
    SettingHandlerMap::SettingUpdated(bComputeShaderDeferredTiledLighting);
    BSDFTiledLighting_uiThreads = (uiWidth + 7) >> 3;
    DAT_14673269c = (uiHeight + 7) >> 3;
  }
  BSDFTiledLighting_pDFTLCS = new BSComputeShader("DFTiledLighting");
  BSDFTiledLighting_pDFTLCS->LoadTechniquesFromStream(apStream);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    unsigned int uiTileCount = BSDFTiledLighting_uiThreads * DAT_14673269c;
    BSDFTiledLighting_pSBLightData = BSGraphics_gRenderer.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    DAT_146723c08 = BSGraphics_gRenderer.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    BSDFTiledLighting_pSBLightIndices = BSGraphics_gRenderer.CreateStructuredBuffer(0x200, uiTileCount, true, false, 0, false, false);
    BSDFTiledLighting_pSBDepthBound = BSGraphics_gRenderer.CreateStructuredBuffer(8, uiTileCount, true, false, 0, false, false);
    BSDFTiledLighting_uiNumLights = 0;
    memset(BSDFTiledLighting_pLightDataList, 0, sizeof(BSDFTiledLighting_pLightDataList));
    BSDFTiledLighting_uiBuffer = 0;
  }
}
}   // namespace f4m_14286dc90
