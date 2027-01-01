#include "bscore/bsthashmap.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslargerefdata.h"
#include "shared/tesforms/world/bgslargerefdata.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fLargeRefMinSize;
int BSsprintf(char *, unsigned __int64, const char *, ...);
extern IOManager *pIOManager;

SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);

bool QueuedPromoteLargeReferencesTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    TESForm *pOwner2 = pOwner;
    BSsprintf(apDescription, aiSize, "QueuedPromoteLargeReferencesTask for (%i, %i) '%s' (%08X)",
        static_cast<TESObjectCELL *>(pOwner2)->GetDataX(), static_cast<TESObjectCELL *>(pOwner2)->GetDataY(), pOwner2->GetFormEditorID(),
        pOwner2->GetFormID());
    return true;
}

void QueuedPromoteLargeReferencesTask::Finish() {
    QueuedPromoteReferencesTask::Finish();
    pIOManager->AddPostProcessTask(this);
}

BGSLargeRefData::BGSLargeRefData() {}

BGSLargeRefData::~BGSLargeRefData() {
    ClearAllOverlapData();
}

OverlapRefDataRemoverFunc::OverlapRefDataRemoverFunc(unsigned int auiRefID) : uiRemoveRefID(auiRefID) {}

bool BGSLargeRefData::IsLargeRef(TESObjectREFR *apRef) {
    bool blarge = false;
    if (apRef && apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormTypeAsChar() == STAT_ID) {
        float frad;
        BGSPrimitive *pprim = apRef->QExtra().GetPrimitive();
        if (pprim)
            frad = pprim->QRadii().Length();
        else
            frad = apRef->GetObjectReference()->GetBoundSize() * apRef->GetScale();
        if (frad > fLargeRefMinSize.uValue.f)
            blarge = true;
    }
    return blarge;
}

namespace {

OwnerCellChecker::OwnerCellChecker(const TESObjectREFR &arRef) : rRef(arRef), bAttached(false) {}

}  // namespace
