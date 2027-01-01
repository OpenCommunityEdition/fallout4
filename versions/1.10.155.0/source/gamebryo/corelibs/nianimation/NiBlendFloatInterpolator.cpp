#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c251a0
// NiBlendFloatInterpolator::CopyMembers   niblendfloatinterpolator.cpp:145
namespace f4m_141c251b0 {
// The helper initializes the destination object before its slot is copied.  src: reasoned name from call graph
extern "C" void NiBlendInterpolator_CopyMembers(void* destination, void* source);

// Both arguments point at objects carrying a 32-bit slot at offset 0x48.
struct SlotHolder {
    char before[0x48];
    int slot;
};

// Copies the slot from the source object into the destination object.
int NiBlendFloatInterpolator_CopyMembers(SlotHolder* source, SlotHolder* destination) {
    NiBlendInterpolator_CopyMembers(source, destination);
    int value = source->slot;
    destination->slot = value;
    return value;
}
}   // namespace f4m_141c251b0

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

// @f4 0x141c25220
// NiBlendFloatInterpolator::LinkObject   niblendfloatinterpolator.cpp:165
namespace f4m_141c25230 {
void NiBlendInterpolator_LinkObject();

void NiBlendFloatInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c25230

// @f4 0x141c25230
// NiBlendFloatInterpolator::RegisterStreamables   niblendfloatinterpolator.cpp:170
namespace f4m_141c25240 {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendFloatInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c25240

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

// @f4 0x141c25390
// NiBlendFloatInterpolator::NiBlendFloatInterpolator   niblendfloatinterpolator.cpp:28
namespace f4m_141c253a0 {
uint64_t NiBlendInterpolator_ctor();

extern unsigned char DAT_142e1e388[];
extern float NiInterpolator_INVALID_FLOAT;

uint64_t NiBlendFloatInterpolator_ctor(uint64_t arg1)
{
    NiBlendInterpolator_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1e388);
    const float value3 = NiInterpolator_INVALID_FLOAT;
    *reinterpret_cast<float*>(arg1 + 0x48) = value3;
    return arg1;
}
}   // namespace f4m_141c253a0

// @f4 0x141c253d0
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.cpp:116
namespace f4m_141c253e0 {
class NiObjectNET;

// src: RTTI (.?AVNiBlendFloatInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendFloatInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendFloatInterpolator_StoreSingleValue(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendFloatInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendFloatInterpolator_BlendValues(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 44, overridden by NiBlendFloatInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendFloatInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendFloatInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c253e0

// @f4 0x141c25450
// NiBlendFloatInterpolator::IsFloatValueSupported   niblendfloatinterpolator.cpp:37
namespace f4m_141c25460 {
class NiBlendFloatInterpolator;

bool NiBlendFloatInterpolator_IsFloatValueSupported(const NiBlendFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c25460

// @f4 0x141c25460
// NiBlendFloatInterpolator::NiBlendFloatInterpolator   niblendfloatinterpolator.cpp:33
namespace f4m_141c25470 {
uint64_t NiBlendInterpolator_ctor_2();

extern unsigned char DAT_142e1e388[];
extern float NiInterpolator_INVALID_FLOAT;

uint64_t NiBlendFloatInterpolator_ctor_2(uint64_t arg1)
{
    NiBlendInterpolator_ctor_2();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1e388);
    const float value3 = NiInterpolator_INVALID_FLOAT;
    *reinterpret_cast<float*>(arg1 + 0x48) = value3;
    return arg1;
}
}   // namespace f4m_141c25470

// @f4 0x141c254a0
// NiBlendFloatInterpolator::InterpolatorIsCorrectType   niblendfloatinterpolator.cpp:43
namespace f4m_141c254b0 {
// NiBlendFloatInterpolator_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c254b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c254b0 {
    uint64_t unk00;  // 00

    void NiBlendFloatInterpolator_InterpolatorIsCorrectType(Inner_141c254b0* a_object);
};

void Object_141c254b0::NiBlendFloatInterpolator_InterpolatorIsCorrectType(Inner_141c254b0* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c254b0

// @f4 0x141c256c0
// CreateNS_NiBlendFloatInterpolator::Create   niblendfloatinterpolator.cpp:155
namespace f4m_141c256d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendFloatInterpolator_CreateObject();

void CreateNS_NiBlendFloatInterpolator_Create(void)
{
    NiBlendFloatInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c256d0

// @f4 0x141c256e0
// NiBlendFloatInterpolator::`scalar deleting destructor'
namespace f4m_141c256f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendFloatInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c256f0

// @f4 0x141c25740
// NiBlendFloatInterpolator::GetRTTI   niblendfloatinterpolator.h:24
namespace f4m_141c25750 {
struct NiRTTI;
extern const NiRTTI NiBlendFloatInterpolator_ms_RTTI;

class NiBlendFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendFloatInterpolator::GetRTTI() const
{
    return &NiBlendFloatInterpolator_ms_RTTI;
}
}   // namespace f4m_141c25750

// @f4 0x141c25750
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.h:43
namespace f4m_141c25760 {
void NiInterpolator_Update();

void NiBlendFloatInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c25760

// @f4 0x141c25760
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.h:42
namespace f4m_141c25770 {
void NiInterpolator_Update_2();

void NiBlendFloatInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c25770

// @f4 0x141c25770
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.h:44
namespace f4m_141c25780 {
void NiInterpolator_Update_3();

void NiBlendFloatInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c25780

// @f4 0x141c25780
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.h:41
namespace f4m_141c25790 {
void NiInterpolator_Update_4();

void NiBlendFloatInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c25790

// @f4 0x141c25790
// NiBlendFloatInterpolator::Update   niblendfloatinterpolator.h:40
namespace f4m_141c257a0 {
void NiInterpolator_Update_5();

void NiBlendFloatInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c257a0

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
