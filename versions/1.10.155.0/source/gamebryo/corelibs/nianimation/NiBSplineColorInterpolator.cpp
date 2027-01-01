#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c36400
// NiBSplineColorInterpolator::CopyMembers   nibsplinecolorinterpolator.cpp:147
namespace f4m_141c36410 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineColorInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	unsigned int v0 = apThis->u40;
	apArg1->u40 = v0;
}
}   // namespace f4m_141c36410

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

// @f4 0x141c364a0
// NiBSplineColorInterpolator::LinkObject   nibsplinecolorinterpolator.cpp:170
namespace f4m_141c364b0 {
void NiBSplineInterpolator_LinkObject();

void NiBSplineColorInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c364b0

// @f4 0x141c364b0
// NiBSplineColorInterpolator::RegisterStreamables   nibsplinecolorinterpolator.cpp:175
namespace f4m_141c364c0 {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c364c0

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

// @f4 0x141c36650
// NiBSplineColorInterpolator::NiBSplineColorInterpolator   nibsplinecolorinterpolator.cpp:27
namespace f4m_141c36660 {
extern uint8_t DAT_142e20a08[];
void NiBSplineInterpolator_ctor(uint64_t, uint64_t, uint64_t);

uint64_t *
NiBSplineColorInterpolator_ctor(uint64_t *argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)

{
  NiBSplineInterpolator_ctor((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument4));
  *argument1 = (uint64_t)DAT_142e20a08;
  argument1[6] = 0;
  argument1[7] = 0;
  *(uint32_t *)(argument1 + 8) = argument3;
  return argument1;
}
}   // namespace f4m_141c36660

// @f4 0x141c366a0
// NiBSplineColorInterpolator::NiBSplineColorInterpolator   nibsplinecolorinterpolator.cpp:34
namespace f4m_141c366b0 {
// Constructor of NiBSplineColorInterpolator from a default color: no spline data or basis yet, the default value
// copied, and the control-point handle invalid.  src: RTTI (class and vtable name)

struct NiColorA
{
	float r;  // 00
	float g;  // 04
	float b;  // 08
	float a;  // 0C
};

class __declspec(novtable) NiBSplineInterpolator
{
public:
	// The NiBSplineInterpolator constructor (data, basis data), by placeholder.
	NiBSplineInterpolator(void* a_data, void* a_basisData) { NiBSplineInterpolator_ctor(a_data, a_basisData); }

	virtual void Unk00();

	void NiBSplineInterpolator_ctor(void* a_data, void* a_basisData);

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator  // src: RTTI
{
public:
	NiBSplineColorInterpolator(const NiColorA& a_defaultValue);

	virtual void Unk00();

	NiColorA defaultValue;     // 30
	uint32_t colorCPHandle;    // 40
};

NiBSplineColorInterpolator::NiBSplineColorInterpolator(const NiColorA& a_defaultValue) :
	NiBSplineInterpolator(0, 0),
	defaultValue(a_defaultValue),
	colorCPHandle(0xFFFF)
{
}
}   // namespace f4m_141c366b0

// @f4 0x141c367f0
// NiBSplineColorInterpolator::IsColorAValueSupported   nibsplinecolorinterpolator.cpp:38
namespace f4m_141c36800 {
class NiBSplineColorInterpolator;

bool NiBSplineColorInterpolator_IsColorAValueSupported(const NiBSplineColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c36800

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

// @f4 0x141c36850
// NiBSplineColorInterpolator::GetChannelCount   nibsplinecolorinterpolator.cpp:43
namespace f4m_141c36860 {
class NiBSplineColorInterpolator;

unsigned int NiBSplineColorInterpolator_GetChannelCount(const NiBSplineColorInterpolator*)
{
    return 1u;
}
}   // namespace f4m_141c36860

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

// @f4 0x141c368a0
// NiBSplineColorInterpolator::GetChannelPosed   nibsplinecolorinterpolator.cpp:78
namespace f4m_141c368b0 {
// The check slot at 0x1e8.  src: reasoned name
struct CheckVTable {
    void* unknown[0x3d];
    int32_t (*Test)(void* self, uint32_t value);  // 0x1e8
};

// The object carrying the check table.  src: reasoned name
struct CheckObject {
    CheckVTable* vtable;  // 0x00
};

// Tells whether the object reports no match for the zero id.
// src: reasoned name
bool CheckObject_IsEmpty(CheckObject* self, uint16_t id)
{
    for (uint16_t zero = 0; zero == id; ++zero)
        return self->vtable->Test(self, 0) == 0;

    return false;
}
}   // namespace f4m_141c368b0

// @f4 0x141c368e0
// NiBSplineColorInterpolator::GetControlHandle   nibsplinecolorinterpolator.cpp:117
namespace f4m_141c368f0 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t NiBSplineColorInterpolator_GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

uint32_t NiBSplineColorInterpolator::NiBSplineColorInterpolator_GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c368f0

// @f4 0x141c36900
// NiBSplineColorInterpolator::SetControlHandle   nibsplinecolorinterpolator.cpp:129
namespace f4m_141c36910 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    void NiBSplineColorInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c36910

// @f4 0x141c36920
// CreateNS_NiBSplineColorInterpolator::Create   nibsplinecolorinterpolator.cpp:158
namespace f4m_141c36930 {
void NiBSplineColorInterpolator_CreateObject();

void CreateNS_NiBSplineColorInterpolator_Create(void)
{
    NiBSplineColorInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c36930

// @f4 0x141c36930
// NiBSplineColorInterpolator::~NiBSplineColorInterpolator
namespace f4m_141c36940 {
void NiBSplineInterpolator_dtor();

void NiBSplineColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace f4m_141c36940

// @f4 0x141c36940
// NiPointer<NiBSplineData>::operator=   nismartpointer.h:155
namespace f4m_141c36950 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c36950

// @f4 0x141c369b0
// NiBSplineColorInterpolator::`scalar deleting destructor'
namespace f4m_141c369c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineColorInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c369c0

// @f4 0x141c36a20
// NiBSplineColorInterpolator::GetRTTI   nibsplinecolorinterpolator.h:27
namespace f4m_141c36a30 {
struct NiRTTI;
extern const NiRTTI NiBSplineColorInterpolator_ms_RTTI;

class NiBSplineColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineColorInterpolator::GetRTTI() const
{
    return &NiBSplineColorInterpolator_ms_RTTI;
}
}   // namespace f4m_141c36a30

// @f4 0x141c36a30
// NiPointer<NiBSplineData>::Release   nismartpointer.h:82
namespace f4m_141c36a40 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c36a40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c36a40 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_141c36a40* a_object);
};

void Object_141c36a40::NiPointer_Release(Inner_141c36a40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c36a40

// @f4 0x141c36a50
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.h:65
namespace f4m_141c36a60 {
void NiInterpolator_Update();

void NiBSplineColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c36a60

// @f4 0x141c36a60
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.h:66
namespace f4m_141c36a70 {
void NiInterpolator_Update_2();

void NiBSplineColorInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c36a70

// @f4 0x141c36a70
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.h:67
namespace f4m_141c36a80 {
void NiInterpolator_Update_3();

void NiBSplineColorInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c36a80

// @f4 0x141c36a80
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.h:68
namespace f4m_141c36a90 {
void NiInterpolator_Update_4();

void NiBSplineColorInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c36a90

// @f4 0x141c36a90
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.h:64
namespace f4m_141c36aa0 {
void NiInterpolator_Update_5();

void NiBSplineColorInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c36aa0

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
