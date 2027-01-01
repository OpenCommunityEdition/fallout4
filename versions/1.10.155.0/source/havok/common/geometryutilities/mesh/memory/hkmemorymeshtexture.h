#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkImage;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    class Sampler : public hkMeshTexture::Sampler {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(Sampler);
        virtual void sample(const hkVector4f &, hkVector4f &) const;
        virtual hkImage *getImage(int) const;
        Sampler(const hkStringPtr &);
    protected:
        hkStringPtr m_imgFilename;
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshTexture);
    hkMemoryMeshTexture(hkFinishLoadedObjectFlag f) : hkMeshTexture(f), m_filename(f), m_data(f) {}
    hkMemoryMeshTexture();
    virtual void getData(unsigned char *&, int &, hkMeshTexture::Format &);
    virtual void setData(unsigned char *, int, hkMeshTexture::Format);
    virtual hkMeshTexture::Format getFormat() const;
    virtual const char *getFilename() const;
    virtual void setFilename(const char *);
    virtual bool getHasMipMaps() const;
    virtual void setHasMipMaps(bool);
    virtual hkMeshTexture::FilterMode getFilterMode() const;
    virtual void setFilterMode(hkMeshTexture::FilterMode);
    virtual hkMeshTexture::TextureUsageType getUsageHint() const;
    virtual void setUsageHint(hkMeshTexture::TextureUsageType);
    virtual int getTextureCoordChannel() const;
    virtual void setTextureCoordChannel(int);
    virtual bool isReadOnly() const { return false; }
    virtual hkMeshTexture::Sampler *createSampler() const;
    virtual bool equals(const hkMeshTexture *) const;
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
protected:
    hkStringPtr m_filename;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    hkEnum<hkMeshTexture::Format, signed char> m_format;
    hkBool m_hasMipMaps;
    hkEnum<hkMeshTexture::FilterMode, signed char> m_filterMode;
    hkEnum<hkMeshTexture::TextureUsageType, signed char> m_usageHint;
    int m_textureCoordChannel;
};
