#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1401cfab0
// ConfigureFadeNodeRange   globalfunc.cpp:1329
namespace f4m_1401cfac0 {
extern float CELL_WIDTH_FLOAT;
extern float DAT_1436d4068;
extern float DAT_1436d4080;
extern float DAT_1438c4fa8;

class NiPoint3 {
public:
    NiPoint3() {}
    float x;
    float y;
    float z;
};

class NiAVObject {
public:
    char cPad00[0xBC];
    float fWorldBoundRadius;
    char cPadC0[0x5C];
    unsigned char cFadeType;
};

class BSFadeNode : public NiAVObject {
public:
    void SetRange(float afNearDist, float afFarDist);
};

class TESObjectREFR {
public:
    static NiPoint3 GetBoundMax(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x1401cfac0
void ConfigureFadeNodeRange(BSFadeNode& arFadeNode, float afCellWidthMultiplier, bool abMaxRange) {
    if (arFadeNode.cFadeType == 10) {
        arFadeNode.SetRange(DAT_1438c4fa8 * DAT_1436d4080, DAT_1438c4fa8);
        return;
    }
    float fRadius = arFadeNode.fWorldBoundRadius;
    if (fRadius < 0.001f) {
        fRadius = TESObjectREFR::GetBoundMax(&arFadeNode).z * 0.5f;
    }
    float fCellWidth = CELL_WIDTH_FLOAT;
    float fFarDist = (fCellWidth * afCellWidthMultiplier) * 0.5f - (fCellWidth * 0.5f + fRadius);
    if (!abMaxRange) {
        float fMax = fRadius * DAT_1436d4068;
        if (fRadius != 0.0f && fMax < fFarDist) {
            fFarDist = fMax;
        }
    }
    arFadeNode.SetRange(fFarDist * DAT_1436d4080, fFarDist);
}
}   // namespace f4m_1401cfac0

// @f4 0x1401cfde0
// <lambda_f103ab6d87544d8313f617a8c19c2842>::operator()   globalfunc.cpp:578
namespace f4m_1401cfdf0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct SourceData
{
    void* vtable;
    void* owner;
    const void* type;
    void* context;
    void* payload;
    uint32_t flags;
    Vector4 value;
};

struct SourceObject;
struct SourceObjectVTable
{
    void* inheritedMethods[59];
    bool (*HasValue)(SourceObject* object);
};

struct SourceObject
{
    const SourceObjectVTable* vtable;
    uint64_t objectState[9];
    const SourceData* data;
};

struct ValueRequest
{
    uint64_t requestState[39];
    SourceObject* source;
};

struct ValueOutput
{
    Vector4* value;
};

extern const void* DAT_146541fb0;

int32_t lambda_f103ab6d_op_call(ValueOutput* output, const ValueRequest& request)
{
    SourceObject* source = request.source;
    if (source && source->vtable->HasValue(source))
    {
        const SourceData* data = source->data;
        if (data && data->type == DAT_146541fb0)
        {
            Vector4* value = output->value;
            value->x = data->value.x;
            value->y = data->value.y;
            value->z = data->value.z;
            value->w = data->value.w;
        }
    }
    return output->value->w > 0.0f;
}
}   // namespace f4m_1401cfdf0

// @f4 0x1401d1f00
// NiBound::WhichSide   nibound.inl:73
namespace f4m_1401d1f10 {
class NiPlane {
public:
    NiPoint3 normal;
    float constant;
};

enum PlaneSide { Intersecting, Positive, Negative };

class NiBound {
public:
    PlaneSide WhichSide(const NiPlane& plane) const;
    NiPoint3 center;
    float radius;
};

// src: NiBound and NiPlane layouts, signed center distance and sphere radius.
PlaneSide NiBound::WhichSide(const NiPlane& plane) const
{
    float distance = plane.normal.x * center.x + plane.normal.y * center.y
                   + plane.normal.z * center.z - plane.constant;
    if (distance <= -radius)
        return Negative;
    return distance >= radius ? Positive : Intersecting;
}
}   // namespace f4m_1401d1f10
