// The inline functions and templates of headers that the original's compiler wrote out for BGSDecalManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ITempEffectFactory;
class __declspec(dllexport) NiColor;
namespace DirectX { struct __declspec(dllexport) XMMATRIX; }
class __declspec(dllexport) NiObject;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BSTempEffect;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) DecalData;
class __declspec(dllexport) BSTempEffectParticle;
class __declspec(dllexport) BSMultiBoundAABB;
class __declspec(dllexport) BSMultiBoundOBB;
class __declspec(dllexport) BGSDecalNode;
class __declspec(dllexport) BSTempEffectGeometryDecal;
namespace BSResource { struct __declspec(dllexport) FileID; }
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BSTriShape;
class __declspec(dllexport) NiTransform;

#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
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
#include "shared/misc/bgsdecalnode.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/decaldata.h"

template __m128 DirectX::XMVectorSwizzle<1, 0, 0, 0>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<2, 2, 1, 1>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<3, 3, 3, 2>(__m128 const &);
template NiPointer<BGSDecalNode> && std::move<NiPointer<BGSDecalNode> &>(NiPointer<BGSDecalNode> &);
template BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::BSTArrayConstIterator(NiPointer<BGSDecalNode> const *);
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::BSTArrayConstIterator(NiPointer<BSTempEffect> const *);
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<BSTempEffect>> const &);
template BSTArrayIterator<NiPointer<BGSDecalNode>>::BSTArrayIterator(NiPointer<BGSDecalNode> *);
template BSTArrayIterator<NiPointer<BGSDecalNode>>::BSTArrayIterator(BSTArrayIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayIterator<NiPointer<BSTempEffect>>::BSTArrayIterator(NiPointer<BSTempEffect> *);
template BSTArrayIterator<NiPointer<BSTempEffect>>::BSTArrayIterator(BSTArrayIterator<NiPointer<BSTempEffect>> const &);
template NiPointer<BGSDecalNode>::NiPointer(NiPointer<BGSDecalNode> const &);
template NiPointer<BGSDecalNode>::NiPointer(BGSDecalNode *);
template NiPointer<BSTempEffect>::NiPointer(NiPointer<BSTempEffect> const &);
template NiPointer<BSTempEffect>::NiPointer(BSTempEffect *);
template NiPointer<BSTempEffect>::NiPointer<BSTempEffect>();
template NiPointer<BSTempEffectGeometryDecal>::NiPointer(BSTempEffectGeometryDecal *);
template NiPointer<BSTempEffectParticle>::NiPointer<BSTempEffectParticle>();
template NiPointer<BSTriShape>::NiPointer(NiPointer<BSTriShape> const &);
template NiPointer<BSTriShape>::NiPointer<BSTriShape>();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>();
template SettingT<INIPrefSettingCollection>::SettingT(char const *, int);
template SettingT<INIPrefSettingCollection>::SettingT(char const *, unsigned int);
template BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<BGSDecalNode>>::~BSTArrayConstIterator<NiPointer<BGSDecalNode>>();
template BSTArrayConstIterator<NiPointer<BSTempEffect>>::~BSTArrayConstIterator<NiPointer<BSTempEffect>>();
template BSTArrayIterator<NiPointer<BGSDecalNode>>::~BSTArrayIterator<NiPointer<BGSDecalNode>>();
template BSTArrayIterator<NiPointer<BSTempEffect>>::~BSTArrayIterator<NiPointer<BSTempEffect>>();
template NiPointer<BGSDecalNode>::~NiPointer<BGSDecalNode>();
template NiPointer<BSTempEffect>::~NiPointer<BSTempEffect>();
template NiPointer<BSTempEffectGeometryDecal>::~NiPointer<BSTempEffectGeometryDecal>();
template NiPointer<BSTempEffectParticle>::~NiPointer<BSTempEffectParticle>();
template NiPointer<BSTriShape>::~NiPointer<BSTriShape>();
template BSTArrayIterator<NiPointer<BGSDecalNode>> const & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator=(BSTArrayIterator<NiPointer<BGSDecalNode>> const &);
template BSTArrayIterator<NiPointer<BSTempEffect>> const & BSTArrayIterator<NiPointer<BSTempEffect>>::operator=(BSTArrayIterator<NiPointer<BSTempEffect>> const &);
template NiPointer<BSTempEffect> & NiPointer<BSTempEffect>::operator=(NiPointer<BSTempEffect> const &);
template NiPointer<BSTempEffect> & NiPointer<BSTempEffect>::operator=(BSTempEffect *);
template NiPointer<BSTempEffectParticle> & NiPointer<BSTempEffectParticle>::operator=(BSTempEffectParticle *);
template NiPointer<BSTriShape> & NiPointer<BSTriShape>::operator=(NiPointer<BSTriShape> const &);
template NiPointer<BSTriShape> & NiPointer<BSTriShape>::operator=(BSTriShape *);
template bool BSTArrayConstIterator<NiPointer<BGSDecalNode>>::operator!=(BSTArrayConstIterator<NiPointer<BGSDecalNode>> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator!=(BSTArrayConstIterator<NiPointer<BSTempEffect>> const &) const;
template bool NiPointer<NiAVObject>::operator!=(NiAVObject *) const;
template bool NiPointer<NiTexture>::operator!=(NiTexture *) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator!=(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> const *);
template NiPointer<BGSDecalNode> & BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSSkin::Instance>::operator BSSkin::Instance *() const;
template BGSDecalNode * NiPointer<BGSDecalNode>::operator->() const;
template BSTempEffect * NiPointer<BSTempEffect>::operator->() const;
template BSTempEffectGeometryDecal * NiPointer<BSTempEffectGeometryDecal>::operator->() const;
template BSTempEffectParticle * NiPointer<BSTempEffectParticle>::operator->() const;
template BSTriShape * NiPointer<BSTriShape>::operator->() const;
template NiPointer<BSTempEffect> const & BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator*() const;
template NiPointer<BGSDecalNode> & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator*() const;
template NiPointer<BSTempEffect> & BSTArrayIterator<NiPointer<BSTempEffect>>::operator*() const;
template BSTArrayConstIterator<NiPointer<BSTempEffect>> & BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator++();
template BSTArrayIterator<NiPointer<BGSDecalNode>> & BSTArrayIterator<NiPointer<BGSDecalNode>>::operator++();
template BSTArrayIterator<NiPointer<BSTempEffect>> & BSTArrayIterator<NiPointer<BSTempEffect>>::operator++();
template BGSDecalNode * NiPointer<BGSDecalNode>::Acquire(BGSDecalNode *);
template BSTempEffect * NiPointer<BSTempEffect>::Acquire(BSTempEffect *);
template BSTempEffectGeometryDecal * NiPointer<BSTempEffectGeometryDecal>::Acquire(BSTempEffectGeometryDecal *);
template BSTempEffectParticle * NiPointer<BSTempEffectParticle>::Acquire(BSTempEffectParticle *);
template BSTriShape * NiPointer<BSTriShape>::Acquire(BSTriShape *);
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Add(NiPointer<BGSDecalNode> &&);
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<BSTempEffect> const & BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool NiTFlags<unsigned short, NiProperty>::GetBit(unsigned short) const;
template unsigned int BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<BSTempEffect>>);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::QAllocSize() const;
template NiPointer<NiTexture> const & BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>::QData() const;
template void NiPointer<BGSDecalNode>::Release(BGSDecalNode *);
template void NiPointer<BSTempEffect>::Release(BSTempEffect *);
template void NiPointer<BSTempEffectGeometryDecal>::Release(BSTempEffectGeometryDecal *);
template void NiPointer<BSTempEffectParticle>::Release(BSTempEffectParticle *);
template void NiPointer<BSTriShape>::Release(BSTriShape *);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect>>);
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<BGSDecalNode>>);
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<BSTempEffect>>);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::SetAt(unsigned int, NiPointer<BSTempEffect> const &);
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<BGSDecalNode>> BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::end() const;
template BSTempEffect * NiPointer<BSTempEffect>::getPtr() const;
