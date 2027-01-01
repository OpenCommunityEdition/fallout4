// The inline functions and templates of headers that the original's compiler wrote out for BGSAIOpsMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "shared/ai/bgsaiopsmeter.h"

template BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::~BSTSingletonSDMOpStaticBuffer();
template BGSAIOperationsMeter *& BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::QInstancePtr();
