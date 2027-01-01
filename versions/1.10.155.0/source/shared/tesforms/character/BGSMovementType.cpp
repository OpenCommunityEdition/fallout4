#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

BGSMovementType::BGSMovementType() {
    SetFormType(MOVT_ID);
}

BGSMovementType *BGSMovementType::GetDefaultMovementType(BGSMovementType::BaseMoveType aeType) {
    TESForm *pForm = 0;
    switch (aeType) {
    case DEFAULT:
        pForm = BGSDefaultObjectManager::GetDefaultObject(DO_DEFAULT_MOVEMENT_DEFAULT);
        break;
    case SWIM:
        pForm = BGSDefaultObjectManager::GetDefaultObject(DO_DEFAULT_MOVEMENT_SWIM);
        break;
    case FLY:
        pForm = BGSDefaultObjectManager::GetDefaultObject(DO_DEFAULT_MOVEMENT_FLY);
        break;
    case SNEAK:
        pForm = BGSDefaultObjectManager::GetDefaultObject(DO_DEFAULT_MOVEMENT_SNEAK);
        break;
    }
    return static_cast<BGSMovementType *>(pForm);
}
