// The inline functions and templates of headers that the original's compiler wrote out for DebugTextExteriorLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSTerrainChunk;
class __declspec(dllexport) CellLoaderTask;
#endif

#ifdef BETAVERSION
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#endif

#ifdef BETAVERSION
template BSAutoLock<BSReadWriteLock, ::BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable<unsigned int, NiPointer<CellLoaderTask>>>>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable<unsigned int, NiPointer<CellLoaderTask>>>>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<CellLoaderTask>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
#endif
