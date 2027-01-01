#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"

BaseFormComponent *GetComponentsALCH(TESForm *apForm, unsigned int auiType) {
    if (auiType == 0x53554343 && apForm)
        return &apForm[12];
    return 0;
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
