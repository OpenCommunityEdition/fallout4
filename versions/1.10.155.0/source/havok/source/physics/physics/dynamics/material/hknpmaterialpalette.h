#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpMaterialPaletteEntryIdDiscriminant;
class hknpRefMaterial;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpMaterialDescriptor;
struct hknpMaterialId;
template <class T, int U, class V> struct hkHandle;

class hknpMaterialPalette : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMaterialPalette(hkFinishLoadedObjectFlag);
    hknpMaterialPalette();
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(hknpMaterialId);
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(hknpRefMaterial *);
    hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant> addEntry(const char *);
    const hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> & getEntries() const;
    static const hkInternalClassMember Members[0];
protected:
    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;  // 0x10
};
