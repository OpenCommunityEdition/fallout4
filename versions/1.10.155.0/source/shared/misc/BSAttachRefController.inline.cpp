// The inline functions and templates of headers that the original's compiler wrote out for BSAttachRefController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/misc/bsattachrefcontroller.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#endif

template NiTFlags<unsigned short, BSAttachRefController>::NiTFlags<unsigned short, BSAttachRefController>();
template NiTFlags<unsigned short, BSAttachRefController> & NiTFlags<unsigned short, BSAttachRefController>::operator=(unsigned short const &);

#ifdef BETAVERSION
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::Add(char const *const &);
template char const ** NiTMallocInterface<char const *>::Allocate(unsigned int);
template void NiTMallocInterface<char const *>::Deallocate(char const **);
template void NiTArray<char const *, NiTMallocInterface<char const *>>::SetAt(unsigned int, char const *const &);
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::SetAtGrow(unsigned int, char const *const &);
template void NiTArray<char const *, NiTMallocInterface<char const *>>::SetSize(unsigned int);
#endif
