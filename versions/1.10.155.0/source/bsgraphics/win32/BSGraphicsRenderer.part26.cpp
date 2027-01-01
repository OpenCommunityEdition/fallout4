#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af65e0
// BSGraphics::`dynamic initializer for 'gRenderer''   bsgraphicsrenderer.cpp:214
namespace f4m_142af65f0 {
extern uint64_t BSGraphics_pData;
extern volatile uint64_t BSGraphics_pDefaultContext;
extern uint64_t DAT_1461e0910;
extern uint64_t DAT_1461e2658;
extern uint64_t DAT_1461e2660;
extern uint64_t DAT_1461e2668;
extern uint64_t DAT_1461e2670;
extern uint64_t DAT_1461e2678;
extern uint64_t DAT_1461e2680;
extern uint64_t DAT_1461e2688;
extern uint64_t DAT_1461e2690;
extern uint64_t DAT_1461e2698;
extern uint64_t DAT_1461e26a0;
extern uint64_t DAT_1461e26a8;
extern uint64_t DAT_1461e26b0;
extern uint64_t DAT_1461e26b8;
extern uint64_t DAT_1461e26c0;
extern uint64_t DAT_1461e26c8;
extern uint64_t DAT_1461e26d0;
extern uint64_t DAT_1461e26d8;
extern __m128i DAT_1461e26e0;

extern __declspec(thread) uint64_t BSGraphics_pCurContext;

extern "C" void BSGraphics_RendererData_ctor(uint64_t self);
extern "C" void atexit_f(void* fn);
extern "C" void BSGraphics_destroy_gRenderer(void);

void BSGraphics_init_gRenderer(void)
{
    BSGraphics_RendererData_ctor((uint64_t)&DAT_1461e0910);
    BSGraphics_pData = (uint64_t)&DAT_1461e0910;
    uint64_t mem = BSGraphics_pCurContext;
    if (mem == 0)
        mem = BSGraphics_pDefaultContext;
    mem += 0x1b70;
    __m128i zero = _mm_setzero_si128();
    DAT_1461e0910 = mem;
    DAT_1461e2660 = 0;
    DAT_1461e2680 = 0;
    DAT_1461e26a0 = 0;
    DAT_1461e26e0 = zero;
    DAT_1461e26c0 = 0;
    DAT_1461e2668 = 0;
    DAT_1461e2688 = 0;
    DAT_1461e26a8 = 0;
    DAT_1461e26c8 = 0;
    DAT_1461e2670 = 0;
    DAT_1461e2690 = 0;
    DAT_1461e26b0 = 0;
    DAT_1461e26d0 = 0;
    DAT_1461e2678 = 0;
    DAT_1461e2698 = 0;
    DAT_1461e26b8 = 0;
    DAT_1461e26d8 = 0;
    DAT_1461e2658 = 0;
    atexit_f((void*)&BSGraphics_destroy_gRenderer);
}
}   // namespace f4m_142af65f0

// @f4 0x142af66d0
// BSGraphics::`dynamic initializer for 'pAlphaTestMergeInstancedZPrePassDrawDataA''   bsgraphicsrenderer.cpp:9523
namespace f4m_142af66e0 {
extern unsigned char DAT_146425328[];

void BSGraphics_init_pAlphaTestMergeInstancedZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(DAT_146425328);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x38;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace f4m_142af66e0

// @f4 0x142af6700
// BSGraphics::`dynamic initializer for 'pAlphaTestZPrePassDrawDataA''   bsgraphicsrenderer.cpp:9520
namespace f4m_142af6710 {
struct Slot48 { void* pad; void* a; void* b; char rest[0x30]; };
extern Slot48 DAT_1461e5328[];
void ClearSlotTable_142af6710() { Slot48* p = DAT_1461e5328; for (int i = 0x3fff; i >= 0; --i, ++p) { p->a = 0; p->b = 0; } }
}   // namespace f4m_142af6710

// @f4 0x142af6730
// BSGraphics::`dynamic initializer for 'pFPAlphaTestZPrePassDrawDataA''   bsgraphicsrenderer.cpp:9521
namespace f4m_142af6740 {
extern unsigned char DAT_146305338[];

void BSGraphics_init_pFPAlphaTestZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(DAT_146305338);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x48;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace f4m_142af6740

// @f4 0x142af6760
// BSGraphics::`dynamic initializer for 'strShaderIDPath''   bsgraphicsrenderer.cpp:211
namespace f4m_142af6770 {
// src: placeholder name BSGraphics_init_strShaderIDPath (dynamic initializer for 'strShaderIDPath', PC_PDB_2019 0x142af6770)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;
extern void BSGraphics_destroy_strShaderIDPath();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_strShaderIDPath);
    }
};

int BSGraphics_init_strShaderIDPath()
{
    reinterpret_cast<SettingInit &>(BSGraphics_strShaderIDPath).SettingInit::SettingInit();
    return atexit(BSGraphics_destroy_strShaderIDPath);
}
}   // namespace f4m_142af6770
