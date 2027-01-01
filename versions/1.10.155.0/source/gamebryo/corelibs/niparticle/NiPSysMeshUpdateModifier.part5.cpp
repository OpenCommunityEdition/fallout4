#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c65f70
// NiPSysMeshUpdateModifier::GetRTTI   nipsysmeshupdatemodifier.h:26
namespace f4m_141c65f80 {
struct NiRTTI;
extern const NiRTTI NiPSysMeshUpdateModifier_ms_RTTI;

class NiPSysMeshUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshUpdateModifier::GetRTTI() const
{
    return &NiPSysMeshUpdateModifier_ms_RTTI;
}
}   // namespace f4m_141c65f80
