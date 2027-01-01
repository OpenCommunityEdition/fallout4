#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsbloodsplattershaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

void BSBloodSplatterShaderProperty::CopyMembers(BSBloodSplatterShaderProperty *pDest, NiCloningProcess &arCloneData) {
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    for (int i = 0; i < 3; ++i)
        pDest->spTexture[i] = spTexture[i];
    pDest->eTextureClampMode = eTextureClampMode;
}

int BSBloodSplatterShaderProperty::QShader() const {
    return 9;
}

int BSBloodSplatterShaderProperty::ForEachTexture(BSShaderProperty::ForEachVisitor &arVisitor) {
    unsigned int i = 0;
    NiPointer<NiTexture> *texture = spTexture;
    int ires;
    do {
        ires = arVisitor(*texture);
        if (ires <= 0)
            break;
        ++i;
        ++texture;
    } while (i < 3);
    return ires;
}

void BSBloodSplatterShaderProperty::LoadTexture(unsigned int auiIndex, const char *apFilename) {
    BSShaderManager::GetTexture(apFilename, true, spTexture[auiIndex], false, false, false);
}
