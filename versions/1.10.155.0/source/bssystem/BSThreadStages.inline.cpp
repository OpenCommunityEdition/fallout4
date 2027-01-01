// The inline functions and templates of headers that the original's compiler wrote out for BSThreadStages.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstaticarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsthreadstages.h"

template BSStaticArray<void *>::BSStaticArray(unsigned int);
template BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>();
template BSStaticArray<void *>::~BSStaticArray<void *>();
template BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::~BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>();
template void *& BSStaticArray<void *>::operator[](unsigned int);
template void *const & BSStaticArray<void *>::operator[](unsigned int) const;
template void BSStaticArray<void *>::AllocateElements();
template void BSStaticArray<void *>::ConstructElements();
template void BSStaticArray<void *>::DeallocateElements();
template void BSStaticArray<void *>::DestructElements();
template unsigned int BSStaticArray<void *>::QNumElements() const;
