// The inline functions and templates of headers that the original's compiler wrote out for BSFadeNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderPropertyLightData;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSGeometryListCullingProcess;

#include <new>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bsmain/bsnodevisitation.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::ConstructItems<BSFadeNode::FlattenedGeometryData const &>(unsigned int, unsigned int, BSFadeNode::FlattenedGeometryData const &);
template BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArrayIterator<BSFadeNode::FlattenedGeometryData>::BSTArrayIterator(BSFadeNode::FlattenedGeometryData *);
template BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArrayIterator<BSFadeNode::FlattenedGeometryData>::~BSTArrayIterator();
template BSFadeNode::FlattenedGeometryData & BSTArrayIterator<BSFadeNode::FlattenedGeometryData>::operator*() const;
template BSGeometry & NiPointer<BSGeometry>::operator*() const;
template BSTArrayIterator<BSFadeNode::FlattenedGeometryData> & BSTArrayIterator<BSFadeNode::FlattenedGeometryData>::operator++();
template unsigned int BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::Add(BSFadeNode::FlattenedGeometryData const &);
template unsigned int BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<const NiPointer<NiAccumulator> & (BSCullingProcess::*)() const, &BSCullingProcess::GetAccumulator>;
template BSFadeNode::FlattenedGeometryData const & BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFadeNode::FlattenedGeometryData & BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::GetLast();
template struct Emit<void (BSFadeNode::FlattenedGeometryData::*)(const NiBound &), &BSFadeNode::FlattenedGeometryData::SetBound>;
template struct Emit<void (BSFadeNode::FlattenedGeometryData::*)(unsigned int, bool), &BSFadeNode::FlattenedGeometryData::SetFlags>;
template bool BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, NiUpdateData & a0) { ::new (p) NiUpdateData::AutoFadeNodeDepth(a0); }
void EmitCall2(NiUpdateData::AutoFadeNodeDepth *p) { p->NiUpdateData::AutoFadeNodeDepth::~AutoFadeNodeDepth(); }
#pragma inline_depth()
