// The inline functions and templates of headers that the original's compiler wrote out for bhkUtilFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCompressedMeshShapeCinfo;
class __declspec(dllexport) hknpCompressedMeshShape;
class __declspec(dllexport) hknpMaskedShape;
class __declspec(dllexport) hknpStaticCompoundShape;
class __declspec(dllexport) hknpBSMaterial;
class __declspec(dllexport) hknpDefaultCompressedMeshShapeCinfo;
struct __declspec(dllexport) hkcdRayCastResult;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhkphysicssystem.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template unsigned int AddUnique<bhkPhysicsSystem *, BSScrapArrayAllocator>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> &, bhkPhysicsSystem *const &);
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::ConstructItems<bhkPhysicsSystem *const &>(unsigned int, unsigned int, bhkPhysicsSystem *const &);
template unsigned int Find<bhkPhysicsSystem *, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *>, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &, unsigned int, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *> const &);
template unsigned int Find<bhkPhysicsSystem *, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &);
template hknpShapeInstance const * hkAddByteOffsetConst<hknpShapeInstance>(hknpShapeInstance const *, __int64);
template hknpBody const *&& std::move<hknpBody const *&>(hknpBody const *&);
template BSScrapArray<bhkPhysicsSystem *>::BSScrapArray(unsigned int);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<bhkPhysicsSystem *>::BSTArrayConstIterator(bhkPhysicsSystem *const *);
template BSTArrayIterator<bhkPhysicsSystem *>::BSTArrayIterator(bhkPhysicsSystem **);
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapSet<hknpBodyId>::BSTScrapSet();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<bhkPhysicsSystem *>::~BSTArrayConstIterator();
template BSTArrayIterator<bhkPhysicsSystem *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<bhkPhysicsSystem *>::operator!=(BSTArrayConstIterator<bhkPhysicsSystem *> const &) const;
template bhkPhysicsSystem *const & BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template hknpBSMaterial & hkArrayBase<hknpBSMaterial>::operator[](int);
template bool ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *>::operator()(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &) const;
template unsigned int BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::Add(bhkPhysicsSystem *const &);
template unsigned int BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Add(hknpBody const *&&);
template unsigned int BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScrapSet<unsigned int>::QSize() const;
template unsigned int BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template void * BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void hkArrayBase<hknpShapeInstance>::_pushBack(hkMemoryAllocator &, hknpShapeInstance const &);
template hkResult hkArrayBase<hknpBSMaterial>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<bhkPhysicsSystem *> BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::begin();
template hknpBodyCinfo const * hkArrayBase<hknpBodyCinfo>::begin() const;
template BSTArrayIterator<bhkPhysicsSystem *> BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::end();
template hknpBodyCinfo const * hkArrayBase<hknpBodyCinfo>::end() const;
template int hkArrayBase<hknpBSMaterial>::getSize() const;
template hkBool hkArrayBase<hkGeometry::Triangle>::isEmpty() const;
template void hkArray<hknpShapeInstance, hkContainerHeapAllocator>::pushBack(hknpShapeInstance const &);
