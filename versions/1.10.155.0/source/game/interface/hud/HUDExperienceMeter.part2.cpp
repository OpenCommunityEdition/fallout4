#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x140a2e5c0
// HUDExperienceMeter::UpdateDisplayObject   hudexperiencemeter.cpp:51
namespace f4m_140a2e5d0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
            }

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            ObjectInterface* pObjectInterface;  // 00
            unsigned int Type;                  // 08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                           // 10
            unsigned __int64 DataAux;           // 18
        };
    }
}

class BSGFxObject : public Scaleform::GFx::Value
{
public:
    void SetMemberFloat(const char* apMemberName, float afValue);
    bool Invoke(const char* apFunctionName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs,
                unsigned int auiNumArgs);
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    bool SetText(const char* apText);

    BSGFxDisplayObject* pDisplayParent;  // 28
    float fOriginalWidth;                // 30
    float fOriginalHeight;               // 34
    float fOriginalX;                    // 38
    float fOriginalY;                    // 3c
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    float fBrightnessColorR;    // 40
    float fBrightnessColorG;    // 44
    float fBrightnessColorB;    // 48
    float fBrightnessColorA;    // 4c
    float fTargetColorR;        // 50
    float fTargetColorG;        // 54
    float fTargetColorB;        // 58
    float fTargetColorA;        // 5c
    float fBackgroundColorR;    // 60
    float fBackgroundColorG;    // 64
    float fBackgroundColorB;    // 68
    float fBackgroundColorA;    // 6c
    float fFadeStartColorR;     // 70
    float fFadeStartColorG;     // 74
    float fFadeStartColorB;     // 78
    float fFadeStartColorA;     // 7c
    void* pShaderFXEffects;     // 80
    unsigned int uiEffectCount; // 88
    unsigned int uiFxFlags;     // 8c
    float fBlinkTimer;          // 90
    float fFadeTimer;           // 94
    unsigned int eFxType;       // 98
    unsigned int eLastFxType;   // 9c
    void* pEventSinkVtable;     // a0
    bool bIsWarning;            // a8
    bool bIsAlternate;          // a9
};

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual void UpdateDisplayObject();

    void* pShaderFXInfos;       // b0
    unsigned int uiInfoCount;   // b8
    unsigned int uiInfoFlags;   // bc
    float fFadeTargetAlpha;     // c0
    float fFadeStartAlpha;      // c4
    float fFadeElapsed;         // c8
    float fFadeDuration;        // cc
    float fCurrentAlpha;        // d0
    float fDisplayTimer;        // d4
    float fDisplayTime;         // d8
    float fLastUpdate;          // dc
    float fShowTime;            // e0
    float fHideTime;            // e4
    float fFadePerSecond;       // e8
    unsigned int uiHUDMode;     // ec
    bool bIsVisible;            // f0
    bool bWidgetEnabled;        // f1
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* apComponent);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* apComponent);

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            new (AlignedBuffer) T(arOther.Value());
            hasValue = true;
        }
    }

    const T& Value() const { return *reinterpret_cast<const T*>(AlignedBuffer); }

    union
    {
        char AlignedBuffer[sizeof(T)];
        unsigned int uiAlign;
    };
    bool hasValue;
};

struct ExperienceMeterDisplayData
{
    unsigned int XPAmount;   // 00
    float ProgressPercent;   // 04
    bool ShowLevelUp;        // 08
    bool SyncedXP;           // 09
};

struct ExperienceMeterDisplayEvent;

template <class T>
class BSTValueEventSink
{
public:
    virtual ~BSTValueEventSink();

    // The last value received and whether a new event arrived since it was read.
    struct ValueState
    {
        ValueState() : EventReceived(false) {}
        ValueState(const ValueState& arOther) : OptionalValue(arOther.OptionalValue), EventReceived(arOther.EventReceived) {}

        BSTOptional<ExperienceMeterDisplayData> OptionalValue;  // 00
        bool EventReceived;                                     // 10
    };

    ValueState State;      // 08
    BSSpinLock DataLock;   // 1c
};

class HUDExperienceMeter : public HUDComponentBase
{
public:
    virtual void UpdateDisplayObject();

    BSGFxShaderFXTarget XPLabel;                                          // 0f8
    BSGFxShaderFXTarget XPBar;                                            // 1a8
    BSGFxShaderFXTarget LevelUpText;                                      // 258
    BSGFxShaderFXTarget NumberText;                                       // 308
    BSTValueEventSink<ExperienceMeterDisplayEvent> ExperienceDisplayData; // 3b8
    bool ShowingSyncedXP;                                                 // 3e0
};

// A string with a fixed 260-character buffer.
struct FixedString260
{
    FixedString260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char Buffer[260];         // 000
    char* pString;            // 108
    unsigned short sLen;      // 110
    unsigned short sMaxLen;   // 112
};

int BSStringT_SPrintF(FixedString260* apString, const char* apFormat, ...);

class Actor;
unsigned short Actor_GetLevel(const Actor* apActor);
extern Actor* pPlayer;

void SendHUDMessage_ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
void UIUtils_PlayMenuSound(const char* apSoundName);
void nsLevelUpMenu_OnLevelUpMessageDisplayed();

extern bool DAT_143761c78;
extern const char* DAT_14372fe78;
extern float DAT_14375fdb0;
extern float DAT_14376bec8;

// src: PC_PDB_2019 0x140a2e5d0
void HUDExperienceMeter::UpdateDisplayObject()
{
    BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState xpData;
    {
        BSAutoLock<BSSpinLock> lock(ExperienceDisplayData.DataLock);
        new (&xpData) BSTValueEventSink<ExperienceMeterDisplayEvent>::ValueState(ExperienceDisplayData.State);
        ExperienceDisplayData.State.EventReceived = false;
    }

    if (xpData.EventReceived)
    {
        if (xpData.OptionalValue.hasValue)
        {
            FixedString260 numberText;
            BSStringT_SPrintF(&numberText, "%04u", xpData.OptionalValue.Value().XPAmount);
            NumberText.SetText(numberText.c_str());

            float fPercent = xpData.OptionalValue.Value().ProgressPercent;
            if (DAT_143761c78)
            {
                if (fPercent > 1.0f)
                {
                    fPercent = fmodf(fPercent, 1.0f);
                }
                else if (!(fPercent >= 0.0f))
                {
                    fPercent = fmodf(fPercent, 1.0f) + 1.0f;
                }
            }
            else if (fPercent > 1.0f)
            {
                fPercent = 1.0f;
            }
            else if (!(fPercent >= 0.0f))
            {
                fPercent = 0.0f;
            }
            XPBar.SetMemberFloat("Percent", fPercent);

            ShowingSyncedXP = xpData.OptionalValue.Value().SyncedXP;
            if (xpData.OptionalValue.Value().ShowLevelUp)
            {
                FixedString260 youveReachedLevel;
                BSStringT_SPrintF(&youveReachedLevel, "$$YOU'VE_REACHED_LEVEL %u.", Actor_GetLevel(pPlayer));
                SendHUDMessage_ShowHUDMessage(youveReachedLevel.c_str(), 0, true, true);

                Scaleform::GFx::Value gfxLevelUpString(DAT_14372fe78);
                LevelUpText.Invoke("AnimateText", 0, &gfxLevelUpString, 1);
                UIUtils_PlayMenuSound("UILevelUpText");
                nsLevelUpMenu_OnLevelUpMessageDisplayed();
            }
            fFadePerSecond = DAT_14375fdb0;
            HUDComponentBase_EnableWidgetDisplay(this);
        }
        else
        {
            fFadePerSecond = ShowingSyncedXP ? DAT_14376bec8 : DAT_14375fdb0;
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a2e5d0
