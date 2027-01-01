// The inline functions and templates of headers that the original's compiler wrote out for BSAttachRefController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) BSAttachRefController;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiTimeController;
#ifdef BETAVERSION
class __declspec(dllexport) NiRTTI;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/misc/bsattachrefcontroller.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#endif

template NiTFlags<unsigned short, BSAttachRefController>::NiTFlags();
template NiTFlags<unsigned short, BSAttachRefController> & NiTFlags<unsigned short, BSAttachRefController>::operator=(unsigned short const &);

#ifdef BETAVERSION
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::Add(char const *const &);
template char const ** NiTMallocInterface<char const *>::Allocate(unsigned int);
template void NiTMallocInterface<char const *>::Deallocate(char const **);
template void NiTArray<char const *, NiTMallocInterface<char const *>>::SetAt(unsigned int, char const *const &);
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::SetAtGrow(unsigned int, char const *const &);
template void NiTArray<char const *, NiTMallocInterface<char const *>>::SetSize(unsigned int);
#endif
