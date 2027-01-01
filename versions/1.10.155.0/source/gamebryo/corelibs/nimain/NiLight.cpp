#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x141bb57c0
// NiLight::CopyMembers   nilight.cpp:65
namespace f4m_141bb57d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

struct Object2
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

void NiAVObject_CopyMembers(void*, void*);

void NiLight_CopyMembers(Object* apArg1, Object2* apArg2)
{
    NiAVObject_CopyMembers(apArg1, apArg2);
    apArg2->m144 = apArg1->m144;
    apArg2->m120 = apArg1->m120;
    apArg2->m124 = apArg1->m124;
    apArg2->m128 = apArg1->m128;
    apArg2->m12c = apArg1->m12c;
    apArg2->m130 = apArg1->m130;
    apArg2->m134 = apArg1->m134;
    apArg2->m138 = apArg1->m138;
    apArg2->m13c = apArg1->m13c;
    apArg2->m140 = apArg1->m140;
    float value = apArg1->m15c;
    apArg2->m150 = apArg1->m150;
    apArg2->m154 = apArg1->m154;
    apArg2->m158 = apArg1->m158;
    (&apArg2->m15c)[0] = value;
}
}   // namespace f4m_141bb57d0

// @f4 0x141bb58a0
// NiLight::LoadBinary   nilight.cpp:80
namespace f4m_141bb58b0 {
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

// src: modding community (NiColor: three floats, streamed by its own LoadBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void NiAVObject_LoadBinary(NiLightStreamView* light, PairStream& stream);   // NiAVObject::LoadBinary
void NiColor_LoadBinary(NiLightColor* color, PairStream& stream);      // NiColor::LoadBinary

// src: RTTI (slot 27 of NiLight's vtable) and Gamebryo (NiLight::LoadBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void LoadBinary(NiLightStreamView* light, PairStream& stream)
{
    NiAVObject_LoadBinary(light, stream);
    PairLoadBinary(stream, light->dimmer);
    NiColor_LoadBinary(&light->ambient, stream);
    NiColor_LoadBinary(&light->diffuse, stream);
    NiColor_LoadBinary(&light->specular, stream);
}
}   // namespace f4m_141bb58b0

// @f4 0x141bb5920
// NiLight::LinkObject   nilight.cpp:91
namespace f4m_141bb5930 {
void NiAVObject_LinkObject();

void NiLight_LinkObject(void)
{
    NiAVObject_LinkObject();
    return;
}
}   // namespace f4m_141bb5930

// @f4 0x141bb5930
// NiLight::RegisterStreamables   nilight.cpp:99
namespace f4m_141bb5940 {
void NiAVObject_RegisterStreamables();

void NiLight_RegisterStreamables(void)
{
    NiAVObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141bb5940

// @f4 0x141bb5940
// NiLight::SaveBinary   nilight.cpp:107
namespace f4m_141bb5950 {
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

// src: modding community (NiColor: three floats, streamed by its own SaveBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void NiAVObject_SaveBinary(NiLightStreamView* light, PairStream& stream);   // NiAVObject::SaveBinary
void NiColor_SaveBinary(const NiLightColor* color, PairStream& stream);      // NiColor::SaveBinary

// src: RTTI (slot 30 of NiLight's vtable) and Gamebryo (NiLight::SaveBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void SaveBinary(NiLightStreamView* light, PairStream& stream)
{
    NiAVObject_SaveBinary(light, stream);
    PairSaveBinary(stream, light->dimmer);
    NiColor_SaveBinary(&light->ambient, stream);
    NiColor_SaveBinary(&light->diffuse, stream);
    NiColor_SaveBinary(&light->specular, stream);
}
}   // namespace f4m_141bb5950

// @f4 0x141bb5ad0
// NiLight::NiLight   nilight.cpp:30
namespace f4m_141bb5ae0 {
class NiAVObject {
protected:
    NiAVObject();
    virtual ~NiAVObject();
    char avData[0x118];
};

struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

class NiLight : public NiAVObject {
public:
    NiLight();
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
    __declspec(align(16)) NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x141bb5ae0
NiLight::NiLight()
{
    m_pvRendererData = 0;
    m_fDimmer = 1.0f;
    m_kAmb.r = 1.0f;
    m_kAmb.g = 1.0f;
    m_kAmb.b = 1.0f;
    m_kDiff.r = 1.0f;
    m_kDiff.g = 1.0f;
    m_kDiff.b = 1.0f;
    m_kSpec.r = 1.0f;
    m_kSpec.g = 1.0f;
    m_kSpec.b = 1.0f;
    ModelBound.center = NiPoint3_ZERO;
    ModelBound.radius = -1.0f;
}
}   // namespace f4m_141bb5ae0

// @f4 0x141bb5c00
// NiLight::~NiLight   nilight.cpp:55
namespace f4m_141bb5c10 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142e168e8;
extern "C" void NiAVObject_dtor(Obj*);
void NiLight_dtor(Obj* self) { self->m_value = &DAT_142e168e8; NiAVObject_dtor(self); }
}   // namespace f4m_141bb5c10

// @f4 0x141bb5e20
// NiLight::IsLight   nilight.cpp:165
namespace f4m_141bb5e30 {
class NiPointLight;

NiPointLight* NiLight_IsLight(NiPointLight* self)
{
    return self;
}
}   // namespace f4m_141bb5e30

// @f4 0x141bb5e30
// <lambda_fde513930c6eba31c5ed4e16af1270b1>::<lambda_fde513930c6eba31c5ed4e16af1270b1>   bsqueuedresourcecollection.h:216
namespace f4m_141bb5e40 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_fde51393_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141bb5e40

// @f4 0x141bb5e40
// <lambda_fde513930c6eba31c5ed4e16af1270b1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141bb5e50 {
extern void* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* self, void* target, uint32_t key);

// Forwards the key and the target pointer to BSResource_Streamer_RescheduleEntry when the target is set.
bool lambda_fde51393_op_call(uint32_t* key, void** target) {
    if (*target) {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, *target, *key);
    }
    return false;
}
}   // namespace f4m_141bb5e50

// @f4 0x141bb5ed0
// <lambda_515eba8c1bd2fe7187e1801c8fcdc567>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141bb5ee0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_515eba8c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141bb5ee0

// @f4 0x141bb5ef0
// <lambda_515eba8c1bd2fe7187e1801c8fcdc567>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141bb5f00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_515eba8c(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141bb5f00

// @f4 0x141bb5f20
// NiLight::`scalar deleting destructor'
namespace f4m_141bb5f30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e168e8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiAVObject_dtor(Object*, int);

void* NiLight_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e168e8;
    NiAVObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb5f30

// @f4 0x141bb5f80
// NiLight::GetRTTI   nilight.h:27
namespace f4m_141bb5f90 {
struct NiRTTI;
extern const NiRTTI NiLight_ms_RTTI;

class NiLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLight::GetRTTI() const
{
    return &NiLight_ms_RTTI;
}
}   // namespace f4m_141bb5f90

// @f4 0x142aef230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aef240 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aef240

// @f4 0x142aef240
// `dynamic initializer for 'NiLight::ms_RTTI''   nilight.cpp:26
namespace f4m_142aef250 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLight_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLight type by name.  src: STRING "NiLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLight_ms_RTTI, "NiLight", &NiAVObject_ms_RTTI);
}
}   // namespace f4m_142aef250

// @f4 0x142bfe070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfe080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfe080
