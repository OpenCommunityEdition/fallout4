#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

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
