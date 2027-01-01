// The inline functions and templates of headers that the original's compiler wrote out for TESCombatStyle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCombatStyle;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<CombatStyleCloseRangeData>(CombatStyleCloseRangeData &);
template bool TESFile::GetChunkDataStruct<CombatStyleCoverData>(CombatStyleCoverData &);
template bool TESFile::GetChunkDataStruct<CombatStyleFlightData>(CombatStyleFlightData &);
template bool TESFile::GetChunkDataStruct<CombatStyleGeneralData>(CombatStyleGeneralData &);
template bool TESFile::GetChunkDataStruct<CombatStyleLongRangeData>(CombatStyleLongRangeData &);
template bool TESFile::GetChunkDataStruct<CombatStyleMeleeData>(CombatStyleMeleeData &);
template bool TESFile::GetChunkDataStruct<CombatStyleRangedData>(CombatStyleRangedData &);
template ConcreteFormFactory<TESCombatStyle, 83>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESCombatStyle, 83>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESCombatStyle, 83>::GetFormID() const;
template char const * ConcreteFormFactory<TESCombatStyle, 83>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectType() const;
