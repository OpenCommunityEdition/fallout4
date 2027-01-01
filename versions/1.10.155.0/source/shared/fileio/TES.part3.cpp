#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109b20
// FloatToInt   bsutilities.h:163
namespace f4m_140109b30 {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace f4m_140109b30

// @f4 0x140109b30
// FloatToIntTruncate   bsutilities.h:155
namespace f4m_140109b40 {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace f4m_140109b40

// @f4 0x140109d00
// TESObjectCELL::GetChildNode   tesobjectcell.h:1272
namespace f4m_140109d10 {
extern "C" const uint8_t* TESObjectCELL_Get3D(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = TESObjectCELL_Get3D(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}
}   // namespace f4m_140109d10

// @f4 0x140109f30
// BSShaderManager::GetShadowSceneNode   bsshadermanager.h:607
namespace f4m_140109f40 {
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return BSShaderManager_St[sceneGraphIndex];
}
}   // namespace f4m_140109f40

// @f4 0x140109f80
// Sky::GetSun   sky.h:450
namespace f4m_140109f90 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Sky_GetSun(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140109f90

// @f4 0x140109fd0
// BSShaderManager::GetTimer   bsshadermanager.h:297
namespace f4m_140109fe0 {
extern "C" float DAT_146721b98[];

float BSShaderManager_GetTimer(int32_t index)
{
    float val = DAT_146721b98[index];
    return val;
}
}   // namespace f4m_140109fe0
