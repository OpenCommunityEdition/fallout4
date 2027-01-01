#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141bd1340
// NiFloatExtraData::CopyMembers   nifloatextradata.cpp:29
namespace f4m_141bd1350 {
extern "C" {
    void NiExtraData_CopyMembers(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void NiFloatExtraData_CopyMembers(TargetObject* self, SourceObject* source) {
    NiExtraData_CopyMembers(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}
}   // namespace f4m_141bd1350

// @f4 0x141bd1370
// NiFloatExtraData::LoadBinary   nifloatextradata.cpp:42
namespace f4m_141bd1380 {
// Reads float extra data: its base data, then its float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void NiFloatExtraData_LoadBinary(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::NiFloatExtraData_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.istr->Read(&floatData, sizeof(floatData));
}
}   // namespace f4m_141bd1380

// @f4 0x141bd13c0
// NiFloatExtraData::LinkObject   nifloatextradata.cpp:48
namespace f4m_141bd13d0 {
void NiExtraData_LinkObject();

void NiFloatExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd13d0

// @f4 0x141bd13d0
// NiFloatExtraData::RegisterStreamables   nifloatextradata.cpp:53
namespace f4m_141bd13e0 {
void NiExtraData_RegisterStreamables();

void NiFloatExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd13e0

// @f4 0x141bd13e0
// NiFloatExtraData::SaveBinary   nifloatextradata.cpp:58
namespace f4m_141bd13f0 {
// Writes float extra data: its base data, then its float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); SaveBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void NiFloatExtraData_SaveBinary(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::NiFloatExtraData_SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.ostr->Write(&floatData, sizeof(floatData));
}
}   // namespace f4m_141bd13f0

// @f4 0x141bd1510
// NiFloatExtraData::NiFloatExtraData   nifloatextradata.inl:18
namespace f4m_141bd1520 {
// The constructor of NiFloatExtraData: builds the base part, sets its own vtable and clears the 32-bit value at +0x18.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b965e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141bd1520 {
public:
    Base_141bd1520() { NiExtraData_ctor(); }
    virtual ~Base_141bd1520();

    void NiExtraData_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// src: RTTI
class NiFloatExtraData : public Base_141bd1520 {
public:
    NiFloatExtraData();
    virtual ~NiFloatExtraData();

    uint32_t value;  // 18
};

NiFloatExtraData::NiFloatExtraData() : value(0)
{
}
}   // namespace f4m_141bd1520

// @f4 0x141bd1550
// NiFloatExtraData::`scalar deleting destructor'
namespace f4m_141bd1560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiFloatExtraData, vtable slot 0 is its scalar deleting destructor)
class NiFloatExtraData
{
public:
	virtual ~NiFloatExtraData() { NiExtraData_dtor(this); }

	void* NiFloatExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* NiFloatExtraData::NiFloatExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiFloatExtraData::~NiFloatExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd1560

// @f4 0x141bd15b0
// NiFloatExtraData::GetRTTI   nifloatextradata.h:23
namespace f4m_141bd15c0 {
struct NiRTTI;
extern const NiRTTI NiFloatExtraData_ms_RTTI;

class NiFloatExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraData::GetRTTI() const
{
    return &NiFloatExtraData_ms_RTTI;
}
}   // namespace f4m_141bd15c0

// @f4 0x142aefef0
// `dynamic initializer for 'NiFloatExtraData::ms_RTTI''   nifloatextradata.cpp:19
namespace f4m_142aeff00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraData type by name.  src: STRING "NiFloatExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraData_ms_RTTI, "NiFloatExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aeff00
