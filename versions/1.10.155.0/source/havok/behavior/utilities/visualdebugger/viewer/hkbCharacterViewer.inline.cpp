// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCharacterSkinInfo;
class __declspec(dllexport) hkForwardingDisplayGeometryBuilder;
class __declspec(dllexport) hkbCharacterViewer;
class __declspec(dllexport) hkDisplayGeometryBuilder;
class __declspec(dllexport) hkbSkeletonViewer;
class __declspec(dllexport) hkProcess;

#include "havok/behavior/utilities/visualdebugger/hkbskinloader.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdisplaygeometrybuilder.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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

template hkFixedArray<unsigned __int64>::hkFixedArray();
template hkLocalBuffer<unsigned __int64>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned __int64 *>::hkPadSpu();
template hkLocalBuffer<unsigned __int64>::~hkLocalBuffer();
template void hkPadSpu<unsigned __int64 *>::operator=(unsigned __int64 *);
template hkbCharacterDebugData::AttachmentIdPair const & hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::operator[](int) const;
template hkbCharacterDebugData::MeshBodyIdPair const & hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::operator[](int) const;
template unsigned __int64 & hkFixedArray<unsigned __int64>::operator[](int);
template struct EmitConversion<hkPadSpu<unsigned __int64 *>, unsigned __int64 *>;
template unsigned __int64 * hkFixedArray<unsigned __int64>::begin();
template struct Emit<const hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> & (hkbCharacterDebugData::*)() const, &hkbCharacterDebugData::getBoneAttachments>;
template struct Emit<const hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> & (hkbCharacterDebugData::*)() const, &hkbCharacterDebugData::getSkins>;
template unsigned __int64 * hkPadSpu<unsigned __int64 *>::val() const;
