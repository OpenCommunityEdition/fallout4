#include "bsaudio/bsiaudioeffect.h"
#include "bscore/bstarray.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"

unsigned int BGSAudioEffectChain::QEffectCount() const {
    return EffectA.QSize();
}

void BGSAudioEffectChain::ForEachEffectImpl(const BSIAudioEffectVisitorBase &arVisitor) const {
    EffectA.ForEach(arVisitor);
}

const char *BGSAudioEffectChain::GetDebugID() const {
    return GetFormEditorID();
}
