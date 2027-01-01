#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x141bd0320
// NiBooleanExtraData::CopyMembers   nibooleanextradata.cpp:30
namespace f4m_141bd0330 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned char u18;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

void NiExtraData_CopyMembers();

void NiBooleanExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	unsigned char v0 = apThis->u18;
	apArg1->u18 = (unsigned char)v0;
}
}   // namespace f4m_141bd0330

// @f4 0x141bd0350
// NiBooleanExtraData::LoadBinary   nibooleanextradata.cpp:43
namespace f4m_141bd0360 {
// Reads boolean extra data: its base data, then its value, stored as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_LoadBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    uint8_t stored;
    stream.istr->Read(&stored, sizeof(stored));
    booleanData = stored != 0;
}
}   // namespace f4m_141bd0360

// @f4 0x141bd03a0
// NiBooleanExtraData::LinkObject   nibooleanextradata.cpp:51
namespace f4m_141bd03b0 {
void NiExtraData_LinkObject();

void NiBooleanExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd03b0

// @f4 0x141bd03b0
// NiBooleanExtraData::RegisterStreamables   nibooleanextradata.cpp:56
namespace f4m_141bd03c0 {
void NiExtraData_RegisterStreamables();

void NiBooleanExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd03c0

// @f4 0x141bd03c0
// NiBooleanExtraData::SaveBinary   nibooleanextradata.cpp:61
namespace f4m_141bd03d0 {
// Writes boolean extra data: its base data, then its value as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_SaveBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    uint8_t stored = booleanData;
    stream.ostr->Write(&stored, sizeof(stored));
}
}   // namespace f4m_141bd03d0

// @f4 0x141bd0410
// NiBooleanExtraData::IsEqual   nibooleanextradata.cpp:68
namespace f4m_141bd0420 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Boolean Data).
class NiBooleanExtraData : public NiExtraData
{
public:
    bool NiBooleanExtraData_IsEqual(NiObject* object);

    bool booleanData;   // 018
};

bool NiBooleanExtraData::NiBooleanExtraData_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    if (booleanData != static_cast<NiBooleanExtraData*>(object)->booleanData)
        return false;
    return true;
}
}   // namespace f4m_141bd0420

// @f4 0x141bd04f0
// NiBooleanExtraData::NiBooleanExtraData   nibooleanextradata.inl:18
namespace f4m_141bd0500 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned char uiValue;
};
extern void* DAT_142e19978[];
void NiExtraData_ctor(Object* apThis);

Object* NiBooleanExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = DAT_142e19978;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141bd0500

// @f4 0x141bd0530
// NiBooleanExtraData::`scalar deleting destructor'
namespace f4m_141bd0540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiBooleanExtraData, vtable slot 0 is its scalar deleting destructor)
class NiBooleanExtraData
{
public:
	virtual ~NiBooleanExtraData() { NiExtraData_dtor(this); }

	void* NiBooleanExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* NiBooleanExtraData::NiBooleanExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiBooleanExtraData::~NiBooleanExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd0540

// @f4 0x141bd0590
// NiBooleanExtraData::GetRTTI   nibooleanextradata.h:23
namespace f4m_141bd05a0 {
struct NiRTTI;
extern const NiRTTI NiBooleanExtraData_ms_RTTI;

class NiBooleanExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBooleanExtraData::GetRTTI() const
{
    return &NiBooleanExtraData_ms_RTTI;
}
}   // namespace f4m_141bd05a0

// @f4 0x142aefe40
// `dynamic initializer for 'NiBooleanExtraData::ms_RTTI''   nibooleanextradata.cpp:20
namespace f4m_142aefe50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBooleanExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBooleanExtraData_ms_RTTI, "NiBooleanExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefe50
