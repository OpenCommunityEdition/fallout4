#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8100
// BSPSysLODModifier::GetRTTI   bspsyslodmodifier.h:30
namespace f4m_1428c8110 {
struct NiRTTI;
extern const NiRTTI BSPSysLODModifier_ms_RTTI;

class BSPSysLODModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysLODModifier::GetRTTI() const
{
    return &BSPSysLODModifier_ms_RTTI;
}
}   // namespace f4m_1428c8110
