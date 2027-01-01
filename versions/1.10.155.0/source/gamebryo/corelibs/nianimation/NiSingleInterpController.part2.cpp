#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1f7d0
// NiSingleInterpController::CopyMembers   nisingleinterpcontroller.cpp:101
namespace f4m_141c1f7e0 {
uint64_t NiInterpController_CopyMembers();
uint64_t NiObject_CreateSharedClone(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f7e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSingleInterpController_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = NiInterpController_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value291 == 0)) {
        const uint64_t callResult411 = NiObject_CreateSharedClone(value291, arg3);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
        if (!(value461 == callResult411)) {
            if (!(callResult411 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult411)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x48) = callResult411;
            if (!(value461 == 0)) {
                const uint32_t atomicValue731 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value461)->value));
                if (!(atomicValue731 != 0)) {
                    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value461);
                    const uint64_t callResult821 = reinterpret_cast<DispatchInterface141c1f7e0_52*>(value461)->Invoke();
                    return callResult821;
                } else {
                    return callResult411;
                }
            } else {
                return callResult411;
            }
        } else {
            return callResult411;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c1f7e0

// @f4 0x141c1f840
// NiSingleInterpController::LoadBinary   nisingleinterpcontroller.cpp:126
namespace f4m_141c1f850 {
// Reads a single-interpolator controller: its base class's data, then the link to its interpolator.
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

    // NiRefObject's reference count (src: CommonLibF4 NiRefObject.h).
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
    unsigned char unknown00C[0x4];
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

class NiStream
{
public:
    NiObject* NiStream_ResolveLinkID();   // the next linked object of the stream being loaded
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiObject
{
public:
    void NiInterpController_LoadBinary(NiStream& stream);   // NiInterpController::LoadBinary, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;
};

void NiSingleInterpController::NiSingleInterpController_LoadBinary(NiStream& stream)
{
    NiInterpController::NiInterpController_LoadBinary(stream);
    interpolator = static_cast<NiInterpolator*>(stream.NiStream_ResolveLinkID());
}
}   // namespace f4m_141c1f850

// @f4 0x141c1f940
// NiSingleInterpController::IsEqual   nisingleinterpcontroller.cpp:160
namespace f4m_141c1f950 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

bool NiInterpController_IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiSingleInterpController) and RTTI. Equal when the base is equal and
// both hold an equal interpolator, or neither holds one.
bool IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other)
{
    if (!NiInterpController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->interpolator && !other->interpolator) || (!controller->interpolator && other->interpolator)) {
        return false;
    }
    if (controller->interpolator && !controller->interpolator->IsEqual(other->interpolator)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1f950

// @f4 0x141c1f9e0
// NiSingleInterpController::GetInterpolatorIndexFx   nisingleinterpcontroller.cpp:207
namespace f4m_141c1f9f0 {
// The index of a single-interpolator controller's interpolator by name: 0 when the name is its target's, else the
// invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint16_t NiInterpController_INVALID_INDEX;   // the invalid interpolator index

// Private stand-ins until include/ has the types; fields after CommonLibF4 BSFixedString.h, NiObjectNET.h and
// NiTimeController.h.
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }

    const char* _data;
};

// src: RTTI (NiObjectNET)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown008[0x8];
    BSFixedString name;
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    virtual ~NiSingleInterpController();
    uint16_t NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& id) const;

    unsigned char unknown008[0x30];
    NiObjectNET* target;
};

uint16_t NiSingleInterpController::NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& id) const
{
    if (target->name == id)
        return 0;
    return NiInterpController_INVALID_INDEX;
}
}   // namespace f4m_141c1f9f0

// @f4 0x141c1fa10
// NiSingleInterpController::SetInterpolator   nisingleinterpcontroller.cpp:43
namespace f4m_141c1fa20 {
// Sets the controller's interpolator (any index): a reference-counted pointer assignment.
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

    // src: CommonLibF4 NiRefObject.h
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;   // 008
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h), assigned from a plain pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); the interpolator field as the
// NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiObject
{
public:
    void NiSingleInterpController_SetInterpolator(NiInterpolator* value, uint16_t index);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_SetInterpolator(NiInterpolator* value, uint16_t index)
{
    interpolator = value;
}
}   // namespace f4m_141c1fa20

// @f4 0x141c1fa50
// NiSingleInterpController::ResetTimeExtrema   nisingleinterpcontroller.cpp:81
namespace f4m_141c1fa60 {
struct Target_141c1fa60;

class NiSingleInterpController
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void NiSingleInterpController_ResetTimeExtrema();           // slot 56

    bool IsFlagged() const { return flagged; }

    void NiInterpController_ResetTimeExtrema();

    char pad08[0x10 - 0x8];
    uint16_t flagBits : 5;          // 0x10
    uint16_t flagged : 1;
    uint16_t flagRest : 10;
    char pad12[0x1c - 0x12];
    float startTime;                // 0x1c
    float endTime;                  // 0x20
    char pad24[0x48 - 0x24];
    Target_141c1fa60* target;       // 0x48
};

void NiInterpolator_GetActiveTimeRange(Target_141c1fa60* target, float* start, float* end, bool flag);

void NiSingleInterpController::NiSingleInterpController_ResetTimeExtrema()
{
    if (!IsFlagged())
    {
        NiInterpController_ResetTimeExtrema();
        if (target)
            NiInterpolator_GetActiveTimeRange(target, &startTime, &endTime, true);
    }
}
}   // namespace f4m_141c1fa60

// @f4 0x141c1faa0
// NiSingleInterpController::GuaranteeTimeRange   nisingleinterpcontroller.cpp:72
namespace f4m_141c1fab0 {
// Makes the controller's interpolator cover a time range, when it has one.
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
    virtual void unknown1A8(float start, float end);
};

class NiObjectNET;

// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h
class NiTimeController : public NiObject
{
public:
    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
    unsigned char unknown040[0x8];
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
};

// src: RTTI (NiSingleInterpController); the interpolator field as the NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_GuaranteeTimeRange(float start, float end);

    NiInterpolator* interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_GuaranteeTimeRange(float start, float end)
{
    if (interpolator)
        interpolator->unknown1A8(start, end);
}
}   // namespace f4m_141c1fab0

// @f4 0x141c1fac0
// NiSingleInterpController::ProcessClone   nisingleinterpcontroller.cpp:112
namespace f4m_141c1fad0 {
// Finishes cloning a single-interpolator controller: its base class's part, then its interpolator.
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

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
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

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_ProcessClone(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiTimeController
{
public:
    void NiSingleInterpController_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x38];
    NiInterpolator* interpolator;
};

void NiSingleInterpController::NiSingleInterpController_ProcessClone(NiCloningProcess& cloning)
{
    NiTimeController::NiTimeController_ProcessClone(cloning);
    if (interpolator)
        interpolator->ProcessClone(cloning);
}
}   // namespace f4m_141c1fad0

// @f4 0x141c1fb30
// NiSingleInterpController::TargetIsRequiredType   nisingleinterpcontroller.cpp:66
namespace f4m_141c1fb40 {
// Whether the controller's target is of a type it can control, by its virtual at +0x1F8.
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

    uint32_t refCount;   // 008
};

class NiObjectNET;

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); slots after NiObject's
// by their vtable offset; the target field after CommonLibF4 NiTimeController.h
class NiSingleInterpController : public NiObject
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
    virtual bool NiSingleInterpController_TargetIsRequiredType() const;
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual bool unknown1F8(NiObjectNET* object) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

bool NiSingleInterpController::NiSingleInterpController_TargetIsRequiredType() const
{
    return unknown1F8(target);
}
}   // namespace f4m_141c1fb40

// @f4 0x142af0a90
// `dynamic initializer for 'NiSingleInterpController::ms_RTTI''   nisingleinterpcontroller.cpp:21
namespace f4m_142af0aa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSingleInterpController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSingleInterpController type by name.  src: STRING "NiSingleInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSingleInterpController_ms_RTTI, "NiSingleInterpController", &NiInterpController_ms_RTTI);
}
}   // namespace f4m_142af0aa0
