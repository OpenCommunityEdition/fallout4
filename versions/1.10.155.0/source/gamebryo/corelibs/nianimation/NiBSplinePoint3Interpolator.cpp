#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c38cb0
// NiBSplinePoint3Interpolator::CopyMembers   nibsplinepoint3interpolator.cpp:147
namespace f4m_141c38cc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplinePoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_141c38cc0

// @f4 0x141c38cf0
// NiBSplinePoint3Interpolator::LoadBinary   nibsplinepoint3interpolator.cpp:163
namespace f4m_141c38d00 {
// NiBSplinePoint3Interpolator, virtual function slot 27.  src: RTTI (owner field)
// Helpers are bound to their addresses in the shared symbol map.
void NiBSplineInterpolator_LoadBinary(void* a1, void* a2);
void NiPoint3_LoadBinary(void* a1, void* a2);

// The spline basis object stored on a data source at +0x398.  src: RTTI + executable offsets
struct BSplineBasis {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual size_t AccumulateControlPoints(float* out, int count) = 0; // vtable +0x28
    size_t m_accumulated; // +8
};

// The data object handed to the interpolator.  src: executable offsets
struct SplineDataSource {
    char _pad[0x398];
    BSplineBasis* basis; // +0x398
};

// The point-3 spline interpolator.  src: RTTI (owner)
struct NiBSplinePoint3Interpolator {
    char _base[0x30];
    char _controlPoints[0x0c]; // +0x30
    float m_value;             // +0x3c
};

void NiBSplinePoint3Interpolator__Update(NiBSplinePoint3Interpolator* self, SplineDataSource* data)
{
    NiBSplineInterpolator_LoadBinary(self, data);
    NiPoint3_LoadBinary(self->_controlPoints, data);

    BSplineBasis* basis = data->basis;
    basis->m_accumulated += basis->AccumulateControlPoints(&self->m_value, 4);
}
}   // namespace f4m_141c38d00

// @f4 0x141c38d40
// NiBSplinePoint3Interpolator::LinkObject   nibsplinepoint3interpolator.cpp:171
namespace f4m_141c38d50 {
void NiBSplineInterpolator_LinkObject();

void NiBSplinePoint3Interpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c38d50

// @f4 0x141c38d50
// NiBSplinePoint3Interpolator::RegisterStreamables   nibsplinepoint3interpolator.cpp:176
namespace f4m_141c38d60 {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplinePoint3Interpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c38d60

// @f4 0x141c38d70
// NiBSplinePoint3Interpolator::SaveBinary   nibsplinepoint3interpolator.cpp:185
namespace f4m_141c38d80 {
// Writes a point B-spline interpolator: its base class's data, its constant value, then its control-point
// handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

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
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void NiBSplineInterpolator_SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void NiPoint3_SaveBinary(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    void NiBSplinePoint3Interpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

void NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::NiBSplineInterpolator_SaveBinary(stream);
    value.NiPoint3_SaveBinary(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace f4m_141c38d80

// @f4 0x141c38e30
// NiBSplinePoint3Interpolator::CreateObject   nibsplinepoint3interpolator.cpp:159
namespace f4m_141c38e40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = DAT_1438cce00;
        if (fence != 2)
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
    kBSplinePoint3Interpolator = 0x74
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

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiBSplinePoint3Interpolator()
        : NiBSplineInterpolator(nullptr, nullptr), m_kPoint3CPHandle(0xffff), m_kPoint3Value() {}

    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

// src: PC_PDB_2019 0x141c38e40
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplinePoint3Interpolator);
    NiBSplinePoint3Interpolator* object = new NiBSplinePoint3Interpolator;
    return object;
}
}   // namespace f4m_141c38e40

// @f4 0x141c38ef0
// NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator   nibsplinepoint3interpolator.cpp:27
namespace f4m_141c38f00 {
extern void* DAT_142e21798[]; // ??_7NiBSplinePoint3Interpolator@@6B@

struct NiBSplinePoint3Interpolator;
void NiBSplineInterpolator_ctor(NiBSplinePoint3Interpolator* object, void* data, void* basis); // base constructor

// src: RTTI
struct NiBSplinePoint3Interpolator
{
    NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator_ctor(void* data, uint32_t handle, void* basis); // constructor

    void**   vtable; // 0x00
    uint8_t  unk08[0x28];
#pragma pack(push, 4)
    struct Cache
    {
        void Clear()
        {
            unk00 = NULL;
            unk08 = 0;
        }
        void*    unk00; // 0x30
        uint32_t unk08; // 0x38
    } cache;
#pragma pack(pop)
    uint32_t handle; // 0x3c
};

NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_ctor(void* data, uint32_t h, void* basis)
{
    NiBSplineInterpolator_ctor(this, data, basis);
    vtable = DAT_142e21798;
    cache.Clear();
    handle = h;
    return this;
}
}   // namespace f4m_141c38f00

// @f4 0x141c38f40
// NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator   nibsplinepoint3interpolator.cpp:34
namespace f4m_141c38f50 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_142e21798[];
void NiBSplineInterpolator_ctor(Object*, unsigned int, unsigned int);

Object* NiBSplinePoint3Interpolator_ctor_2(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->pVtable = DAT_142e21798;
	apThis->u30 = apArg1->u0;
	apThis->u34 = apArg1->u4;
	apThis->u38 = apArg1->u8;
	apThis->u3c = 0xffff;
	return apThis;
}
}   // namespace f4m_141c38f50

// @f4 0x141c39070
// NiBSplinePoint3Interpolator::IsPoint3ValueSupported   nibsplinepoint3interpolator.cpp:38
namespace f4m_141c39080 {
class NiBSplineCompPoint3Interpolator;

bool NiBSplinePoint3Interpolator_IsPoint3ValueSupported(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c39080

// @f4 0x141c39080
// NiBSplinePoint3Interpolator::SetPoseValue   nibsplinepoint3interpolator.cpp:107
namespace f4m_141c39090 {
struct Vec3_141c39090 { float x, y, z; };

class Refd_141c39090
{
public:
    virtual void Dummy() {}
    virtual void Destroy() {}

    volatile long refCount;
};

struct Holder_141c39090
{
    char pad[0x20];
    Refd_141c39090* object;
    uint64_t pad2;
    Vec3_141c39090 pos;
    uint32_t index;

    void NiBSplinePoint3Interpolator_SetPoseValue(const Vec3_141c39090* p);
};

void Holder_141c39090::NiBSplinePoint3Interpolator_SetPoseValue(const Vec3_141c39090* p)
{
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    Refd_141c39090* o = object;
    if (o) {
        index = 0xffff;
        object = 0;
        if (_InterlockedDecrement((long*)&o->refCount) == 0)
            o->Destroy();
    }
}
}   // namespace f4m_141c39090

// @f4 0x141c390d0
// NiBSplinePoint3Interpolator::GetChannelCount   nibsplinepoint3interpolator.cpp:43
namespace f4m_141c390e0 {
class NiBSplineCompPoint3Interpolator;

unsigned int NiBSplinePoint3Interpolator_GetChannelCount(const NiBSplineCompPoint3Interpolator*)
{
    return 1u;
}
}   // namespace f4m_141c390e0

// @f4 0x141c390e0
// NiBSplinePoint3Interpolator::GetDimension   nibsplinepoint3interpolator.cpp:90
namespace f4m_141c390f0 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDimension: NiBSplineCompPoint3Interpolator, virtual function slot 62; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDimension(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c390f0

// @f4 0x141c39100
// NiBSplinePoint3Interpolator::GetDegree   nibsplinepoint3interpolator.cpp:99
namespace f4m_141c39110 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDegree: NiBSplineCompPoint3Interpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDegree(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c39110

// @f4 0x141c39120
// NiBSplinePoint3Interpolator::GetChannelPosed   nibsplinepoint3interpolator.cpp:77
namespace f4m_141c39130 {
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

bool NiBSplinePoint3Interpolator_GetChannelPosed(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace f4m_141c39130

// @f4 0x141c39160
// NiBSplinePoint3Interpolator::GetControlHandle   nibsplinepoint3interpolator.cpp:116
namespace f4m_141c39170 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    uint32_t NiBSplinePoint3Interpolator_GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

uint32_t NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c39170

// @f4 0x141c39180
// NiBSplinePoint3Interpolator::SetControlHandle   nibsplinepoint3interpolator.cpp:129
namespace f4m_141c39190 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    void NiBSplinePoint3Interpolator_SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

void NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c39190

// @f4 0x141c391a0
// CreateNS_NiBSplinePoint3Interpolator::Create   nibsplinepoint3interpolator.cpp:159
namespace f4m_141c391b0 {
void NiBSplinePoint3Interpolator_CreateObject();

void CreateNS_NiBSplinePoint3Interpolator_Create(void)
{
    NiBSplinePoint3Interpolator_CreateObject();
    return;
}
}   // namespace f4m_141c391b0

// @f4 0x141c391b0
// NiBSplinePoint3Interpolator::`scalar deleting destructor'
namespace f4m_141c391c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplinePoint3Interpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c391c0

// @f4 0x141c39210
// NiBSplinePoint3Interpolator::GetRTTI   nibsplinepoint3interpolator.h:27
namespace f4m_141c39220 {
struct NiRTTI;
extern const NiRTTI NiBSplinePoint3Interpolator_ms_RTTI;

class NiBSplinePoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplinePoint3Interpolator::GetRTTI() const
{
    return &NiBSplinePoint3Interpolator_ms_RTTI;
}
}   // namespace f4m_141c39220

// @f4 0x141c39220
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.h:66
namespace f4m_141c39230 {
void NiInterpolator_Update();

void NiBSplinePoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c39230

// @f4 0x141c39230
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.h:67
namespace f4m_141c39240 {
void NiInterpolator_Update_2();

void NiBSplinePoint3Interpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c39240

// @f4 0x141c39240
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.h:65
namespace f4m_141c39250 {
void NiInterpolator_Update_3();

void NiBSplinePoint3Interpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c39250

// @f4 0x141c39250
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.h:68
namespace f4m_141c39260 {
void NiInterpolator_Update_4();

void NiBSplinePoint3Interpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c39260

// @f4 0x141c39260
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.h:64
namespace f4m_141c39270 {
void NiInterpolator_Update_5();

void NiBSplinePoint3Interpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c39270

// @f4 0x142af1710
// `dynamic initializer for 'NiBSplinePoint3Interpolator::ms_RTTI''   nibsplinepoint3interpolator.cpp:20
namespace f4m_142af1720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplinePoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplinePoint3Interpolator type by name.  src: STRING "NiBSplinePoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplinePoint3Interpolator_ms_RTTI, "NiBSplinePoint3Interpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1720
