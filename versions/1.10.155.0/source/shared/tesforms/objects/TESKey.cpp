#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

TESKey::TESKey() {
    SetFormType(KEYM_ID);
    SetInitialized(true);
}

TESKey::~TESKey() {
    TESObjectMISC::ClearData();
}

BGSKeyword *TESKey::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_KEY));
}
