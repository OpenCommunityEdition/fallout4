#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

bool NiPSysEmitter::Update(float __formal, NiPSysData *pkData, NiPoint3 *__formal_, NiPoint3 *__formal__, NiColorA *__formal___) {
    return pkData->GetActiveVertexCount() != 0;
}

bool NiPSysEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}
