#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d83140
// bhkNPCollisionObject::GetRTTI   bhknpcollisionobject.h:122
namespace f4m_141d83150 {
class NiRTTI;
class bhkNPCollisionObject;
extern const NiRTTI bhkNPCollisionObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObject_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObject_GetRTTI(const bhkNPCollisionObject*)
{
    return &bhkNPCollisionObject_ms_RTTI;
}
}   // namespace f4m_141d83150

// @f4 0x141d83150
// bhkNPCollisionObjectBase::GetRTTI   bhknpcollisionobject.h:47
namespace f4m_141d83160 {
class NiRTTI;
class bhkNPCollisionObjectBase;
extern const NiRTTI bhkNPCollisionObjectBase_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObjectBase_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObjectBase_GetRTTI(const bhkNPCollisionObjectBase*)
{
    return &bhkNPCollisionObjectBase_ms_RTTI;
}
}   // namespace f4m_141d83160

// @f4 0x141d83160
// bhkNPCollisionObjectUnlinked::GetRTTI   bhknpcollisionobject.h:352
namespace f4m_141d83170 {
extern char bhkNPCollisionObjectUnlinked_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* bhkNPCollisionObjectUnlinked_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::bhkNPCollisionObjectUnlinked_GetRTTI() const
{
    return &bhkNPCollisionObjectUnlinked_ms_RTTI;
}
}   // namespace f4m_141d83170

// @f4 0x141d83170
// bhkNPCollisionProxyObject::GetRTTI   bhknpcollisionobject.h:375
namespace f4m_141d83180 {
class NiRTTI;
class bhkNPCollisionProxyObject;
extern const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionProxyObject_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionProxyObject_GetRTTI(const bhkNPCollisionProxyObject*)
{
    return &bhkNPCollisionProxyObject_ms_RTTI;
}
}   // namespace f4m_141d83180
