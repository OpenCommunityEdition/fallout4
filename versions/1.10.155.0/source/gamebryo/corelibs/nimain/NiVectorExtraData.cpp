#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd7e90
// NiVectorExtraData::CopyMembers   nivectorextradata.cpp:62
namespace f4m_141bd7ea0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void NiExtraData_CopyMembers();

void NiVectorExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141bd7ea0

// @f4 0x141bd7ed0
// NiVectorExtraData::LoadBinary   nivectorextradata.cpp:79
namespace f4m_141bd7ee0 {
// The binary input of a stream.
struct StreamInput_141bd7ee0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    // Reads raw bytes and advances the position.
    void ReadBytes(void* buffer, uint32_t size)
    {
        StreamInput_141bd7ee0* in = input;
        in->position += in->Read(buffer, size);
    }

    uint8_t                unk000[0x398];
    StreamInput_141bd7ee0* input; // 0x398
};

struct Object_141bd7ee0
{
    void NiVectorExtraData_LoadBinary(NiStream* stream);

    uint8_t  unk00[0x18];
    uint32_t unk18; // 0x18
    uint32_t unk1C; // 0x1C
    uint32_t unk20; // 0x20
    uint32_t unk24; // 0x24
};

void NiExtraData_LoadBinary(Object_141bd7ee0* object, NiStream* stream); // base class load

// Loads the base, then four 32-bit values.
void Object_141bd7ee0::NiVectorExtraData_LoadBinary(NiStream* stream)
{
    NiExtraData_LoadBinary(this, stream);
    stream->ReadBytes(&unk18, 4);
    stream->ReadBytes(&unk1C, 4);
    stream->ReadBytes(&unk20, 4);
    stream->ReadBytes(&unk24, 4);
}
}   // namespace f4m_141bd7ee0

// @f4 0x141bd7f80
// NiVectorExtraData::LinkObject   nivectorextradata.cpp:89
namespace f4m_141bd7f90 {
void NiExtraData_LinkObject();

void NiVectorExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd7f90

// @f4 0x141bd7f90
// NiVectorExtraData::RegisterStreamables   nivectorextradata.cpp:94
namespace f4m_141bd7fa0 {
void NiExtraData_RegisterStreamables();

void NiVectorExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd7fa0

// @f4 0x141bd7fa0
// NiVectorExtraData::SaveBinary   nivectorextradata.cpp:99
namespace f4m_141bd7fb0 {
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

// src: RTTI (.?AVNiVectorExtraData@@); the fields this function streams
struct NiVectorExtraDataStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
    uint32_t value20;  // 20
    uint32_t value24;  // 24
};

void NiExtraData_SaveBinary(NiVectorExtraDataStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiVectorExtraData) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(NiVectorExtraDataStreamView* object, PairStream& stream)
{
    NiExtraData_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value18);
    PairSaveBinary(stream, object->value1C);
    PairSaveBinary(stream, object->value20);
    PairSaveBinary(stream, object->value24);
}
}   // namespace f4m_141bd7fb0

// @f4 0x141bd8140
// NiVectorExtraData::NiVectorExtraData   nivectorextradata.cpp:28
namespace f4m_141bd8150 {
extern "C" void NiExtraData_ctor(void* self);
extern "C" void* DAT_142e1b298;

struct NiVectorExtraData_141bd8150 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" NiVectorExtraData_141bd8150* NiVectorExtraData_ctor(NiVectorExtraData_141bd8150* self, const uint32_t* src)
{
    NiExtraData_ctor(self);
    self->vtable = &DAT_142e1b298;
    self->unk18 = src[0];
    self->unk1c = src[1];
    self->unk20 = src[2];
    self->unk24 = src[3];
    return self;
}
}   // namespace f4m_141bd8150

// @f4 0x141bd8190
// NiVectorExtraData::NiVectorExtraData   nivectorextradata.cpp:33
namespace f4m_141bd81a0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	float f1c;
	float f20;
	unsigned int u24;
};

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

extern void* DAT_142e1b298[];
void NiExtraData_ctor();

Object* NiVectorExtraData_ctor_2(Object* apThis, Arg1* apArg1)
{
	NiExtraData_ctor();
	apThis->pVtable = DAT_142e1b298;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	float v2 = apArg1->f8;
	apThis->u24 = 0;
	apThis->f18 = v0;
	apThis->f1c = v1;
	apThis->f20 = v2;
	return apThis;
}
}   // namespace f4m_141bd81a0

// @f4 0x141bd8230
// NiVectorExtraData::NiVectorExtraData   nivectorextradata.cpp:23
namespace f4m_141bd8240 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142e1b298[];
void NiExtraData_ctor(Object* apThis);

Object* NiVectorExtraData_ctor_3(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = DAT_142e1b298;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bd8240

// @f4 0x141bd8290
// NiVectorExtraData::`scalar deleting destructor'
namespace f4m_141bd82a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiVectorExtraData, vtable slot 0 is its scalar deleting destructor)
class NiVectorExtraData
{
public:
	virtual ~NiVectorExtraData() { NiExtraData_dtor(this); }

	void* NiVectorExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* NiVectorExtraData::NiVectorExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiVectorExtraData::~NiVectorExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd82a0

// @f4 0x141bd82f0
// NiVectorExtraData::GetRTTI   nivectorextradata.h:26
namespace f4m_141bd8300 {
struct NiRTTI;
extern const NiRTTI NiVectorExtraData_ms_RTTI;

class NiVectorExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiVectorExtraData::GetRTTI() const
{
    return &NiVectorExtraData_ms_RTTI;
}
}   // namespace f4m_141bd8300

// @f4 0x142af0210
// `dynamic initializer for 'NiVectorExtraData::ms_RTTI''   nivectorextradata.cpp:19
namespace f4m_142af0220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiVectorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVectorExtraData type by name.  src: STRING "NiVectorExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiVectorExtraData_ms_RTTI, "NiVectorExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af0220
