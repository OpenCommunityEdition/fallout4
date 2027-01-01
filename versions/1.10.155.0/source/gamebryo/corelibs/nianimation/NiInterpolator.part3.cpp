#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2be70
// NiInterpolator::GetSequenceInterpolator   niinterpolator.cpp:183
namespace f4m_141c2be80 {
// The interpolator for a sequence: a clone of this one, with the clone's virtual at +0x1C0 run on it.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    NiObject* NiObject_Clone();   // a clone of this object

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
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
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual NiInterpolator* NiInterpolator_GetSequenceInterpolator(float start, float end);
    virtual void unknown1B8();
    virtual void unknown1C0();
};

NiInterpolator* NiInterpolator::NiInterpolator_GetSequenceInterpolator(float start, float end)
{
    NiInterpolator* clone = static_cast<NiInterpolator*>(NiObject_Clone());
    clone->unknown1C0();
    return clone;
}
}   // namespace f4m_141c2be80

// @f4 0x142af10a0
// `dynamic initializer for 'NiInterpolator::INVALID_QUATERNION''   niinterpolator.cpp:29
namespace f4m_142af10b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float DAT_142c4b1f4;
extern "C" unsigned char NiInterpolator_INVALID_QUATERNION[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_INVALID_QUATERNION()
{
    float value = DAT_142c4b1f4;
    NiQuaternion_ctor(NiInterpolator_INVALID_QUATERNION, value, value, value, value);
}
}   // namespace f4m_142af10b0

// @f4 0x142af10d0
// `dynamic initializer for 'NiInterpolator::ms_RTTI''   niinterpolator.cpp:24
namespace f4m_142af10e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpolator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpolator type by name.  src: STRING "NiInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpolator_ms_RTTI, "NiInterpolator", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af10e0
