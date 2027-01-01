// The inline functions and templates of headers that the original's compiler wrote out for Precipitation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4A; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4A; }
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) Main;

#include "bscore/bstobjectarena.h"
#include "bsmain/bscullingprocess.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>();
template NiPointer<NiCamera>::NiPointer(NiPointer<NiCamera> const &);
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page::Page(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page **&);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::~BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::~BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>();
template NiPointer<BSGeometry> & NiPointer<BSGeometry>::operator=(NiPointer<BSGeometry> const &);
template bool NiPointer<BSGeometry>::operator!=(NiPointer<BSGeometry> const &) const;
template NiCamera & NiPointer<NiCamera>::operator*() const;
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Clear(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Clear(bool);
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::ClearFront(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::ClearFront(bool);
template char const * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::PageEnd(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page const *);
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::QEmpty() const;
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Reserve();
