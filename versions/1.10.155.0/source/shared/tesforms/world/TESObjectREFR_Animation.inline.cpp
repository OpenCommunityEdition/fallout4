// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Animation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AnimationStreamLoadGame;
class __declspec(dllexport) AnimationStreamSaveGame;
struct __declspec(dllexport) BSAnimationUpdateData;
namespace BSAnimGraphVisit { class __declspec(dllexport) BShkbVisitor; }
class __declspec(dllexport) IAnimationStreamRead;
class __declspec(dllexport) IAnimationStreamWrite;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) ExtraAnimGraphManager;
class __declspec(dllexport) BSIRagdollDriver;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) hkbNode;
#ifdef BETAVERSION
class __declspec(dllexport) NiTimeController;
#endif

#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/animation/animationsystemutils_visitor.h"
#include "shared/animation/bgsfootikraycastinterfacedb.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr_animation.local.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSActiveGraphIfInactiveEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<BSStaticStringT<260> const &>(unsigned int, unsigned int, BSStaticStringT<260> const &);
template unsigned int Find<BSTEventSink<BSActiveGraphIfInactiveEvent> *, ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTEventSink<BSActiveGraphIfInactiveEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSActiveGraphIfInactiveEvent> *>(BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTEventSink<BSActiveGraphIfInactiveEvent> *> const &);
template unsigned int Find<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSActiveGraphIfInactiveEvent> *>(BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &);
template void BipedAnim::ForEachBipedObject<UpdateAnimationBIPObjectVisitor>(UpdateAnimationBIPObjectVisitor const &) const;
template bool IsInArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTEventSink<BSActiveGraphIfInactiveEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSActiveGraphIfInactiveEvent> *>(BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTEventSink<BSActiveGraphIfInactiveEvent> *> const &);
template bool IsInArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSActiveGraphIfInactiveEvent> *>(BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &);
template bool IAnimationStreamRead::Read<bool>(bool &);
template bool IAnimationStreamWrite::Write<bool>(bool const &);
template BSScrapArray<BSStaticStringT<260>>::BSScrapArray();
template BSStaticStringT<260>::BSStaticStringT(BSStaticStringT<260> const &);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::BSStringT(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &);
template BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSStaticStringT<260>>::BSTArrayConstIterator(BSStaticStringT<260> const *);
template BSTArrayIterator<BSStaticStringT<260>>::BSTArrayIterator(BSStaticStringT<260> *);
template BSTArrayConstIterator<BSStaticStringT<260>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSStaticStringT<260>>::~BSTArrayIterator();
template hkBool hkEnum<hkbClipGenerator::PlaybackMode, signed char>::operator==(hkbClipGenerator::PlaybackMode) const;
template bool BSTArrayConstIterator<BSStaticStringT<260>>::operator!=(BSTArrayConstIterator<BSStaticStringT<260>> const &) const;
template BSTEventSink<BSActiveGraphIfInactiveEvent> *const & BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template struct EmitConversion<hkEnum<hkbNodeType, unsigned char>, hkbNodeType>;
template BSStaticStringT<260> & BSTArrayIterator<BSStaticStringT<260>>::operator*() const;
template BSTArrayIterator<BSStaticStringT<260>> & BSTArrayIterator<BSStaticStringT<260>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTEventSink<BSActiveGraphIfInactiveEvent> *>::operator()(BSTEventSink<BSActiveGraphIfInactiveEvent> *const &, BSTEventSink<BSActiveGraphIfInactiveEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSActiveGraphIfInactiveEvent> *const &);
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add(BSStaticStringT<260> const &);
template unsigned int BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDM<BGSSynchronizedAnimationManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstance();
template BGSFootIkRaycastInterfaceDB *& BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstancePtr();
template BGSSynchronizedAnimationManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstancePtr();
template void BSTEventSource<BSActiveGraphIfInactiveEvent>::RegisterSink(BSTEventSink<BSActiveGraphIfInactiveEvent> *);
template void BSTEventSource<BSAnimationGraphEvent>::RegisterSink(BSTEventSink<BSAnimationGraphEvent> *);
template void BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSActiveGraphIfInactiveEvent>::UnregisterSink(BSTEventSink<BSActiveGraphIfInactiveEvent> *);
template void BSTEventSource<BSAnimationGraphEvent>::UnregisterSink(BSTEventSink<BSAnimationGraphEvent> *);
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::end();
