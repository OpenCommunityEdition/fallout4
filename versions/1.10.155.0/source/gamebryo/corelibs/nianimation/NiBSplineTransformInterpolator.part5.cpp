#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141c39400
// NiBSplineTransformInterpolator::LoadBinary   nibsplinetransforminterpolator.cpp:257
namespace f4m_141c39410 {
extern "C" void NiBSplineInterpolator_LoadBinary(void* self);
extern "C" void NiQuatTransform_LoadBinary(void* self, void* param);

struct VTable_141c39410 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* (*func28)(void* self, void* dest, uint32_t size);
};

struct Stream_141c39410 {
    void* vtable;
    uint64_t unk08;
};

struct Reader_141c39410 {
    uint8_t unk000[0x398];
    Stream_141c39410* stream;
};

struct Target_141c39410 {
    uint8_t unk00[0x30];
    uint8_t unk30[0x20];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" void NiBSplineTransformInterpolator_LoadBinary(Target_141c39410* self, Reader_141c39410* reader)
{
    NiBSplineInterpolator_LoadBinary(self);
    NiQuatTransform_LoadBinary(reinterpret_cast<uint8_t*>(self) + 0x30, reader);

    Stream_141c39410* stream = reader->stream;
    VTable_141c39410* vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    void* result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x50, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);

    stream = reader->stream;
    vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x54, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);

    stream = reader->stream;
    vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x58, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);
}
}   // namespace f4m_141c39410

// @f4 0x141c394d0
// NiBSplineTransformInterpolator::SaveBinary   nibsplinetransforminterpolator.cpp:283
namespace f4m_141c394e0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineTransformInterpolator@@); the fields this function streams
struct NiBSplineTransformInterpolatorStreamView {
    uint8_t unk00[0x30];
    uint8_t transform[0x20];   // 30 (an NiQuatTransform)
    uint32_t translationHandle;  // 50
    uint32_t rotationHandle;     // 54
    uint32_t scaleHandle;        // 58
};

void NiBSplineInterpolator_SaveBinary(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& stream);  // NiBSplineInterpolator::SaveBinary
void NiQuatTransform_SaveBinary(void* transform, SplineStream& stream);                                         // NiQuatTransform::SaveBinary

// src: RTTI (slot 30 of NiBSplineTransformInterpolator's vtable) and Gamebryo
// (NiBSplineTransformInterpolator::SaveBinary): the base interpolator, the transform, then the three control-point
// handles.
void SaveBinary(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& stream)
{
    NiBSplineInterpolator_SaveBinary(interpolator, stream);
    NiQuatTransform_SaveBinary(interpolator->transform, stream);
    SplineSaveBinary(stream, interpolator->translationHandle);
    SplineSaveBinary(stream, interpolator->rotationHandle);
    SplineSaveBinary(stream, interpolator->scaleHandle);
}
}   // namespace f4m_141c394e0

// @f4 0x141c39690
// NiBSplineTransformInterpolator::NiBSplineTransformInterpolator   nibsplinetransforminterpolator.cpp:30
namespace f4m_141c396a0 {
class NiPoint3
{
public:
	NiPoint3& operator=(const NiPoint3& pt)
	{
		x = pt.x;
		y = pt.y;
		z = pt.z;
		return *this;
	}

	float x, y, z;
};

class NiQuaternion
{
public:
	float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE; // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform
{
public:
	NiQuatTransform()
	{
		m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
		m_kRotate = NiQuatTransform_INVALID_ROTATE;
		m_fScale = NiQuatTransform_INVALID_SCALE;
	}

	NiPoint3 m_kTranslate;
	NiQuaternion m_kRotate;
	float m_fScale;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator
{
public:
	virtual ~NiBSplineInterpolator();

protected:
	NiBSplineInterpolator(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);

	char pad08[0x30 - 0x8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
	NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
		unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
	virtual ~NiBSplineTransformInterpolator();

protected:
	NiQuatTransform m_kTransformValue;
	unsigned int m_kTransCPHandle;
	unsigned int m_kRotCPHandle;
	unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c396a0 (Gamebryo NiBSplineTransformInterpolator.cpp)
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle,
	unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData)
	: NiBSplineInterpolator(pkData, pkBasisData), m_kTransCPHandle(kTransCPHandle), m_kRotCPHandle(kRotCPHandle),
	  m_kScaleCPHandle(kScaleCPHandle)
{
}
}   // namespace f4m_141c396a0

// @f4 0x141c39a30
// NiBSplineTransformInterpolator::SetPoseRotate   nibsplinetransforminterpolator.cpp:176
namespace f4m_141c39a40 {
struct Color_141c39a40 {
    float r;
    float g;
    float b;
    float a;

    Color_141c39a40& operator=(const Color_141c39a40& other)
    {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};

struct Interpolator_141c39a40 {
    char unk00[0x20];
    void* data;              // 20
    char unk28[0x14];
    Color_141c39a40 value;   // 3c
    char unk4c[8];
    unsigned int cache;      // 54
};

// src: reasoned; stores the pose colour and invalidates the cache when there is key data. Name unknown.
void NiBSplineTransformInterpolator_SetPoseRotate(Interpolator_141c39a40* interpolator, const Color_141c39a40* value)
{
    interpolator->value = *value;
    if (interpolator->data) {
        interpolator->cache = 0xffff;
    }
}
}   // namespace f4m_141c39a40

// @f4 0x142af1730
// `dynamic initializer for 'NiBSplineTransformInterpolator::ms_RTTI''   nibsplinetransforminterpolator.cpp:20
namespace f4m_142af1740 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineTransformInterpolator type by name.  src: STRING "NiBSplineTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineTransformInterpolator_ms_RTTI, "NiBSplineTransformInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1740
