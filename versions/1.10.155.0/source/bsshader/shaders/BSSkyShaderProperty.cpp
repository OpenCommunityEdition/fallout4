#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern MEM_CONTEXT etMemContextS;

NiObject *BSSkyShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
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
