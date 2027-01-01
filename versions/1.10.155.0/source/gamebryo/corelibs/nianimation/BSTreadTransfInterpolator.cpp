#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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

bool BSTreadTransfInterpolator::IsEqual(NiObject *apObject) {
    return NiKeyBasedInterpolator::IsEqual(apObject);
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
