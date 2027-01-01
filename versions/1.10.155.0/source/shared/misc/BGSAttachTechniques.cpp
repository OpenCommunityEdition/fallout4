#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bspsysarrayemitter.h"
#include "bsmain/bsutilities.h"
#include "bsshader/bsshaderutil.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/misc/bgsattachtechniques.local.h"
#include "shared/misc/xgamesetting.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BSAttachTechniques { void KillAll(); }

namespace BGSAttachTechniquesUtil {

AttachTechniqueKeywordFinder::AttachTechniqueKeywordFinder(const char *apName) {
    SetName(apName);
}

const char *AttachTechniqueKeywordFinder::QResult() const {
    return pResult;
}

const unsigned int AttachTechniqueKeywordFinder::QNameLen() const {
    return uiLen;
}

ProcessTechniquesFunctor::~ProcessTechniquesFunctor() {}

bool AttachTechniquesFunctor::operator()(const RefAttachTechniqueInput &arData, BSAttachTechniques::BSAttachTechnique *apTechnique) {
    if (apTechnique)
        return apTechnique->Attach(arData);
    return false;
}

bool DetachTechniquesFunctor::operator()(const RefAttachTechniqueInput &arData, BSAttachTechniques::BSAttachTechnique *apTechnique) {
    if (apTechnique)
        return apTechnique->Detach(arData);
    return false;
}

}  // namespace BGSAttachTechniquesUtil

void BGSParticleArrayAttach::Shutdown() {}

BGSParticleArrayAttach::EmitterPolicy::~EmitterPolicy() {}

void BGSParticleArrayAttach::EmitterPolicy::Reset() {}

unsigned int BGSParticleArrayAttach::CollectEmitterPolicy::QSize() const {
    return EmittersA.QSize();
}

BSPSysArrayEmitter *BGSParticleArrayAttach::CollectEmitterPolicy::GetAt(unsigned int auiIndex) const {
    return EmittersA[auiIndex];
}

void BGSParticleArrayAttach::ClearEmitterPolicy::Process(BSPSysArrayEmitter *apEmitter) {
    apEmitter->ClearAll();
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

bool BGSHavokGeometryAttach::AttachPolicy::Process(RefAttachTechniqueInput &arData) {
    if (arData.QHavokWorld()) {
        arData.QHavokWorld()->AddObjects(arData.QAttaching(), true, false, arData.QCollisionGroup(), false, 0);
        return true;
    }
    return false;
}

bool BGSHavokGeometryAttach::DetachPolicy::Process(RefAttachTechniqueInput &arData) {
    if (arData.QHavokWorld()) {
        bhkWorld::RemoveObjects(arData.QAttaching(), true, false);
        return true;
    }
    return false;
}

void BGSNamedNodeAttach::Shutdown() {}

NiNode *BGSNamedNodeAttach::GetNodeFromSuffix(const RefAttachTechniqueInput &arData) {
    if (arData.QTechniqueSuffix().QLength() != 0) {
        NiAVObject *pObjectByName = BSUtilities::GetObjectByName(arData.QRoot(), arData.QTechniqueSuffix(), true, true);
        if (pObjectByName)
            return pObjectByName->IsNode();
        return arData.QRoot();
    }
    return 0;
}

BGSNamedNodeAttach::ActionPolicy::~ActionPolicy() {}

bool BGSNamedNodeAttach::AttachPolicy::Process(RefAttachTechniqueInput &arData) {
    if (arData.QTechniqueSuffix().QLength() != 0) {
        NiAVObject *pObjectByName = BSUtilities::GetObjectByName(arData.QRoot(), arData.QTechniqueSuffix(), true, true);
        NiNode *pNode = pObjectByName ? pObjectByName->IsNode() : arData.QRoot();
        if (pNode) {
            NiAVObject *pAVObject = arData.QAttaching();
            pNode->AttachChild(pAVObject, true);
            BSShaderUtil::InvalidateRenderPasses(pAVObject);
            return true;
        }
        return false;
    }
    return false;
}

bool BGSNamedNodeAttach::DetachPolicy::Process(RefAttachTechniqueInput &arData) {
    if (arData.QTechniqueSuffix().QLength() != 0) {
        NiAVObject *pObjectByName = BSUtilities::GetObjectByName(arData.QRoot(), arData.QTechniqueSuffix(), true, true);
        NiNode *pNode = pObjectByName ? pObjectByName->IsNode() : arData.QRoot();
        if (pNode) {
            pNode->DetachChild(arData.QAttaching());
            return true;
        }
        return false;
    }
    return false;
}

BGSMultiTechniqueAttach::ActionPolicy::~ActionPolicy() {}

void BGSAttachTechniques::InitSDM() {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    BGSParticleArrayAttach::Instantiate();
    BGSHavokGeometryAttach::Instantiate();
    BGSNamedNodeAttach::Instantiate();
    BGSMultiTechniqueAttach::Instantiate();
}

void BGSAttachTechniques::KillSDM() {
    BGSMultiTechniqueAttach::Shutdown();
    BSAttachTechniques::KillAll();
}
