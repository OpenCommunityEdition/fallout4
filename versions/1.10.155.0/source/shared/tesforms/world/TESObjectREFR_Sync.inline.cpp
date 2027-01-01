// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Sync.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<BSVisit::BSVisitControl (NiAVObject *)>(NiAVObject *, BSVisit::BSVisitControl (&)(NiAVObject *));

#ifdef BETAVERSION
template BSStaticStringT<32>::BSStaticStringT();
template BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::BSStringT();
template FixedLengthMemoryManagementPol<char, 32>::FixedLengthMemoryManagementPol();
template BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::~BSStringT();
template FixedLengthMemoryManagementPol<char, 32>::~FixedLengthMemoryManagementPol();
template unsigned __int64 FixedLengthMemoryManagementPol<char, 32>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 32>::Deallocate(char *&);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
#endif
