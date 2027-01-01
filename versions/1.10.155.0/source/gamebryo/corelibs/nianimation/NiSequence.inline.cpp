// The inline functions and templates of headers that the original's compiler wrote out for NiSequence.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiSequence;

#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiPointer<NiTransformController>::NiPointer(NiPointer<NiTransformController> const &);
template NiPointer<NiTransformController>::NiPointer();
template NiTArray<char *, NiTMallocInterface<char *>>::NiTArray<char *, NiTMallocInterface<char *>>(unsigned int, unsigned int);
template NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<NiTransformController>>::NiTObjectArray(unsigned int, unsigned int);
template NiTPrimitiveArray<char *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<char *, NiTMallocInterface<char *>>::~NiTArray<char *, NiTMallocInterface<char *>>();
template NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::~NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>();
template NiTObjectArray<NiPointer<NiTransformController>>::~NiTObjectArray();
template NiTPrimitiveArray<char *>::~NiTPrimitiveArray();
template NiPointer<NiTransformController> & NiPointer<NiTransformController>::operator=(NiPointer<NiTransformController> const &);
template bool NiPointer<NiTransformController>::operator==(NiPointer<NiTransformController> const &) const;
template bool NiPointer<NiTransformController>::operator!=(NiPointer<NiTransformController> const &) const;
template char ** NiTMallocInterface<char *>::Allocate(unsigned int);
template NiPointer<NiTransformController> * NiTNewInterface<NiPointer<NiTransformController>>::Allocate(unsigned int);
template void NiTMallocInterface<char *>::Deallocate(char **);
template void NiTNewInterface<NiPointer<NiTransformController>>::Deallocate(NiPointer<NiTransformController> *);
template unsigned int NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::GetSize() const;
template char * NiTArray<char *, NiTMallocInterface<char *>>::RemoveAt(unsigned int);
template NiPointer<NiTransformController> NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::RemoveAt(unsigned int);
template void NiTArray<char *, NiTMallocInterface<char *>>::SetAt(unsigned int, char *const &);
template void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::SetAt(unsigned int, NiPointer<NiTransformController> const &);
template unsigned int NiTArray<char *, NiTMallocInterface<char *>>::SetAtGrow(unsigned int, char *const &);
template unsigned int NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::SetAtGrow(unsigned int, NiPointer<NiTransformController> const &);
template void NiTArray<char *, NiTMallocInterface<char *>>::SetGrowBy(unsigned int);
template void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::SetGrowBy(unsigned int);
template void NiTArray<char *, NiTMallocInterface<char *>>::SetSize(unsigned int);
template void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::SetSize(unsigned int);
