// The inline functions and templates of headers that the original's compiler wrote out for hknpBroadPhaseViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayAABB;
class __declspec(dllexport) hknpBroadPhaseViewer;

#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/shape/hkdisplayaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkDisplayAABB * hkAllocateStack<hkDisplayAABB>(int, char const *);
template void hkDeallocateStack<hkDisplayAABB>(hkDisplayAABB *, int);
template hkFixedArray<hkDisplayAABB>::hkFixedArray();
template hkLocalBuffer<hkDisplayAABB>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkDisplayAABB *>::hkPadSpu();
template hkLocalBuffer<hkDisplayAABB>::~hkLocalBuffer();
template void hkPadSpu<hkDisplayAABB *>::operator=(hkDisplayAABB *);
template hkDisplayAABB & hkFixedArray<hkDisplayAABB>::operator[](int);
template struct EmitConversion<hkPadSpu<hkDisplayAABB *>, hkDisplayAABB *>;
template hkDisplayAABB * hkPadSpu<hkDisplayAABB *>::val() const;
