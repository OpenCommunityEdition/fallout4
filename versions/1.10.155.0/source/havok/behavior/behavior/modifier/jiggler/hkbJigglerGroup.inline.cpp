// The inline functions and templates of headers that the original's compiler wrote out for hkbJigglerGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoneIndexArray;

#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkbBoneIndexArray>::hkRefPtr();
template void hkRefPtr<hkbBoneIndexArray>::operator=(hkRefPtr<hkbBoneIndexArray> const &);
template struct EmitConversion<hkRefPtr<hkbBoneIndexArray>, hkbBoneIndexArray *>;
template void hkRefPtr<hkbBoneIndexArray>::setAndDontIncrementRefCount(hkbBoneIndexArray *);
template hkbBoneIndexArray * hkRefPtr<hkbBoneIndexArray>::val() const;
