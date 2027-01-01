#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

namespace BGSTypedFormValuePair { void Clear(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> *&arpPairs); }
namespace BGSTypedFormValuePair { unsigned int FindIndexForForm(const TESForm *, BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *); }
BaseFormComponent *GetComponentsMISC(TESForm *, unsigned int);

namespace {

RegisterComponentAccessFunction MISCregister(35, GetComponentsMISC);

}  // namespace

TESObjectMISC::TESObjectMISC() {
    SetFormType(MISC_ID);
    pComponentDataA = 0;
    pDisplayIndexA = 0;
    SetInitialized(true);
}

TESObjectMISC::~TESObjectMISC() {
    TESObjectMISC::ClearData();
}

void TESObjectMISC::ClearData() {
    TESForm::ClearData();
    BGSTypedFormValuePair::Clear(pComponentDataA);
    unsigned char *payload = pDisplayIndexA;
    delete[] payload;
    pDisplayIndexA = 0;
}

void TESObjectMISC::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESValueForm::SaveGame(apSaveGameBuffer);
}

void TESObjectMISC::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESValueForm::LoadGame(apLoadGameBuffer);
}

unsigned char TESObjectMISC::GetDisplayIndex(BGSComponent *apComponent) const {
    if (apComponent) {
        unsigned int uiIndexForForm = BGSTypedFormValuePair::FindIndexForForm(apComponent, pComponentDataA);
        if (uiIndexForForm != 0xFFFFFFFF && pDisplayIndexA)
            return pDisplayIndexA[uiIndexForForm];
        return 0;
    }
    return 0;
}

BGSKeyword *TESObjectMISC::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_MISC));
}
