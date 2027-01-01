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
