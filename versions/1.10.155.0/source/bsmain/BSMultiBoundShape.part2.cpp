#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141cc2bc0
// BSMultiBoundShape::RegisterStreamables   bsmultiboundshape.cpp:109
namespace f4m_141cc2bd0 {
struct Object_141cc2bd0
{
    bool BSMultiBoundShape_RegisterStreamables();
    bool NiObject_RegisterStreamables(); // the base class test
};

// Forwards to the base class test.
bool Object_141cc2bd0::BSMultiBoundShape_RegisterStreamables()
{
    return NiObject_RegisterStreamables() != false;
}
}   // namespace f4m_141cc2bd0

// @f4 0x141cc2ca0
// BSMultiBoundShape::VisibleAgainstActiveOccluders   bsmultiboundshape.cpp:166
namespace f4m_141cc2cb0 {
class NiPlane
{
public:
    NiPoint3 normal;  // 00
    float constant;   // 0C
};

class NiFrustumPlanes
{
public:
    NiPlane cullingPlanes[6];  // 00
    uint32_t activePlanes;     // 60
};

class NiCamera : public NiObject
{
public:
    uint64_t unk10;            // 10
    uint64_t unk18;            // 18
    uint64_t unk20;            // 20
    uint64_t unk28;            // 28
    uint64_t unk30;            // 30
    uint64_t unk38;            // 38
    uint64_t unk40;            // 40
    uint64_t unk48;            // 48
    uint64_t unk50;            // 50
    uint64_t unk58;            // 58
    uint64_t unk60;            // 60
    uint64_t unk68;            // 68
    uint64_t unk70;            // 70
    uint64_t unk78;            // 78
    uint64_t unk80;            // 80
    uint64_t unk88;            // 88
    uint64_t unk90;            // 90
    uint64_t unk98;            // 98
    NiPoint3 worldTranslate;   // A0
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    uint64_t unk08;               // 08
    uint64_t unk10;               // 10
    NiCamera* camera;             // 18
    uint64_t unk20;               // 20
    uint64_t unk28;               // 28
    uint64_t unk30;               // 30
    uint32_t unk38;               // 38
    NiFrustumPlanes frustumPlanes;  // 3C
    uint64_t unkA0;               // A0
    uint64_t unkA8;               // A8
    uint64_t unkB0;               // B0
    uint64_t unkB8;               // B8
    uint64_t unkC0;               // C0
    uint64_t unkC8;               // C8
    uint64_t unkD0;               // D0
    uint64_t unkD8;               // D8
    uint64_t unkE0;               // E0
    uint64_t unkE8;               // E8
    uint64_t unkF0;               // F0
    uint64_t unkF8;               // F8
    uint64_t unk100;              // 100
    uint64_t unk108;              // 108
    uint64_t unk110;              // 110
    uint64_t unk118;              // 118
    uint64_t unk120;              // 120
    uint64_t unk128;              // 128
    uint64_t unk130;              // 130
    uint64_t unk138;              // 138
    uint64_t unk140;              // 140
    uint64_t unk148;              // 148
    uint64_t unk150;              // 150
    int32_t cullMode;             // 158
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane();  // src: reasoned name (BSOcclusionPlane returns true)
    virtual bool GetIsBox();

    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    uint64_t unk20;          // 20
    uint64_t unk28;          // 28
    uint64_t unk30;          // 30
    uint64_t unk38;          // 38
    uint64_t unk40;          // 40
    uint64_t unk48;          // 48
    uint32_t frustumState;   // 50
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& viewPoint);
    const NiFrustumPlanes& GetFrustumPlanes(const NiPoint3& viewPoint);
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
    bool UpdateFrustumPlanes(const NiCamera& camera);

    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    NiFrustumPlanes frustumPlanes;  // 70
    uint32_t unkD4;                 // D4
    uint64_t unkD8;                 // D8
    NiFrustumPlanes viewPlanes;     // E0
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes& planes) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& planes) const = 0;

    bool VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder);

    uint32_t cullResult;  // 10
};

// src: PC_PDB_2019 0x141cc2cb0
bool BSMultiBoundShape::VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder)
{
    if (akCuller.cullMode == 1 || akCuller.cullMode == 3 || !apOccluder)
        return true;

    if (apOccluder->GetIsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(apOccluder);
        if (plane->frustumState == 0) {
            bool withinFrustum = plane->WithinAdjustedFrustum(akCuller.camera->worldTranslate);
            plane->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (plane->frustumState != 1) {
            return true;
        }
        const NiFrustumPlanes& occluderPlanes = plane->GetFrustumPlanes(akViewPoint);
        if (CompletelyWithinFrustum(occluderPlanes)) {
            cullResult = 2;
            return false;
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(apOccluder);
        if (box->frustumState == 0) {
            bool withinFrustum = box->WithinFrustum(*akCuller.camera, akCuller.frustumPlanes);
            box->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (box->frustumState != 1) {
            return true;
        }
        box->UpdateFrustumPlanes(*akCuller.camera);
        if (CompletelyWithinFrustum(box->frustumPlanes) && CompletelyWithinFrustum(box->viewPlanes)) {
            cullResult = 2;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141cc2cb0

// @f4 0x142af4950
// `dynamic initializer for 'BSMultiBoundShape::ms_RTTI''   bsmultiboundshape.cpp:29
namespace f4m_142af4960 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundShape_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundShape type by name.  src: STRING "BSMultiBoundShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundShape_ms_RTTI, "BSMultiBoundShape", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af4960
