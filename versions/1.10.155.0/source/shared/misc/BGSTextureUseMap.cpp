#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgstextureusemap.h"

void BGSTextureUseMap::CollectTexUseData(NiNode *apNode, TESForm *apDefaultUser, bool abCheckActors) {
    pDefaultUser = apDefaultUser;
    CollectTexUseDataRecursive(apNode, abCheckActors);
}

BSVisit::BSVisitControl BGSTextureUseMap::TextureUse::operator()(BSGeometry *apTexture) {
    if (apTexture->QShaderProperty())
        apTexture->QShaderProperty()->ForEachTexture(*this);
    return BSVisit::Continue;
}

int BGSTextureSearch::operator()(NiTexture *apObject) {
    int iValue = 1;
    if (apObject == spTexture)
        iValue = -1;
    return iValue;
}
