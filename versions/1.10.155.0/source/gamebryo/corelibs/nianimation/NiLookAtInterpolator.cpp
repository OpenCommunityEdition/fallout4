#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiLookAtInterpolator::IsTransformValueSupported() const {
    return true;
}

void NiLookAtInterpolator::SetLookAtName(const BSFixedString &kName) {
    m_kLookAtName = kName;
}

bool NiLookAtInterpolator::AlwaysUpdate() const {
    return true;
}

namespace CreateNS_NiLookAtInterpolator {

NiObject *Create() {
    return NiLookAtInterpolator::CreateObject();
}

}  // namespace CreateNS_NiLookAtInterpolator

NiObject *NiLookAtInterpolator::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiLookAtInterpolator(0, X, false);
}

void NiLookAtInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}
