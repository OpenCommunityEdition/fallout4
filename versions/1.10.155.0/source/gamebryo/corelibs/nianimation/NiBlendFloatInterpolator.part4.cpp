#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c251d0
// NiBlendFloatInterpolator::LoadBinary   niblendfloatinterpolator.cpp:158
namespace f4m_141c251e0 {
// Reads a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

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

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void NiBlendInterpolator_LoadBinary(NiStream& stream);   // NiBlendInterpolator::LoadBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void NiBlendFloatInterpolator_LoadBinary(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::NiBlendFloatInterpolator_LoadBinary(NiStream& stream)
{
    NiBlendInterpolator::NiBlendInterpolator_LoadBinary(stream);
    stream.istr->Read(&value, sizeof(value));
}
}   // namespace f4m_141c251e0

// @f4 0x141c25240
// NiBlendFloatInterpolator::SaveBinary   niblendfloatinterpolator.cpp:175
namespace f4m_141c25250 {
// Writes a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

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

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void NiBlendInterpolator_SaveBinary(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void NiBlendFloatInterpolator_SaveBinary(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::NiBlendFloatInterpolator_SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::NiBlendInterpolator_SaveBinary(stream);
    stream.ostr->Write(&value, sizeof(value));
}
}   // namespace f4m_141c25250

// @f4 0x142af0c00
// `dynamic initializer for 'NiBlendFloatInterpolator::ms_RTTI''   niblendfloatinterpolator.cpp:21
namespace f4m_142af0c10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendFloatInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendFloatInterpolator type by name.  src: STRING "NiBlendFloatInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendFloatInterpolator_ms_RTTI, "NiBlendFloatInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0c10
