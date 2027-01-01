#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c36450
// NiBSplineColorInterpolator::LoadBinary   nibsplinecolorinterpolator.cpp:162
namespace f4m_141c36460 {
// Reads a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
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

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void NiBSplineInterpolator_LoadBinary(NiStream& stream);   // NiBSplineInterpolator::LoadBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_LoadBinary(NiStream& stream);   // reads the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::NiBSplineInterpolator_LoadBinary(stream);
    value.NiColorA_LoadBinary(stream);
    stream.istr->Read(&handle, sizeof(handle));
}
}   // namespace f4m_141c36460

// @f4 0x141c364d0
// NiBSplineColorInterpolator::SaveBinary   nibsplinecolorinterpolator.cpp:184
namespace f4m_141c364e0 {
// Writes a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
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

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void NiBSplineInterpolator_SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::NiBSplineInterpolator_SaveBinary(stream);
    value.NiColorA_SaveBinary(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace f4m_141c364e0

// @f4 0x141c36800
// NiBSplineColorInterpolator::SetPoseValue   nibsplinecolorinterpolator.cpp:108
namespace f4m_141c36810 {
// Reference-counted object: the count at +0x08, DeleteThis in vtable slot 1.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Four 32-bit values copied as a block.
struct Rect141c36810 {
    float left;
    float right;
    float top;
    float bottom;
};

// Stand-in: a cached object at +0x20, a rectangle at +0x30 and an index at +0x40.
struct Stand141c36810 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* object;
    void* unk28;
    Rect141c36810 rect;
    uint32_t index;

    void NiBSplineColorInterpolator_SetPoseValue(const Rect141c36810& value);
};

void Stand141c36810::NiBSplineColorInterpolator_SetPoseValue(const Rect141c36810& value)
{
    rect.left = value.left;
    rect.right = value.right;
    rect.top = value.top;
    rect.bottom = value.bottom;
    NiRefObject* current = object;
    if (current) {
        index = 0xFFFF;
        object = 0;
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis();
    }
}
}   // namespace f4m_141c36810

// @f4 0x141c36860
// NiBSplineColorInterpolator::GetDimension   nibsplinecolorinterpolator.cpp:91
namespace f4m_141c36870 {
// The number of values in a key on a channel: 4 for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t NiBSplineColorInterpolator_GetDimension(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::NiBSplineColorInterpolator_GetDimension(uint16_t channel) const
{
    if (0 == channel)
        return 4;
    return 0;
}
}   // namespace f4m_141c36870

// @f4 0x141c36880
// NiBSplineColorInterpolator::GetDegree   nibsplinecolorinterpolator.cpp:100
namespace f4m_141c36890 {
// The curve degree on a channel: cubic (3) for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t NiBSplineColorInterpolator_GetDegree(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::NiBSplineColorInterpolator_GetDegree(uint16_t channel) const
{
    if (0 == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c36890

// @f4 0x142af1600
// `dynamic initializer for 'NiBSplineColorInterpolator::ms_RTTI''   nibsplinecolorinterpolator.cpp:20
namespace f4m_142af1610 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineColorInterpolator type by name.  src: STRING "NiBSplineColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineColorInterpolator_ms_RTTI, "NiBSplineColorInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1610
