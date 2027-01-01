#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturestreamertypes.h"

namespace BSGraphics { extern __declspec(thread) unsigned int uiLODLevel; }
namespace BSGraphics { extern bool bEnableDegrades; }
namespace BSGraphics { extern RendererData *pData; }

namespace BSGraphics {

void Renderer::SetTextureLoadLevel(unsigned int auiLevel) {
    uiLODLevel = auiLevel;
}

void Renderer::SetDegradesEnabled(bool abEnable) {
    bEnableDegrades = abEnable;
}

void GetChunkSizes(unsigned int *apuiOutSizes, const BSTextureStreamer::ChunkDesc *apSrcA, unsigned int auiChunkCount) {
    for (unsigned int i = 0; i < auiChunkCount; ++i)
        apuiOutSizes[i] = apSrcA[i].uiUncompressedSize;
}

Texture *Renderer::TextureDegrade(Texture *apTexture, unsigned int auiValue, bool abValue) {
    if (apTexture->uiDegradeLevel < auiValue && (apTexture->usFlags & 1) != 0 && (apTexture->usFlags & 2) == 0) {
        pData->D3DResourceCreator->AddDeferredTextureCopy(apTexture, auiValue, 0);
        apTexture->usFlags &= ~0xFD;
    }
    return apTexture;
}

void Renderer::FinishStreamingTextureUpgrade(Texture *apTexture) {}

bool Renderer::TextureUpgrade(Texture *apTexture, unsigned int auiDegradeLevel, bool abForce, Texture *&apNewTexture) {
    apNewTexture = apTexture;
    apTexture->usDesiredDegradeLevel = static_cast<unsigned char>(auiDegradeLevel);
    return true;
}

}  // namespace BSGraphics
