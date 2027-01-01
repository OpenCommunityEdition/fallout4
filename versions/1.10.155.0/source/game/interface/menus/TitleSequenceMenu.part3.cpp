#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"

// @f4 0x142acf280
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142acf290 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acf290()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acf290

// @f4 0x142acf2d0
// `dynamic initializer for 'g_TitleSequenceMenuFactory''   titlesequencemenu.cpp:16
namespace f4m_142acf2e0 {
// dynamic initializer for 'g_TitleSequenceMenuFactory'  // src: PDB 1.10.155

extern const char g_pTitleSequenceMenuNameA_f[];     // g_pTitleSequenceMenuNameA  // src: STRING "TitleSequenceMenu"
extern void* DAT_1458d0898;            // the shared UI instance (pinstanceS)
extern unsigned char DAT_145a66dd0[];  // static buffer backing the UI instance

// TMenuFactory<TitleSequenceMenu>::CreateMenu  // src: PDB 1.10.155
void* TMenuFactory_CreateMenu(const void* message);

// UI::UI, constructed in place in its static buffer  // src: PDB 1.10.155
void* UI_ctor(void* instanceBuffer);

// UI::RegisterMenu  // src: PDB 1.10.155
typedef void* (*CreateMenuFn)(const void*);
void UI_RegisterMenu(void* ui, const char* menuName, CreateMenuFn factory, void* reserved);

void init_g_TitleSequenceMenuFactory()
{
    void* ui = DAT_1458d0898;
    if (ui == NULL) {
        ui = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    UI_RegisterMenu(ui, g_pTitleSequenceMenuNameA_f, TMenuFactory_CreateMenu, NULL);
}
}   // namespace f4m_142acf2e0
