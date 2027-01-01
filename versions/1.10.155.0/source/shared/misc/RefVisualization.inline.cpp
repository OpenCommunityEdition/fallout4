// The inline functions and templates of headers that the original's compiler wrote out for RefVisualization.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#endif

#ifdef BETAVERSION
template NiPointer<NiTimeController>::NiPointer(NiTimeController *);
template NiPointer<NiTimeController>::~NiPointer();
#endif
