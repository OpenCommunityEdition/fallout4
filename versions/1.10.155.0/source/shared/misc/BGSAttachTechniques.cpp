#include <string.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bspsysarrayemitter.h"
#include "bsmain/bsutilities.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/misc/bgsattachtechniques.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"

static BSFixedString attachTag;
#undef BS_FILE
#define BS_FILE "..\\Shared\\Misc\\BGSAttachTechniques.cpp"
namespace BGSAttachTechniquesUtil { bool ProcessAttachTechniques(RefAttachTechniqueInput &arData, BGSAttachTechniquesUtil::ProcessTechniquesFunctor &arFunctor); }
namespace BGSAttachTechniquesUtil { void ConvertSpecialCharacters(const char *apInput, char *apOutput); }
static BSFixedString AttachPrefix;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BSAttachTechniques { void KillAll(); }

namespace BGSAttachTechniquesUtil {

BSFixedString attachTag("AttachT");
BSFixedString AttachPrefix("AtT");

AttachTechniqueKeywordFinder::AttachTechniqueKeywordFinder(const char *apName) {
    SetName(apName);
}

}  // namespace BGSAttachTechniquesUtil

void BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder::SetName(const char *apName) {
    BSstrcpy(pKeywordA, 256, AttachPrefix.QString());
    uiLen = BSstrlen(pKeywordA);
    pKeywordA[uiLen] = '_';
    ++uiLen;
    pKeywordA[uiLen] = '\0';
    char pbuffer[256];
    BGSAttachTechniquesUtil::ConvertSpecialCharacters(apName, pbuffer);
    BSstrcat(pKeywordA, 256, pbuffer);
    uiLen = BSstrlen(pKeywordA);
    pResult = 0;
}

namespace BGSAttachTechniquesUtil {

const char *AttachTechniqueKeywordFinder::QResult() const {
    return pResult;
}

const unsigned int AttachTechniqueKeywordFinder::QNameLen() const {
    return uiLen;
}

}  // namespace BGSAttachTechniquesUtil

BSContainer::ForEachResult BGSAttachTechniquesUtil::AttachTechniqueKeywordFinder::operator()(BGSKeyword *apKeyword) {
    const char *pname = apKeyword->GetFormEditorID();
    if (pname) {
        unsigned int uiValue = uiLen;
        int iValue = BSstrncmp(pname, pKeywordA, uiValue);
        if (!iValue) {
            pResult = const_cast<char *>(pname);
            return static_cast<BSContainer::ForEachResult>(iValue);
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}

namespace BGSAttachTechniquesUtil {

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

void RefAttachTechniqueInput::Clear() {
    pObject = 0;
    pRace = 0;
    pHavokWorld = 0;
    uiCollisionGroup = 0;
    TechniqueSuffix = BSFixedString::QEmptyString();
    BSAttachTechniques::AttachTechniqueInput::Clear();
}

bool BGSAttachTechniques::AttachItem(RefAttachTechniqueInput &arData) {
    if (arData.QAttaching()) {
        AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 328);
        BGSAttachTechniquesUtil::AttachTechniquesFunctor functor;
        BGSAttachTechniquesUtil::ProcessAttachTechniques(arData, functor);
        NiNode *pattaching = arData.QAttaching()->IsNode();
        if (pattaching && !pattaching->GetParent()) {
            bool b = pattaching->GetChildCount() > 0;
            if (!b)
                b = NiControllerManager::GetNiControllerManager(pattaching) ? true : false;
            if (b)
                arData.QRoot()->AttachChild(pattaching, true);
        }
        AddLightsAndAddonNodes(pattaching);
    }
    return true;
}

bool BGSAttachTechniques::DetachItem(RefAttachTechniqueInput &arData) {
    BGSAttachTechniquesUtil::DetachTechniquesFunctor functor;
    BGSAttachTechniquesUtil::ProcessAttachTechniques(arData, functor);
    if (arData.QRoot() && arData.QAttaching() && arData.QAttaching()->GetParent()) {
        NiNode *obj = arData.QRoot();
        obj->DetachChild(arData.QAttaching());
    }
    unsigned char low = arData.QAttaching()->QFlags() >> 14;
    NiAVObject *pAVObject = arData.QAttaching();
    BSFadeNode *pfadenode = arData.QAttaching() && low & 1 ? pAVObject->IsFadeNode() : 0;
    ShadowSceneNode *scene = BSShaderManager::QState().pShadowSceneNode[0];
    if (scene && pfadenode)
        scene->RemoveObject(pfadenode, true, true);
    unsigned char uiValue = arData.QRoot()->QFlags() >> 14;
    if (arData.QRoot() && uiValue & 1) {
        NiNode *pNode = arData.QRoot();
        BSFadeNode *prootFadeNode = pNode->IsFadeNode();
        if (prootFadeNode)
            prootFadeNode->AtomicUpdateGeomArray(false);
    }
    return true;
}

void BGSParticleArrayAttach::Shutdown() {}

BGSParticleArrayAttach::EmitterPolicy::~EmitterPolicy() {}

void BGSParticleArrayAttach::EmitterPolicy::Reset() {}

unsigned int BGSParticleArrayAttach::CollectEmitterPolicy::QSize() const {
    return EmittersA.QSize();
}

BSPSysArrayEmitter *BGSParticleArrayAttach::CollectEmitterPolicy::GetAt(unsigned int auiIndex) const {
    return EmittersA[auiIndex];
}

void BGSParticleArrayAttach::CollectEmitterPolicy::Process(BSPSysArrayEmitter *apEmitter) {
    EmittersA.Add(apEmitter);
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

BSTArray<BSFixedString, BSTArrayHeapAllocator> BGSParticleArrayAttach::ExcludeListA;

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

BSFixedString kBGSMultiTechniqueAttachTag("MultiTechnique");

bool BGSMultiTechniqueAttach::IsValidMultiAttach(RefAttachTechniqueInput &arData) {
    NiAVObject *pchild = arData.QAttaching();
    NiObjectNET *pParent = pchild ? pchild->IsNode() : 0;
    bool bcanMultiAttach = pParent ? true : false;
    if (pParent) {
        NiIntegerExtraData *pExtra = static_cast<NiIntegerExtraData *>(pParent->GetExtraData(attachTag));
        if (pExtra->GetValue() != 1)
            bcanMultiAttach = false;
        for (unsigned int ui = 0; bcanMultiAttach && ui < static_cast<NiNode *>(pParent)->GetArrayCount(); ++ui) {
            NiAVObject *pChild = static_cast<NiNode *>(pParent)->GetAt(ui);
            if (pChild) {
                if (!pChild->GetExtraData(attachTag))
                    bcanMultiAttach = false;
            }
        }
    }
    return bcanMultiAttach;
}

BGSMultiTechniqueAttach::ActionPolicy::~ActionPolicy() {}

void BGSAttachTechniques::InitSDM() {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 1205);
    BGSParticleArrayAttach::Instantiate();
    BGSHavokGeometryAttach::Instantiate();
    BGSNamedNodeAttach::Instantiate();
    BGSMultiTechniqueAttach::Instantiate();
}

void BGSAttachTechniques::KillSDM() {
    BGSMultiTechniqueAttach::Shutdown();
    BSAttachTechniques::KillAll();
}
