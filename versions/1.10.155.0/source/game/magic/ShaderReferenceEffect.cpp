#include "bssystem/bsfixedstring.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace FixedStrings { extern BSFixedString strHeadMagicNode; }
namespace FixedStrings { extern BSFixedString strLeftMagicNode; }
namespace FixedStrings { extern BSFixedString strRightMagicNode; }
namespace WeaponUtils { bool IsWeaponAttachBone(const BSFixedString &); }

namespace {

void ReattachRef3D(TESObjectREFR *apRef) {
    if (apRef && apRef->GetParentCell())
        apRef->GetParentCell()->AttachReference3D(apRef, false, true);
}

bool MagicNodeFilterFunction(const BSFixedString &arNodeName) {
    return arNodeName == FixedStrings::strHeadMagicNode || arNodeName == FixedStrings::strLeftMagicNode ||
        arNodeName == FixedStrings::strRightMagicNode;
}

bool CombinedNodeFilterFunction(const BSFixedString &arNodeName) {
    return WeaponUtils::IsWeaponAttachBone(arNodeName) || arNodeName == FixedStrings::strHeadMagicNode ||
        arNodeName == FixedStrings::strLeftMagicNode || arNodeName == FixedStrings::strRightMagicNode;
}

}  // namespace

void ShaderReferenceEffect::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    ReferenceEffect::FinishLoadGame(apLoadGameBuffer);
}

void ShaderReferenceEffect::Push() {
    if (pEffectShaderData)
        ++uiPushCount;
}

bool ShaderReferenceEffect::GetStackable() const {
    return true;
}

NiAVObject *ShaderReferenceEffect::Get3D() const {
    return Particles.QParticleRoot();
}
