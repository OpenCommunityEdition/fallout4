#include "f4_common.h"
#include <math.h>

// @f4 0x142557f40
// PathSmootherAddNodeForWaterPath::operator()   bspathingnodegenerator.cpp:333
namespace f4m_142557f50 {
struct Position_142557f50 { float x, y, z; };

struct Element_142557f50
{
    Element_142557f50(const Element_142557f50& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position_142557f50 pos;     // 0x18
};

bool BSNavmeshMath_SnapPointToPlane(const Position_142557f50* pos, void* a, void* b, float* out);
bool BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const Position_142557f50* pos, float* out);
void BSTArray_Add(void* self, const Element_142557f50* element);

class Owner_142557f50
{
public:
    char pad[0x40];
    void* first;    // 0x40
    void* second;   // 0x48
    bool PathSmootherAddNodeForWaterPath_op_call(const Element_142557f50* request);
};

bool Owner_142557f50::PathSmootherAddNodeForWaterPath_op_call(const Element_142557f50* request)
{
    Element_142557f50 element(*request);
    float lowZ = element.pos.z;
    float highZ = element.pos.z;
    if (BSNavmeshMath_SnapPointToPlane(&element.pos, first, second, &lowZ)
        && BSNavmesh_ComputeTriangleZForLocation(request->target, request->id, &request->pos, &highZ)
        && lowZ < highZ)
        BSTArray_Add(this, &element);
    return true;
}
}   // namespace f4m_142557f50
