#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSTreadTransfInterpolator.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSTreadTransfInterpolator::BSTreadTransfInterpolator() : Links(0), uiNumLinks(0), fCurrLerp(0.0f), fDiffLerp(0.0f), uiLastLerpIdx(0) {
}

BSTreadTransfInterpolator::BSTreadTransfInterpolator(unsigned int auiNumLinks, BSTreadTransfInterpolator::LinkInfo *apLinks,
                                                     NiFloatData *apLerpData) : Links(apLinks), uiNumLinks(auiNumLinks), fCurrLerp(0.0f),
                                                     fDiffLerp(0.0f), uiLastLerpIdx(0), spLerpData(apLerpData) {}

NiObject *BSTreadTransfInterpolator::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    return new BSTreadTransfInterpolator;
}

namespace CreateNS_BSTreadTransfInterpolator {

NiObject *Create() {
    return BSTreadTransfInterpolator::CreateObject();
}

}  // namespace CreateNS_BSTreadTransfInterpolator

void BSTreadTransfInterpolator::LinkObject(NiStream &arStream) {
    NiKeyBasedInterpolator::LinkObject(arStream);
}

bool BSTreadTransfInterpolator::RegisterStreamables(NiStream &arStream) {
    bool bret = NiKeyBasedInterpolator::RegisterStreamables(arStream);
    if (bret) {
        for (unsigned int ui = 0; ui < uiNumLinks; ++ui)
            arStream.RegisterFixedString(Links[ui].Name);
        if (spLerpData)
            spLerpData->RegisterStreamables(arStream);
    }
    return bret;
}

void BSTreadTransfInterpolator::SaveBinary(NiStream &arStream) {
    NiKeyBasedInterpolator::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, uiNumLinks);
    for (unsigned int ui = 0; ui < uiNumLinks; ++ui) {
        arStream.SaveFixedString(Links[ui].Name);
        Links[ui].Start.SaveBinary(arStream);
        Links[ui].End.SaveBinary(arStream);
    }
    arStream.SaveLinkID(spLerpData);
}

bool BSTreadTransfInterpolator::IsEqual(NiObject *apObject) {
    return NiKeyBasedInterpolator::IsEqual(apObject);
}

NiObject *BSTreadTransfInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 139);
    BSTreadTransfInterpolator *pkObject = new BSTreadTransfInterpolator;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

unsigned short BSTreadTransfInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int BSTreadTransfInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!usChannel && spLerpData)
        return spLerpData->GetNumKeys();
    return 0;
}

NiAnimationKey::KeyContent BSTreadTransfInterpolator::GetKeyContent(unsigned short usChannel) const {
    return static_cast<NiAnimationKey::KeyContent>(!usChannel ? 0 : 6);
}

bool BSTreadTransfInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (spLerpData)
        GetKeyCount(usChannel);
    return false;
}

bool BSTreadTransfInterpolator::IsTransformValueSupported() const {
    return true;
}
