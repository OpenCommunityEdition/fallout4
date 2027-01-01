// The inline functions and templates of headers that the original's compiler wrote out for BSThreadStages.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSThreadStages;

#include "bscore/bsstaticarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsthreadstages.h"
#include "bssystem/win32/bsthreadstages_win32.inl"

template void BSThreadStages::ForEach<void (*)(void *&)>(void (*)(void *&));
template BSStaticArray<BSThreadStages *>::BSStaticArray(unsigned int);
template BSStaticArray<void *>::BSStaticArray(unsigned int);
template BSTSingletonSDM<BSThreadStagesManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::BSTSingletonSDMOpStaticBuffer();
template BSStaticArray<BSThreadStages *>::~BSStaticArray();
template BSStaticArray<void *>::~BSStaticArray();
template BSTSingletonSDM<BSThreadStagesManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::~BSTSingletonSDMOpStaticBuffer();
template BSThreadStages *& BSStaticArray<BSThreadStages *>::operator[](unsigned int);
template BSThreadStages *const & BSStaticArray<BSThreadStages *>::operator[](unsigned int) const;
template void *& BSStaticArray<void *>::operator[](unsigned int);
template void *const & BSStaticArray<void *>::operator[](unsigned int) const;
template void BSStaticArray<BSThreadStages *>::AllocateElements();
template void BSStaticArray<void *>::AllocateElements();
template void BSStaticArray<BSThreadStages *>::ConstructElements();
template void BSStaticArray<void *>::ConstructElements();
template void BSStaticArray<BSThreadStages *>::DeallocateElements();
template void BSStaticArray<void *>::DeallocateElements();
template void BSStaticArray<BSThreadStages *>::DestructElements();
template void BSStaticArray<void *>::DestructElements();
template unsigned int BSStaticArray<BSThreadStages *>::QNumElements() const;
template unsigned int BSStaticArray<void *>::QNumElements() const;
