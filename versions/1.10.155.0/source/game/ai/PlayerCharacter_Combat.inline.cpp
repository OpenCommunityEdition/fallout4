// The inline functions and templates of headers that the original's compiler wrote out for PlayerCharacter_Combat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceModifierInstanceDOF;
class __declspec(dllexport) NiMatrix3;

#include "bscore/bstarray.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

template NiPointer<ImageSpaceModifierInstanceDOF> & NiPointer<ImageSpaceModifierInstanceDOF>::operator=(ImageSpaceModifierInstanceDOF *);
template ImageSpaceModifierInstanceDOF * NiPointer<ImageSpaceModifierInstanceDOF>::operator->() const;
template ImageSpaceModifierInstanceDOF * NiPointer<ImageSpaceModifierInstanceDOF>::Acquire(ImageSpaceModifierInstanceDOF *);
template unsigned int BSTArray<EquippedItem, BSTArrayHeapAllocator>::Add(EquippedItem const &);
template unsigned int BSTArray<EquippedItem, BSTArrayHeapAllocator>::AddUninitialized();
