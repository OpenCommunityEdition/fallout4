// The inline functions and templates of headers that the original's compiler wrote out for ExtraDataCell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/havok/cellhfcollision.h"

template NiPointer<CellHfCollision>::NiPointer(CellHfCollision *);
template NiPointer<CellHfCollision>::NiPointer();
template NiPointer<bhkWorld>::NiPointer(bhkWorld *);
template NiPointer<bhkWorld>::NiPointer();
template NiPointer<CellHfCollision>::~NiPointer();
template NiPointer<bhkWorld>::~NiPointer();
template NiPointer<CellHfCollision> & NiPointer<CellHfCollision>::operator=(CellHfCollision *);
template NiPointer<bhkWorld> & NiPointer<bhkWorld>::operator=(bhkWorld *);
template CellHfCollision * NiPointer<CellHfCollision>::Acquire(CellHfCollision *);
template bhkWorld * NiPointer<bhkWorld>::Acquire(bhkWorld *);
template void NiPointer<CellHfCollision>::Release(CellHfCollision *);
template void NiPointer<bhkWorld>::Release(bhkWorld *);
