#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c31360
// NiBlendBoolInterpolator::CopyMembers   niblendboolinterpolator.cpp:159
namespace f4m_141c31370 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned char u48;
};

struct Arg1
{
	char pad00[0x48];
	unsigned char u48;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendBoolInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBlendInterpolator_CopyMembers();
	unsigned char v0 = apThis->u48;
	apArg1->u48 = (unsigned char)v0;
}
}   // namespace f4m_141c31370

// @f4 0x141c31390
// NiBlendBoolInterpolator::LoadBinary   niblendboolinterpolator.cpp:172
namespace f4m_141c313a0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void NiBlendBoolInterpolator_LoadBinary(File* file);
};

void NiBlendInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBlendBoolInterpolator_LoadBinary(File* file)
{
    NiBlendInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace f4m_141c313a0

// @f4 0x141c31400
// NiBlendBoolInterpolator::SaveBinary   niblendboolinterpolator.cpp:189
namespace f4m_141c31410 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void NiBlendBoolInterpolator_SaveBinary(File* file);
};

void NiBlendInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBlendBoolInterpolator_SaveBinary(File* file)
{
    NiBlendInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace f4m_141c31410

// @f4 0x141c31450
// NiBlendBoolInterpolator::IsEqual   niblendboolinterpolator.cpp:196
namespace f4m_141c31460 {
// Equal when the base comparison holds and the two values match.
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

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool NiBlendInterpolator_IsEqual(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendBoolInterpolator); the value named in our own words.
class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    bool NiBlendBoolInterpolator_IsEqual(NiObject* object);

    bool value;
};

bool NiBlendBoolInterpolator::NiBlendBoolInterpolator_IsEqual(NiObject* object)
{
    if (!NiBlendInterpolator::NiBlendInterpolator_IsEqual(object))
        return false;
    NiBlendBoolInterpolator* other = static_cast<NiBlendBoolInterpolator*>(object);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace f4m_141c31460

// @f4 0x141c31490
// NiBlendBoolInterpolator::CreateObject   niblendboolinterpolator.cpp:169
namespace f4m_141c314a0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned char NiInterpolator_INVALID_BOOL;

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
    kBlendBoolInterpolator = 0x74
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

class NiBlendInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBlendInterpolator();

private:
    char interpolatorState[56];
};

class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBlendBoolInterpolator();

private:
    NiBlendBoolInterpolator() : m_bBoolValue(NiInterpolator_INVALID_BOOL) {}

    unsigned char m_bBoolValue;
};

// src: PC_PDB_2019 0x141c314a0
NiObject* NiBlendBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBlendBoolInterpolator);
    return new NiBlendBoolInterpolator;
}
}   // namespace f4m_141c314a0

// @f4 0x141c31690
// NiBlendBoolInterpolator::InterpolatorIsCorrectType   niblendboolinterpolator.cpp:43
namespace f4m_141c316a0 {
// NiBlendBoolInterpolator_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c316a0 {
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
    virtual void Unk2E();  // 170
};

struct Object_141c316a0 {
    uint64_t unk00;  // 00

    void NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object);
};

void Object_141c316a0::NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c316a0

// @f4 0x142af1490
// `dynamic initializer for 'NiBlendBoolInterpolator::ms_RTTI''   niblendboolinterpolator.cpp:21
namespace f4m_142af14a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendBoolInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendBoolInterpolator type by name.  src: STRING "NiBlendBoolInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendBoolInterpolator_ms_RTTI, "NiBlendBoolInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af14a0
