#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x142a8d440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8d450 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8d450

// @f4 0x142a8d450
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a8d460 {
struct FloatPair
{
    float first;
    float second;
};

extern FloatPair Render_Matrix3x4_Identity, DAT_1458d0818, DAT_1458d0820;
extern FloatPair DAT_1458d0828, DAT_1458d0830, DAT_1458d0838;

void init_Identity()
{
    std::memset(&Render_Matrix3x4_Identity, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0820, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0838, 0, sizeof(FloatPair));

    Render_Matrix3x4_Identity.first = 1.0f;
    DAT_1458d0820.second = 1.0f;
    DAT_1458d0838.first = 1.0f;

    std::memset(&DAT_1458d0818, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0828, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0830, 0, sizeof(FloatPair));
}
}   // namespace f4m_142a8d460

// @f4 0x142a8d5d0
// `dynamic initializer for 'g_VertibirdMenuFactory''   vertibirdmenu.cpp:21
namespace f4m_142a8d5e0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_VertibirdMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "VertibirdMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8d5e0
