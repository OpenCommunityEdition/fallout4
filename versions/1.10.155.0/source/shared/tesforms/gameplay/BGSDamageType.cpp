#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdamagetype.local.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

BGSDefaultObject DamageTypePhysical_DO("DamageTypePhysical_DO", 12, "Physical damage type form");

BGSDamageType::~BGSDamageType() {}

void BGSDamageType::InitializeData() {
    kData.pResistance = 0;
    kData.pSpell = 0;
}

OLD_Data::OLD_Data() : eResistance(0), pSpell(0) {}
