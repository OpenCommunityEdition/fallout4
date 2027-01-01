// The inline functions and templates of headers that the original's compiler wrote out for NiTreeCtrl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiMultiTargetTransformController;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiExtraDataContainer;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) bhkNPCollisionObject;
class __declspec(dllexport) NiFilename;
class __declspec(dllexport) hknpConstraintManager;
class __declspec(dllexport) hknpConstraint;
#endif

#ifdef BETAVERSION
#include <windows.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bscore/newoverloads.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
#endif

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

#ifdef BETAVERSION
template BSSimpleList<_TREEITEM *>::BSSimpleList(_TREEITEM *const &);
template BSSimpleList<_TREEITEM *>::BSSimpleList();
template NiTArray<char const *, NiTMallocInterface<char const *>>::NiTArray(unsigned int, unsigned int);
template NiTMap<NiAVObject *, _TREEITEM *>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::NiTMapBase(unsigned int);
template NiTPrimitiveArray<char const *>::NiTPrimitiveArray(unsigned int, unsigned int);
template BSSimpleList<_TREEITEM *>::~BSSimpleList();
template NiTArray<char const *, NiTMallocInterface<char const *>>::~NiTArray();
template NiTMap<NiAVObject *, _TREEITEM *>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::~NiTMapBase();
template NiTPrimitiveArray<char const *>::~NiTPrimitiveArray();
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int) const;
template hkcdVertex const & hkRelArray<hkcdVertex>::operator[](int) const;
template struct EmitConversion<NiPointer<bhkPhysicsSystem>, bhkPhysicsSystem *>;
template struct EmitConversion<hkRefPtr<hknpPhysicsSystem>, hknpPhysicsSystem *>;
template struct EmitConversion<hkRefPtr<hknpWorld>, hknpWorld *>;
template struct EmitConversion<hkRefPtr<hkpConstraintData>, hkpConstraintData *>;
template hknpPhysicsSystem * hkRefPtr<hknpPhysicsSystem>::operator->() const;
template hkpConstraintData * hkRefPtr<hkpConstraintData>::operator->() const;
template void BSSimpleList<_TREEITEM *>::AddHead(_TREEITEM *const &, BSSimpleList<_TREEITEM *> * (*)(_TREEITEM *, void *), void *);
template void * DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>::Allocate();
template struct Emit<HWND__ * (*)(const char *, const char *, unsigned long, int, int, int, int, HWND__ *, HMENU__ *, HINSTANCE__ *, void *), &BSCreateWindow>;
template struct Emit<unsigned short (*)(tagWNDCLASSA *), &BSRegisterClass>;
template void NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::ClearValue(NiTMapItem<NiAVObject *, _TREEITEM *> *);
template void DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>::Deallocate(void *);
template void NiTMap<NiAVObject *, _TREEITEM *>::DeleteItem(NiTMapItem<NiAVObject *, _TREEITEM *> *);
template char const *const & NiTArray<char const *, NiTMallocInterface<char const *>>::GetAt(unsigned int) const;
template bool NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::GetAt(NiAVObject *, _TREEITEM *&) const;
template _TREEITEM *const & BSSimpleList<_TREEITEM *>::GetItem() const;
template BSSimpleList<_TREEITEM *> * BSSimpleList<_TREEITEM *>::GetNext() const;
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::GetSize() const;
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetSize() const;
template struct Emit<NiPoint3 & (*)(NiPoint3 &, const hkVector4f &), &HK2NI>;
template struct Emit<NiTransform & (*)(NiTransform &, const hkTransformf &), &HK2NI>;
template struct Emit<float (*)(float), &HK2NI>;
template bool NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::IsKeysEqual(NiAVObject *, NiAVObject *) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::KeyToHashIndex(NiAVObject *) const;
template NiTMapItem<NiAVObject *, _TREEITEM *> * NiTMap<NiAVObject *, _TREEITEM *>::NewItem();
template void BSSimpleList<_TREEITEM *>::RemoveAll(void (*)(BSSimpleList<_TREEITEM *> *, void *), void *);
template void NiTArray<char const *, NiTMallocInterface<char const *>>::RemoveAll();
template void NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::RemoveAll();
template void NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::SetAt(NiAVObject *, _TREEITEM *);
template void NiTMapBase<DFALL<NiTMapItem<NiAVObject *, _TREEITEM *>>, NiAVObject *, _TREEITEM *>::SetValue(NiTMapItem<NiAVObject *, _TREEITEM *> *, NiAVObject *, _TREEITEM *);
template struct Emit<const hknpConstraint & (hknpWorld::*)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const, &hknpWorld::getConstraint>;
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::getSize() const;
template unsigned short hkRelArray<hkVector4f>::getSize() const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::isValid() const;
template struct Emit<char * (*)(char *, const char *), &ourStrcpy>;
template hknpPhysicsSystem * hkRefPtr<hknpPhysicsSystem>::val() const;
template hknpWorld * hkRefPtr<hknpWorld>::val() const;
template hkpConstraintData * hkRefPtr<hkpConstraintData>::val() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::value() const;
#endif
