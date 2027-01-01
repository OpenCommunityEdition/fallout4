#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsshader/uishaderfxinfo.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nirect.h"

class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class NiColor;
struct ApplyColorUpdateEvent;
struct BSTObjectArenaScrapAlloc;
struct GameColorData;
struct UIShaderFXInfo;
template <class T, class U, int V> class BSTObjectArena;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Movie; class Value; }}

enum class HUDColorTypes {
    NO_COLOR_MULTIPLIER,
    MENU_NO_COLOR_BACKGROUND,
    GAMEPLAY_HUD_COLOR,
    PLAYER_SET_COLOR,
    POWER_ARMOR_COLOR_ONLY,
    WARNING_COLOR,
    ALT_WARNING_COLOR,
    CUSTOM_COLOR,
};

enum class BackgroundColorTypes {
    NO_BACKGROUND_COLOR,
    GAMEPLAY_HUD_COLOR,
    PLAYER_SET_COLOR,
    POWER_ARMOR_COLOR_ONLY,
    CUSTOM_COLOR,
};

struct GameColorData {
    NiColor GameplayHUDColor;  // 0x0
    NiColor PlayerSetColor;  // 0xc
    NiColor PowerArmorHUDColor;  // 0x18
    NiColor HUDWarningColor;  // 0x24
    NiColor HUDAltWarningColor;  // 0x30
    NiColor PlayerSetBackgroundColor;  // 0x3c
    NiColor PowerArmorBackgroundColor;  // 0x48
    NiColor GameplayHUDBackgroundColor;  // 0x54
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    struct ShaderFXBounds {
        ShaderFXBounds(const NiRect<float> & arBounds, float aAlpha) : Bounds(arBounds), Alpha(aAlpha) {}
        NiRect<float> Bounds;  // 0x0
        float Alpha;  // 0x10
    };
    typedef BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32> BoundsArena;
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arColorFXInfosA, BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arBackgroundFXInfosA) const;
    virtual ~BSGFxShaderFXTarget();
    BSGFxShaderFXTarget(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie & arParentObject, const char * arObjectInit);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value & arParentObject, const char * arObjectInit);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value & arFlashObject);
    void EnableShadedBackground(const NiColor & arBackgroundColor, float aBackgroundRectScale);
    void EnableShadedBackground(BackgroundColorTypes arBackgroundColor, float aBackgroundRectScale);
    void EnableVerticalGradient();
    void SetBackgroundEnabled(bool aEnabled);
    void SetToHUDColor(bool aUseWarningColor);
    void CreateAndSetFiltersToHUD(HUDColorTypes aeColorType, float aBrightness);
    void CreateAndSetFiltersToColor(unsigned int aColorRed, unsigned int aColorGreen, unsigned int aColorBlue, float aBrightness);
    void CreateAndSetFiltersToColor(const NiColor & arColor, float aBrightness);
    void SetUseAlphaForDropshadow(bool aUseAlpha);
    bool ShouldProvideQuads() const;
    static void SetGameColors(const GameColorData & arGameColors);
    HUDColorTypes QHUDColorType() const { return eHUDColorType; }
    BackgroundColorTypes QBackgroundColorType() const;
private:
    virtual BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent &, BSTEventSource<ApplyColorUpdateEvent> *);
    void ReenableBackgroundQuad();
    void GetFlashObjectShadedBackgroundSettings();
    bool ShouldUseChildQuads() const;
    void GetColorBoundRects(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32> & arOutArena) const;
    NiRect<float> GetScreenSpaceBounds() const;
    void GetColorQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arColorFXInfosA) const;
    void GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arBackgroundFXInfosA) const;
    void EnableColorMultipliers(const NiColor & arColorMultipliers, float aBrightness);
    void ApplyBackgroundColorFromType();
    NiColor GetColorMultipliersFromType();
    static GameColorData GameColors;
    UIShaderColors ShaderFX;  // 0x58
protected:
    BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x90
private:
    HUDColorTypes eHUDColorType;  // 0xa8
    BackgroundColorTypes eBackgroundColorType;  // 0xac
};
