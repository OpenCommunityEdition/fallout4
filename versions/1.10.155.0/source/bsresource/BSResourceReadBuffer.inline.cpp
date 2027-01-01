// The inline functions and templates of headers that the original's compiler wrote out for BSResourceReadBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourcereadbuffer.local.h"

template BSTSingletonSDM<BufferDesc, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BufferDesc>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BufferDesc, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BufferDesc>::~BSTSingletonSDMOpStaticBuffer();
template BufferDesc * BSTSingletonSDMOpStaticBuffer<BufferDesc>::Create();
template void BSTSingletonSDM<BufferDesc, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::InitSDM();
template void * BSTSingletonSDMOpStaticBuffer<BufferDesc>::QBuffer();
template BufferDesc & BSTSingletonSDM<BufferDesc, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BufferDesc & BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::QInstance();
template BufferDesc *& BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::QInstancePtr();

#ifdef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<BufferDesc>::Destroy(BufferDesc *);
template void BSTSingletonSDM<BufferDesc, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BufferDesc, BSTSingletonSDMOpStaticBuffer<BufferDesc>>>::KillSDM();
#endif
