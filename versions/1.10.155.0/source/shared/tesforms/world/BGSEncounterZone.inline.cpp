// The inline functions and templates of headers that the original's compiler wrote out for BGSEncounterZone.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ENCOUNTER_ZONE_DATA;
class __declspec(dllexport) BGSEncounterZone;
class __declspec(dllexport) BGSLocation;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#ifdef BETAVERSION
#include "shared/fileio/tesfile.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><char>(char &) const;
template bool TESForm::InitItemT<BGSLocation>(BGSLocation *&, unsigned int &);
template bool TESForm::InitItemT<BGSLocation>(BGSLocation *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSLocation, TESForm::DefaultFormIDResolver<BGSLocation>>(BGSLocation *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSEncounterZone, 106>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::~ConcreteObjectFormFactory();
template BGSLocation * TESForm::DefaultFormIDResolver<BGSLocation>::operator()(unsigned int &);
template struct Emit<unsigned short (*)(unsigned char, unsigned short), &BSMIN>;
template ENUM_FORM_ID ConcreteFormFactory<BGSEncounterZone, 106>::GetFormID() const;
template char const * ConcreteFormFactory<BGSEncounterZone, 106>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSEncounterZone, 106, 61, 7>::GetObjectType() const;

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<ENCOUNTER_ZONE_DATA>(ENCOUNTER_ZONE_DATA &);
#endif
