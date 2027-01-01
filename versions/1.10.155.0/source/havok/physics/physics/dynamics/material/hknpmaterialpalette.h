#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpMaterialPaletteEntryIdDiscriminant;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpMaterialId;
template <class T, T U, class V> struct hkHandle;

class hknpMaterialPalette : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpMaterialPalette);
    static const hkClass &staticClass();
    hknpMaterialPalette(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_entries(flag) {}
    hknpMaterialPalette();
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(hknpMaterialId);
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(hknpRefMaterial *);
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(const char *);
    const hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> &getEntries() const;
    static const hkInternalClassMember Members[];
protected:
    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;
};
