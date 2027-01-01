#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdamagetype.local.h"

BGSDamageType::~BGSDamageType() {}

void BGSDamageType::InitializeData() {
    kData.pResistance = 0;
    kData.pSpell = 0;
}

OLD_Data::OLD_Data() : eResistance(0), pSpell(0) {}
