// The inline functions and templates of headers that the original's compiler wrote out for BSCubeMapCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCubeMapCamera;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bscubemapcamera.h"

template BSScrapArray<BSCullingGroup>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSCullingGroup, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSCullingGroup * BSTArrayIterator<BSCullingGroup>::operator->() const;
template void BSTArray<BSCullingGroup, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSCullingGroup, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSCullingGroup, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSScrapArrayAllocator>::begin();
