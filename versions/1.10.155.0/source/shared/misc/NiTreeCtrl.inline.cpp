// The inline functions and templates of headers that the original's compiler wrote out for NiTreeCtrl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiExtraDataContainer;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#endif

#ifdef BETAVERSION
template NiTArray<char const *, NiTMallocInterface<char const *>>::NiTArray<char const *, NiTMallocInterface<char const *>>(unsigned int, unsigned int);
template NiTPrimitiveArray<char const *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<char const *, NiTMallocInterface<char const *>>::~NiTArray<char const *, NiTMallocInterface<char const *>>();
template NiTPrimitiveArray<char const *>::~NiTPrimitiveArray();
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int) const;
template char const *const & NiTArray<char const *, NiTMallocInterface<char const *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<char const *, NiTMallocInterface<char const *>>::GetSize() const;
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetSize() const;
template void NiTArray<char const *, NiTMallocInterface<char const *>>::RemoveAll();
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::getSize() const;
template bool hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::isValid() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>::value() const;
#endif
