// The inline functions and templates of headers that the original's compiler wrote out for AppResourceLoaders.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

template void BSResource::EntryDB<BGSBttDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<LipSynchAnimDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
