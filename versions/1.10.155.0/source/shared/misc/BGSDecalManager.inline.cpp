// The inline functions and templates of headers that the original's compiler wrote out for BGSDecalManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiBoundAABB;
class __declspec(dllexport) ITempEffectFactory;
class __declspec(dllexport) NiColor;
namespace DirectX { struct __declspec(dllexport) XMMATRIX; }
class __declspec(dllexport) NiObject;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BGSDecalGroup;
class __declspec(dllexport) BSTempEffect;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) DecalData;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) BGSDecalEmitter;
class __declspec(dllexport) BSTempEffectParticle;
class __declspec(dllexport) BSMultiBoundOBB;
class __declspec(dllexport) BGSDecalNode;
namespace BSDeferredDecal { class __declspec(dllexport) BSDFDecal; }
class __declspec(dllexport) BSTempEffectGeometryDecal;
namespace BSResource { struct __declspec(dllexport) FileID; }
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BSTriShape;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) NiTransform;
struct __declspec(dllexport) hknpCollisionResult;
struct __declspec(dllexport) hknpRayCastQueryResult;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstmessagequeue.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsdecalmanager.local.h"
#include "shared/misc/bgsdecalnode.h"
#include "shared/misc/handlemanager.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/decaldata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Add<BSTempEffectScreenSpaceDecal *>(BSTempEffectScreenSpaceDecal *);
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::ConstructItems<BGSDecalEmitter *const &>(unsigned int, unsigned int, BGSDecalEmitter *const &);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConstructItems<BSTempEffectScreenSpaceDecal *>(unsigned int, unsigned int, BSTempEffectScreenSpaceDecal *);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoAddDecal>(NiAVObject *, DoAddDecal &);
template __m128 DirectX::XMVectorSwizzle<1, 0, 0, 0>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<2, 2, 1, 1>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<3, 3, 3, 2>(__m128 const &);
template NiPointer<BGSDecalNode> && std::move<NiPointer<BGSDecalNode> &>(NiPointer<BGSDecalNode> &);
template BSContainer::ArrayElementDeleter<BGSDecalEmitter>::ArrayElementDeleter();
template BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSDecalEmitter *>::BSTArrayConstIterator(BGSDecalEmitter *const *);
template BSTArrayConstIterator<BGSDecalEmitter *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSDecalEmitter *> const &);
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::BSTArrayConstIterator(NiPointer<BGSDecalNode> const *);
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::BSTArrayConstIterator(NiPointer<BSTempEffect> const *);
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<BSTempEffect>> const &);
template BSTArrayIterator<BGSDecalEmitter *>::BSTArrayIterator(BGSDecalEmitter **);
template BSTArrayIterator<BGSDecalEmitter *>::BSTArrayIterator(BSTArrayIterator<BGSDecalEmitter *> const &);
template BSTArrayIterator<NiPointer<BGSDecalNode>>::BSTArrayIterator(NiPointer<BGSDecalNode> *);
template BSTArrayIterator<NiPointer<BGSDecalNode>>::BSTArrayIterator(BSTArrayIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayIterator<NiPointer<BSTempEffect>>::BSTArrayIterator(NiPointer<BSTempEffect> *);
template BSTArrayIterator<NiPointer<BSTempEffect>>::BSTArrayIterator(BSTArrayIterator<NiPointer<BSTempEffect>> const &);
template BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::BSTCommonStaticMessageQueue();
template BSTMessageQueue<BGSDecalManager::PendingSkinnedDecal>::BSTMessageQueue();
template BSTSingletonSDM<BGSDecalManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSDecalManager>::BSTSingletonSDMOpStaticBuffer();
template ConcreteTempEffectFactory<BSTempEffectScreenSpaceDecal, 2>::ConcreteTempEffectFactory();
template NiPointer<BGSDecalNode>::NiPointer(NiPointer<BGSDecalNode> const &);
template NiPointer<BGSDecalNode>::NiPointer(BGSDecalNode *);
template NiPointer<BSDeferredDecal::BSDFDecal>::NiPointer(BSDeferredDecal::BSDFDecal *);
template NiPointer<BSDeferredDecal::BSDFDecal>::NiPointer();
template NiPointer<BSTempEffect>::NiPointer(NiPointer<BSTempEffect> const &);
template NiPointer<BSTempEffect>::NiPointer(BSTempEffect *);
template NiPointer<BSTempEffect>::NiPointer();
template NiPointer<BSTempEffectGeometryDecal>::NiPointer(BSTempEffectGeometryDecal *);
template NiPointer<BSTempEffectParticle>::NiPointer();
template NiPointer<BSTriShape>::NiPointer(NiPointer<BSTriShape> const &);
template NiPointer<BSTriShape>::NiPointer();
template BSTLocklessQueue::ObjMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjMultiProdCons();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>::PtrMultiProdCons();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::RHandleType();
template SettingT<INIPrefSettingCollection>::SettingT(char const *, int);
template SettingT<INIPrefSettingCollection>::SettingT(char const *, unsigned int);
template BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSDecalEmitter *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSDecalEmitter *>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BGSDecalNode>>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSTempEffect>>::~BSTArrayIterator();
template BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::~BSTCommonStaticMessageQueue();
template BSTMessageQueue<BGSDecalManager::PendingSkinnedDecal>::~BSTMessageQueue();
template BSTSingletonSDM<BGSDecalManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSDecalManager>::~BSTSingletonSDMOpStaticBuffer();
template ConcreteTempEffectFactory<BSTempEffectScreenSpaceDecal, 2>::~ConcreteTempEffectFactory();
template NiPointer<BGSDecalNode>::~NiPointer();
template NiPointer<BSDeferredDecal::BSDFDecal>::~NiPointer();
template NiPointer<BSTempEffect>::~NiPointer();
template NiPointer<BSTempEffectGeometryDecal>::~NiPointer();
template NiPointer<BSTempEffectParticle>::~NiPointer();
template NiPointer<BSTriShape>::~NiPointer();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::~ObjQueueBase();
template BSTArrayIterator<BGSDecalEmitter *> const & BSTArrayIterator<BGSDecalEmitter *>::operator=(BSTArrayIterator<BGSDecalEmitter *> const &);
template BSTArrayIterator<NiPointer<BGSDecalNode>> const & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator=(BSTArrayIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayIterator<NiPointer<BSTempEffect>> const & BSTArrayIterator<NiPointer<BSTempEffect>>::operator=(BSTArrayIterator<NiPointer<BSTempEffect>> const &);
template NiPointer<BSDeferredDecal::BSDFDecal> & NiPointer<BSDeferredDecal::BSDFDecal>::operator=(BSDeferredDecal::BSDFDecal *);
template NiPointer<BSTempEffect> & NiPointer<BSTempEffect>::operator=(NiPointer<BSTempEffect> const &);
template NiPointer<BSTempEffect> & NiPointer<BSTempEffect>::operator=(BSTempEffect *);
template NiPointer<BSTempEffectParticle> & NiPointer<BSTempEffectParticle>::operator=(BSTempEffectParticle *);
template NiPointer<BSTriShape> & NiPointer<BSTriShape>::operator=(NiPointer<BSTriShape> const &);
template NiPointer<BSTriShape> & NiPointer<BSTriShape>::operator=(BSTriShape *);
template bool NiPointer<BSDeferredDecal::BSDFDecal>::operator==(BSDeferredDecal::BSDFDecal *) const;
template bool BSTArrayConstIterator<BGSDecalEmitter *>::operator!=(BSTArrayConstIterator<BGSDecalEmitter *> const &) const;
template bool BSTArrayConstIterator<NiPointer<BGSDecalNode>>::operator!=(BSTArrayConstIterator<NiPointer<BGSDecalNode>> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator!=(BSTArrayConstIterator<NiPointer<BSTempEffect>> const &) const;
template bool NiPointer<BSDeferredDecal::BSDFDecal>::operator!=(BSDeferredDecal::BSDFDecal *) const;
template bool NiPointer<NiAVObject>::operator!=(NiAVObject *) const;
template bool NiPointer<NiTexture>::operator!=(NiTexture *) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator!=(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> const *);
template NiPointer<BGSDecalNode> & BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BGSDecalNode>, BGSDecalNode *>;
template struct EmitConversion<NiPointer<BSTempEffect>, BSTempEffect *>;
template struct EmitConversion<NiPointer<BSTempEffectGeometryDecal>, BSTempEffectGeometryDecal *>;
template struct EmitConversion<NiPointer<BSTempEffectParticle>, BSTempEffectParticle *>;
template struct EmitConversion<NiPointer<BSSkin::Instance>, BSSkin::Instance *>;
template BGSDecalNode * NiPointer<BGSDecalNode>::operator->() const;
template BSDeferredDecal::BSDFDecal * NiPointer<BSDeferredDecal::BSDFDecal>::operator->() const;
template BSTempEffect * NiPointer<BSTempEffect>::operator->() const;
template BSTempEffectGeometryDecal * NiPointer<BSTempEffectGeometryDecal>::operator->() const;
template BSTempEffectParticle * NiPointer<BSTempEffectParticle>::operator->() const;
template BSTriShape * NiPointer<BSTriShape>::operator->() const;
template NiPointer<BSTempEffect> const & BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator*() const;
template BGSDecalEmitter *& BSTArrayIterator<BGSDecalEmitter *>::operator*() const;
template NiPointer<BGSDecalNode> & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator*() const;
template NiPointer<BSTempEffect> & BSTArrayIterator<NiPointer<BSTempEffect>>::operator*() const;
template BSTArrayConstIterator<NiPointer<BSTempEffect>> & BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator++();
template BSTArrayIterator<BGSDecalEmitter *> & BSTArrayIterator<BGSDecalEmitter *>::operator++();
template BSTArrayIterator<NiPointer<BGSDecalNode>> & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator++();
template BSTArrayIterator<NiPointer<BSTempEffect>> & BSTArrayIterator<NiPointer<BSTempEffect>>::operator++();
template BGSDecalNode * NiPointer<BGSDecalNode>::Acquire(BGSDecalNode *);
template BSDeferredDecal::BSDFDecal * NiPointer<BSDeferredDecal::BSDFDecal>::Acquire(BSDeferredDecal::BSDFDecal *);
template BSTempEffect * NiPointer<BSTempEffect>::Acquire(BSTempEffect *);
template BSTempEffectGeometryDecal * NiPointer<BSTempEffectGeometryDecal>::Acquire(BSTempEffectGeometryDecal *);
template BSTempEffectParticle * NiPointer<BSTempEffectParticle>::Acquire(BSTempEffectParticle *);
template BSTriShape * NiPointer<BSTriShape>::Acquire(BSTriShape *);
template unsigned int BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::Add(BGSDecalEmitter *const &);
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Add(NiPointer<BGSDecalNode> &&);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>::Add(BGSDecalManager::PendingSkinnedDecal *);
template unsigned int BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::AddUninitialized();
template BGSDecalManager::PendingSkinnedDecal * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::AllocObject();
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>::Clear();
template BGSDecalManager::PendingSkinnedDecal * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::Consume();
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::FreeObject(BGSDecalManager::PendingSkinnedDecal *);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<BSTempEffect> const & BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool NiTFlags<unsigned short, NiProperty>::GetBit(unsigned short) const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::GetHandle();
template unsigned int BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSDecalEmitter *>);
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<BSTempEffect>>);
template struct Emit<__m128 (*)(const __m128 &), &HK2NI>;
template struct Emit<NiPoint3A & (*)(NiPoint3A &, const hkVector4f &), &HK2NI>;
template struct Emit<NiPoint3A & (*)(NiPoint3A &, const hkVector4f &), &HK2NINS>;
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BGSDecalManager::PendingSkinnedDecal * BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>::Next();
template bool BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::Pop(BGSDecalManager::PendingSkinnedDecal &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>, BGSDecalManager::PendingSkinnedDecal, 128, 0>::Produce(BGSDecalManager::PendingSkinnedDecal *);
template bool BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::Push(BGSDecalManager::PendingSkinnedDecal const &);
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::QAllocSize() const;
template NiPointer<NiTexture> const & BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>::QData() const;
template struct Emit<const BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> & (BGSDecalNode::*)() const, &BGSDecalNode::QDecalA>;
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::QInitialized();
template BGSDecalManager & BSTSingletonSDM<BGSDecalManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSDecalManager & BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::QInstance();
template BGSDecalManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::QInstancePtr();
template void NiPointer<BGSDecalNode>::Release(BGSDecalNode *);
template void NiPointer<BSDeferredDecal::BSDFDecal>::Release(BSDeferredDecal::BSDFDecal *);
template void NiPointer<BSTempEffect>::Release(BSTempEffect *);
template void NiPointer<BSTempEffectGeometryDecal>::Release(BSTempEffectGeometryDecal *);
template void NiPointer<BSTempEffectParticle>::Release(BSTempEffectParticle *);
template void NiPointer<BSTriShape>::Release(BSTriShape *);
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSDecalEmitter *> BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSDecalEmitter *>);
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect>>);
template BSTArrayIterator<BGSDecalEmitter *> BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSDecalEmitter *>);
template void BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<BSTempEffect>>);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::SetAt(unsigned int, NiPointer<BSTempEffect> const &);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::TryPop(BGSDecalManager::PendingSkinnedDecal &);
template bool BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>::TryPush(BGSDecalManager::PendingSkinnedDecal const &);
template BSTArrayIterator<BGSDecalEmitter *> BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSDecalEmitter *> BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::end() const;
template BSTempEffect * NiPointer<BSTempEffect>::getPtr() const;

#ifdef BETAVERSION
template void ClearArray<BGSDecalEmitter, BSTArrayHeapAllocator>(BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator> &, bool);
#endif
