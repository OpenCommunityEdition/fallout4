#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c38630
// NiBSplineFloatInterpolator::CopyMembers   nibsplinefloatinterpolator.cpp:144
namespace f4m_141c38640 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineFloatInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	unsigned int v0 = apThis->u34;
	apArg1->u34 = v0;
}
}   // namespace f4m_141c38640

// @f4 0x141c38670
// NiBSplineFloatInterpolator::LoadBinary   nibsplinefloatinterpolator.cpp:160
namespace f4m_141c38680 {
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

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void NiBSplineInterpolator_LoadBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void LoadBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    NiBSplineInterpolator_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
}
}   // namespace f4m_141c38680

// @f4 0x141c386e0
// NiBSplineFloatInterpolator::LinkObject   nibsplinefloatinterpolator.cpp:167
namespace f4m_141c386f0 {
void NiBSplineInterpolator_LinkObject();

void NiBSplineFloatInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c386f0

// @f4 0x141c386f0
// NiBSplineFloatInterpolator::RegisterStreamables   nibsplinefloatinterpolator.cpp:172
namespace f4m_141c38700 {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c38700

// @f4 0x141c38710
// NiBSplineFloatInterpolator::SaveBinary   nibsplinefloatinterpolator.cpp:181
namespace f4m_141c38720 {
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

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void NiBSplineInterpolator_SaveBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void SaveBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    NiBSplineInterpolator_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
}
}   // namespace f4m_141c38720

// @f4 0x141c387d0
// NiBSplineFloatInterpolator::CreateObject   nibsplinefloatinterpolator.cpp:156
namespace f4m_141c387e0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineFloatInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineFloatInterpolator();

private:
    NiBSplineFloatInterpolator()
        : NiBSplineInterpolator(nullptr, nullptr),
          m_fFloatValue(0.0f), m_kFloatCPHandle(0xffff) {}

    float m_fFloatValue;
    unsigned int m_kFloatCPHandle;
};

// src: PC_PDB_2019 0x141c387e0
NiObject* NiBSplineFloatInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineFloatInterpolator);
    NiBSplineFloatInterpolator* object = new NiBSplineFloatInterpolator;
    return object;
}
}   // namespace f4m_141c387e0

// @f4 0x141c38890
// NiBSplineFloatInterpolator::NiBSplineFloatInterpolator   nibsplinefloatinterpolator.cpp:27
namespace f4m_141c388a0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
};

extern void* DAT_142e21558[];
void NiBSplineInterpolator_ctor(Object*, unsigned __int64, unsigned __int64);

Object* NiBSplineFloatInterpolator_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3)
{
	NiBSplineInterpolator_ctor(apThis, auiArg1, auiArg3);
	apThis->u30 = 0;
	apThis->pVtable = DAT_142e21558;
	apThis->u34 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace f4m_141c388a0

// @f4 0x141c388d0
// NiBSplineFloatInterpolator::NiBSplineFloatInterpolator   nibsplinefloatinterpolator.cpp:34
namespace f4m_141c388e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned int u34;
};

extern void* DAT_142e21558[];
void NiBSplineInterpolator_ctor(Object*, unsigned int, unsigned int);

Object* NiBSplineFloatInterpolator_ctor_2(Object* apThis, float afArg1)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->u34 = 0xffff;
	apThis->f30 = afArg1;
	apThis->pVtable = DAT_142e21558;
	return apThis;
}
}   // namespace f4m_141c388e0

// @f4 0x141c389c0
// NiBSplineFloatInterpolator::IsFloatValueSupported   nibsplinefloatinterpolator.cpp:38
namespace f4m_141c389d0 {
class NiBSplineCompFloatInterpolator;

bool NiBSplineFloatInterpolator_IsFloatValueSupported(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c389d0

// @f4 0x141c389d0
// NiBSplineFloatInterpolator::SetPoseValue   nibsplinefloatinterpolator.cpp:105
namespace f4m_141c389e0 {
class Data_141c389e0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

struct Interpolator_141c389e0 {
    char unk00[0x20];
    Data_141c389e0* data;   // 20
    char unk28[8];
    float value;            // 30
    unsigned int cache;     // 34
};

// src: modding community (NiFloatInterpolator::SetPoseValue shape): stores the pose value and drops the key data. Name unknown.
void NiBSplineFloatInterpolator_SetPoseValue(Interpolator_141c389e0* interpolator, float value)
{
    interpolator->value = value;
    Data_141c389e0* data = interpolator->data;
    if (data) {
        interpolator->cache = 0xffff;
        interpolator->data = 0;
        if (_InterlockedDecrement(&data->refCount) == 0) {
            data->DeleteThis();
        }
    }
}
}   // namespace f4m_141c389e0

// @f4 0x141c38a10
// NiBSplineFloatInterpolator::GetChannelCount   nibsplinefloatinterpolator.cpp:43
namespace f4m_141c38a20 {
class NiBSplineCompFloatInterpolator;

unsigned int NiBSplineFloatInterpolator_GetChannelCount(const NiBSplineCompFloatInterpolator*)
{
    return 1u;
}
}   // namespace f4m_141c38a20

// @f4 0x141c38a20
// NiBSplineFloatInterpolator::GetDimension   nibsplinefloatinterpolator.cpp:88
namespace f4m_141c38a30 {
class NiBSplineCompFloatInterpolator
{
public:
    int NiBSplineFloatInterpolator_GetDimension(unsigned short value);
};

// Whether the supplied 16-bit value is zero.
int NiBSplineCompFloatInterpolator::NiBSplineFloatInterpolator_GetDimension(unsigned short value)
{
    unsigned short a = 0;
    unsigned short b = 0;
    return (a == b) && (b == value);
}
}   // namespace f4m_141c38a30

// @f4 0x141c38a40
// NiBSplineFloatInterpolator::GetDegree   nibsplinefloatinterpolator.cpp:97
namespace f4m_141c38a50 {
// Channel numbers of NiBSplineCompFloatInterpolator.
enum BSplineCompFloatInterpolatorChannel { FLOAT_CHANNEL };

// NiBSplineFloatInterpolator_GetDegree: NiBSplineCompFloatInterpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplineFloatInterpolator_GetDegree(void* self, uint16_t channel)
{
    if (FLOAT_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c38a50

// @f4 0x141c38a60
// NiBSplineFloatInterpolator::GetChannelPosed   nibsplinefloatinterpolator.cpp:75
namespace f4m_141c38a70 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual int unknown1e8(uint32_t value);
};

bool NiBSplineFloatInterpolator_GetChannelPosed(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace f4m_141c38a70

// @f4 0x141c38aa0
// NiBSplineFloatInterpolator::GetControlHandle   nibsplinefloatinterpolator.cpp:114
namespace f4m_141c38ab0 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    uint32_t NiBSplineFloatInterpolator_GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

uint32_t NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c38ab0

// @f4 0x141c38ac0
// NiBSplineFloatInterpolator::SetControlHandle   nibsplinefloatinterpolator.cpp:126
namespace f4m_141c38ad0 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    void NiBSplineFloatInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

void NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c38ad0

// @f4 0x141c38ae0
// CreateNS_NiBSplineFloatInterpolator::Create   nibsplinefloatinterpolator.cpp:156
namespace f4m_141c38af0 {
void NiBSplineFloatInterpolator_CreateObject();

void CreateNS_NiBSplineFloatInterpolator_Create(void)
{
    NiBSplineFloatInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c38af0

// @f4 0x141c38af0
// NiBSplineFloatInterpolator::`scalar deleting destructor'
namespace f4m_141c38b00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineFloatInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c38b00

// @f4 0x141c38b50
// NiBSplineFloatInterpolator::GetRTTI   nibsplinefloatinterpolator.h:24
namespace f4m_141c38b60 {
struct NiRTTI;
extern const NiRTTI NiBSplineFloatInterpolator_ms_RTTI;

class NiBSplineFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineFloatInterpolator::GetRTTI() const
{
    return &NiBSplineFloatInterpolator_ms_RTTI;
}
}   // namespace f4m_141c38b60

// @f4 0x141c38b60
// NiBSplineFloatInterpolator::Update   nibsplinefloatinterpolator.h:64
namespace f4m_141c38b70 {
void NiInterpolator_Update();

void NiBSplineFloatInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c38b70

// @f4 0x141c38b70
// NiBSplineFloatInterpolator::Update   nibsplinefloatinterpolator.h:63
namespace f4m_141c38b80 {
void NiInterpolator_Update_2();

void NiBSplineFloatInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c38b80

// @f4 0x141c38b80
// NiBSplineFloatInterpolator::Update   nibsplinefloatinterpolator.h:62
namespace f4m_141c38b90 {
void NiInterpolator_Update_3();

void NiBSplineFloatInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c38b90

// @f4 0x141c38b90
// NiBSplineFloatInterpolator::Update   nibsplinefloatinterpolator.h:65
namespace f4m_141c38ba0 {
void NiInterpolator_Update_4();

void NiBSplineFloatInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c38ba0

// @f4 0x141c38ba0
// NiBSplineFloatInterpolator::Update   nibsplinefloatinterpolator.h:61
namespace f4m_141c38bb0 {
void NiInterpolator_Update_5();

void NiBSplineFloatInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c38bb0

// @f4 0x142af16f0
// `dynamic initializer for 'NiBSplineFloatInterpolator::ms_RTTI''   nibsplinefloatinterpolator.cpp:20
namespace f4m_142af1700 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineFloatInterpolator type by name.  src: STRING "NiBSplineFloatInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineFloatInterpolator_ms_RTTI, "NiBSplineFloatInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1700
