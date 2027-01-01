// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Animation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSAnimationUpdateData;
namespace BSAnimGraphVisit { class __declspec(dllexport) BShkbVisitor; }
class __declspec(dllexport) IAnimationStreamRead;
class __declspec(dllexport) IAnimationStreamWrite;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) BSIRagdollDriver;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) hkbNode;
#ifdef BETAVERSION
class __declspec(dllexport) NiTimeController;
#endif

#include "bsanimation/bsanimationgraphvisitation.h"
#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/animation/bgsfootikraycastinterfacedb.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/misc/bipedanim.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#endif

template bool BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<BSStaticStringT<260> const &>(unsigned int, unsigned int, BSStaticStringT<260> const &);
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
template bool BSTArrayConstIterator<BSStaticStringT<260>>::operator!=(BSTArrayConstIterator<BSStaticStringT<260>> const &) const;
template hkEnum<hkbNodeType, unsigned char>::operator hkbNodeType() const;
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add(BSStaticStringT<260> const &);
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDM<BGSSynchronizedAnimationManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstance();
template BGSFootIkRaycastInterfaceDB *& BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstancePtr();
template BGSSynchronizedAnimationManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstancePtr();
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::end();
