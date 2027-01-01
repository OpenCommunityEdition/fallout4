#include "bsresource/bsresourceentry.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSMagicShaderParticles::BSMagicShaderParticles() : bHasData(false), bAttached(false), bStopped(false), bUseSizeAdjustments(true),
                                               pFilter(0) {}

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
