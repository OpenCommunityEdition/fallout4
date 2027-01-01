#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryMeshMaterial;
class hkMeshTexture;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hkVertexFormat;
template <class T> class hkRefPtr;

class hkMemoryMeshMaterial : public hkMeshMaterial {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryMeshMaterial(hkFinishLoadedObjectFlag);
    hkMemoryMeshMaterial(const char *);
    virtual ~hkMemoryMeshMaterial();
    hkMemoryMeshMaterial & operator=(const hkMemoryMeshMaterial &);
    virtual const hkClass * getClassType() const;
    virtual hkResult createCompatibleVertexFormat(const hkVertexFormat &, hkVertexFormat &);
    virtual hkMeshVertexBuffer * createCompatibleVertexBuffer(hkMeshVertexBuffer *);
    virtual bool isCompatible(const hkMeshVertexBuffer *);
    virtual bool equals(const hkMeshMaterial *);
    virtual void setName(const char *);
    virtual const char * getName() const;
    virtual int getNumTextures() const;
    virtual hkMeshTexture * getTexture(int) const;
    virtual void addTexture(hkMeshTexture *);
    virtual void setTexture(int, hkMeshTexture *);
    virtual void getColors(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    virtual void setColors(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    virtual unsigned __int64 getUserData() const;
    virtual void setUserData(unsigned __int64);
    virtual float getTesselationFactor() const;
    virtual void setTesselationFactor(float);
    virtual float getDisplacementAmount() const;
    virtual void setDisplacementAmount(float);
protected:
    int reserveTextureSlot(hkMeshTexture *);
public:
    static const hkInternalClassMember Members[0];
    hkStringPtr m_materialName;  // 0x10
    hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator> m_textures;  // 0x18
    hkVector4f m_diffuseColor;  // 0x30
    hkVector4f m_ambientColor;  // 0x40
    hkVector4f m_specularColor;  // 0x50
    hkVector4f m_emissiveColor;  // 0x60
    unsigned __int64 m_userData;  // 0x70
    float m_tesselationFactor;  // 0x78
    float m_displacementAmount;  // 0x7c
};
