// The inline functions and templates of headers that the original's compiler wrote out for AppResourceLoaders.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"

template void BSResource::EntryDB<BGSBtoDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BGSBtrDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BGSBttDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSMaterialDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSModelDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSTextureDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BShkbHkxDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<LipSynchAnimDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>>::SetResourcePriorityBase(unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>>::SetResourcePriorityBase(unsigned int);
