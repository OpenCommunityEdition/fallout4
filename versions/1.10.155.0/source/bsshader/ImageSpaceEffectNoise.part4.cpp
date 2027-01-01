#include "f4_common.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428d50b0
// ImageSpaceEffectNoise::ImageSpaceEffectNoise   imagespaceeffectnoise.cpp:57
namespace f4m_1428d50c0 {
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    ImageSpaceEffectNoise();
    virtual ~ImageSpaceEffectNoise();

    ImageSpaceTexture pNoiseMap;              // +0xb0
    ImageSpaceTexture pTexBuffer;             // +0xd8
    ImageSpaceTexture pPermutedTex2D;         // +0x100
    ImageSpaceTexture pPermutedGradientTex;   // +0x128
    unsigned char p[512];                     // +0x150
    float fTexRatio0[4];                      // +0x350
    float fTexRatio1[4];                      // +0x360
    bool bIsLoaded;                           // +0x370
};

extern const unsigned char permutation_f[256];   // permutation
extern ImageSpaceEffectNoise* ImageSpaceEffectNoise_pInstance;      // the effect instance
// noise offsets passed to the shader as pixel constants
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll0;
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll1;
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll2;
extern NiPoint3 ImageSpaceEffectNoise_fTexScale;
extern NiPoint3 ImageSpaceEffectNoise_fAmplitude;

// src: PC_PDB_2019 0x1428d50c0
ImageSpaceEffectNoise::ImageSpaceEffectNoise()
{
    fTexRatio0[0] = 0.0f;
    fTexRatio0[1] = 0.0f;
    fTexRatio0[2] = 0.0f;
    fTexRatio0[3] = 0.0f;
    fTexRatio1[0] = 0.0f;
    fTexRatio1[1] = 0.0f;
    fTexRatio1[2] = 0.0f;
    fTexRatio1[3] = 0.0f;
    ImageSpaceEffectNoise_pInstance = this;
    bIsLoaded = false;
    for (unsigned int i = 0; i < 256; i++)
        p[i] = p[256 + i] = permutation_f[i];
    ImageSpaceEffectNoise_fTexScroll0.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll0.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll0.z = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.z = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.z = 0.0f;
    ImageSpaceEffectNoise_fTexScale.x = 0.0f;
    ImageSpaceEffectNoise_fTexScale.y = 0.0f;
    ImageSpaceEffectNoise_fTexScale.z = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.x = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.y = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.z = 0.0f;
}
}   // namespace f4m_1428d50c0

// @f4 0x1428d5260
// ImageSpaceEffectNoise::~ImageSpaceEffectNoise   imagespaceeffectnoise.cpp:93
namespace f4m_1428d5270 {
struct Object;
struct Type1_30;
class Type2_0;
class Type3_8;

struct Memberb0_Object
{
	char data[0x28];
};

struct Memberd8_Object
{
	char data[0x28];
};

struct Member100_Object
{
	char data[0x28];
};

struct Member128_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
	char pad3e[0x72];
	Memberb0_Object kb0;
	Memberd8_Object kd8;
	Member100_Object k100;
	Member128_Object k128;
};

struct Type1_30
{
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309e128[];
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectNoise_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309e128;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	Type3_8* v1 = apThis->p30->p8;
	if (v1)
	{
	v1->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	ImageSpaceTexture_dtor(&apThis->k128);
	ImageSpaceTexture_dtor(&apThis->k100);
	ImageSpaceTexture_dtor(&apThis->kd8);
	ImageSpaceTexture_dtor(&apThis->kb0);
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace f4m_1428d5270

// @f4 0x1428d59c0
// ImageSpaceEffectNoise::ImprovedNoise2   imagespaceeffectnoise.cpp:284
namespace f4m_1428d59d0 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float ImageSpaceEffectNoise_ImprovedNoise2(float x, float y,
                              unsigned int width, unsigned int height,
                              bool repeatX, bool repeatY) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the four corners of the noise cell.
float ImageSpaceEffectNoise::ImageSpaceEffectNoise_ImprovedNoise2(float x, float y,
                    unsigned int width, unsigned int height,
                    bool repeatX, bool repeatY) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    x -= ix;
    y -= iy;
    ix &= 255;
    iy &= 255;
    float u = fade(x), v = fade(y);
    int nx = nextCell(ix, width, repeatX);
    int ny = nextCell(iy, height, repeatY);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    const float farX = x - 1.0f, farY = y - 1.0f;
    float upperRight;
    switch (permutation[xy11] & 7) {
    case 0: upperRight = farX + farY; break;
    case 1: upperRight = farX - farY; break;
    case 2: upperRight = farY - farX; break;
    case 3: upperRight = -farX - farY; break;
    case 4: upperRight = farX; break;
    case 5: upperRight = -farX; break;
    case 6: upperRight = farY; break;
    default: upperRight = -farY; break;
    }
    float upperLeft;
    switch (permutation[xy01] & 7) {
    case 0: upperLeft = x + farY; break;
    case 1: upperLeft = x - farY; break;
    case 2: upperLeft = farY - x; break;
    case 3: upperLeft = -x - farY; break;
    case 4: upperLeft = x; break;
    case 5: upperLeft = -x; break;
    case 6: upperLeft = farY; break;
    default: upperLeft = -farY; break;
    }
    float lowerRight;
    switch (permutation[xy10] & 7) {
    case 0: lowerRight = farX + y; break;
    case 1: lowerRight = farX - y; break;
    case 2: lowerRight = y - farX; break;
    case 3: lowerRight = -farX - y; break;
    case 4: lowerRight = farX; break;
    case 5: lowerRight = -farX; break;
    case 6: lowerRight = y; break;
    default: lowerRight = -y; break;
    }
    float lowerLeft;
    switch (permutation[xy00] & 7) {
    case 0: lowerLeft = x + y; break;
    case 1: lowerLeft = x - y; break;
    case 2: lowerLeft = y - x; break;
    case 3: lowerLeft = -x - y; break;
    case 4: lowerLeft = x; break;
    case 5: lowerLeft = -x; break;
    case 6: lowerLeft = y; break;
    default: lowerLeft = -y; break;
    }
    return interpolate(v, interpolate(u, lowerLeft, lowerRight), interpolate(u, upperLeft, upperRight));
}
}   // namespace f4m_1428d59d0

// @f4 0x1428d5d20
// ImageSpaceEffectNoise::ImprovedNoise3   imagespaceeffectnoise.cpp:326
namespace f4m_1428d5d30 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float ImageSpaceEffectNoise_ImprovedNoise3(float x, float y, float z,
                              unsigned int width, unsigned int height, unsigned int depth,
                              bool repeatX, bool repeatY, bool repeatZ) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline float gradient(int hash, float x, float y, float z)
{
    int direction = hash & 15;
    float u = direction < 8 ? x : y;
    float v = direction < 4 ? y : (direction == 12 || direction == 14 ? x : z);
    return ((direction & 1) ? -u : u) + ((direction & 2) ? -v : v);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the eight corners of the noise cell.
float ImageSpaceEffectNoise::ImageSpaceEffectNoise_ImprovedNoise3(float x, float y, float z,
                    unsigned int width, unsigned int height, unsigned int depth,
                    bool repeatX, bool repeatY, bool repeatZ) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    int iz = static_cast<int>(z - 0.5f);
    x -= ix;
    y -= iy;
    z -= iz;
    ix &= 255;
    iy &= 255;
    iz &= 255;
    float u = fade(x), v = fade(y), w = fade(z);
    int nx = nextCell(ix, width, repeatX);
    int ny = nextCell(iy, height, repeatY);
    int nz = nextCell(iz, depth, repeatZ);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    int corner000 = permutation[xy00] + iz, corner100 = permutation[xy10] + iz;
    int corner010 = permutation[xy01] + iz, corner110 = permutation[xy11] + iz;
    int corner001 = permutation[xy00] + nz, corner101 = permutation[xy10] + nz;
    int corner011 = permutation[xy01] + nz, corner111 = permutation[xy11] + nz;
    const float farX = x - 1.0f, farY = y - 1.0f, farZ = z - 1.0f;
    return interpolate(w,
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner000], x, y, z),
                gradient(permutation[corner100], farX, y, z)),
            interpolate(u,
                gradient(permutation[corner010], x, farY, z),
                gradient(permutation[corner110], farX, farY, z))),
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner001], x, y, farZ),
                gradient(permutation[corner101], farX, y, farZ)),
            interpolate(u,
                gradient(permutation[corner011], x, farY, farZ),
                gradient(permutation[corner111], farX, farY, farZ))));
}
}   // namespace f4m_1428d5d30

// @f4 0x1428d6420
// ImageSpaceEffectNoise::`scalar deleting destructor'
namespace f4m_1428d6430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectNoise_dtor(void*, int);

void* ImageSpaceEffectNoise_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectNoise_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428d6430
