// The inline functions and templates of headers that the original's compiler wrote out for BSAnimNoteListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAnimNote;

#include <new>
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsanimnotelistener.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::~NiTArray();
template NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>::~NiTPrimitiveArray();
template unsigned int NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::Add(BSAnimNoteListener::BSAnimReceiverType *const &);
template BSAnimNoteListener::BSAnimReceiverType ** NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>::Allocate(unsigned int);
template void NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::Compact();
template void NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>::Deallocate(BSAnimNoteListener::BSAnimReceiverType **);
template BSAnimNoteListener::BSAnimReceiverType *const & NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::GetSize() const;
template BSAnimNoteListener::BSAnimReceiverType * NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::RemoveAt(unsigned int);
template BSAnimNoteListener::BSAnimReceiverType * NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::RemoveEnd();
template void NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::SetAt(unsigned int, BSAnimNoteListener::BSAnimReceiverType *const &);
template unsigned int NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::SetAtGrow(unsigned int, BSAnimNoteListener::BSAnimReceiverType *const &);
template void NiTArray<BSAnimNoteListener::BSAnimReceiverType *, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *>>::SetSize(unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, BSAnimNote::AnimNoteType a0, IBSAnimNoteReceiver * a1) { ::new (p) BSAnimNoteListener::BSAnimReceiverType(a0, a1); }
#pragma inline_depth()
