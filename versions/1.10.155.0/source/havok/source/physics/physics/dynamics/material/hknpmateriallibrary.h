#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpMaterialDescriptor;
struct hknpMaterialId;

class hknpMaterialLibrary : public hkReferencedObject {
public:
    struct MaterialAddedSignal : public hkSignal1<hknpMaterialId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MaterialAddedSignal(const hknpMaterialLibrary::MaterialAddedSignal &);
        MaterialAddedSignal();
    };
    struct MaterialModifiedSignal : public hkSignal1<hknpMaterialId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MaterialModifiedSignal(const hknpMaterialLibrary::MaterialModifiedSignal &);
        MaterialModifiedSignal();
    };
    struct MaterialRemovedSignal : public hkSignal1<hknpMaterialId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MaterialRemovedSignal(const hknpMaterialLibrary::MaterialRemovedSignal &);
        MaterialRemovedSignal();
    };
    typedef hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> FreeListArray;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMaterialLibrary(hkFinishLoadedObjectFlag);
    hknpMaterialLibrary(int);
    hknpMaterialId addEntry(const hknpMaterialDescriptor &);
    hknpMaterialId addEntry(const hknpMaterial &);
    const hknpMaterial & getEntry(hknpMaterialId id) const;
    void updateEntry(hknpMaterialId, const hknpMaterial &);
    void removeEntry(hknpMaterialId);
    hknpMaterialId findEntryByName(const char *) const;
    const hknpMaterial * getBuffer() const;
    int getCapacity() const;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::Iterator getIterator() const;
    static const hkInternalClassMember Members[0];
    hknpMaterialLibrary::MaterialAddedSignal m_materialAddedSignal;  // 0x10
    hknpMaterialLibrary::MaterialModifiedSignal m_materialModifiedSignal;  // 0x18
    hknpMaterialLibrary::MaterialRemovedSignal m_materialRemovedSignal;  // 0x20
protected:
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;  // 0x28
};
