// The inline functions and templates of headers that the original's compiler wrote out for hkSkinnedRefMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSkinnedRefMeshShape;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedrefmeshshape.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkSkinnedMeshShape>::hkRefPtr(hkSkinnedMeshShape *);
template hkRefPtr<hkSkinnedMeshShape>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkSkinnedMeshShape>::~hkRefPtr();
template void hkRefPtr<hkSkinnedMeshShape>::operator=(hkSkinnedMeshShape *);
template struct EmitConversion<hkRefPtr<hkSkinnedMeshShape>, hkSkinnedMeshShape *>;
template hkSkinnedMeshShape * hkRefPtr<hkSkinnedMeshShape>::val() const;
