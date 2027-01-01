#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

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

extern const hkClass hkMemoryMeshMaterialClass;

class hkMemoryMeshMaterial : public hkMeshMaterial {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshMaterial);
    hkMemoryMeshMaterial(hkFinishLoadedObjectFlag);
    hkMemoryMeshMaterial(const char *);
    virtual ~hkMemoryMeshMaterial();
    hkMemoryMeshMaterial &operator=(const hkMemoryMeshMaterial &);
    virtual const hkClass *getClassType() const { return &hkMemoryMeshMaterialClass; }
    virtual hkResult createCompatibleVertexFormat(const hkVertexFormat &, hkVertexFormat &);
    virtual hkMeshVertexBuffer *createCompatibleVertexBuffer(hkMeshVertexBuffer *);
    virtual bool isCompatible(const hkMeshVertexBuffer *);
    virtual bool equals(const hkMeshMaterial *);
    virtual void setName(const char *);
    virtual const char *getName() const;
    virtual int getNumTextures() const;
    virtual hkMeshTexture *getTexture(int) const;
    virtual void addTexture(hkMeshTexture *);
    virtual void setTexture(int, hkMeshTexture *);
    virtual void getColors(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    virtual void setColors(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    virtual unsigned __int64 getUserData() const { return m_userData; }
    virtual void setUserData(unsigned __int64 userData) { m_userData = userData; }
    virtual float getTesselationFactor() const { return m_tesselationFactor; }
    virtual void setTesselationFactor(float f) { m_tesselationFactor = f; }
    virtual float getDisplacementAmount() const { return m_displacementAmount; }
    virtual void setDisplacementAmount(float f) { m_displacementAmount = f; }
protected:
    int reserveTextureSlot(hkMeshTexture *);
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    unsigned __int64 m_userData;
    float m_tesselationFactor;
    float m_displacementAmount;
};
