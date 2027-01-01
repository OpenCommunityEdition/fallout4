#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern MEM_CONTEXT etMemContextS;
#undef BS_FILE
#define BS_FILE "Shaders\\BSSkyShaderProperty.cpp"

NiObject *BSSkyShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 19);
    return new BSSkyShaderProperty;
}

namespace CreateNS_BSSkyShaderProperty {

NiObject *Create() {
    return BSSkyShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSSkyShaderProperty

void BSSkyShaderProperty::LinkObject(NiStream &kStream) {
    BSShaderProperty::LinkObject(kStream);
}

bool BSSkyShaderProperty::RegisterStreamables(NiStream &kStream) {
    return BSShaderProperty::RegisterStreamables(kStream);
}

void BSSkyShaderProperty::SaveBinary(NiStream &kStream) {
    BSShaderProperty::SaveBinary(kStream);
    kStream.SaveCString(TextureFilename.QString());
    NiStreamSaveBinary(kStream, SkyObjectType);
}

bool BSSkyShaderProperty::IsEqual(NiObject *pkObject) {
    return BSShaderProperty::IsEqual(pkObject);
}

void BSSkyShaderProperty::PostLinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_GAME_SKY, true, __FILE__, __LINE__);
    NiObjectNET::PostLinkObject(kStream);
    if (TextureFilename.QLength() != 0 && SkyObjectType != 3)
        BSShaderManager::GetTexture(TextureFilename.QString(), true, *spTexture, false, true, false);
}

int BSSkyShaderProperty::QShader() const {
    return 7;
}

NiObject *BSSkyShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    BSSkyShaderProperty *pSkyShaderProperty = new BSSkyShaderProperty;
    CopyMembers(pSkyShaderProperty, arCloneData);
    return pSkyShaderProperty;
}

int BSSkyShaderProperty::ForEachTexture(BSShaderProperty::ForEachVisitor &arVisitor) {
    int ires;
    for (int i = 0; i < 3; ++i) {
        ires = arVisitor(spTexture[i]);
        if (ires <= 0)
            break;
    }
    return ires;
}
