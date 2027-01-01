#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefCountedProperties;
class hkUFloat8;
class hkcdShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpBreakableMaterial : public hkReferencedObject {
public:
    class ShapeKeyCollector {
    public:
        virtual ~ShapeKeyCollector();
        virtual void addShapeKey(unsigned int) = 0;
        virtual void addShapeKeyBatch(const unsigned int *, int);
        virtual void addContiguousShapeKeyRange(unsigned int, int);
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeKeyCollector);
        ShapeKeyCollector();
    };
    typedef short MaterialId;
    typedef hkRefCountedProperties Properties;
    typedef unsigned short PropertyKey;
    virtual void createInverseMapping(const hkcdShape *);
    virtual hkpBreakableMaterial *duplicate() = 0;
    virtual void setDefaultMapping();
    virtual short getSubShapeMaterialIndex(const hkcdShape *, unsigned int) const;
    virtual hkpBreakableMaterial *getShapeKeyMaterial(const hkcdShape *, unsigned int) const;
    virtual unsigned int convertShapeKeyToSubShapeId(unsigned int) const;
    virtual void convertShapeKeysToSubShapeIds(hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual void disableSubShapes(hkcdShape *, const short *, int);
    virtual int getNumSubMaterials() const;
    virtual void getShapeKeysForSubShapes(const hkcdShape *, const unsigned int *, int, ShapeKeyCollector *) const;
    virtual void getSubShapeMaterialIndices(const hkcdShape *, const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &) const;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableMaterial);
    hkpBreakableMaterial(hkFinishLoadedObjectFlag);
    hkpBreakableMaterial(const hkpBreakableMaterial &);
    hkpBreakableMaterial(int, float);
    virtual ~hkpBreakableMaterial();
    int getType() const;
    int getMapping() const;
    void setMapping(unsigned int);
    bool isBreakable() const;
    float getMaterialStrength() const;
    void setUnbreakable();
    void setBreakable();
    void setMaterialStrength(float);
    void setExtraData(unsigned char);
    unsigned char getExtraData() const;
    void getEncodedMaterialStrength(hkUFloat8 &) const;
    void ensurePropertiesExist();
    void removeProperties();
    const hkRefCountedProperties *getProperties() const;
    hkRefCountedProperties *getProperties();
    const hkReferencedObject *getProperty(unsigned short) const;
    hkReferencedObject *getProperty(unsigned short);
    static const hkInternalClassMember Members[];
    float m_strength;
    int m_typeAndFlags;
protected:
    hkRefCountedProperties *m_properties;
};
