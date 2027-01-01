#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkImage;
class hkMeshTexture;
class hkVector4f;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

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
        virtual hkImage * getImage(int) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    protected:
        Sampler();
    };
    struct RawBufferDescriptor {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        RawBufferDescriptor(hkFinishLoadedObjectFlag);
        RawBufferDescriptor();
        static const hkInternalClassMember Members[0];
        __int64 m_offset;  // 0x0
        unsigned int m_stride;  // 0x8
        unsigned int m_numElements;  // 0xc
    };
    virtual void getData(unsigned char *&, int &, hkMeshTexture::Format &) = 0;
    virtual void setData(unsigned char *, int, hkMeshTexture::Format) = 0;
    virtual hkMeshTexture::Sampler * createSampler() const = 0;
    virtual hkMeshTexture::Format getFormat() const = 0;
    virtual const char * getFilename() const = 0;
    virtual void setFilename(const char *) = 0;
    virtual bool getHasMipMaps() const = 0;
    virtual void setHasMipMaps(bool) = 0;
    virtual hkMeshTexture::FilterMode getFilterMode() const = 0;
    virtual void setFilterMode(hkMeshTexture::FilterMode) = 0;
    virtual hkMeshTexture::TextureUsageType getUsageHint() const = 0;
    virtual void setUsageHint(hkMeshTexture::TextureUsageType) = 0;
    virtual int getTextureCoordChannel() const = 0;
    virtual void setTextureCoordChannel(int) = 0;
    virtual bool isReadOnly() const = 0;
    virtual bool equals(const hkMeshTexture *) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMeshTexture(hkFinishLoadedObjectFlag);
    hkMeshTexture();
    static const hkInternalClassMember Members[0];
};
