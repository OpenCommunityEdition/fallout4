// The inline functions and templates of headers that the original's compiler wrote out for DebugTextRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) DebugTextRenderer;
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSShadowDirectionalLight;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadowdirectionallight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#endif

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<BSFadeNode const *>(BSFadeNode const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSFadeNode const *>(BSFadeNode const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFadeNode const *const &, unsigned int &) const;
template NiRect<unsigned int>::NiRect(unsigned int, unsigned int, unsigned int, unsigned int);
template BSShadowLight::ShadowMapData & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSShadowLight::ShadowMapData const & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::GetAt(BSFadeNode const *const &, unsigned int &) const;
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFadeNode const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFadeNode const *const &, unsigned int &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BSFadeNode const *>::Hash(BSFadeNode const *const &) const;
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BSFadeNode const *const & BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::QKey() const;
template BSFadeNode const *const & BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
#endif
