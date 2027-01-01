// The inline functions and templates of headers that the original's compiler wrote out for BGSAIOpsMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "shared/ai/bgsaiopsmeter.h"

template BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>();
template BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::~BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>();
template BGSAIOperationsMeter *& BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::QInstancePtr();
