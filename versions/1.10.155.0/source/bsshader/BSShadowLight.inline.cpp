// The inline functions and templates of headers that the original's compiler wrote out for BSShadowLight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCullingGroup;
class __declspec(dllexport) BSShadowLight;

#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

template BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::~BSTArray();
template void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::SetSize(unsigned int);
