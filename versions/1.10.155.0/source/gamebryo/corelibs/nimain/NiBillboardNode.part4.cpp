#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7890
// NiBillboardNode::CreateClone   nibillboardnode.cpp:275
namespace f4m_141bb78a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb78a0
{
    explicit ScopedMemoryContext_141bb78a0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bb78a0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiNode (ctor at 0x141b98920, CopyMembers at 0x141b984c0)
class __declspec(align(16)) NiNode_FUN_141b98920
{
public:
    explicit NiNode_FUN_141b98920(uint32_t childCount) throw();
    virtual ~NiNode_FUN_141b98920() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    void NiNode_CopyMembers(NiNode_FUN_141b98920* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x140 - 0x8];
};

// src: RTTI
class NiBillboardNode : public NiNode_FUN_141b98920
{
public:
    NiBillboardNode() throw() : NiNode_FUN_141b98920(0), flags(1) {}
    virtual ~NiBillboardNode() throw();

    NiBillboardNode* NiBillboardNode_CreateClone(NiCloningProcess& cloning);   // CreateClone

    uint16_t flags;     // 0x140
};

NiBillboardNode* NiBillboardNode::NiBillboardNode_CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141bb78a0 context(0x3b);
    NiBillboardNode* clone = new NiBillboardNode;
    NiNode_CopyMembers(clone, cloning);
    clone->flags = flags;
    return clone;
}
}   // namespace f4m_141bb78a0

// @f4 0x141bb7ad0
// NiBillboardNode::CreateObject   nibillboardnode.cpp:288
namespace f4m_141bb7ae0 {
struct NiBillboardNode {
    void* vtable;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142cbf678[];
extern __declspec(thread) int etMemContextS;
void NiNode_ctor(void*, uint32_t) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiBillboardNode_CreateObject()
{
    ContextGuard guard(0x3b);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    NiBillboardNode* obj = (NiBillboardNode*)MemoryManager_Allocate(DAT_1438cc980, 0x150, 0x10, true);
    if (obj)
    {
        NiNode_ctor(obj, 0);
        ((void**)obj)[0] = (void*)DAT_142cbf678;
        *(uint16_t*)((uint8_t*)obj + 0x140) = 1;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141bb7ae0

// @f4 0x141bb7c20
// NiBillboardNode::UpdateWorldData   nibillboardnode.cpp:238
namespace f4m_141bb7c30 {
// src: PC_PDB_2019 0x141bb7c30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;
class NiNode;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;         // 00
    NiCamera* pCamera;   // 08
    uint8_t unknown010[0x10];
};

// src: PDB 1.10.155 (members; the destructor in slot 0)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t unknown008[0x20];
    NiNode* m_pkParent;     // 28
    NiTransform m_kLocal;   // 30
    NiTransform m_kWorld;   // 70
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (UpdateWorldData, RotateToCamera)
class NiBillboardNode : public NiNode
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

protected:
    void RotateToCamera(const NiCamera* apCamera);
};

// The world translation and scale from the parent's world transform (the local ones at the root); the rotation is
// the camera's, when the update has one.
void NiBillboardNode::UpdateWorldData(NiUpdateData* apData)
{
    if (m_pkParent)
    {
        m_kWorld.m_Translate = m_pkParent->m_kWorld * m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_pkParent->m_kWorld.m_fScale * m_kLocal.m_fScale;
    }
    else
    {
        m_kWorld.m_Translate = m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_kLocal.m_fScale;
    }

    if (apData && apData->pCamera)
        RotateToCamera(apData->pCamera);
}
}   // namespace f4m_141bb7c30

// @f4 0x142aef3a0
// `dynamic initializer for 'NiBillboardNode::ms_RTTI''   nibillboardnode.cpp:21
namespace f4m_142aef3b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBillboardNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBillboardNode type by name.  src: STRING "NiBillboardNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBillboardNode_ms_RTTI, "NiBillboardNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142aef3b0
