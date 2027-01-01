// The inline functions and templates of headers that the original's compiler wrote out for BSStaticTriShapeDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsmain/bsstatictrishapedb.local.h"
#include "bssystem/bstsmartpointer.h"

template BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>();
template BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>::BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>();
template BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>();
template BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>::~BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>();
template BSStaticTriShapeDB::CsgStream * BSTSmartPointerIntrusiveRefCount<BSStaticTriShapeDB::CsgStream>::Acquire(BSStaticTriShapeDB::CsgStream *);
template BSStaticTriShapeDB::Manager * BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>::Create();
template void BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>::InitSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>::QBuffer();
template BSStaticTriShapeDB::Manager & BSTSingletonSDM<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSStaticTriShapeDB::Manager & BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>::QInstance();
template BSStaticTriShapeDB::Manager *& BSTSingletonSDMBase<BSTSDMTraits<BSStaticTriShapeDB::Manager, BSTSingletonSDMOpStaticBuffer<BSStaticTriShapeDB::Manager>>>::QInstancePtr();
