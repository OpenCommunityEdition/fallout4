#include <string.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsstring.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturearray.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace { extern const char *ppixelFormatNamesA[7]; }
namespace NiTextureThreadData { extern __declspec(thread) unsigned int iLoadLevel; }
namespace NiTextureThreadData { extern __declspec(thread) bool AllowDegrade; }

BSCriticalSection NiTexture::ms_kTextureListCriticalSection;

bool IsNameDDX(const char *apName) {
    const char *pext = 0;
    int c = *apName;
    while (c) {
        ++apName;
        if (c == 46)
            pext = apName;
        c = *apName;
    }
    if (pext && !BSstricmp(pext, "ddx"))
        return true;
    return false;
}

BSTextureArray::Texture *NiTexture::IsBSTextureArray() {
    return 0;
}

const char *NiTexture::GetFormatString() const {
    unsigned int uiindex = IRendererResourceManager::pInstance->GetTextureFormat(const_cast<NiTexture *>(this));
    unsigned int eformat;
    switch (uiindex) {
    case 28:
        eformat = 6;
        break;
    case 71:
    case 72:
        eformat = 1;
        break;
    case 74:
    case 75:
        eformat = 2;
        break;
    case 77:
    case 78:
        eformat = 3;
        break;
    case 83:
    case 84:
        eformat = 4;
        break;
    case 87:
    case 91:
        eformat = 5;
        break;
    default:
        eformat = 0;
        break;
    }
    return ppixelFormatNamesA[eformat];
}

void NiTexture::SetLoadLevel(unsigned int aiLoadLevel) {
    NiTextureThreadData::iLoadLevel = aiLoadLevel;
}

unsigned int NiTexture::QLoadLevel() {
    return NiTextureThreadData::iLoadLevel;
}

void NiTexture::SetAllowDegrade(bool aAllowDegrade) {
    NiTextureThreadData::AllowDegrade = aAllowDegrade;
}

unsigned int NiTexture::GetMemorySize() const {
    BSGraphics::Texture *key = pRendererTexture;
    if (key)
        return BSGraphics::gRenderer.GetTextureDataSize(key);
    return 0;
}

unsigned int NiTexture::GetTotalSize() const {
    BSGraphics::Texture *key = pRendererTexture;
    if (key)
        return BSGraphics::gRenderer.GetTextureTotalSize(key);
    return 0;
}

void NiTexture::GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount) const {
    BSGraphics::Texture *pTexture = pRendererTexture;
    if (pTexture) {
        BSGraphics::gRenderer.GetTextureDimensions(pTexture, arWidth, arHeight, arMipCount);
        return;
    }
    arWidth = 0;
    arHeight = 0;
    arMipCount = 0;
}

void NiTexture::GetDimensions(unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount, unsigned int &arArrayCount) const {
    BSGraphics::Texture *resource = pRendererTexture;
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
