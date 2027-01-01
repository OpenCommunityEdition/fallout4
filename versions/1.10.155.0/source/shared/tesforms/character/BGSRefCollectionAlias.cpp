#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesquest.h"

BSFixedString BGSRefAlias::CollType("RefColl");

BGSRefCollectionAlias::BGSRefCollectionAlias() : ucMaxInitialCount(1) {}

BGSRefCollectionAlias::BGSRefCollectionAlias(TESQuest *apQuest, unsigned int aiID) : BGSRefAlias(apQuest, aiID), ucMaxInitialCount(1) {}

BGSRefCollectionAlias::BGSRefCollectionAlias(TESQuest *apQuest, unsigned int aiID, const BSFixedString &aName) : BGSRefAlias(apQuest, aiID,
                                             aName), ucMaxInitialCount(1) {}

BGSRefCollectionAlias::~BGSRefCollectionAlias() {}
