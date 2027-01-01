// The inline functions and templates of headers that the original's compiler wrote out for NiObjectGarbage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::BSTObjectArena();
template NiPointer<NiRefObject>::NiPointer(NiPointer<NiRefObject> const &);
template BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page::Page(BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page **&);
template BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena();
template struct EmitConversion<NiPointer<NiRefObject>, NiRefObject *>;
template NiRefObject * NiPointer<NiRefObject>::operator->() const;
template unsigned int BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Add(NiPointer<NiRefObject> const &);
template void BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Clear(bool);
template void BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::ClearFront(bool);
template char const * BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::PageEnd(BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page const *);
template bool BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::QEmpty() const;
template unsigned int BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::QSize() const;
template void BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::RemoveHeadPage(bool);
template void * BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Reserve();
