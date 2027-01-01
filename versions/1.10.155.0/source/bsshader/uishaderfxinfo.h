#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nirect.h"

struct UIShaderColors;

struct ColorUpdateEvent {
};

struct ApplyColorUpdateEvent {
};

struct UIShaderColors {
    enum Flags {
        F_BackgroundQuad = 1,
        F_ColorMultiplier,
        F_VerticalGradient = 4,
        F_UseAlphaForDropshadow = 8,
    };
    UIShaderColors() : BackgroundQuad(0.0f, 0.0f, 0.0f, 0.0f), ColorBrightness(1.0f), EnabledStates(0) {}
    bool HasAnyFXEnabled() const;
    bool HasBackgroundQuad() const { return EnabledStates & 1; }
    bool HasColorEffects() const { return ((static_cast<unsigned int>(EnabledStates) >> 1) & 1) != 0; }
    bool HasVerticalGradient() const { return ((static_cast<unsigned int>(EnabledStates) >> 2) & 1) != 0; }
    void ClearFlag(unsigned int aFlags) { EnabledStates &= ~aFlags; }
    void SetFlag(unsigned int aFlags) { EnabledStates |= aFlags; }
    void UpdateFlag(unsigned int aFlags, bool aSet) {
        if (aSet)
            EnabledStates |= aFlags;
        else
            EnabledStates &= ~aFlags;
    }
    bool HasFlag(unsigned int aFlags) const { return (EnabledStates & aFlags) != 0; }
    NiRect<float> BackgroundQuad;  // 0x0
    NiColorA BackgroundColor;  // 0x10
    NiColorA ColorMultipliers;  // 0x20
    float ColorBrightness;  // 0x30
    int EnabledStates;  // 0x34
};

struct UIShaderFXInfo {
    UIShaderFXInfo(const NiRect<float> & arRenderQuad, const UIShaderColors & arShaderFX) :
        RenderQuad(arRenderQuad),
        ShaderFX(arShaderFX) {
    }
    UIShaderFXInfo();
    NiRect<float> QScreenSpaceBackgroundRect() const {
        const float fWidth = RenderQuad.m_right - RenderQuad.m_left;
        const float fHeight = RenderQuad.m_bottom - RenderQuad.m_top;
        return NiRect<float>(fWidth * ShaderFX.BackgroundQuad.m_left + RenderQuad.m_left,
                             fWidth * ShaderFX.BackgroundQuad.m_right + RenderQuad.m_left,
                             fHeight * ShaderFX.BackgroundQuad.m_top + RenderQuad.m_top,
                             fHeight * ShaderFX.BackgroundQuad.m_bottom + RenderQuad.m_top);
    }
    NiRect<float> RenderQuad;  // 0x0
    UIShaderColors ShaderFX;  // 0x10
};
