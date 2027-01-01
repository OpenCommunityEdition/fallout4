#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkImage;
class hkMeshTexture;
class hkVector4f;
struct hkInternalClassMember;

class hkMeshTexture : public hkReferencedObject {
public:
    enum Format {
        Unknown,
        PNG,
        TGA,
        BMP,
        DDS,
        RAW,
    };
    enum FilterMode {
        POINT,
        LINEAR,
        ANISOTROPIC,
    };
    enum TextureUsageType {
        UNKNOWN,
        DIFFUSE,
        REFLECTION,
        BUMP,
        NORMAL,
        DISPLACEMENT,
        SPECULAR,
        SPECULARANDGLOSS,
        OPACITY,
        EMISSIVE,
        REFRACTION,
        GLOSS,
        DOMINANTS,
        NOTEXPORTED,
    };
    class Sampler : public hkReferencedObject {
    public:
        virtual void sample(const hkVector4f &, hkVector4f &) const = 0;
        virtual hkImage *getImage(int) const = 0;
        HK_DECLARE_CLASS_ALLOCATOR(Sampler);
    protected:
        Sampler();
    };
    struct RawBufferDescriptor {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RawBufferDescriptor);
        static const hkClass &staticClass();
        HK_DECLARE_POD_TYPE();
        RawBufferDescriptor(hkFinishLoadedObjectFlag f) {}
        RawBufferDescriptor();
        static const hkInternalClassMember Members[];
        __int64 m_offset;
        unsigned int m_stride;
        unsigned int m_numElements;
    };
    virtual void getData(unsigned char *&, int &, Format &) = 0;
    virtual void setData(unsigned char *, int, Format) = 0;
    virtual Sampler *createSampler() const = 0;
    virtual Format getFormat() const = 0;
    virtual const char *getFilename() const = 0;
    virtual void setFilename(const char *) = 0;
    virtual bool getHasMipMaps() const = 0;
    virtual void setHasMipMaps(bool) = 0;
    virtual FilterMode getFilterMode() const = 0;
    virtual void setFilterMode(FilterMode) = 0;
    virtual TextureUsageType getUsageHint() const = 0;
    virtual void setUsageHint(TextureUsageType) = 0;
    virtual int getTextureCoordChannel() const = 0;
    virtual void setTextureCoordChannel(int) = 0;
    virtual bool isReadOnly() const = 0;
    virtual bool equals(const hkMeshTexture *) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshTexture);
    static const hkClass &staticClass();
    hkMeshTexture(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkMeshTexture() {}
    static const hkInternalClassMember Members[];
};
