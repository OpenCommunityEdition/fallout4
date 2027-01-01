#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSModelDB { BSResource::ErrorCode Demand(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &arResult, const BSModelDB::DBTraits::ArgsType &arArgs); }
namespace BSModelDB { BSResource::ErrorCode Request(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &arResult, const BSModelDB::DBTraits::ArgsType &arArgs, unsigned int auiPriority); }

namespace {

BSFixedString MSParticleRootName("Magic Shader Particles");

}  // namespace

BSMagicShaderParticles::BSMagicShaderParticles() : bHasData(false), bAttached(false), bStopped(false), bUseSizeAdjustments(true),
                                               pFilter(0) {}

void BSMagicShaderParticles::Load(const char *apSourceNIF, bool abForce) {
    BSModelDB::DBTraits::ArgsType kArgs;
    if (!abForce)
        bHasData = BSModelDB::Request(apSourceNIF, spProtoSystem, kArgs, 1) != BSResource::EC_NOT_EXIST;
    else
        bHasData = BSModelDB::Demand(apSourceNIF, spProtoSystem, kArgs) != BSResource::EC_NOT_EXIST;
}

void BSMagicShaderParticles::Apply(TESObjectREFR *apTarget, unsigned int auiBoneDepth) {
    NiAVObject *pGet3D = apTarget->Get3D();
    if (pGet3D) {
        pGet3D->IncRefCount();
        NiAVObject *pGet3D2 = apTarget->Get3D();
        Apply(pGet3D2->QTopFadeNode() ? pGet3D2->IsFadeNode() : 0, auiBoneDepth);
        pGet3D->DecRefCount();
    }
}

NiNode *BSMagicShaderParticles::QParticleRoot() const {
    return spParticlesRoot;
}
