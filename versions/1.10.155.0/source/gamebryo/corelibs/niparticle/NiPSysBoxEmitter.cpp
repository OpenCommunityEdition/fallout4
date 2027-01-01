#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141c6ca70
// NiPSysBoxEmitter::CopyMembers   nipsysboxemitter.cpp:67
namespace f4m_141c6ca80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int u80;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int u80;
};

void NiPSysVolumeEmitter_CopyMembers();

void NiPSysBoxEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysVolumeEmitter_CopyMembers();
	apArg1->u78 = apThis->u78;
	apArg1->u7c = apThis->u7c;
	unsigned int v0 = apThis->u80;
	apArg1->u80 = v0;
}
}   // namespace f4m_141c6ca80

// @f4 0x141c6cab0
// NiPSysBoxEmitter::LoadBinary   nipsysboxemitter.cpp:88
namespace f4m_141c6cac0 {
// NiPSysBoxEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the width, height and depth.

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
struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float width;   // +0x78
	float height;  // +0x7C
	float depth;   // +0x80
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream* stream);

void NiPSysBoxEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream* stream)
{
	NiPSysVolumeEmitter_LoadBinary(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}
}   // namespace f4m_141c6cac0

// @f4 0x141c6cb40
// NiPSysBoxEmitter::LinkObject   nipsysboxemitter.cpp:97
namespace f4m_141c6cb50 {
void NiPSysVolumeEmitter_LinkObject();

void NiPSysBoxEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}
}   // namespace f4m_141c6cb50

// @f4 0x141c6cb50
// NiPSysBoxEmitter::RegisterStreamables   nipsysboxemitter.cpp:102
namespace f4m_141c6cb60 {
void NiPSysVolumeEmitter_RegisterStreamables();

void NiPSysBoxEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}
}   // namespace f4m_141c6cb60

// @f4 0x141c6cb60
// NiPSysBoxEmitter::SaveBinary   nipsysboxemitter.cpp:107
namespace f4m_141c6cb70 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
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

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysBoxEmitter@@); the fields this function streams
struct NiPSysBoxEmitterStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    uint32_t value78;  // 78
    uint32_t value7C;  // 7C
    uint32_t value80;  // 80
};

void NiPSysVolumeEmitter_SaveBinary(NiPSysBoxEmitterStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysBoxEmitter) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiPSysBoxEmitterStreamView* object, PairStream& stream)
{
    NiPSysVolumeEmitter_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value78);
    PairSaveBinary(stream, object->value7C);
    PairSaveBinary(stream, object->value80);
}
}   // namespace f4m_141c6cb70

// @f4 0x141c6cd00
// NiPSysBoxEmitter::NiPSysBoxEmitter   nipsysboxemitter.cpp:34
namespace f4m_141c6cd10 {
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
    virtual void Anchor();
    unsigned __int64 m_uiUnknown08;
    unsigned __int64 m_uiUnknown10;
    unsigned __int64 m_uiUnknown18;
    unsigned __int64 m_uiUnknown20;
    unsigned __int64 m_uiUnknown28;
    unsigned __int64 m_uiUnknown30;
    unsigned __int64 m_uiUnknown38;
    unsigned __int64 m_uiUnknown40;
    unsigned __int64 m_uiUnknown48;
    unsigned __int64 m_uiUnknown50;
    unsigned __int64 m_uiUnknown58;
    unsigned __int64 m_uiUnknown60;
    unsigned __int64 m_uiUnknown68;
    unsigned __int64 m_uiUnknown70;
protected:
    NiPSysVolumeEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual void Anchor();
private:
    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6cd10
NiPSysBoxEmitter::NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar),
      m_fEmitterWidth(fEmitterWidth), m_fEmitterHeight(fEmitterHeight),
      m_fEmitterDepth(fEmitterDepth)
{
}
}   // namespace f4m_141c6cd10

// @f4 0x141c6ce10
// NiPSysBoxEmitter::ProcessClone   nipsysboxemitter.cpp:76
namespace f4m_141c6ce20 {
void NiPSysVolumeEmitter_ProcessClone();

void NiPSysBoxEmitter_ProcessClone(void)
{
    NiPSysVolumeEmitter_ProcessClone();
    return;
}
}   // namespace f4m_141c6ce20

// @f4 0x141c6ce20
// NiPSysBoxEmitter::NiPSysBoxEmitter   nipsysboxemitter.cpp:39
namespace f4m_141c6ce30 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned int u80;
};
extern void* DAT_142e28cc8[];
void NiPSysVolumeEmitter_ctor(Object* apThis);

Object* NiPSysBoxEmitter_ctor(Object* apThis)
{
	NiPSysVolumeEmitter_ctor(apThis);
	apThis->pVtable = DAT_142e28cc8;
	apThis->u78 = 0;
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_141c6ce30

// @f4 0x141c6d030
// CreateNS_NiPSysBoxEmitter::Create   nipsysboxemitter.cpp:85
namespace f4m_141c6d040 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBoxEmitter_CreateObject();

void CreateNS_NiPSysBoxEmitter_Create(void)
{
    NiPSysBoxEmitter_CreateObject();
    return;
}
}   // namespace f4m_141c6d040

// @f4 0x141c6d050
// NiPSysBoxEmitter::`scalar deleting destructor'
namespace f4m_141c6d060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysBoxEmitter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c6d060

// @f4 0x141c6d0b0
// NiPSysBoxEmitter::GetRTTI   nipsysboxemitter.h:23
namespace f4m_141c6d0c0 {
struct NiRTTI;
extern const NiRTTI NiPSysBoxEmitter_ms_RTTI;

class NiPSysBoxEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoxEmitter::GetRTTI() const
{
    return &NiPSysBoxEmitter_ms_RTTI;
}
}   // namespace f4m_141c6d0c0

// @f4 0x142af3050
// `dynamic initializer for 'NiPSysBoxEmitter::ms_RTTI''   nipsysboxemitter.cpp:21
namespace f4m_142af3060 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoxEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoxEmitter type by name.  src: STRING "NiPSysBoxEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoxEmitter_ms_RTTI, "NiPSysBoxEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3060
