#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc4a50
// NiCullingProcess::NiCullingProcess   nicullingprocess.cpp:31
namespace f4m_141bc4a60 {
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane();
};
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(float,float,float,float,float,float,bool);
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};
class NiVisibleArray;
class NiCamera;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
};
// src: PC_PDB_2019 0x141bc4a60
NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet)
    : m_bUseVirtualAppend(false), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0,0,0,0,0,0,false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{}
}   // namespace f4m_141bc4a60

// @f4 0x141bc4bd0
// NiCullingProcess::NiCullingProcess   nicullingprocess.cpp:43
namespace f4m_141bc4be0 {
// src: PC_PDB_2019 0x141bc4be0
struct NiPlane { float v[4]; NiPlane(); };
struct NiFrustum {
    float l, r, t, b, n, f; bool o;
    NiFrustum(float l_, float r_, float t_, float b_, float n_, float f_, bool o_);
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBaseActive;
    unsigned int pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBaseActive(0x3f) {}
};
struct NiVisibleArray;
struct NiCamera;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates;
    bool bUpdateAccumulateFlag;
    bool bIgnorePreprocess;
    bool bCustomCullPlanes;
protected:
    NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend);
};

NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend)
    : m_bUseVirtualAppend(bUseVirtualAppend), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0, 0, 0, 0, 0, 0, false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{
    m_pkVisibleSet = pkVisibleSet;
    m_pkCamera = 0;
}
}   // namespace f4m_141bc4be0

// @f4 0x141bc4df0
// NiCullingProcess::Process   nicullingprocess.cpp:63
namespace f4m_141bc4e00 {
struct NiCullingProcess {
    uint8_t unknownPrefix[0x9c];
    int32_t field_9c;
    uint8_t unknownMiddle[0x7e];
    uint8_t field_11e;
};

struct NiAVObject {
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57(NiCullingProcess* cullingProcess);
    uint8_t unknownPrefix[0x100];
    uint64_t flags;
};

void NiCullingProcess_DoCulling(NiCullingProcess* cullingProcess, NiAVObject* object);

void NiCullingProcess_Process_2(NiCullingProcess* cullingProcess, NiAVObject* object)
{
    uint64_t flags = object->flags;
    const bool hasBit26 = ((flags >> 26) & 1) != 0;
    if (hasBit26 && cullingProcess->field_11e == 0) {
        const bool hasBit39 = ((flags >> 39) & 1) != 0;
        if (hasBit39) {
            return;
        }
    } else {
        const bool hasBit11 = ((flags >> 11) & 1) != 0;
        if (!hasBit11 && cullingProcess->field_9c != 0) {
            return NiCullingProcess_DoCulling(cullingProcess, object);
        }
    }
    object->VirtualSlot57(cullingProcess);
}
}   // namespace f4m_141bc4e00

// @f4 0x142aef600
// `dynamic initializer for 'NiCullingProcess::ms_RTTI''   nicullingprocess.cpp:20
namespace f4m_142aef610 {
extern unsigned char NiCullingProcess_ms_RTTI;
extern void NiRTTI_ctor(void* type, const char* name, void* parent);

// src: STRING "NiCullingProcess".
void RegisterNiCullingProcessType()
{
    NiRTTI_ctor(&NiCullingProcess_ms_RTTI, "NiCullingProcess", 0);
}
}   // namespace f4m_142aef610
