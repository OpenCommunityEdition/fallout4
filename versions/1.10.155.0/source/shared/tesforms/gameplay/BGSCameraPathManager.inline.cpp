// The inline functions and templates of headers that the original's compiler wrote out for BGSCameraPathManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"

template NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<BGSCameraPath *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::~NiTArray();
template NiTPrimitiveArray<BGSCameraPath *>::~NiTPrimitiveArray();
template unsigned int NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::Add(BGSCameraPath *const &);
template BGSCameraPath ** NiTMallocInterface<BGSCameraPath *>::Allocate(unsigned int);
template void NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::Compact();
template void NiTMallocInterface<BGSCameraPath *>::Deallocate(BGSCameraPath **);
template BGSCameraPath *const & NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::GetSize() const;
template unsigned int NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::Remove(BGSCameraPath *const &);
template void NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::RemoveAll();
template void NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::RemoveAll();
template void NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::SetAt(unsigned int, BGSCameraPath *const &);
template unsigned int NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::SetAtGrow(unsigned int, BGSCameraPath *const &);
template void NiTArray<BGSCameraPath *, NiTMallocInterface<BGSCameraPath *>>::SetSize(unsigned int);
