#include "bscore/bstarray.h"
#include "bsmain/bspsysarrayemitter.h"
#include "shared/misc/bgsattachtechniques.local.h"
#include "shared/misc/xgamesetting.h"

namespace BGSAttachTechniquesUtil {

const char *AttachTechniqueKeywordFinder::QResult() const {
    return pResult;
}

const unsigned int AttachTechniqueKeywordFinder::QNameLen() const {
    return uiLen;
}

}  // namespace BGSAttachTechniquesUtil

void BGSParticleArrayAttach::Shutdown() {}

BGSParticleArrayAttach::EmitterPolicy::~EmitterPolicy() {}

unsigned int BGSParticleArrayAttach::CollectEmitterPolicy::QSize() const {
    return EmittersA.QSize();
}

BSPSysArrayEmitter *BGSParticleArrayAttach::CollectEmitterPolicy::GetAt(unsigned int auiIndex) const {
    return EmittersA[auiIndex];
}

BGSParticleArrayAttach::EmitterVisitor::EmitterVisitor(BGSParticleArrayAttach::EmitterPolicy &arPolicy) : pPolicy(&arPolicy) {}

BGSParticleArrayAttach::EmitterVisitor::~EmitterVisitor() {
    pPolicy->Reset();
}

BGSParticleArrayAttach::AttachNodeVisitor::AttachNodeVisitor(BGSParticleArrayAttach::CollectEmitterPolicy &arPolicy) : pPolicy(&arPolicy) {}

SettingT<GameSettingCollection> BGSParticleArrayAttach::sParticleArrayAttachExcludeList("sParticleArrayAttachExcludeList",
    "Node1,Node2,Node3");

void BGSHavokGeometryAttach::Shutdown() {}

BGSHavokGeometryAttach::ActionPolicy::~ActionPolicy() {}

void BGSNamedNodeAttach::Shutdown() {}

BGSNamedNodeAttach::ActionPolicy::~ActionPolicy() {}

BGSMultiTechniqueAttach::ActionPolicy::~ActionPolicy() {}
