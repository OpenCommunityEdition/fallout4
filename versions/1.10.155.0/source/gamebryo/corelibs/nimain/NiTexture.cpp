#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturearray.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }

BSTextureArray::Texture * NiTexture::IsBSTextureArray() {
    return 0;
}

unsigned int NiTexture::GetMemorySize() const {
    BSGraphics::Texture * key = pRendererTexture;
    if (key)
        return BSGraphics::gRenderer.GetTextureDataSize(key);
    return 0;
}

unsigned int NiTexture::GetTotalSize() const {
    BSGraphics::Texture * key = pRendererTexture;
    if (key)
        return BSGraphics::gRenderer.GetTextureTotalSize(key);
    return 0;
}

void NiTexture::GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount) const {
    BSGraphics::Texture * pTexture = pRendererTexture;
    if (pTexture) {
        BSGraphics::gRenderer.GetTextureDimensions(pTexture, arWidth, arHeight, arMipCount);
        return;
    }
    arWidth = 0;
    arHeight = 0;
    arMipCount = 0;
}

void NiTexture::GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount,
    unsigned int &arArrayCount) const {
    BSGraphics::Texture * resource = pRendererTexture;
    if (resource) {
        BSGraphics::gRenderer.GetTextureDimensions(resource, arWidth, arHeight, arMipCount, arArrayCount);
    } else {
        arWidth = 0;
        arHeight = 0;
        arMipCount = 0;
        arArrayCount = 0;
    }
}

unsigned short NiTexture::GetMinLOD() const {
    unsigned short uiValue = 0;
    if (pRendererTexture)
        uiValue = BSGraphics::gRenderer.GetTextureMinLOD(pRendererTexture);
    return uiValue;
}
