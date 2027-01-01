#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void sample(const hkVector4f &, hkVector4f &) const;
        virtual hkImage * getImage(int) const;
        Sampler(const hkStringPtr &);
    protected:
        hkStringPtr m_imgFilename;  // 0x10
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryMeshTexture(hkFinishLoadedObjectFlag);
    hkMemoryMeshTexture();
    virtual void getData(unsigned char *&, int &, hkMeshTexture::Format &);
    virtual void setData(unsigned char *, int, hkMeshTexture::Format);
    virtual hkMeshTexture::Format getFormat() const;
    virtual const char * getFilename() const;
    virtual void setFilename(const char *);
    virtual bool getHasMipMaps() const;
    virtual void setHasMipMaps(bool);
    virtual hkMeshTexture::FilterMode getFilterMode() const;
    virtual void setFilterMode(hkMeshTexture::FilterMode);
    virtual hkMeshTexture::TextureUsageType getUsageHint() const;
    virtual void setUsageHint(hkMeshTexture::TextureUsageType);
    virtual int getTextureCoordChannel() const;
    virtual void setTextureCoordChannel(int);
    virtual bool isReadOnly() const;
    virtual hkMeshTexture::Sampler * createSampler() const;
    virtual bool equals(const hkMeshTexture *) const;
    virtual const hkClass * getClassType() const;
    static const hkInternalClassMember Members[0];
protected:
    hkStringPtr m_filename;  // 0x10
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;  // 0x18
    hkEnum<hkMeshTexture::Format, signed char> m_format;  // 0x28
    hkBool m_hasMipMaps;  // 0x29
    hkEnum<hkMeshTexture::FilterMode, signed char> m_filterMode;  // 0x2a
    hkEnum<hkMeshTexture::TextureUsageType, signed char> m_usageHint;  // 0x2b
    int m_textureCoordChannel;  // 0x2c
};
