#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c794e0
// NiPSysSphereEmitter::CopyMembers   nipsyssphereemitter.cpp:75
namespace f4m_141c794f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
};

void NiPSysVolumeEmitter_CopyMembers();

void NiPSysSphereEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysVolumeEmitter_CopyMembers();
	unsigned int v0 = apThis->u78;
	apArg1->u78 = v0;
}
}   // namespace f4m_141c794f0

// @f4 0x141c79510
// NiPSysSphereEmitter::LoadBinary   nipsyssphereemitter.cpp:94
namespace f4m_141c79520 {
// NiPSysSphereEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysSphereEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysSphereEmitter* self, NiStream* stream);

void NiPSysSphereEmitter_LoadBinary(NiPSysSphereEmitter* self, NiStream* stream)
{
	NiPSysVolumeEmitter_LoadBinary(self, stream);
	StreamRead(stream, &self->radius, 4);
}
}   // namespace f4m_141c79520

// @f4 0x141c79580
// NiPSysSphereEmitter::SaveBinary   nipsyssphereemitter.cpp:111
namespace f4m_141c79590 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x78.  src: reasoned name
struct Record {
    char unknown000[0x78];
    uint32_t value;

    void NiPSysSphereEmitter_SaveBinary(File* file);
};

void NiPSysVolumeEmitter_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPSysSphereEmitter_SaveBinary(File* file)
{
    NiPSysVolumeEmitter_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c79590

// @f4 0x141c796d0
// NiPSysSphereEmitter::NiPSysSphereEmitter   nipsyssphereemitter.cpp:33
namespace f4m_141c796e0 {
class NiAVObject;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();

protected:
    NiPSysVolumeEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

    uint8_t data[0x70];
};

class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual ~NiPSysSphereEmitter();

    float m_fEmitterRadius;
};

// src: PC_PDB_2019 0x141c796e0
NiPSysSphereEmitter::NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar)
    , m_fEmitterRadius(fEmitterRadius)
{
}
}   // namespace f4m_141c796e0

// @f4 0x142af3d20
// `dynamic initializer for 'NiPSysSphereEmitter::ms_RTTI''   nipsyssphereemitter.cpp:21
namespace f4m_142af3d30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphereEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphereEmitter type by name.  src: STRING "NiPSysSphereEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphereEmitter_ms_RTTI, "NiPSysSphereEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3d30
