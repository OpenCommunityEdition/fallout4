#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <stddef.h>
#include <float.h>

// @f4 0x141c21060
// NiPathInterpolator::CreateClone   nipathinterpolator.cpp:761
namespace f4m_141c21070 {
__declspec(thread) uint8_t tlsPad_141c21070[0x9c0];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t tls_index;
extern uint32_t NiInterpolator_INVALID_QUATERNION;
extern uint32_t DAT_145c0aa4c;
extern uint32_t DAT_145c0aa50;
extern uint32_t DAT_145c0aa54;
extern float NiInterpolator_INVALID_POINT3;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern __declspec(thread) int32_t etMemContextS;

extern uint8_t DAT_142e1d968[];

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void NiKeyBasedInterpolator_ctor(void* object);
void NiPathInterpolator_CopyMembers(void* self, void* clone, void* process);

struct Interpolator_141c21070
{
    void* vptr;                  
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    uint16_t flags;              
    uint16_t unk1a;              
    uint32_t unk1c;              
    uint32_t unk20;              
    uint32_t unk24;              
    uint32_t unk28;              
    uint32_t unk2c;              
    uint32_t unk30;              
    uint32_t unk34;              
    uint32_t unk38;              
    uint32_t unk3c;              
    float unk40;                 
    uint32_t unk44;              
    uint32_t unk48;              
    uint16_t unk4c;              
    uint16_t unk4e;              
    uint32_t unk50;              
    uint32_t unk54;              
    uint32_t unk58;              
    uint32_t unk5c;              
    uint32_t unk60;              
    uint32_t unk64;              
    float unk68;                 
    float unk6c;                 
    float unk70;                 
    uint32_t unk74;              
};

struct AllocationContextScope_141c21070
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x141c21070
Interpolator_141c21070* NiPathInterpolator_CreateClone(Interpolator_141c21070* self, void* process)
{
    AllocationContextScope_141c21070 scope;
    scope.Enter(0x74);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Interpolator_141c21070* clone = (Interpolator_141c21070*)MemoryManager_Allocate(&DAT_1438cc980, 0x78, 0, false);
    if (clone != 0)
    {
        NiKeyBasedInterpolator_ctor(clone);
        clone->vptr = DAT_142e1d968;
        (&clone->flags)[0] = 0;
        clone->unk28 = 0;
        clone->unk2c = 0;
        clone->unk30 = 0;
        clone->unk34 = 0;
        clone->unk58 = NiInterpolator_INVALID_QUATERNION;
        clone->unk5c = DAT_145c0aa4c;
        clone->unk60 = DAT_145c0aa50;
        clone->unk64 = DAT_145c0aa54;
        clone->unk68 = NiInterpolator_INVALID_POINT3;
        clone->unk6c = DAT_14384aa64;
        clone->unk70 = DAT_14384aa68;
        (&clone->flags)[0] = 0;
        clone->unk1c = 0;
        clone->unk20 = 0;
        (&clone->flags)[0] &= 0xffcb;
        clone->unk44 = 0;
        clone->unk48 = 0;
        clone->unk54 = 1;
        clone->unk4c = 0;
        (&clone->flags)[0] &= 0xffbf;
        (&clone->flags)[0] |= 2;
        clone->unk50 = 0;
        *(uint64_t*)&clone->unk38 = 0;
        clone->unk40 = -1.0f;
        (&clone->flags)[0] |= 1;
        clone->unk74 = 0xff7fffff;
    }
    else
    {
        clone = 0;
    }
    NiPathInterpolator_CopyMembers(self, clone, process);
    scope.Leave();
    return clone;
}
}   // namespace f4m_141c21070

// @f4 0x141c211d0
// NiPathInterpolator::CopyMembers   nipathinterpolator.cpp:765
namespace f4m_141c211e0 {
// src: PC_PDB_2019 0x141c211e0

class NiCloningProcess;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class NiObject : public NiRefObject {
protected:
    NiObject();
public:
    void CopyMembers(NiObject* dest, NiCloningProcess& data);
    virtual const class NiRTTI* GetRTTI() const;
    virtual class NiNode* IsNode();
    virtual const class NiNode* IsNode() const;
    virtual class NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class BSGeometry* IsGeometry();
    virtual class NiTriStrips* IsTriStrips();
    virtual class BSTriShape* IsTriShape();
    virtual class BSDynamicTriShape* IsDynamicTriShape();
    virtual class BSSegmentedTriShape* IsSegmentedTriShape();
    virtual class BSSubIndexTriShape* IsSubIndexTriShape();
    virtual class NiGeometry* IsNiGeometry();
    virtual class NiTriBasedGeom* IsNiTriBasedGeom();
    virtual class NiTriShape* IsNiTriShape();
    virtual class NiParticles* IsParticlesGeom();
    virtual class NiParticleSystem* IsParticleSystem();
    virtual class BSLines* IsLinesGeom();
    virtual class NiLight* IsLight();
    virtual class bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual class bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual class bhkRigidBody* IsBhkRigidBody() const;
    virtual class bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual class bhkNPCollisionObject* IsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
};

template<class T> class NiPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void operator=(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
private:
    T* ptr;
};


class NiPosData : public NiObject
{
public:
    unsigned int keyCount;
};
class NiFloatData : public NiObject {};

struct NiQuaternion { float w, x, y, z; };
class NiInterpolator : public NiObject
{
protected:
    float lastInterpolationTime;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    }
private:
    // This entry forwards to NiInterpolator::CopyMembers.
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

void* NiMalloc(size_t size);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning);
    float GetTotalPathLength() const;

private:
    void SetConstVelocity(bool value)
    {
        m_uFlags.Set(4, value);
        if (value && m_uFlags.Get(0))
        {
            m_fTotalLength = GetTotalPathLength();
            m_uFlags.Set(0, false);
        }
    }

    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
    NiQuaternion m_kRotation;
    NiPoint3 m_kPosition;
    float m_fLastTime;
};

void NiPathInterpolator::CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spPathData)
        pkDest->m_spPathData = static_cast<NiPosData*>(m_spPathData->CreateClone(kCloning));
    if (m_spPctData)
        pkDest->m_spPctData = static_cast<NiFloatData*>(m_spPctData->CreateClone(kCloning));

    pkDest->m_uFlags.Set(2, m_uFlags.Get(2));
    pkDest->m_uFlags.Set(3, m_uFlags.Get(3));
    pkDest->m_eBankDir = m_eBankDir;
    pkDest->SetConstVelocity(m_uFlags.Get(4));
    pkDest->m_uFlags.Set(5, m_uFlags.Get(5));
    pkDest->m_fMaxBankAngle = m_fMaxBankAngle;
    pkDest->m_fSmoothing = m_fSmoothing;
    pkDest->m_sFollowAxis = m_sFollowAxis;
    pkDest->m_uFlags.Set(6, m_uFlags.Get(6));
    pkDest->m_uFlags.Set(1, m_uFlags.Get(1));

    if (m_pfPartialLength)
    {
        unsigned int count = m_spPathData ? m_spPathData->keyCount : 0;
        size_t bytes = sizeof(float) * count;
        pkDest->m_pfPartialLength = static_cast<float*>(NiMalloc(bytes));
        memcpy_s(pkDest->m_pfPartialLength, count * static_cast<unsigned int>(sizeof(float)), m_pfPartialLength, bytes);
    }
    pkDest->m_fTotalLength = m_fTotalLength;
}
}   // namespace f4m_141c211e0

// @f4 0x141c213b0
// NiPathInterpolator::LoadBinary   nipathinterpolator.cpp:835
namespace f4m_141c213c0 {
uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface141c213c0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ReadLinkID(uint64_t);

uint64_t NiPathInterpolator_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c213c0_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c213c0_4f*>(value6)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c213c0_6d*>(value10)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c213c0_8b*>(value14)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c213c0_a9*>(value18)->Invoke(arg1 + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    NiStream_ReadLinkID(arg2);
    return NiStream_ReadLinkID(arg2);
}
}   // namespace f4m_141c213c0

// @f4 0x141c21490
// NiPathInterpolator::LinkObject   nipathinterpolator.cpp:849
namespace f4m_141c214a0 {
struct SharedObject_141c214a0
{
    virtual void unk00();             
    virtual void unk08();           
    long refCount;                    
    uint32_t unk0c;                   
    int32_t unk10;                    
    uint32_t unk14;                   
    void* unk18;                      
    int32_t unk20;                    
};

struct TargetObject_141c214a0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint16_t flags;                   
    uint16_t unk1a;                   
    uint32_t unk1c;                   
    uint64_t unk20;                   
    SharedObject_141c214a0* first;    
    SharedObject_141c214a0* second;   
    uint64_t unk38;                   
    float value40;                    
    uint32_t unk44;                   
    uint64_t unk48;                   
    float value50;                    
};

typedef float (*ValueFn_141c214a0)(void* context, int32_t arg);

extern void* DAT_145c0abb0;

void NiKeyBasedInterpolator_LinkObject(TargetObject_141c214a0* object, void* source);
SharedObject_141c214a0* NiStream_GetObjectFromLinkID(void* source);
float NiPathInterpolator_GetTotalPathLength(TargetObject_141c214a0* object);

void NiPathInterpolator_LinkObject(TargetObject_141c214a0* object, void* source)
{
    NiKeyBasedInterpolator_LinkObject(object, source);

    SharedObject_141c214a0* first = NiStream_GetObjectFromLinkID(source);
    SharedObject_141c214a0* oldFirst = object->first;
    if (oldFirst != first)
    {
        if (first != 0)
            _InterlockedIncrement(&first->refCount);
        object->first = first;
        if (oldFirst != 0)
        {
            long remaining = _InterlockedDecrement(&oldFirst->refCount);
            if (remaining == 0)
                oldFirst->unk08();
        }
    }

    SharedObject_141c214a0* second = NiStream_GetObjectFromLinkID(source);
    SharedObject_141c214a0* oldSecond = object->second;
    if (oldSecond != second)
    {
        if (second != 0)
            _InterlockedIncrement(&second->refCount);
        object->second = second;
        if (oldSecond != 0)
        {
            long remaining = _InterlockedDecrement(&oldSecond->refCount);
            if (remaining == 0)
                oldSecond->unk08();
        }
    }

    object->flags |= 1;
    if (((uint8_t)(object->flags >> 4) & 1) != 0 && ((uint8_t)object->flags & 1) != 0)
    {
        float updated = NiPathInterpolator_GetTotalPathLength(object);
        (&object->value40)[0] = updated;
        object->flags &= 0xfffe;
    }

    SharedObject_141c214a0* valueObject = object->first;
    if (valueObject != 0)
    {
        int32_t arg = valueObject->unk10;
        void* context = valueObject->unk18;
        if (arg != 0)
        {
            ValueFn_141c214a0 resolver = reinterpret_cast<ValueFn_141c214a0*>(&DAT_145c0abb0)[valueObject->unk20];
            object->value50 = resolver(context, arg);
        }
    }
}
}   // namespace f4m_141c214a0

// @f4 0x141c21580
// NiPathInterpolator::RegisterStreamables   nipathinterpolator.cpp:875
namespace f4m_141c21590 {
// Registers the path interpolator with the stream: its base class's objects, then its position data and its
// float data when present.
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

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiPosData, NiFloatData)
class NiPosData : public NiObject
{
};

class NiFloatData : public NiObject
{
};

// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiPathInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

bool NiPathInterpolator::NiPathInterpolator_RegisterStreamables(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(stream))
        return false;
    if (posData)
        posData->RegisterStreamables(stream);
    if (floatData)
        floatData->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c21590

// @f4 0x141c215f0
// NiPathInterpolator::SaveBinary   nipathinterpolator.cpp:888
namespace f4m_141c21600 {
uint64_t NiKeyBasedInterpolator_SaveBinary();
class DispatchInterface141c21600_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_ba {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c21600_d6 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiPathInterpolator_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c21600_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c21600_4f*>(value6)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c21600_6d*>(value10)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c21600_8b*>(value14)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c21600_a9*>(value18)->Invoke(arg1 + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    reinterpret_cast<DispatchInterface141c21600_ba*>(arg2)->Invoke(value23);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    return reinterpret_cast<DispatchInterface141c21600_d6*>(arg2)->Invoke(value26);
}
}   // namespace f4m_141c21600

// @f4 0x141c218a0
// NiPathInterpolator::CreateObject   nipathinterpolator.cpp:832
namespace f4m_141c218b0 {
extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(void* manager, unsigned int* state);
    void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);
    void NiKeyBasedInterpolator_ctor(void* object);
}

struct NiTFlags_u16 {
    NiTFlags_u16() { m_uiFlags = 0; }
    unsigned short m_uiFlags;
};

// Field offsets follow the target disassembly exactly.
struct Interpolator {
    void** vtbl;
    unsigned char unk08[0x10];
    NiTFlags_u16 flags;      // +0x18
    unsigned char unk1a[2];  // +0x1a
    unsigned char unk1c[8];  // +0x1c..0x23
    unsigned long long unk28;// +0x28
    unsigned long long unk30;// +0x30
    unsigned long long unk38;// +0x38
    float unk40;             // +0x40
    unsigned char unk44[8];  // +0x44..0x4b
    unsigned short unk4c;    // +0x4c
    unsigned char unk4e[2];  // +0x4e
    unsigned int unk50;      // +0x50
    unsigned int unk54;      // +0x54
    unsigned int unk58;      // +0x58
    unsigned int unk5c;      // +0x5c
    unsigned int unk60;      // +0x60
    unsigned int unk64;      // +0x64
    float unk68;             // +0x68
    float unk6c;             // +0x6c
    float unk70;             // +0x70
    unsigned int unk74;      // +0x74
};

extern unsigned int NiInterpolator_INVALID_QUATERNION;
extern unsigned int DAT_145c0aa4c;
extern unsigned int DAT_145c0aa50;
extern unsigned int DAT_145c0aa54;
extern float NiInterpolator_INVALID_POINT3;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern void* DAT_142e1d968[];

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x74; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

// src: PC_PDB_2019 0x141c218b0
Interpolator* NiPathInterpolator_CreateObject()
{
    AutoAllocContext ctx;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(DAT_1438cc980, 0x78, 0, false);
    Interpolator* object;
    if (storage) {
        NiKeyBasedInterpolator_ctor(storage);
        unsigned long long zero = 0;
        object = (Interpolator*)storage;
        object->vtbl = DAT_142e1d968;
        unsigned short* pf = &object->flags.m_uiFlags;
        *pf = 0;
        object->unk28 = zero;
        object->unk30 = zero;
        object->unk58 = NiInterpolator_INVALID_QUATERNION;
        object->unk5c = DAT_145c0aa4c;
        object->unk60 = DAT_145c0aa50;
        object->unk64 = DAT_145c0aa54;
        object->unk68 = NiInterpolator_INVALID_POINT3;
        object->unk6c = DAT_14384aa64;
        object->unk70 = DAT_14384aa68;
        *pf = 0;
        *(unsigned long long*)object->unk1c = zero;
        *pf &= 0xffcb;
        *(unsigned long long*)object->unk44 = zero;
        object->unk54 = 1;
        object->unk4c = 0;
        *pf &= 0xffbf;
        *pf |= 2;
        object->unk50 = 0;
        object->unk38 = zero;
        object->unk40 = -1.0f;
        *pf |= 1;
        object->unk74 = 0xff7fffff;
    } else {
        object = 0;
    }
    return object;
}
}   // namespace f4m_141c218b0

// @f4 0x141c219f0
// NiPathInterpolator::NiPathInterpolator   nipathinterpolator.cpp:30
namespace f4m_141c21a00 {
extern unsigned char DAT_142e1d968[];
extern unsigned char NiInterpolator_INVALID_POINT3[];
extern unsigned char DAT_14384aa64[];
extern unsigned char DAT_14384aa68[];
extern unsigned char NiInterpolator_INVALID_QUATERNION[];
extern unsigned char DAT_145c0aa4c[];
extern unsigned char DAT_145c0aa50[];
extern unsigned char DAT_145c0aa54[];
void NiKeyBasedInterpolator_ctor(__int64);

__int64 NiPathInterpolator_ctor(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned short* vp9000;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1024;
    unsigned int v1025;
    unsigned int v1026;
    unsigned int v1027;
    float v1028;
    float v1029;
    float v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    NiKeyBasedInterpolator_ctor((__int64)((__int64)(a0)));
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((__int64)DAT_142e1d968);
    *(__int64*)((char*)(v1006)) = (__int64)(v1021);
    vp9000 = (unsigned short*)((char*)(v1006) + 24);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 40) = (__int64)(v1005);
    if (v1005 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)(v1006) + 48) = (__int64)(v1004);
    if (v1004 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1004) + 8));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1022 = (unsigned int)((int)(*(int*)NiInterpolator_INVALID_QUATERNION));
    *(int*)((char*)(v1006) + 88) = (int)(v1022);
    v1024 = (unsigned int)((int)(*(int*)DAT_145c0aa4c));
    *(int*)((char*)(v1006) + 92) = (int)(v1024);
    v1025 = (unsigned int)((int)(*(int*)DAT_145c0aa50));
    *(int*)((char*)(v1006) + 96) = (int)(v1025);
    v1026 = (unsigned int)((int)(*(int*)DAT_145c0aa54));
    *(int*)((char*)(v1006) + 100) = (int)(v1026);
    v1027 = (unsigned int)((int)65483);
    v1028 = (float)((float)(*(float*)NiInterpolator_INVALID_POINT3));
    *(float*)((char*)(v1006) + 104) = (float)(v1028);
    v1029 = (float)((float)(*(float*)DAT_14384aa64));
    *(float*)((char*)(v1006) + 108) = (float)(v1029);
    v1030 = (float)((float)(*(float*)DAT_14384aa68));
    *(float*)((char*)(v1006) + 112) = (float)(v1030);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 28) = (__int64)(v1020);
    *vp9000 &= (unsigned short)(v1027);
    *(__int64*)((char*)(v1006) + 68) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 84) = (int)((int)1);
    *(unsigned short*)((char*)(v1006) + 76) = (unsigned short)((unsigned short)(v1020));
    v1031 = (unsigned int)((int)65471);
    *vp9000 &= (unsigned short)(v1031);
    *vp9000 |= (unsigned short)2;
    *(int*)((char*)(v1006) + 80) = (int)((unsigned int)(v1020));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 64) = (int)((int)(-1082130432));
    *vp9000 |= (unsigned short)1;
    *(int*)((char*)(v1006) + 116) = (int)((int)(-8388609));
    v1032 = (__int64)(v1006);
    return (__int64)(v1032);
}
}   // namespace f4m_141c21a00

// @f4 0x141c21af0
// NiPathInterpolator::~NiPathInterpolator   nipathinterpolator.cpp:54
namespace f4m_141c21b00 {
// A reference-counted payload held by the intrusive pointers below.
// The second virtual slot frees the object when the count drops to zero.
// src: reasoned name (count at +0x08, release hook at vtable slot 1).
struct Counted {
    virtual void UnusedSlot() = 0;   // vtable slot 0
    virtual void Destroy() = 0;      // vtable slot 1
    volatile long count;             // +0x08
};

// Destroyed object: the vtable lives at +0x00, the intrusive pointers at
// +0x28 and +0x30, and a raw allocation at +0x38.  src: RTTI.
struct NiPathInterpolator {
    void* vtable;            // +0x00
    uint64_t unk08;          // +0x08
    uint64_t unk10;          // +0x10
    uint64_t unk18;          // +0x18
    uint64_t unk20;          // +0x20
    Counted* path;           // +0x28
    Counted* keys;           // +0x30
    void* buffer;            // +0x38
};

extern "C" {
extern unsigned char DAT_142e1d968[];                 // NiPathInterpolator vftable
void NiFree_f(void* memory);                     // NiFree
void NiKeyBasedInterpolator_dtor(void* self);                       // base destructor
}

// Releases the payloads owned by an interpolator and hands it to its base
// destructor.  src: RTTI (NiPathInterpolator).
void NiPathInterpolator_Destroy(NiPathInterpolator* self)
{
    self->vtable = DAT_142e1d968;

    Counted* old = self->path;
    if (old)
    {
        self->path = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->keys;
    if (old)
    {
        self->keys = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    NiFree_f(self->buffer);

    old = self->keys;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->path;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }

    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace f4m_141c21b00

// @f4 0x141c21dc0
// NiPathInterpolator::IsTransformValueSupported   nipathinterpolator.cpp:330
namespace f4m_141c21dd0 {
class NiPathInterpolator;

bool NiPathInterpolator_IsTransformValueSupported(const NiPathInterpolator*)
{
    return true;
}
}   // namespace f4m_141c21dd0

// @f4 0x141c21f60
// NiPathInterpolator::ReplacePctKeys   nipathinterpolator.cpp:227
namespace f4m_141c21f70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0xc];
    Object3* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c85658[];
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiFloatData_ReplaceAnim(void*, void*, int, int);

void NiPathInterpolator_ReplacePctKeys(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg1->m30 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            NiObject_ctor(result2);
            result2->m10 = 0;
            result2->m0 = DAT_142c85658;
            result2->m18 = 0;
            result2->m20 = 0;
            result2->m24 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)apArg1->m30 != (void*)value5)
        {
            Object3* value7 = apArg1->m30;
            if (value5 != 0)
            {
                void* value6 = apArg1->m30;
                _InterlockedIncrement((long*)&value5->m8);
                value7 = (Object3*)value6;
            }
            apArg1->m30 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m8);
                if (count0 == 0)
                {
                    value7->vf1();
                }
            }
        }
    }
    NiFloatData_ReplaceAnim(apArg1->m30, apArg2, apArg3, apArg4);
    apArg1->m20 = 0;
}
}   // namespace f4m_141c21f70

// @f4 0x141c22050
// NiPathInterpolator::GetTotalPathLength   nipathinterpolator.cpp:237
namespace f4m_141c22060 {
extern void* NiMalloc_f(size_t size);
extern void NiFree_f(void* ptr);

struct NiPosData {
    uint8_t baseData[0x10];
    uint32_t numKeys;
};

class NiPathInterpolator {
public:
    uint8_t baseData[0x28];
    NiPosData* m_spPathData;
    void* m_spPctData;
    mutable float* m_pfPartialLength;
    mutable float m_fTotalLength;

    float NiPathInterpolator_PathLength(int i0, int i1, float fTime) const;
    float GetTotalPathLength() const;
};

// src: PC_PDB_2019 0x141c22060
float NiPathInterpolator::GetTotalPathLength() const
{
    if (m_fTotalLength < 0.0f) {
        uint32_t numKeys = m_spPathData ? m_spPathData->numKeys : 0;
        NiFree_f(m_pfPartialLength);
        m_pfPartialLength = static_cast<float*>(NiMalloc_f(static_cast<size_t>(numKeys) * sizeof(float)));
        m_pfPartialLength[0] = 0.0f;
        for (uint32_t i0 = 0, i1 = 1; i0 < numKeys - 1; ++i0, ++i1) { float arcLength = NiPathInterpolator_PathLength(i0, i1, 1.0f); m_pfPartialLength[i1] = m_pfPartialLength[i0] + arcLength; }
        m_fTotalLength = m_pfPartialLength[numKeys - 1];
    }
    return m_fTotalLength;
}
}   // namespace f4m_141c22060

// @f4 0x141c22150
// NiPathInterpolator::GetKeyChannelCount   nipathinterpolator.cpp:61
namespace f4m_141c22160 {
class NiPathInterpolator;

unsigned int NiPathInterpolator_GetKeyChannelCount(const NiPathInterpolator*)
{
    return 2u;
}
}   // namespace f4m_141c22160

// @f4 0x141c22160
// NiPathInterpolator::GetKeyCount   nipathinterpolator.cpp:66
namespace f4m_141c22170 {
// The key count of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t NiPathInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyCount(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.numKeys;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.numKeys;
    }
    return 0;
}
}   // namespace f4m_141c22170

// @f4 0x141c22190
// NiPathInterpolator::GetKeyType   nipathinterpolator.cpp:90
namespace f4m_141c221a0 {
// The key type of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t NiPathInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyType(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.interpolation;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.interpolation;
    }
    return 0;
}
}   // namespace f4m_141c221a0

// @f4 0x141c221c0
// NiPathInterpolator::GetKeyContent   nipathinterpolator.cpp:123
namespace f4m_141c221d0 {
// The kind of keys a path interpolator holds on a channel: position keys on channel 0 (the path), float keys on
// channel 1 (the percentage along it), none on any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiPathInterpolator)
class NiPathInterpolator
{
public:
    enum
    {
        kFloatKeys = 0,
        kPositionKeys = 1,
        kNoKeys = 6
    };

    virtual ~NiPathInterpolator();
    uint32_t NiPathInterpolator_GetKeyContent(uint16_t channel) const;
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyContent(uint16_t channel) const
{
    if (channel == 0)
        return kPositionKeys;
    return channel == 1 ? kFloatKeys : kNoKeys;
}
}   // namespace f4m_141c221d0

// @f4 0x141c221e0
// NiPathInterpolator::GetKeyArray   nipathinterpolator.cpp:135
namespace f4m_141c221f0 {
// The key array of a channel: the path's for channel 0, the percent's for 1; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void* NiPathInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void* NiPathInterpolator::NiPathInterpolator_GetKeyArray(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.keys;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.keys;
    }
    return NULL;
}
}   // namespace f4m_141c221f0

// @f4 0x141c22210
// NiPathInterpolator::GetKeyStride   nipathinterpolator.cpp:169
namespace f4m_141c22220 {
// The size of one key of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint8_t NiPathInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint8_t NiPathInterpolator::NiPathInterpolator_GetKeyStride(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.keySize;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.keySize;
    }
    return 0;
}
}   // namespace f4m_141c22220

// @f4 0x141c22240
// NiPathInterpolator::GetChannelPosed   nipathinterpolator.cpp:721
namespace f4m_141c22250 {
class NiPathInterpolator;

bool NiPathInterpolator_GetChannelPosed(const NiPathInterpolator*)
{
    return false;
}
}   // namespace f4m_141c22250

// @f4 0x141c22250
// NiPathInterpolator::GuaranteeTimeRange   nipathinterpolator.cpp:728
namespace f4m_141c22260 {
// Makes the percent data cover a time range, when there is percent data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// Makes a float data's keys cover a time range.
void NiFloatData_GuaranteeKeysAtStartAndEnd(NiFloatData* data, float start, float end);

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void NiPathInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void NiPathInterpolator::NiPathInterpolator_GuaranteeTimeRange(float start, float end)
{
    if (percentData)
        NiFloatData_GuaranteeKeysAtStartAndEnd(percentData, start, end);
}
}   // namespace f4m_141c22260

// @f4 0x141c22330
// NiPathInterpolator::ProcessClone   nipathinterpolator.cpp:814
namespace f4m_141c22340 {
// Finishes cloning a path interpolator: its base object's part, then its position data and float data.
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

    void NiObject_ProcessClone(NiCloningProcess& cloning);   // NiObject::ProcessClone, the base class's own

    unsigned char unknown008[0x8];
};


// src: RTTI (NiFloatData)
class NiFloatData : public NiObject
{
};

// src: RTTI (NiPosData)
class NiPosData : public NiObject
{
};

// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiObject
{
public:
    void NiPathInterpolator_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

void NiPathInterpolator::NiPathInterpolator_ProcessClone(NiCloningProcess& cloning)
{
    NiObject::NiObject_ProcessClone(cloning);
    if (posData)
        posData->ProcessClone(cloning);
    if (floatData)
        floatData->ProcessClone(cloning);
}
}   // namespace f4m_141c22340

// @f4 0x141c22380
// NiPathInterpolator::GenPathInterp   nipathinterpolator.cpp:487
namespace f4m_141c22390 {
class NiPosData {
public:
    char pad[0x18];
    void* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
};

typedef void (*InterpFunction)(float fTime, const void* pKey0, const void* pKey1, void* pResult);
extern InterpFunction DAT_145c0acd0[];

class NiPathInterpolator {
public:
    char pad[0x28];
    NiPosData* m_spPathData;

    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
};

// src: PC_PDB_2019 0x141c22390
NiPoint3 NiPathInterpolator::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    NiPosData* pkPathData = m_spPathData;
    void* pkKeys = 0;
    int eType;
    unsigned char ucSize;

    if (pkPathData) {
        eType = pkPathData->m_eType;
        ucSize = pkPathData->m_ucKeySize;
        pkKeys = pkPathData->m_pkKeys;
    } else {
        eType = 0;
        ucSize = 0;
    }

    InterpFunction pfnInterp = DAT_145c0acd0[eType];
    NiPoint3 kResult;
    pfnInterp(fNormTime, (const char*)pkKeys + (unsigned int)iI1 * ucSize,
        (const char*)pkKeys + (unsigned int)iI2 * ucSize, &kResult);
    return kResult;
}
}   // namespace f4m_141c22390

// @f4 0x141c232c0
// NiPathInterpolator::SetConstantVelocityData   nipathinterpolator.cpp:265
namespace f4m_141c232d0 {
// Computes the object's current value.  src: reasoned name
extern "C" float NiPathInterpolator_GetTotalPathLength(void* aSelf);

// The object.  src: reasoned name
struct Self
{
    char pad000[0x18];
    unsigned short m_uFlags18;  // 0x18
    char pad01A[0x26];
    float m_f40;                // 0x40
};

// Refreshes the value when the object is dirty.
// src: reasoned name
void NiPathInterpolator_SetConstantVelocityData(Self* self)
{
    if (self->m_uFlags18 & 1)
    {
        float* pValue = &self->m_f40;
        *pValue = NiPathInterpolator_GetTotalPathLength(self);
        self->m_uFlags18 &= 0xFFFE;
    }
}
}   // namespace f4m_141c232d0

// @f4 0x141c23480
// NiPathInterpolator::GetActiveTimeRangeImpl   nipathinterpolator.cpp:974
namespace f4m_141c23490 {
void* NiKeyBasedInterpolator_GetChannelTimeRange(void* a, uint16_t b, float* c, float* d);
void* NiPathInterpolator_GetActiveTimeRangeImpl(void* a, float* b, float* c) { return NiKeyBasedInterpolator_GetChannelTimeRange(a, 1, b, c); }
}   // namespace f4m_141c23490

// @f4 0x141c234a0
// CreateNS_NiPathInterpolator::Create   nipathinterpolator.cpp:832
namespace f4m_141c234b0 {
void NiPathInterpolator_CreateObject_f();

void CreateNS_NiPathInterpolator_Create(void)
{
    NiPathInterpolator_CreateObject_f();
    return;
}
}   // namespace f4m_141c234b0

// @f4 0x141c234b0
// NiBinaryStreamLoad<short>   nibinaryloadsave.h:36
namespace f4m_141c234c0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_f(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c234c0

// @f4 0x141c234d0
// NiBinaryStreamLoad<NiTFlags<unsigned short,NiPathInterpolator> >   nibinaryloadsave.h:36
namespace f4m_141c234e0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_2(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c234e0

// @f4 0x141c234f0
// NiBinaryStreamLoadEnum<enum NiPathInterpolator::BankDir>   nibinaryloadsave.h:77
namespace f4m_141c23500 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_f(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c23500

// @f4 0x141c23510
// NiBinaryStreamSave<short>   nibinaryloadsave.h:92
namespace f4m_141c23520 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<short>(NiBinaryStream& stream, short* values, uint32_t count)
{
    uint32_t elementSize = sizeof(short);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c23520

// @f4 0x141c23530
// NiBinaryStreamSave<NiTFlags<unsigned short,NiPathInterpolator> >   nibinaryloadsave.h:92
namespace f4m_141c23540 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)
class NiPathInterpolator;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiPathInterpolator>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiPathInterpolator>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiPathInterpolator>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c23540

// @f4 0x141c23550
// NiBinaryStreamSaveEnum<enum NiPathInterpolator::BankDir>   nibinaryloadsave.h:130
namespace f4m_141c23560 {
struct PositionTrackingStream141c23560 {
    typedef size_t (*Transfer)(PositionTrackingStream141c23560*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c23560(PositionTrackingStream141c23560* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c23560

// @f4 0x141c23570
// NiStreamLoadBinary<short>   nistream.inl:22
namespace f4m_141c23580 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiStreamLoadBinary_f(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141c23580

// @f4 0x141c235a0
// NiStreamLoadBinary<NiTFlags<unsigned short,NiPathInterpolator> >   nistream.inl:22
namespace f4m_141c235b0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiStreamLoadBinary_2(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141c235b0

// @f4 0x141c235d0
// NiStreamLoadEnum<enum NiPathInterpolator::BankDir>   nistream.inl:42
namespace f4m_141c235e0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c235e0

// @f4 0x141c23600
// NiStreamSaveBinary<short>   nistream.inl:48
namespace f4m_141c23610 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141c23610

// @f4 0x141c23630
// NiStreamSaveBinary<NiTFlags<unsigned short,NiPathInterpolator> >   nistream.inl:48
namespace f4m_141c23640 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_2(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141c23640

// @f4 0x141c23660
// NiStreamSaveEnum<enum NiPathInterpolator::BankDir>   nistream.inl:69
namespace f4m_141c23670 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c23670

// @f4 0x141c236c0
// NiPosData::NiPosData   niposdata.inl:17
namespace f4m_141c236d0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142e1d818[];
void NiObject_ctor(Object* apThis);

Object* NiPosData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e1d818;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_141c236d0

// @f4 0x141c23710
// NiPointer<NiPosData>::operator=   nismartpointer.h:155
namespace f4m_141c23720 {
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
}   // namespace f4m_141c23720

// @f4 0x141c23780
// NiPathInterpolator::`scalar deleting destructor'
namespace f4m_141c23790 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPathInterpolator_dtor(void*, int);

void* NiPathInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPathInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c23790

// @f4 0x141c237e0
// NiPosData::`scalar deleting destructor'
namespace f4m_141c237f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPosData_dtor(void*, int);

void* NiPosData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPosData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c237f0

// @f4 0x141c23a40
// NiPathInterpolator::GetRTTI   nipathinterpolator.h:35
namespace f4m_141c23a50 {
struct NiRTTI;
extern const NiRTTI NiPathInterpolator_ms_RTTI;

class NiPathInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPathInterpolator::GetRTTI() const
{
    return &NiPathInterpolator_ms_RTTI;
}
}   // namespace f4m_141c23a50

// @f4 0x141c23a50
// NiPosData::GetRTTI   niposdata.h:32
namespace f4m_141c23a60 {
struct NiRTTI;
extern const NiRTTI NiPosData_ms_RTTI;

class NiPosData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPosData::GetRTTI() const
{
    return &NiPosData_ms_RTTI;
}
}   // namespace f4m_141c23a60

// @f4 0x141c23a60
// NiPathInterpolator::GetSmoothing   nipathinterpolator.inl:138
namespace f4m_141c23a70 {
struct Self141c23a70 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float NiPathInterpolator_GetSmoothing(Self141c23a70* self)
{
    return self->value;
}
}   // namespace f4m_141c23a70

// @f4 0x141c23a70
// NiAnimationKey::GetTime   nianimationkey.inl:35
namespace f4m_141c23a80 {
// Returns the float stored at the start of the given object.
float NiAnimationKey_GetTime(const float* value)
{
    return *value;
}
}   // namespace f4m_141c23a80

// @f4 0x141c23a80
// NiQuatTransform::MakeInvalid   niquattransform.inl:177
namespace f4m_141c23a90 {
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

struct Point3
{
    float x;
    float y;
    float z;
};

struct AnimationTransform
{
    Quaternion rotation;
    Point3 translation;
    float scale;
};

void NiQuatTransform_MakeInvalid(AnimationTransform* transform)
{
    const float invalid = -FLT_MAX;
    transform->rotation.w = invalid;
    transform->translation.x = invalid;
    transform->scale = invalid;
}
}   // namespace f4m_141c23a90

// @f4 0x141c23aa0
// NiPointer<NiPosData>::Release   nismartpointer.h:82
namespace f4m_141c23ab0 {
// A reference-counted object: vtable pointer at offset 0, 32-bit refcount at offset 8.
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

// NiPointer_Release: release a reference.  When the count reaches zero, dispatch the
// object's virtual cleanup (vtable slot 1) with the object as `this`.
void NiPointer_Release(void*, RefCounted* obj)
{
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;
    typedef void (*DestroyFn)(RefCounted*);
    ((DestroyFn)obj->vtable[1])(obj);
}
}   // namespace f4m_141c23ab0

// @f4 0x141c23ac0
// NiPathInterpolator::SetAllowFlip   nipathinterpolator.inl:71
namespace f4m_141c23ad0 {
// NiPathInterpolator_SetAllowFlip: sets or clears flag 0x4 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23ad0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void NiPathInterpolator_SetAllowFlip(bool a_set);
};

void Object_141c23ad0::NiPathInterpolator_SetAllowFlip(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_141c23ad0

// @f4 0x141c23ae0
// NiPathInterpolator::SetBank   nipathinterpolator.inl:81
namespace f4m_141c23af0 {
// NiPathInterpolator_SetBank: sets or clears flag 0x8 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23af0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void NiPathInterpolator_SetBank(bool a_set);
};

void Object_141c23af0::NiPathInterpolator_SetBank(bool a_set)
{
    if (a_set) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
}
}   // namespace f4m_141c23af0

// @f4 0x141c23b00
// NiPathInterpolator::SetBankDir   nipathinterpolator.inl:91
namespace f4m_141c23b10 {
struct Object_141c23b10
{
    uint8_t unk00[0x54];
    uint32_t value; // 0x54
};

// Sets the 32-bit field at offset 0x54.
void NiPathInterpolator_SetBankDir(Object_141c23b10* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141c23b10

// @f4 0x141c23b10
// NiTFlags<unsigned short,NiPathInterpolator>::SetBit   niflags.h:43
namespace f4m_141c23b20 {
void NiTFlags_SetBit(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}
}   // namespace f4m_141c23b20

// @f4 0x141c23b30
// NiPathInterpolator::SetBit   nipathinterpolator.h:39
namespace f4m_141c23b40 {
struct Object
{
    uint8_t unknown000[0x18];
    uint16_t unknown018;
};

void NiPathInterpolator_SetBit(Object* object, bool set, uint16_t mask)
{
    if (set)
        object->unknown018 |= mask;
    else
        object->unknown018 &= ~mask;
}
}   // namespace f4m_141c23b40

// @f4 0x141c23b50
// NiPathInterpolator::SetCVDataNeedsUpdate   nipathinterpolator.inl:173
namespace f4m_141c23b60 {
// NiPathInterpolator_SetCVDataNeedsUpdate: sets or clears flag 0x1 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void NiPathInterpolator_SetCVDataNeedsUpdate(bool a_set);
};

void Object_141c23b60::NiPathInterpolator_SetCVDataNeedsUpdate(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace f4m_141c23b60

// @f4 0x141c23b70
// NiPathInterpolator::SetConstVelocity   nipathinterpolator.inl:101
namespace f4m_141c23b80 {
extern "C" float NiPathInterpolator_GetTotalPathLength(void* self);

struct Self
{
    char pad000[0x18];
    unsigned short m_uFlags;
    char pad01a[0x26];
    float m_f40;
};

void NiPathInterpolator_SetConstVelocity(Self* self, bool a2)
{
    if (a2)
    {
        self->m_uFlags |= 0x10;
        if (self->m_uFlags & 1)
        {
            float& f = self->m_f40;
            f = NiPathInterpolator_GetTotalPathLength(self);
            self->m_uFlags &= 0xFFFE;
        }
    }
    else
    {
        self->m_uFlags &= 0xFFEF;
    }
}
}   // namespace f4m_141c23b80

// @f4 0x141c23ca0
// NiPathInterpolator::Update   nipathinterpolator.h:137
namespace f4m_141c23cb0 {
void NiInterpolator_Update();

void NiPathInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c23cb0

// @f4 0x141c23cb0
// NiPathInterpolator::Update   nipathinterpolator.h:139
namespace f4m_141c23cc0 {
void NiInterpolator_Update_2();

void NiPathInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c23cc0

// @f4 0x141c23cc0
// NiPathInterpolator::Update   nipathinterpolator.h:138
namespace f4m_141c23cd0 {
void NiInterpolator_Update_3();

void NiPathInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c23cd0

// @f4 0x141c23cd0
// NiPathInterpolator::Update   nipathinterpolator.h:140
namespace f4m_141c23ce0 {
void NiInterpolator_Update_4();

void NiPathInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c23ce0

// @f4 0x141c23ce0
// NiPathInterpolator::Update   nipathinterpolator.h:136
namespace f4m_141c23cf0 {
void NiInterpolator_Update_5();

void NiPathInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c23cf0

// @f4 0x142af0b20
// `dynamic initializer for 'NiPathInterpolator::ms_RTTI''   nipathinterpolator.cpp:21
namespace f4m_142af0b30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPathInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPathInterpolator type by name.  src: STRING "NiPathInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPathInterpolator_ms_RTTI, "NiPathInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0b30
