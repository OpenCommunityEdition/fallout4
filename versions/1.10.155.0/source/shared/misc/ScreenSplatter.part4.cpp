#include "f4_common.h"
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "NiRefObject.h"

// @f4 0x142b5b2a0
// `dynamic atexit destructor for 'ScreenSplatter::spCamera''
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_142b5b2b0 {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

extern NiRefObject* ScreenSplatter_spCamera;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spCamera()
{
    if (ScreenSplatter_spCamera)
        ScreenSplatter_spCamera->DecRefCount();
}
}   // namespace f4m_142b5b2b0
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
