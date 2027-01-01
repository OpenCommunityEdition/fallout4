#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142896660
// BSShaderRenderTargets::GetSAOZMipCount   bsshaderrendertargets.cpp:767
namespace f4m_142896670 {
// mov eax, dword ptr [rip -> BSShaderRenderTargets_saoZMipCount]. // src: reasoned name

extern "C" { extern int BSShaderRenderTargets_saoZMipCount; }

int BSShaderRenderTargets_GetSAOZMipCount(void)
{
    return BSShaderRenderTargets_saoZMipCount;
}
}   // namespace f4m_142896670

// @f4 0x142896670
// BSShaderRenderTargets::Create   bsshaderrendertargets.cpp:219
namespace f4m_142896680 {
// Creates the renderer's colour, depth and cube render targets at start-up.

struct ColorTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    unsigned char copyable;
    unsigned char unorderedAccess;
    unsigned char mipGeneration;
    unsigned char unk13;
    int mipLevel;
    unsigned parentTarget;
    bool dynamicResolution;
    ColorTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e, int mip, unsigned parent, bool dynamic)
        : width(w), height(h), format(fmt), multiSample(0), copyable(a), unorderedAccess(b), mipGeneration(c),
          unk13(e), mipLevel(mip), parentTarget(parent), dynamicResolution(dynamic) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct DepthTarget {
    unsigned width;
    unsigned height;
    unsigned arraySize;
    unsigned format;
    unsigned multiSample;
    unsigned char stencil;
    unsigned char unk15;
    unsigned char use16bit;
    unsigned char unk17;
    DepthTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e)
        : width(w), height(h), arraySize(1), format(fmt), multiSample(0), stencil(a), unk15(b), use16bit(c),
          unk17(e) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct CubeTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    bool mipGeneration;
    int unk14;
    int unk18;
    int unk1C;
    unsigned unk20;
    CubeTarget(unsigned w, unsigned h, unsigned fmt)
        : width(w), height(h), format(fmt), multiSample(0), mipGeneration(false), unk14(-1), unk18(-1), unk1C(-1),
          unk20(0) {}
};

struct TargetManager;
struct RenderSettings;
extern RenderSettings ImageSpaceEffectHDR_spAdaptedLight;
extern TargetManager BSGraphics_gRenderTargetManager;
extern unsigned DAT_146541f68, DAT_146541f6c, BSShaderRenderTargets_saoZMipCount;
extern unsigned SAVEGAME_SCREENSHOT_DIMS, DAT_1438ca54c, SAVEGAME_SCREENSHOT_DIMS_WS, DAT_1438ca554;
extern unsigned MAX_LENSFLARE_LIGHTS, DAT_1438ca508, DAT_1438ca520, DAT_1438ca538, DAT_1438c99a8;
extern bool DAT_146721bc6, DAT_146721bc7, DAT_1438c9410, DAT_1438c9ef0;
extern const float DAT_142c67568;
void ImageSpaceTexture_ClearTexture(RenderSettings*);
void BSGraphics_RenderTargetManager_CreateRenderTarget(TargetManager*, unsigned, const ColorTarget*, unsigned char);
void BSGraphics_RenderTargetManager_CreateDepthStencilTarget(TargetManager*, unsigned, const DepthTarget*, unsigned char);
void BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(TargetManager*, unsigned, const CubeTarget*, unsigned char);
void NVGodrays_GetBufferProperties(unsigned*, unsigned*);
inline void ColorTarget::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateRenderTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }
inline void DepthTarget::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateDepthStencilTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }

void BSShaderRenderTargets_Create() {
    ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    unsigned width = DAT_146541f68;
    unsigned height = DAT_146541f6c;
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(14);
        t.Create(13, 0);
        t.unorderedAccess = 1;
        t.Create(2);
        t.copyable = 0;
        t.Create(1);
        t.dynamicResolution = false;
        DepthTarget d(width, height, 0, 1, 0, 1, 0);
        d.Create(4, 0);
        d.unk15 = 1;
        d.Create(1);
    }
    {
        ColorTarget t(width, height, 10, 0, 0, 0, 0, -1, 0, false);
        t.Create(84);
        t.Create(85);
    }
    {
        ColorTarget t(width >> 1ull, height >> 1ull, 29, 0, 0, 0, 0, -1, 0, false);
        ColorTarget n(width >> 1ull, height >> 1ull, 34, 0, 0, 0, 0, -1, 0, false);
        ColorTarget s(width >> 1ull, height >> 1ull, 41, 0, 0, 0, 0, -1, 0, false);
        DepthTarget d(width >> 1ull, height >> 1ull, 0, 1, 0, 1, 0);
        t.Create(5);
        t.Create(6, 0);
        t.Create(7);
        n.Create(4);
        d.Create(2, 0);
        s.Create(8);
    }
    {
        bool wide = !((float)height / (float)width >= DAT_142c67568);
        ColorTarget t(wide ? SAVEGAME_SCREENSHOT_DIMS_WS : SAVEGAME_SCREENSHOT_DIMS, wide ? DAT_1438ca554 : DAT_1438ca54c, 28, 0, 0, 0, 1, -1,
                      0, false);
        t.Create(3);
    }
    {
        ColorTarget t(128, 102, 87, 0, 0, 0, 1, -1, 0, false);
        t.Create(99, 2);
    }
    {
        ColorTarget t(width / 4, height / 4, 26, 0, 1, 0, 0, -1, 0, false);
        t.Create(68);
        t.Create(69);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(15);
        t.Create(62);
        t.Create(63);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(64);
    }
    {
        ColorTarget t(width, height, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(27);
        t.Create(28, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(26);
        if (DAT_146721bc6)
            t.Create(31);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(30);
        t.dynamicResolution = false;
        t.unorderedAccess = 1;
        t.Create(37);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(58);
        t.Create(59);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(39);
    }
    {
        ColorTarget t(width, height, 34, 0, 0, 0, 0, -1, 0, true);
        t.Create(32);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(19);
    }
    {
        ColorTarget t(width / 2, height / 2, 61, 0, 0, 0, 1, -1, 0, true);
        t.Create(20);
    }
    {
        ColorTarget t(width / 2, height / 2, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(21, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(22, 0);
    }
    {
        ColorTarget t(width / 2, height / 2, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(23, 0);
    }
    {
        DepthTarget d(width / 2, height / 2, 0, 1, 0, 1, 0);
        d.Create(11, 0);
    }
    {
        ColorTarget t(512, 512, 61, 0, 0, 0, 0, -1, 0, true);
        t.Create(86, 0);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 0, 1);
        d.Create(8);
    }
    {
        ColorTarget t(width / 4, height / 4, 24, 0, 1, 0, 0, -1, 0, false);
        t.Create(24);
        t.Create(25);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(38, 0);
    }
    {
        ColorTarget t(width, height, 41, 0, 1, 1, 0, -1, 0, false);
        t.Create(40);
    }
    {
        unsigned smaller = DAT_146541f68 <= DAT_146541f6c ? DAT_146541f68 : DAT_146541f6c;
        unsigned levels = 0;
        while (smaller >= (1u << levels))
            ++levels;
        BSShaderRenderTargets_saoZMipCount = levels > 5 ? 5 : levels;
        for (unsigned i = 0; i < BSShaderRenderTargets_saoZMipCount; ++i) {
            unsigned h = height >> i;
            unsigned w = width >> i;
            if (!h || !w) {
                BSShaderRenderTargets_saoZMipCount = i;
                break;
            }
            ColorTarget t(w, h, 41, 0, 1, 0, 0, -1, 0, false);
            t.mipLevel = (int)i;
            t.parentTarget = 40;
            t.Create(41 + i);
        }
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(52);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(53);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(54);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(55);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(56);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(57, 0);
    }
    {
        ColorTarget t(MAX_LENSFLARE_LIGHTS, 1, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(65, 0);
    }
    {
        ColorTarget t(DAT_1438ca508, DAT_1438ca520, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(60);
        t.Create(61);
    }
    {
        DepthTarget d(DAT_1438ca508, DAT_1438ca520, 0, 1, 0, 1, 1);
        d.Create(3, 0);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 1, 0, -1, 0, true);
        t.Create(16, 2);
        t.Create(17, 2);
        t.Create(18, 2);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(29);
    }
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(33);
        if (DAT_146721bc7)
            t.Create(34);
        if (DAT_1438c9410) {
            t.unorderedAccess = 1;
            t.dynamicResolution = false;
            t.Create(35);
            if (DAT_146721bc7)
                t.Create(36);
        }
    }
    {
        DepthTarget d(DAT_1438ca538, DAT_1438ca538, 0, 1, 1, 0, 1);
        d.Create(5);
        d.arraySize = DAT_1438c99a8;
        d.Create(6);
    }
    {
        ColorTarget t(512, 512, 10, 0, 0, 0, 0, -1, 0, true);
        t.Create(10);
        t.Create(11);
    }
    {
        CubeTarget c(512, 512, 26);
        BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(&BSGraphics_gRenderTargetManager, 0, &c, 1);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 1, 0);
        d.Create(7, 0);
    }
    for (unsigned slot = 70; width > 1 || height > 1; ++slot) {
        if (width % 4 == 0)
            width = width / 4;
        else
            width = width / 4 + 1;
        if (width < 1)
            width = 1;
        if (height % 4 == 0)
            height = height / 4;
        else
            height = height / 4 + 1;
        if (height < 1)
            height = 1;
        ColorTarget t(width, height, 26, 0, 1, 0, 0, -1, 0, false);
        if (slot == 70 || (height == 1 && width == 1)) {
            t.Create(slot);
            if (height == 1 && width == 1)
                t.Create(++slot);
        } else {
            t.Create(slot, 0);
            if (height == 1 && width == 1)
                t.Create(++slot);
        }
    }
    if (DAT_1438c9ef0) {
        unsigned quality;
        unsigned format;
        NVGodrays_GetBufferProperties(&quality, &format);
        DepthTarget d(1, 1, format, 1, 0, 1, 0);
        d.Create(10);
    }
}
}   // namespace f4m_142896680

// @f4 0x1428975b0
// <lambda_c92cf1b4420fa7137b4bbce5faa387b0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428975c0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c92cf1b4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428975c0

// @f4 0x142897640
// <lambda_d5f144a11538e16dc9e4bb3b0365a709>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142897650 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d5f144a1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142897650

// @f4 0x142897660
// <lambda_d5f144a11538e16dc9e4bb3b0365a709>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142897670 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d5f144a1(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142897670

// @f4 0x142b4ee70
// `dynamic initializer for 'uPipboyTargetWidth''   bsshaderrendertargets.cpp:28
namespace f4m_142b4ee80 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting uPipboyTargetWidth_f;   // INIPrefSetting "uPipboyTargetWidth:Display"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void destroy_uPipboyTargetWidth();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uPipboyTargetWidth:Display": registers it with the INIPrefSettingCollection.
// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at uPipboyTargetWidth_f)
void InitINIPrefSetting_uPipboyTargetWidth_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&uPipboyTargetWidth_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_uPipboyTargetWidth);
}
}   // namespace f4m_142b4ee80

// @f4 0x142c0b520
// `dynamic atexit destructor for 'uPipboyTargetWidth''
namespace f4m_142c0b530 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* uPipboyTargetWidth_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at uPipboyTargetWidth_f)
void DestroyINIPrefSetting_uPipboyTargetWidth_Display()
{
	uPipboyTargetWidth_f = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&uPipboyTargetWidth_f));
	Setting_dtor(&uPipboyTargetWidth_f);
}
}   // namespace f4m_142c0b530
