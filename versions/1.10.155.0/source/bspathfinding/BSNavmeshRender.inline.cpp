// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshRender.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshrender.h"
#endif

#ifdef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>();
template BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>();
template BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>::~BSTSingletonSDMOpStaticBuffer();
#endif
