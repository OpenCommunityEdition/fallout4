#pragma once
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hksignalslots.hxx"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpMaterialDescriptor;
struct hknpMaterialId;

class hknpMaterialLibrary : public hkReferencedObject {
public:
    struct MaterialAddedSignal : public hkSignal1<hknpMaterialId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MaterialAddedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *object, const char *name) { return subscribe(object, &T::onMaterialAddedSignal, name); }
        MaterialAddedSignal(const MaterialAddedSignal &);
        MaterialAddedSignal() : hkSignal1<hknpMaterialId>("MaterialAddedSignal") {}
    };
    struct MaterialModifiedSignal : public hkSignal1<hknpMaterialId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MaterialModifiedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *object, const char *name) { return subscribe(object, &T::onMaterialModifiedSignal, name); }
        MaterialModifiedSignal(const MaterialModifiedSignal &);
        MaterialModifiedSignal() : hkSignal1<hknpMaterialId>("MaterialModifiedSignal") {}
    };
    struct MaterialRemovedSignal : public hkSignal1<hknpMaterialId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MaterialRemovedSignal);
        MaterialRemovedSignal(const MaterialRemovedSignal &);
        MaterialRemovedSignal() : hkSignal1<hknpMaterialId>("MaterialRemovedSignal") {}
    };
    typedef hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> FreeListArray;
    HK_DECLARE_CLASS_ALLOCATOR(hknpMaterialLibrary);
    static const hkClass &staticClass();
    hknpMaterialLibrary(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_entries(flag) {}
    hknpMaterialLibrary(int);
    hknpMaterialId addEntry(const hknpMaterialDescriptor &);
    hknpMaterialId addEntry(const hknpMaterial &);
    const hknpMaterial &getEntry(hknpMaterialId id) const;
    void updateEntry(hknpMaterialId, const hknpMaterial &);
    void removeEntry(hknpMaterialId);
    hknpMaterialId findEntryByName(const char *) const;
    const hknpMaterial *getBuffer() const;
    int getCapacity() const;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::Iterator getIterator() const;
    static const hkInternalClassMember Members[];
    MaterialAddedSignal m_materialAddedSignal;
    MaterialModifiedSignal m_materialModifiedSignal;
    MaterialRemovedSignal m_materialRemovedSignal;
protected:
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;
};

#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.inl"
