#pragma once
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/container/array/hkarray.h"

class NiAVObject;
class hkpBSMaterial;
struct hkContainerHeapAllocator;
struct hkGeometry;

namespace {

class CreatehkGeometryFunctor {
    CreatehkGeometryFunctor(const CreatehkGeometryFunctor &);
public:
    CreatehkGeometryFunctor(const BSFixedString &, unsigned int);
    bool operator()(NiAVObject *);
    const hkArray<hkpBSMaterial, hkContainerHeapAllocator> &QMaterialA() const;
    const hkArray<hkGeometry, hkContainerHeapAllocator> &QGeometryA() const;
private:
    CreatehkGeometryFunctor &operator=(const CreatehkGeometryFunctor &);
    bool IsSubGeometryName(const BSFixedString &) const;
    unsigned int uiFilterInfo;
    BSFixedString ParentName;
    hkArray<hkGeometry, hkContainerHeapAllocator> GeometryA;
    hkArray<hkpBSMaterial, hkContainerHeapAllocator> MaterialA;
};

}  // namespace `anonymous-namespace'
