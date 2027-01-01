#include "bsmain/queuedfiles.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"

BaseFormComponent *GetComponentsALCH(TESForm *, unsigned int);

BaseFormComponent *GetComponentsALCH(TESForm *apForm, unsigned int auiType) {
    if (auiType == 0x53554343 && apForm)
        return &apForm[12];
    return 0;
}

namespace {

RegisterComponentAccessFunction ALCHregister(48, GetComponentsALCH);

}  // namespace

AlchemyItem::~AlchemyItem() {
    RemoveAllEffects();
    TESForm::ClearData();
}

void AlchemyItem::InitializeData() {
    data.Initialize();
    MagicItem::InitializeData();
}

void AlchemyItem::ClearData() {
    RemoveAllEffects();
    TESForm::ClearData();
}

void AlchemyItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkDataStructStream<AlchemyItem::Data>(data);
}
