#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x141bc2e80
// BSDynamicTriShape::CreateClone   bsdynamictrishape.cpp:276
namespace f4m_141bc2e90 {
extern __declspec(thread) int etMemContextS;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
extern "C" void* MemoryManager_Allocate(char* manager, unsigned __int64 size, unsigned int alignment, bool aligned);
extern "C" void* BSDynamicTriShape_ctor(void* address);
extern "C" void BSDynamicTriShape_CopyMembers(void* self, void* clone, void* proc);

struct NiObject;
struct NiCloningProcess;
struct BSDynamicTriShape
{
    NiObject* CreateClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141bc2e90
NiObject* BSDynamicTriShape::CreateClone(NiCloningProcess& kCloning)
{

struct StateGuard
{
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x3b; }
    ~StateGuard() { etMemContextS = saved; }
};
    StateGuard guard;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x1b0, 0x10, true);
    NiObject* clone;
    if (memory)
        clone = (NiObject*)BSDynamicTriShape_ctor(memory);
    else
        clone = 0;
    BSDynamicTriShape_CopyMembers(this, clone, &kCloning);
    return clone;
}
}   // namespace f4m_141bc2e90

// @f4 0x141bc3080
// BSDynamicTriShape::LoadBinary   bsdynamictrishape.cpp:307
namespace f4m_141bc3090 {
// src: PC_PDB_2019 0x141bc3090

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
    void ReadBytes(void* data, unsigned int size) { absoluteCurrentPos += DoRead(data, size); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void LoadBinary(NiStream&);
    unsigned char state[360];
};
class BSDynamicTriShape : public BSTriShape
{
public:
    virtual void LoadBinary(NiStream& kStream);
    void SetDynamicDataSize(unsigned int);
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
    BSSpinLock DynamicDataAccessSpinLock;
    void* pDynamicData;
    unsigned char remaining[40];
};
static_assert(sizeof(BSDynamicTriShape) == 432, "packet layout");

void BSDynamicTriShape::LoadBinary(NiStream& kStream)
{
    BSTriShape::LoadBinary(kStream);
    kStream.m_pkIstr->Read(uiDynamicDataSize);
    SetDynamicDataSize(uiDynamicDataSize);
    kStream.m_pkIstr->ReadBytes(pDynamicData, uiDynamicDataSize);
}
}   // namespace f4m_141bc3090

// @f4 0x141bc3640
// BSDynamicTriShape::UpdateDynamicPositionsEyeData   bsdynamictrishape.cpp:137
namespace f4m_141bc3650 {
namespace DirectX {
namespace PackedVector {
uint16_t* __cdecl XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount);
}
}

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* data);
    uint64_t m00, m08;
};

struct Pad64 { uint64_t q0, q1, q2, q3, q4, q5, q6, q7; };
struct Pad256 { Pad64 b0, b1, b2, b3; };

class BSGeometry {
public:
    uint64_t GetVertexDesc() const;

    Pad256 m000;
    uint64_t m100[4];
    NiBound bound;
    uint64_t m130[4];
    uint64_t vertexDesc;
    uint32_t m158[3];
    uint16_t numVertices;
    uint16_t m166;
    uint32_t m168[4];
    BSSpinLock lock;
    uint8_t* dynamicData;
};

static inline int GetEyeDataFlag(uint64_t desc) {
    if (desc & 0x10000000000000ULL) return 0;
    return (desc & 0x4000000000000000ULL) ? 1 : -1;
}

void BSDynamicTriShape_UpdateDynamicPositionsEyeData(BSGeometry* self, const float* pos, const float* eyeData, bool computeBound) {
    self->lock.Lock();
    uint32_t stride = (uint32_t)(self->vertexDesc >> 2) & 0x3c;
    uint8_t* dst = self->dynamicData;
    bool hasEye = (GetEyeDataFlag(self->GetVertexDesc()) == 1);
    if (pos) {
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)dst, stride, pos, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 2), stride, pos + 1, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 4), stride, pos + 2, 12, self->numVertices);
    }
    if (eyeData && hasEye) {
        uint8_t* eyeDst = dst + ((uint32_t)(self->vertexDesc >> 34) & 0x3c);
        for (uint32_t i = 0; i < self->numVertices; ++i) {
            memcpy_s(eyeDst, 4, eyeData, 4);
            eyeDst += stride;
            eyeData += 1;
        }
    }
    if (computeBound) {
        self->bound.ComputeFromData(self->numVertices, (const NiPoint3*)pos);
    }
    self->lock.Unlock();
}
}   // namespace f4m_141bc3650

// @f4 0x141bc3810
// BSDynamicTriShape::UpdateDynamicLandPositionsNormalsColors   bsdynamictrishape.cpp:174
namespace f4m_141bc3820 {
struct Object_141bc3820 { float x, y, z; };
struct ColorA_141bc3820 { float r, g, b, a; };

struct Shape_141bc3820 {
    char pad0[0x120];
    char bound[0x30];
    unsigned __int64 vertexDesc;
    char pad1[0x164 - 0x158];
    unsigned short vertexCount;
    char pad2[0x178 - 0x166];
    BSSpinLock lock;
    unsigned char* pDynamicData;
};

extern float DAT_142c48d60;
extern float DAT_142c4b1f0;

unsigned short* DirectX_PackedVector_XMConvertFloatToHalfStream(unsigned short*, unsigned __int64, const float*, unsigned __int64, unsigned __int64);
void BSGraphics_Utility_ConvertFloatToHalfStream(unsigned short*, unsigned int, float*, unsigned int, unsigned int, unsigned short*);
void BSGraphics_Utility_ConvertFloatToUByteStream(unsigned char*, unsigned int, float*, unsigned int, unsigned int, float, float, unsigned short*);
void NiBound_ComputeFromData(void*, int, const Object_141bc3820*);

static inline unsigned int AttrOffset_141bc3820(unsigned __int64 desc, unsigned int attr)
{
    return (unsigned int)(desc >> (4 * attr + 2)) & 0x3c;
}

// src: PC_PDB_2019 0x141bc3820
void BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors(Shape_141bc3820* self, Object_141bc3820* apPositions, Object_141bc3820* apNormals,
                   Object_141bc3820* apBinormals, Object_141bc3820* apTangents, ColorA_141bc3820* apColors,
                   bool abComputeBound)
{
    self->lock.Lock();
    unsigned char* data = self->pDynamicData;
    unsigned int posOff = (unsigned int)(self->vertexDesc >> 2) & 0x3c;

    if (apPositions) {
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)data, posOff, (const float*)apPositions, 12, self->vertexCount);
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)(data + 2), posOff, (const float*)apPositions + 1, 12, self->vertexCount);
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)(data + 4), posOff, (const float*)apPositions + 2, 12, self->vertexCount);
    }
    float hi = DAT_142c48d60;
    float lo = DAT_142c4b1f0;
    if (apNormals) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 3);
        float* in = (float*)apNormals;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 12, self->vertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apBinormals) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 4);
        float* in = (float*)apBinormals;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 12, self->vertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apTangents) {
        unsigned int nOff = (unsigned int)(self->vertexDesc >> 0xe) & 0x3c;
        unsigned int bOff = (unsigned int)(self->vertexDesc >> 0x12) & 0x3c;
        float* in = (float*)apTangents;
        BSGraphics_Utility_ConvertFloatToHalfStream((unsigned short*)(data + 6), posOff, in, 12, self->vertexCount, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + 3 + nOff, posOff, in + 1, 12, self->vertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + 3 + bOff, posOff, in + 2, 12, self->vertexCount, lo, hi, 0);
    }
    if (apColors) {
        unsigned int off = AttrOffset_141bc3820(self->vertexDesc, 5);
        float* in = (float*)apColors;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 16, self->vertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 16, self->vertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 16, self->vertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 3, posOff, in + 3, 16, self->vertexCount, 0.0f, hi, 0);
    }
    if (apPositions && abComputeBound)
        NiBound_ComputeFromData(self->bound, self->vertexCount, apPositions);
    self->lock.Unlock();
}
}   // namespace f4m_141bc3820

// @f4 0x141bc3c90
// BSDynamicTriShape::UpdateDynamicLandTextureWeights   bsdynamictrishape.cpp:241
namespace f4m_141bc3ca0 {
struct VertexChannels {
  char geometry[0x150];
  unsigned __int64 descriptor;
  char skinData[12];
  unsigned short vertexCount;
  char geometryData[18];
  BSSpinLock lock;
  unsigned char *vertices;
};
struct Color4 { float red, green, blue, alpha; };
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern void BSGraphics_Utility_ConvertFloatToUByteStream(unsigned char *, unsigned, const float *, unsigned,
                         unsigned, float, float, const unsigned short *);
inline void UnlockVertices(BSSpinLock &spinLock) {
  long count = spinLock.lockCount;
  long *depth = (long*)&spinLock.lockCount;
  if (count - 1 == 0) {
    spinLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(depth, 0, count);
  } else
    _InterlockedDecrement(depth);
}

void BSDynamicTriShape_UpdateDynamicLandTextureWeights(VertexChannels *mesh, const Color4 *first, const Color4 *second) {
  BSSpinLock_Lock(&mesh->lock, 0);
  unsigned char *data = mesh->vertices;
  unsigned stride = static_cast<unsigned>((mesh->descriptor >> 2) & 60);
  unsigned offset = static_cast<unsigned>((mesh->descriptor >> 30) & 60);
  if (first) {
    unsigned char *dest = data + offset;
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 0, stride, &first->red, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 1, stride, &first->green, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 2, stride, &first->blue, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 3, stride, &first->alpha, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
  }
  if (second) {
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 4 + offset, stride, &second->red, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 5 + offset, stride, &second->green, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 6 + offset, stride, &second->blue, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 7 + offset, stride, &second->alpha, sizeof(Color4), mesh->vertexCount, 0.0f, 1.0f, 0);
  }
  UnlockVertices(mesh->lock);
}
}   // namespace f4m_141bc3ca0

// @f4 0x141bc40b0
// DirectX::PackedVector::XMConvertFloatToHalfStream   directxpackedvector.inl:148
namespace f4m_141bc40c0 {
namespace DirectX {
namespace PackedVector {

static inline uint16_t XMConvertFloatToHalf(float Value) {
    uint32_t Result;
    uint32_t IValue = reinterpret_cast<const uint32_t*>(&Value)[0];
    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue = IValue & 0x7FFFFFFFU;

    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }

        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return static_cast<uint16_t>(Result | Sign);
}

// src: PC_PDB_2019 0x141bc40c0
uint16_t* XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount) {
    const uint8_t* pInputVector = reinterpret_cast<const uint8_t*>(pInputStream);
    uint8_t* pOutputVector = reinterpret_cast<uint8_t*>(pOutputStream);

    for (size_t i = 0; i < FloatCount; ++i) {
        *reinterpret_cast<uint16_t*>(pOutputVector) = XMConvertFloatToHalf(*reinterpret_cast<const float*>(pInputVector));
        pInputVector += InputStride;
        pOutputVector += OutputStride;
    }

    return pOutputStream;
}

} // namespace PackedVector
} // namespace DirectX
}   // namespace f4m_141bc40c0

// @f4 0x142aef570
// `dynamic initializer for 'BSDynamicTriShape::ms_RTTI''   bsdynamictrishape.cpp:24
namespace f4m_142aef580 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynamicTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynamicTriShape type by name.  src: STRING "BSDynamicTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDynamicTriShape_ms_RTTI, "BSDynamicTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142aef580
