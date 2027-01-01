#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <stdlib.h>
#include <type_traits>
#include "Actor.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>
#include <atomic>

// @f4 0x141278350
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141278360 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141278360

// @f4 0x1412783a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412783b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412783b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412783b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412783b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412783b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412783b0** item)
{
    EntryManager1412783b0* manager = DAT_1458cd0a0;
    Entry1412783b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412783b0

// @f4 0x141278410
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_141278420 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_141278420

// @f4 0x141278470
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_141278480 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141278480;

class Checker_141278480 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141278480* a_item);  // 20
};

struct Callback_141278480 {
    bool*              result;   // 00
    Checker_141278480* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_141278480* a_item);
};

uint32_t Callback_141278480::lambda_8070c6ed_op_call(void* a_key, Item_141278480* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141278480

// @f4 0x1412784b0
// HUDMenuUtils::GetPlayerSetColor   hudmenu.cpp:142
namespace f4m_1412784c0 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_143806738;
extern uint8_t DAT_143806750;
extern uint8_t DAT_143806768;
extern float DAT_142c5b73c;

// HUDMenuUtils_GetPlayerSetColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetPlayerSetColor() {
    Float3 result;
    result.x = DAT_143806738 * DAT_142c5b73c;
    result.y = DAT_143806750 * DAT_142c5b73c;
    result.z = DAT_143806768 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_1412784c0

// @f4 0x141278510
// HUDMenuUtils::GetPowerArmorHUDColor   hudmenu.cpp:133
namespace f4m_141278520 {
struct NiColor
{
    float r;
    float g;
    float b;
};
extern float DAT_1438ca488;
extern float DAT_1438ca4a0;
extern float DAT_1438ca4b8;

struct HUDMenuUtils
{
    static NiColor GetPowerArmorHUDColor();
};

// src: PC_PDB_2019 0x141278520
NiColor HUDMenuUtils::GetPowerArmorHUDColor()
{
    NiColor result;
    float level = 0.003921569f;
    float scale = 255.0f;
    int64_t red = (int64_t)(DAT_1438ca488 * scale);
    int64_t green = (int64_t)(DAT_1438ca4a0 * scale);
    int64_t blue = (int64_t)(DAT_1438ca4b8 * scale);
    uint8_t redByte = (uint8_t)red;
    uint8_t greenByte = (uint8_t)green;
    uint8_t blueByte = (uint8_t)blue;
    result.r = (float)redByte * level;
    result.g = (float)greenByte * level;
    result.b = (float)blueByte * level;
    return result;
}
}   // namespace f4m_141278520

// @f4 0x1412785a0
// HUDMenuUtils::GetGameplayHUDColor   hudmenu.cpp:117
namespace f4m_1412785b0 {
// src: PC_PDB_2019 0x1412785b0
// HUDMenuUtils::GetGameplayHUDColor

class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f) : r(afR), g(afG), b(afB) {}
};

class Actor;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern unsigned char Main_bGameDataLoaded;
extern void* pPlayer;
extern const float DAT_142c75d78;
extern const float DAT_142c5b73c;
extern const float DAT_1438ca488;
extern const float DAT_1438ca4a0;
extern const float DAT_1438ca4b8;
extern unsigned char DAT_143806738;
extern unsigned char DAT_143806750;
extern unsigned char DAT_143806768;

namespace HUDMenuUtils
{
    NiColor GetGameplayHUDColor();
}

NiColor HUDMenuUtils::GetGameplayHUDColor()
{
    NiColor kColor(0.0f, 0.0f, 0.0f);

    if (Main_bGameDataLoaded)
    {
        Actor* pActor = (Actor*)pPlayer;
        if (pActor && PowerArmor::QActorInPowerArmor(*pActor))
        {
            float fScale = DAT_142c75d78;
            kColor = NiColor((float)(unsigned char)(__int64)(DAT_1438ca488 * fScale) * DAT_142c5b73c,
                             (float)(unsigned char)(__int64)(DAT_1438ca4a0 * fScale) * DAT_142c5b73c,
                             (float)(unsigned char)(__int64)(DAT_1438ca4b8 * fScale) * DAT_142c5b73c);
            return kColor;
        }
    }

    kColor = NiColor((float)DAT_143806738 * DAT_142c5b73c,
                     (float)DAT_143806750 * DAT_142c5b73c,
                     (float)DAT_143806768 * DAT_142c5b73c);
    return kColor;
}
}   // namespace f4m_1412785b0

// @f4 0x1412786c0
// HUDMenuUtils::GetHUDWarningColor   hudmenu.cpp:151
namespace f4m_1412786d0 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_143806780;
extern uint8_t DAT_143806798;
extern uint8_t DAT_1438067b0;
extern float DAT_142c5b73c;

// HUDMenuUtils_GetHUDWarningColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetHUDWarningColor() {
    Float3 result;
    result.x = DAT_143806780 * DAT_142c5b73c;
    result.y = DAT_143806798 * DAT_142c5b73c;
    result.z = DAT_1438067b0 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_1412786d0

// @f4 0x141278720
// HUDMenuUtils::GetHUDAltWarningColor   hudmenu.cpp:160
namespace f4m_141278730 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_1438067c8;
extern uint8_t DAT_1438067e0;
extern uint8_t DAT_1438067f8;
extern float DAT_142c5b73c;

// HUDMenuUtils_GetHUDAltWarningColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetHUDAltWarningColor() {
    Float3 result;
    result.x = DAT_1438067c8 * DAT_142c5b73c;
    result.y = DAT_1438067e0 * DAT_142c5b73c;
    result.z = DAT_1438067f8 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_141278730

// @f4 0x141278780
// HUDMenuUtils::GetPlayerSetBackgroundColor   hudmenu.cpp:169
namespace f4m_141278790 {
extern SettingT<INIPrefSettingCollection> iHUDColorR_f, iHUDColorG_f, iHUDColorB_f;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPlayerColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(iHUDColorR_f.uValue.i) * scale,
                      static_cast<unsigned char>(iHUDColorG_f.uValue.i) * scale,
                      static_cast<unsigned char>(iHUDColorB_f.uValue.i) * scale);
    }
    // src: PC_PDB_2019 0x141278790
    NiColor GetPlayerSetBackgroundColor()
    {
        NiColor color;
        GetPlayerColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace f4m_141278790

// @f4 0x141278810
// HUDMenuUtils::GetPowerArmorBackgroundColor   hudmenu.cpp:177
namespace f4m_141278820 {

extern SettingT<INISettingCollection> fPAEffectColorR, fPAEffectColorG, fPAEffectColorB;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPowerArmorColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(fPAEffectColorR.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorG.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorB.uValue.f * 255.0f) * scale);
    }
    // src: PC_PDB_2019 0x141278820
    NiColor GetPowerArmorBackgroundColor()
    {
        NiColor color;
        GetPowerArmorColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace f4m_141278820

// @f4 0x1412788e0
// HUDMenuUtils::GetGameplayHUDBackgroundColor   hudmenu.cpp:185
namespace f4m_1412788f0 {
// NiColor: NetImmerse 3-component RGB float color
class NiColor {
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}

    NiColor& operator/=(float fScalar)
    {
        float fInvScalar = 1.0f / fScalar;
        r *= fInvScalar;
        g *= fInvScalar;
        b *= fInvScalar;
        return *this;
    }

    NiColor operator/(float fScalar) const
    {
        NiColor kResult;
        kResult = *this;
        kResult /= fScalar;
        return kResult;
    }
};

extern float DAT_1438068b8;

namespace HUDMenuUtils {
    NiColor GetGameplayHUDColor();

    // src: PC_PDB_2019 0x1412788f0
    // Returns the gameplay HUD background color by scaling HUD color.
    NiColor GetGameplayHUDBackgroundColor()
    {
        return GetGameplayHUDColor() / DAT_1438068b8;
    }
}
}   // namespace f4m_1412788f0

// @f4 0x141278cf0
// HUDMenu::~HUDMenu   hudmenu.cpp:442
namespace f4m_141278d00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct HUDMenu;
struct Object2_141278d00;
struct Object3_141278d00;
struct Object4_141278d00;

struct HUDMenu
{
    ~HUDMenu();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x10f];
    unsigned char m200; // +0x200
    uint8_t pad201[0x17];
    int m218; // +0x218
};

struct Object2_141278d00
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3_141278d00
{
    virtual void* vf0(int);
};

struct Object4_141278d00
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object2_141278d00* DAT_145adbc48;
extern Object3_141278d00* DAT_145a601b0;
extern unsigned char DAT_142d28e30[];
extern unsigned char DAT_142d87868[];
extern unsigned char DAT_142d87888[];
extern unsigned char DAT_142d87938[];
extern unsigned char DAT_142d87988[];
extern unsigned char DAT_142d879a0[];
extern void* DAT_1458d0780;
void* SendHUDMessage_ShowHUD();
void GameMenuBase_dtor(void*);
void* BSTArray_dtor(void*);
void* BSTEventSource_UnregisterSink(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object4_141278d00*);
void* BSTArrayHeapAllocator_dtor(Object4_141278d00*);
void* BSInputEnableManager_UnregisterForUserEventEnabled(void*, void*);
void* BSFixedString_dtor(void*);

// src: PC_PDB_2019 0x141278d00
HUDMenu::~HUDMenu()
{
    this->m0 = DAT_142d87888;
    this->m10 = DAT_142d87938;
    this->me0 = DAT_142d87988;
    this->me8 = DAT_142d879a0;
    if (DAT_145adbc48 != 0)
    {
        BSTEventSource_UnregisterSink(&DAT_145adbc48->m10, &this->me8);
    }
    if (DAT_145a601b0 != 0)
    {
        DAT_145a601b0->vf0(0);
        DAT_145a601b0 = 0;
    }
    BSInputEnableManager_UnregisterForUserEventEnabled(DAT_1458d0780, &this->me0);
    if (this->m218 == 3)
    {
        SendHUDMessage_ShowHUD();
    }
    Object4_141278d00* sub = (Object4_141278d00*)&this->m200;
    void* value13 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value11 = sub->m0;
        if (sub->m10 != 0)
        {
            int value6 = sub->m10;
            void* value7 = sub->m0;
            void* cur = value7;
            unsigned __int64 cur2 = (unsigned int)value6;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value13 = value11;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSTArray_dtor(&this->mf0);
    this->me8 = DAT_142d87868;
    this->me0 = DAT_142d28e30;
    GameMenuBase_dtor(this);
}
}   // namespace f4m_141278d00

// @f4 0x141279000
// HUDMenu::UpdateHUD   hudmenu.cpp:677
namespace f4m_141279010 {
struct Manager;
extern Manager* DAT_145a601b0;
void PowerArmorGeometry_UpdatePowerArmorHUD(Manager*);

struct Listener;
struct ListenerMethods {
    void* precedingMethods[4];
    void (*Notify)(Listener*);
};
struct Listener {
    const ListenerMethods* methods;
};

struct ListenerArray {
    uint32_t capacityFlags;
    union {
        Listener* inlineEntries[32];
        Listener** heapEntries;
    } storage;
    uint32_t count;


};
struct ListenerGroup {
    unsigned char groupState[0xf0];
    ListenerArray listeners;
    void HUDMenu_UpdateHUD();
};

void ListenerGroup::HUDMenu_UpdateHUD()
{
    PowerArmorGeometry_UpdatePowerArmorHUD(DAT_145a601b0);
    const uint32_t count = listeners.count;
    Listener** current;
    if (!count)
        current = 0;
    else if (listeners.capacityFlags & 0x80000000u)
        current = listeners.storage.inlineEntries;
    else
        current = listeners.storage.heapEntries;

    Listener** end = 0;
    if (count) {
        Listener** entries;
        if (listeners.capacityFlags & 0x80000000u)
            entries = listeners.storage.inlineEntries;
        else
            entries = listeners.storage.heapEntries;
        end = entries + count;
    }
    for (; current != end; ++current) {
        Listener* listener = *current;
        listener->methods->Notify(listener);
    }
}
}   // namespace f4m_141279010

// @f4 0x1412790a0
// HUDMenu::OnHUDMessage   hudmenu.cpp:655
namespace f4m_1412790b0 {
extern void* HUDCRC32_HDT_SET_MODE;
extern void* HUDCRC32_HDT_UPDATE_HUD_OPACITY;
extern void* DAT_145a64308;
extern void* DAT_1458cec18;
extern void* DAT_145a644e0;
extern float DAT_143782628;

struct HUDDataBase {
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[0x10];
    BSFixedString FixedStringData;
};

struct HUDData {
    HUDDataBase base;
};

struct HUDModeType {
    void* Name;
};

struct ColorUpdateEvent {
    uint8_t Value;
};

struct ColorUpdateEventSource {
    uint8_t pad00[0x10];
};

class HUDMenu_2790b0;

extern void HUDMenu_OnHUDMessage_SetMode(HUDMenu_2790b0* thisPtr, const HUDData& arHUDData);
extern const HUDModeType& HUDMode_QPowerArmor();
extern ColorUpdateEventSource* BSTGlobalEvent_EventSource_ctor(void* a1, void* a2);
extern void BSTEventSource_Notify(ColorUpdateEventSource* source, const ColorUpdateEvent& event);
extern void* Interface3D_Renderer_GetByName(const BSFixedString& name);

class HUDMenu_2790b0 {
public:
    bool OnHUDMessage(const HUDData& arHUDData);
};

// src: PC_PDB_2019 0x1412790b0
bool HUDMenu_2790b0::OnHUDMessage(const HUDData& arHUDData)
{
    void* messageType = arHUDData.base.MessageType;

    if (messageType == HUDCRC32_HDT_SET_MODE) {
        HUDMenu_OnHUDMessage_SetMode(this, arHUDData);
        const HUDModeType& mode = HUDMode_QPowerArmor();
        if (*(void**)&arHUDData.base.FixedStringData == mode.Name) {
            ColorUpdateEvent event = {};
            ColorUpdateEventSource* source = (ColorUpdateEventSource*)DAT_145a64308;
            if (!source) {
                source = BSTGlobalEvent_EventSource_ctor(&DAT_145a644e0, (uint8_t*)DAT_1458cec18 + 0x10);
                DAT_145a64308 = source;
            }
            BSTEventSource_Notify((ColorUpdateEventSource*)((uint8_t*)source + 0x10), event);
        }
        return true;
    }

    if (messageType == HUDCRC32_HDT_UPDATE_HUD_OPACITY) {
        void* renderer = Interface3D_Renderer_GetByName(*(const BSFixedString*)((uint8_t*)this + 0x48));
        if (renderer)
            *(float*)((uint8_t*)renderer + 0x48) = DAT_143782628;
        return true;
    }

    return false;
}
}   // namespace f4m_1412790b0

// @f4 0x141279220
// HUDMenu::ProcessEvent   hudmenu.cpp:894
namespace f4m_141279230 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t HUDMenu_ProcessEvent(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p1);
    char* v2 = *reinterpret_cast<char**>((v1 + 0xE8));
    char* v3 = *reinterpret_cast<char**>(v2);
    (*reinterpret_cast<void (***)(char*, char*, char*)>(v2))[5](v2, (p0 + 0x118), p0);
    return 0;
}
}   // namespace f4m_141279230

// @f4 0x1412792e0
// HUDMenu::MapCodeObjectFunctions   hudmenu.cpp:458
namespace f4m_1412792f0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void HUDMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "GetButtonFromUserEvent", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 1);
}
}   // namespace f4m_1412792f0

// @f4 0x1412796c0
// HUDMenu::UpdateHUDOpacity   hudmenu.cpp:1008
namespace f4m_1412796d0 {
char* Interface3D_Renderer_GetByName(char*);
extern float DAT_143782628;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDMenu_UpdateHUDOpacity(char* arg0)
{
    char* result1 = Interface3D_Renderer_GetByName((arg0 + 0x48));
    if (result1 != 0) {
        float value2 = DAT_143782628;
        *reinterpret_cast<float*>((result1 + 0x48)) = value2;
    }
}
}   // namespace f4m_1412796d0

// @f4 0x1412796f0
// HUDMenu::CheckHudMode   hudmenu.cpp:939
namespace f4m_141279700 {
struct Listener;

struct ListenerArrayStorage
{
    Listener** entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerArrayStorage storage;
    uint32_t size;
};

struct ListenerOwner
{
    bool HUDMenu_CheckHudMode(Listener* const& listener) const;

    const ListenerArray& Listeners() const
    {
        return *reinterpret_cast<const ListenerArray*>(
            reinterpret_cast<const unsigned char*>(this) + 0x200);
    }
};

bool ListenerOwner::HUDMenu_CheckHudMode(Listener* const& listener) const
{
    const uint32_t count = Listeners().size;
    uint32_t match = UINT32_MAX;
    uint32_t index = 0;
    if (count != 0)
    {
        size_t byteOffset = 0;
        do
        {
            if (match != UINT32_MAX)
                break;
            const unsigned char* entries = reinterpret_cast<const unsigned char*>(Listeners().storage.entries);
            if (*reinterpret_cast<Listener* const*>(entries + byteOffset) == listener)
                match = index;
            byteOffset += sizeof(Listener*);
        } while (++index < count);
    }
    return match != UINT32_MAX;
}
}   // namespace f4m_141279700

// @f4 0x141279760
// HUDMenu::OnHUDModeChanged   hudmenu.cpp:903
namespace f4m_141279770 {
struct Node_141279770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

struct SmallArray_141279770
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        Node_141279770** heapEntries;
        Node_141279770* inlineStorage[32];
    };
    uint32_t count;

    Node_141279770** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return heapEntries;
    }

    Node_141279770** end()
    {
        if (!count)
            return 0;
        Node_141279770** entries;
        if (capacityAndStorage & 0x80000000)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

struct Buffer_141279770
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_141279770
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    SmallArray_141279770 array;
    Buffer_141279770 buffer;
};

extern "C" uint8_t* DAT_145a601b0;
extern "C" uint8_t DAT_145a60e90;
extern "C" uint8_t* DAT_145a60e70;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_1458d42d0;
extern "C" uint8_t* DAT_1458d42c0;

extern "C" void HUDModes_OnHUDModesChanged(void* allocator, void* buffer);
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* type, void* context);
extern "C" void BSTEventSource_Notify_2(void* sink, void** local);
extern "C" void* BSTGlobalEvent_EventSource_ctor_3(void* type, void* context);
extern "C" void BSTEventSource_Notify_3(void* sink, uint16_t* flags);

// src: PC_PDB_2019 0x141279770
void HUDMenu_OnHUDModeChanged(Owner_141279770* self)
{
    Buffer_141279770* buffer = &self->buffer;
    HUDModes_OnHUDModesChanged(DAT_145a601b0 + 0x140, buffer);

    Node_141279770** it = self->array.begin();
    Node_141279770** end = self->array.end();
    for (; it != end; ++it)
        (*it)->unk28(buffer);

    {
        uint8_t* sink = DAT_145a60e70;
        void* local = buffer;
        if (!sink) {
            sink = (uint8_t *)(BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60e90, DAT_1458cec18 + 0x10));
            DAT_145a60e70 = sink;
        }
        BSTEventSource_Notify_2(sink + 0x10, &local);
    }

    {
        uint8_t* sink = DAT_1458d42c0;
        struct PickRefStateChangedEvent { char type[2]; };
        PickRefStateChangedEvent flags;
        flags.type[0] = 1;
        flags.type[1] = 1;
        if (!sink) {
            sink = (uint8_t *)(BSTGlobalEvent_EventSource_ctor_3(&DAT_1458d42d0, DAT_1458cec18 + 0x10));
            DAT_1458d42c0 = sink;
        }
        BSTEventSource_Notify_3(sink + 0x10, (uint16_t*)&flags);
    }
}
}   // namespace f4m_141279770

// @f4 0x1412798a0
// HUDMenu::SetHUDColor   hudmenu.cpp:920
namespace f4m_1412798b0 {
struct ColorUpdateEvent {
    uint8_t value;
};

// src: PDB 1.10.155
class HUDComponentBase {
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void updateColor();
};

struct ComponentPtr {
    HUDComponentBase* ptr;
    HUDComponentBase* operator->() const { return this->ptr; }
};

struct ColorEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t eventSource;
};

template <class T, uint32_t N>
struct BSTSmallArrayStorage {
    uint32_t capacity;
    uint32_t pad;
    union {
        T* heap;
        T local[N];
    } buffer;
};

template <class T, uint32_t N>
struct BSTSmallArray : BSTSmallArrayStorage<T, N>, BSTArrayBase {
    T* getData() {
        return (this->capacity & 0x80000000u) ? this->buffer.local : this->buffer.heap;
    }
    static T* first(BSTSmallArray* array, uint32_t count) {
        return count == 0 ? nullptr : array->getData();
    }
    static T* last(BSTSmallArray* array, uint64_t count, T* empty) {
        return (uint32_t)count == 0 ? empty : array->getData() + count;
    }
};

struct GameMenuBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

struct UserEventEnabledEventSink {
    uint64_t vtable;
};

struct RequestHUDModesEventSink {
    uint64_t vtable;
};

// src: PDB 1.10.155
class HUDMenu : public GameMenuBase, public UserEventEnabledEventSink, public RequestHUDModesEventSink {
public:
    BSTSmallArray<ComponentPtr, 32> HUDObjectsA;

    void SetHUDColor();
};

extern "C" {
extern ColorEventSource* DAT_145a64308;
extern unsigned char DAT_145a644e0[];
extern unsigned char* DAT_1458cec18;
ColorEventSource* BSTGlobalEvent_EventSource_ctor(void* storage, void* killer);
void BSTEventSource_Notify(void* source, const ColorUpdateEvent* event);
}

// src: PC_PDB_2019 0x1412798b0
void HUDMenu::SetHUDColor()
{
    ComponentPtr* end;
    ComponentPtr* begin;
    HUDMenu* menu = this;
    ColorUpdateEvent event = {};
    ColorEventSource* source = DAT_145a64308;
    if (source == nullptr) {
        source = BSTGlobalEvent_EventSource_ctor(DAT_145a644e0, DAT_1458cec18 + 0x10);
        DAT_145a64308 = source;
    }
    BSTEventSource_Notify(&source->eventSource, &event);

    uint32_t count = menu->HUDObjectsA.size;
    begin = BSTSmallArray<ComponentPtr, 32>::first(&menu->HUDObjectsA, count);
    end = nullptr;
    end = BSTSmallArray<ComponentPtr, 32>::last(&menu->HUDObjectsA, (uint64_t)count, end);
    for (; begin != end; ++begin) {
        (*begin)->updateColor();
    }
}
}   // namespace f4m_1412798b0

// @f4 0x141279970
// HUDMenu::ProcessEvent   hudmenu.cpp:880
namespace f4m_141279980 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

unsigned __int64 HUDMode_QMovementDisabled();
void SendHUDMessage_PushHudMode(unsigned __int64);
void SendHUDMessage_PopHudMode(unsigned __int64);

unsigned int HUDMenu_ProcessEvent_2(void*, Arg1* apArg1)
{
	if (apArg1->u8 != 2)
	{
	if (!(apArg1->u0 & 1))
	{
	if ((apArg1->u4 & 1))
	{
	unsigned __int64 r0 = HUDMode_QMovementDisabled();
	SendHUDMessage_PushHudMode(r0);
	return 0;
	}
	}
	if ((apArg1->u0 & 1))
	{
	unsigned __int64 r2 = HUDMode_QMovementDisabled();
	SendHUDMessage_PopHudMode(r2);
	}
	}
	return 0;
}
}   // namespace f4m_141279980

// @f4 0x141279c50
// PowerArmorHUDMenu::~PowerArmorHUDMenu   hudmenu.cpp:1152
namespace f4m_141279c60 {
void BSTEventSource_UnregisterSink_2(char*, char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d15358[];
extern char DAT_142d879b8[];
extern char DAT_142d87a68[];
extern char DAT_142d87ab8[];
extern char* DAT_145a60e70;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PowerArmorHUDMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d879b8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d87a68;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d87ab8;
    char* value1 = DAT_145a60e70;
    if (value1 != 0) {
        BSTEventSource_UnregisterSink_2((value1 + 0x10), (arg0 + 0xE0));
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d15358;
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_141279c60

// @f4 0x141279d00
// PowerArmorHUDMenu::AdvanceMovie   hudmenu.cpp:1167
namespace f4m_141279d10 {
extern "C" void IMenu_AdvanceMovie(void* self, float time, uint64_t flags);

struct FUN_141279d10_Sub {
    void* vtable;
};

struct FUN_141279d10_Self {
    uint8_t unk00[0xE8];
    FUN_141279d10_Sub* sub;
};

extern "C" void PowerArmorHUDMenu_AdvanceMovie(FUN_141279d10_Self* self, float time, uint64_t flags)
{
    FUN_141279d10_Sub* sub = self->sub;
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(FUN_141279d10_Sub*);
    reinterpret_cast<VFunc>(vtable[4])(sub);
    IMenu_AdvanceMovie(self, time, flags);
}
}   // namespace f4m_141279d10

// @f4 0x141279d50
// PowerArmorHUDMenu::ProcessEvent   hudmenu.cpp:1176
namespace f4m_141279d60 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PowerArmorHUDMenu_ProcessEvent(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, char*)>(v1))[5](v1, v2);
    return 0;
}
}   // namespace f4m_141279d60

// @f4 0x141279d70
// PreloadPowerArmor::RegisterSink   hudmenu.cpp:1188
namespace f4m_141279d80 {
struct Object;
struct Owner;
Owner* PreloadPowerArmor_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PreloadPowerArmor_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(PreloadPowerArmor_QEventSource(object), object);
}
}   // namespace f4m_141279d80

// @f4 0x141279da0
// PreloadPowerArmor::UnregisterSink   hudmenu.cpp:1188
namespace f4m_141279db0 {
struct Object;
struct Owner;
Owner* PreloadPowerArmor_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PreloadPowerArmor_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_3(PreloadPowerArmor_QEventSource(object), object);
}
}   // namespace f4m_141279db0

// @f4 0x141279dd0
// PreloadPowerArmor::NotifyOfPreloadPowerArmor   hudmenu.cpp:1188
namespace f4m_141279de0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* PreloadPowerArmor_QEventSource();
void BSTEventSource_Notify_4(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void PreloadPowerArmor_NotifyOfPreloadPowerArmor()
{
    Scratch scratch;
    BSTEventSource_Notify_4(PreloadPowerArmor_QEventSource(), &scratch);
}
}   // namespace f4m_141279de0

// @f4 0x141279e00
// ExitPowerArmor::RegisterSink   hudmenu.cpp:1189
namespace f4m_141279e10 {
struct Object;
struct Owner;
Owner* ExitPowerArmor_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ExitPowerArmor_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(ExitPowerArmor_QEventSource(object), object);
}
}   // namespace f4m_141279e10

// @f4 0x141279e30
// ExitPowerArmor::UnregisterSink   hudmenu.cpp:1189
namespace f4m_141279e40 {
struct Object;
struct Owner;
Owner* ExitPowerArmor_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ExitPowerArmor_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_4(ExitPowerArmor_QEventSource(object), object);
}
}   // namespace f4m_141279e40

// @f4 0x141279e60
// ExitPowerArmor::NotifyOfExitPowerArmor   hudmenu.cpp:1189
namespace f4m_141279e70 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* ExitPowerArmor_QEventSource();
void BSTEventSource_Notify_5(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void ExitPowerArmor_NotifyOfExitPowerArmor()
{
    Scratch scratch;
    BSTEventSource_Notify_5(ExitPowerArmor_QEventSource(), &scratch);
}
}   // namespace f4m_141279e70

// @f4 0x141279ff0
// PowerArmorGeometry::~PowerArmorGeometry   hudmenu.cpp:1206
namespace f4m_14127a000 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char QHUDRainRenderer_2_destroy_HUDRainRendererStr[];
extern unsigned char QPowerArmorRenderer_2_destroy_PowerArmorRendererStr[];
extern unsigned char DAT_142d13ef0[];
extern unsigned char DAT_142d13f08[];
extern unsigned char DAT_142d13f20[];
extern unsigned char DAT_142d13f38[];
extern unsigned char DAT_142d17fe8[];
extern unsigned char DAT_142d18000[];
extern unsigned char DAT_142d18d68[];
extern unsigned char DAT_142d18d80[];
extern unsigned char DAT_142d87ad0[];
extern unsigned char DAT_142d87ae8[];
extern unsigned char DAT_142d87b00[];
extern unsigned char DAT_142d87b18[];
extern unsigned char DAT_142d87b30[];
extern unsigned char DAT_142d87b48[];
extern unsigned char DAT_142d87b68[];
extern unsigned char DAT_142d87c48[];
extern unsigned char DAT_142d87c60[];
extern unsigned char DAT_142d88528[];
extern unsigned char DAT_142d88540[];
extern unsigned char DAT_145a601b0[];
extern unsigned char DAT_145a60560[];
extern unsigned char DAT_145a60570[];
extern unsigned char DAT_145a65618[];
extern unsigned char DAT_145a65ed8[];
extern unsigned char DAT_145a66008[];
extern unsigned char DAT_145a66340[];
extern unsigned char PowerArmorRendererStr_f[];
extern unsigned char DAT_145adb9f8[];
extern unsigned char HUDRainRendererStr_f[];
extern unsigned char DAT_145adba08[];
void BSTArray_Clear(__int64, unsigned char);
void SimpleAnimationGraphManagerHolder_dtor(__int64);
void BSTEventSource_UnregisterSink_5(__int64, __int64);
void BSTEventSource_UnregisterSink_6(__int64, __int64);
void BSTEventSource_UnregisterSink_7(__int64, __int64);
void BSTEventSource_UnregisterSink_8(__int64, __int64);
__int64 Interface3D_Renderer_Create(__int64, int, float, int);
void Interface3D_Renderer_Release(__int64);
__int64 Interface3D_Renderer_GetByName(__int64);
__int64 PreloadPowerArmor_QEventSource();
__int64 ExitPowerArmor_QEventSource();
void BSTEventSource_UnregisterSink_9(__int64, __int64);
void BSTEventSource_UnregisterSink_4(__int64, __int64);
void BSTEventSource_UnregisterSink_3(__int64, __int64);
void BSTEventSource_UnregisterSink_10(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void BSFixedString_ctor(__int64, __int64);
void BSFixedString_dtor(__int64);
void atexit_f(__int64);

void PowerArmorGeometry_dtor(__int64 obj)
{
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    __int64 value14;
    __int64 value15;
    __int64 value16;
    __int64 ptr;
    __int64 ptr2;
    __int64 index;
    unsigned int value17;
    __int64 count;
    __int64 value18;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    __int64 value22;
    __int64 value23;
    __int64 value24;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value25;
    __int64 value26;
    __int64 value27;
    __int64 value28;
    __int64 value29;
    __int64 value30;
    __int64 value31;
    __int64 value32;
    __int64 value33;
    __int64 value34;
    __int64 value35;
    __int64 value36;
    __int64 value37;
    __int64 value38;
    __int64 value39;
    __int64 value40;
    __int64 value41;
    __int64 value42;
    unsigned char flag;
    unsigned char flag2;
    __int64 ptr5;
    int value43;
    __int64 ptr6;
    int value44;
    __int64 ptr7;
    int value45;
    *(__int64*)obj = (__int64)DAT_142d87b68;
    *(__int64*)((char*)obj + 0x18) = (__int64)DAT_142d87c48;
    *(__int64*)((char*)obj + 0x20) = (__int64)DAT_142d87c60;
    value = *(int*)DAT_145adb9f8;
    flag = (unsigned char)((unsigned char)value & 1);
    if (flag == 0) {
        value2 = value | 1;
        *(int*)DAT_145adb9f8 = value2;
        BSFixedString_ctor((__int64)PowerArmorRendererStr_f, (__int64)DAT_142d88528);
        atexit_f((__int64)QPowerArmorRenderer_2_destroy_PowerArmorRendererStr);
    }
    value3 = Interface3D_Renderer_GetByName((__int64)PowerArmorRendererStr_f);
    if (value3 == 0) {
        value4 = (unsigned int)value3 + 6;
        value3 = Interface3D_Renderer_Create((__int64)PowerArmorRendererStr_f, value4, (float)0, 0);
        if (value3 == 0) goto done;
    }
    value5 = value3;
    Interface3D_Renderer_Release(value5);
    done:
    value6 = *(int*)DAT_145adba08;
    flag2 = (unsigned char)((unsigned char)value6 & 1);
    if (flag2 == 0) {
        value7 = value6 | 1;
        *(int*)DAT_145adba08 = value7;
        BSFixedString_ctor((__int64)HUDRainRendererStr_f, (__int64)DAT_142d88540);
        atexit_f((__int64)QHUDRainRenderer_2_destroy_HUDRainRendererStr);
    }
    value8 = Interface3D_Renderer_GetByName((__int64)HUDRainRendererStr_f);
    if (value8 == 0) {
        value9 = (unsigned int)value8 + 6;
        value8 = Interface3D_Renderer_Create((__int64)HUDRainRendererStr_f, value9, (float)0, 0);
        if (value8 == 0) goto done2;
    }
    value10 = value8;
    Interface3D_Renderer_Release(value10);
    done2:
    value11 = PreloadPowerArmor_QEventSource();
    value12 = obj + 24;
    value13 = value11;
    BSTEventSource_UnregisterSink_3(value13, value12);
    value14 = ExitPowerArmor_QEventSource();
    value15 = obj + 32;
    value16 = value14;
    BSTEventSource_UnregisterSink_4(value16, value15);
    ptr = *(__int64*)((char*)obj + 0x168);
    if (ptr != 0) {
        ptr5 = (__int64)(int*)((char*)ptr + 8);
        value43 = _InterlockedDecrement((long*)ptr5);
        if (value43 == 0) {
            *(__int64*)ptr;
            ((VObject*)ptr)->Unk_01();
        }
    }
    ptr2 = obj + 320;
    index = *(__int64*)ptr2;
    if (index != 0) {
        value17 = *(int*)((char*)ptr2 + 0x10);
        if (value17 != 0) {
            count = value17;
            do {
                value18 = index;
                BSFixedString_dtor(value18);
                index = index + 8;
                count = count - 1;
            } while (count != 0);
        }
        value19 = ptr2;
        BSTArrayHeapAllocator_Deallocate(value19);
        *(int*)((char*)ptr2 + 0x10) = 0;
    }
    value20 = ptr2 + 16;
    BSTArrayBase_dtor(value20);
    value21 = ptr2;
    BSTArrayHeapAllocator_dtor(value21);
    value22 = obj + 296;
    BSTArray_Clear(value22, 1);
    value23 = obj + 312;
    BSTArrayBase_dtor(value23);
    value24 = obj + 296;
    BSTArrayHeapAllocator_dtor(value24);
    ptr3 = *(__int64*)((char*)obj + 0xf0);
    if (ptr3 != 0) {
        ptr6 = (__int64)(int*)((char*)ptr3 + 8);
        value44 = _InterlockedDecrement((long*)ptr6);
        if (value44 == 0) {
            *(__int64*)ptr3;
            ((VObject2*)ptr3)->Unk_01();
        }
    }
    ptr4 = *(__int64*)((char*)obj + 0xe8);
    if (ptr4 != 0) {
        ptr7 = (__int64)(int*)((char*)ptr4 + 8);
        value45 = _InterlockedDecrement((long*)ptr7);
        if (value45 == 0) {
            *(__int64*)ptr4;
            ((VObject3*)ptr4)->Unk_01();
        }
    }
    *(__int64*)((char*)obj + 0xc0) = (__int64)DAT_142d87b48;
    value25 = *(__int64*)DAT_145a66008;
    if (value25 != 0) {
        value26 = obj + 192;
        value27 = value25 + 16;
        BSTEventSource_UnregisterSink_9(value27, value26);
    }
    if (*(unsigned char*)((char*)obj + 0xcc) != 0) {
        *(unsigned char*)((char*)obj + 0xcc) = 0;
    }
    *(__int64*)((char*)obj + 0xc0) = (__int64)DAT_142d87b30;
    *(__int64*)((char*)obj + 0xa0) = (__int64)DAT_142d18000;
    value28 = *(__int64*)DAT_145a65618;
    if (value28 != 0) {
        value29 = obj + 160;
        value30 = value28 + 16;
        BSTEventSource_UnregisterSink_7(value30, value29);
    }
    if (*(unsigned char*)((char*)obj + 0xac) != 0) {
        *(unsigned char*)((char*)obj + 0xac) = 0;
    }
    *(__int64*)((char*)obj + 0xa0) = (__int64)DAT_142d17fe8;
    *(__int64*)((char*)obj + 0x80) = (__int64)DAT_142d18d80;
    value31 = *(__int64*)DAT_145a65ed8;
    if (value31 != 0) {
        value32 = obj + 128;
        value33 = value31 + 16;
        BSTEventSource_UnregisterSink_8(value33, value32);
    }
    if (*(unsigned char*)((char*)obj + 0x8c) != 0) {
        *(unsigned char*)((char*)obj + 0x8c) = 0;
    }
    *(__int64*)((char*)obj + 0x80) = (__int64)DAT_142d18d68;
    *(__int64*)((char*)obj + 0x68) = (__int64)DAT_142d13f38;
    value34 = *(__int64*)DAT_145a60570;
    if (value34 != 0) {
        value35 = obj + 104;
        value36 = value34 + 16;
        BSTEventSource_UnregisterSink_6(value36, value35);
    }
    if (*(unsigned char*)((char*)obj + 0x71) != 0) {
        *(unsigned char*)((char*)obj + 0x71) = 0;
    }
    *(__int64*)((char*)obj + 0x68) = (__int64)DAT_142d13f20;
    *(__int64*)((char*)obj + 0x48) = (__int64)DAT_142d13f08;
    value37 = *(__int64*)DAT_145a60560;
    if (value37 != 0) {
        value38 = obj + 72;
        value39 = value37 + 16;
        BSTEventSource_UnregisterSink_5(value39, value38);
    }
    if (*(unsigned char*)((char*)obj + 0x58) != 0) {
        *(unsigned char*)((char*)obj + 0x58) = 0;
    }
    *(__int64*)((char*)obj + 0x48) = (__int64)DAT_142d13ef0;
    *(__int64*)((char*)obj + 0x30) = (__int64)DAT_142d87b18;
    value40 = *(__int64*)DAT_145a66340;
    if (value40 != 0) {
        value41 = obj + 48;
        value42 = value40 + 16;
        BSTEventSource_UnregisterSink_10(value42, value41);
    }
    if (*(unsigned char*)((char*)obj + 0x39) != 0) {
        *(unsigned char*)((char*)obj + 0x39) = 0;
    }
    *(__int64*)((char*)obj + 0x30) = (__int64)DAT_142d87b00;
    *(__int64*)((char*)obj + 0x20) = (__int64)DAT_142d87ae8;
    *(__int64*)((char*)obj + 0x18) = (__int64)DAT_142d87ad0;
    *(__int64*)DAT_145a601b0 = 0;
    SimpleAnimationGraphManagerHolder_dtor(obj);
}
}   // namespace f4m_14127a000

// @f4 0x14127aa70
// PowerArmorGeometry::GetPowerArmorShouldBeVisible   hudmenu.cpp:810
namespace f4m_14127aa80 {
class Type_145aa4388;
struct Object;

class Type_145aa4388
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual unsigned __int64 V145();
};

struct Object
{
	char pad00[0x15c];
	unsigned char u15c;
};

extern Type_145aa4388* pPlayer;
unsigned __int64 PowerArmor_GetPowerArmorRace();

unsigned char PowerArmorGeometry_GetPowerArmorShouldBeVisible(Object* apThis)
{
	unsigned __int64 r0 = pPlayer->V145();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = PowerArmor_GetPowerArmorRace();
	unsigned __int64 v1 = r1;
	if (v0 == v1)
	{
	if (apThis->u15c)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14127aa80

// @f4 0x14127aad0
// PowerArmorGeometry::ShowPipboyPAGeometry   hudmenu.cpp:1429
namespace f4m_14127aae0 {
struct RefCountedObject
{
    virtual void Delete(uint32_t flags);
    volatile long references;
};

struct ObjectReference
{
    RefCountedObject* object;

    void Release()
    {
        RefCountedObject* target = object;
        if (target && !_InterlockedDecrement(&target->references))
            target->Delete(1);
    }
};

struct QueryObject
{
    typedef bool (*QueryFunction)(QueryObject*, ObjectReference*);
    const uintptr_t* dispatch;

    bool Query(ObjectReference* result)
    {
        const size_t querySlot = 4;
        return reinterpret_cast<QueryFunction>(dispatch[querySlot])(this, result);
    }
};

struct RenderState;
struct RenderController
{
    typedef void (*SetEnabledFunction)(RenderController*, bool);
    const uintptr_t* dispatch;

    void SetEnabled(bool enabled)
    {
        const size_t setEnabledSlot = 45;
        reinterpret_cast<SetEnabledFunction>(dispatch[setEnabledSlot])(this, enabled);
    }
};

struct RenderView : QueryObject
{
    RenderState* GetState()
    {
        return *reinterpret_cast<RenderState**>(reinterpret_cast<char*>(this) + 0xe0);
    }

    RenderController* GetController()
    {
        return *reinterpret_cast<RenderController**>(reinterpret_cast<char*>(this) + 0xf0);
    }
};

struct ViewService
{
    QueryObject* GetQuery()
    {
        return reinterpret_cast<QueryObject*>(reinterpret_cast<char*>(this) + 0x48);
    }
};

extern ViewService* pPlayer;
void ImageSpaceModifierInstanceForm_Trigger(RenderState* state, float scale, void* options);
void BSAnimationGraphManager_AddDependentManager(RefCountedObject* service, ObjectReference* view, bool enabled);

void PowerArmorGeometry_ShowPipboyPAGeometry(RenderView* view)
{
    if (RenderController* controller = view->GetController())
        controller->SetEnabled(false);
    ImageSpaceModifierInstanceForm_Trigger(view->GetState(), 1.0f, 0);

    QueryObject* service = pPlayer->GetQuery();
    ObjectReference serviceObject = {};
    ObjectReference viewObject = {};
    if (service->Query(&serviceObject) && view->Query(&viewObject))
        BSAnimationGraphManager_AddDependentManager(serviceObject.object, &viewObject, true);
    viewObject.Release();
    serviceObject.Release();
}
}   // namespace f4m_14127aae0

// @f4 0x14127aba0
// PowerArmorGeometry::HidePipboyPAGeometry   hudmenu.cpp:1444
namespace f4m_14127abb0 {
class Object;
class Type1_f0;
struct Type_145aa4388;
struct Local10;
class Type4_0;
struct Local8;
class Type6_0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4(void*);
	char pad08[0xd8];
	unsigned __int64 ue0;
	char pade8[0x8];
	Type1_f0* pf0;
};

class Type1_f0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Member48_Type_145aa4388
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4(void*);
};

struct Type_145aa4388
{
	char pad00[0x48];
	Member48_Type_145aa4388 k48;
};

struct Local10
{
	Type4_0* p0;
};

class Type4_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type6_0* p0;
};

class Type6_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern Type_145aa4388* pPlayer;
void ImageSpaceModifierInstanceForm_Stop(unsigned __int64);
void BSAnimationGraphManager_RemoveDependentManager(Type4_0*, void*);

void PowerArmorGeometry_HidePipboyPAGeometry(Object* apThis)
{
	Local8 kLocal8;
	Local10 kLocal10;
	Type1_f0* v0 = (Type1_f0*)apThis->pf0;
	if (v0)
	{
	v0->V45(1);
	}
	ImageSpaceModifierInstanceForm_Stop(apThis->ue0);
	kLocal10.p0 = 0;
	kLocal8.p0 = 0;
	unsigned char r2 = pPlayer->k48.V4(&kLocal10);
	if ((unsigned char)r2)
	{
	unsigned char r3 = apThis->V4(&kLocal8);
	if ((unsigned char)r3)
	{
	BSAnimationGraphManager_RemoveDependentManager(kLocal10.p0, &kLocal8);
	}
	}
	Type6_0* v1 = (Type6_0*)kLocal8.p0;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type4_0* v2 = (Type4_0*)kLocal10.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace f4m_14127abb0

// @f4 0x14127ac60
// PowerArmorGeometry::GetPipboyPAGeometry   hudmenu.cpp:1419
namespace f4m_14127ac70 {
struct Obj { char m_pad[1]; };
Obj* PowerArmorGeometry_GetPipboyPAGeometry(Obj* self) { return (Obj*)((char*)self + 0xf0); }
}   // namespace f4m_14127ac70

// @f4 0x14127ac70
// PowerArmorGeometry::ProcessEvent   hudmenu.cpp:1466
namespace f4m_14127ac80 {
void PowerArmorGeometry_RequestPowerArmorGeometry(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PowerArmorGeometry_ProcessEvent(char* p0)
{
    PowerArmorGeometry_RequestPowerArmorGeometry((p0 - 0x18));
    return 0;
}
}   // namespace f4m_14127ac80

// @f4 0x14127ac90
// PowerArmorGeometry::ProcessEvent   hudmenu.cpp:1473
namespace f4m_14127aca0 {
// src: RTTI and modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining)
            DeleteThis();
    }

private:
    long m_uiRefCount;
};

// src: RTTI and modding community
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class TESImageSpaceModifier;

// src: modding community
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (pointer != object) {
            T* old = pointer;
            if (object)
                object->IncRefCount();
            pointer = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140ae59b0
enum UI_DEPTH_PRIORITY {
    kPowerArmorDepth = 6  // src: renderer creation for the power armor HUD
};

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    static Renderer* Create(const BSFixedString& name, UI_DEPTH_PRIORITY priority, float fov, bool);
    void Release();
};
}

// src: modding community
enum BSEventNotifyControl {
    kContinue
};

// src: PC_PDB_2019 0x14127aca0
namespace ExitPowerArmor {
struct Event {};
}

namespace PreloadPowerArmor {
struct Event;
}

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

// src: PC_PDB_2019 0x14081ddc0
class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
    void ClearAnimationGraphManager();
};

class BSAnimationGraphLoadTask;

// src: PC_PDB_2019 0x1408216e0
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphLoadTask* loadingTask;
    BSSpinLock loadingTaskLock;
};

// src: PC_PDB_2019 0x14127aca0
class BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Allocator>
class BSTSingletonSDM {
    bool isConstructed;
};

template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
};

namespace BSResource {
template <class T, class Args>
class Entry;
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Entry, class DB>
class RHandleType;
}

namespace BSModelDB {
struct DBTraits;
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x14127aca0
class PowerArmorGeometry
    : public SimpleAnimationGraphManagerHolder,
      public BSIntrusiveRefCounted,
      public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<PreloadPowerArmor::Event>,
      public BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~PowerArmorGeometry();
    virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event&, BSTEventSource<PreloadPowerArmor::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source);

private:
    // src: PC_PDB_2019 0x14127bfe0
    Interface3D::Renderer* GetRenderer(const BSFixedString& name)
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(name);
        return renderer ? renderer : Interface3D::Renderer::Create(name, kPowerArmorDepth, 0.0f, false);
    }

    std::aligned_storage<24, 8>::type PipboySpotLightEvent;
    std::aligned_storage<32, 8>::type NextAmmoCount;
    std::aligned_storage<24, 8>::type PlayerReloaded;
    std::aligned_storage<32, 8>::type RadsCount;
    std::aligned_storage<32, 8>::type RadsPercentOfLethal;
    std::aligned_storage<32, 8>::type RadiationSourceCount;
    TESImageSpaceModifier* pPAPipboyEffect;
    NiPointer<NiNode> spPADashDials;
    NiPointer<NiNode> spPipboyPAGlass;
    NiAVObject* pPADashLightSpot;
    NiAVObject* pPADashLightScope;
    NiAVObject* pPADashLightAux;
    NiAVObject* pPADash;
    NiAVObject* pPlane;
    NiAVObject* pCompass;
    BSTArray<ModelHandle, BSTArrayHeapAllocator> Queued3D;
    std::aligned_storage<32, 8>::type ValidHUDModes;
    float fRadiationSmoother;
    NiPointer<NiNode> spdbHUDRain;
};

// src: PC_PDB_2019 renderer-name statics and their initialization guards
extern BSFixedString PowerArmorRendererStr_f;
extern unsigned int DAT_145adb9f8;
extern BSFixedString HUDRainRendererStr_f;
extern unsigned int DAT_145adba08;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void QPowerArmorRenderer_2_destroy_PowerArmorRendererStr_2();
void QHUDRainRenderer_2_destroy_HUDRainRendererStr_2();

// src: renderer name string
inline const BSFixedString& PowerArmorRendererName()
{
    const unsigned int initialized = DAT_145adb9f8;
    if (!(initialized & 1)) {
        DAT_145adb9f8 = initialized | 1;
        BSFixedString_ctor(&PowerArmorRendererStr_f, "PowerArmorRenderer");
        atexit(QPowerArmorRenderer_2_destroy_PowerArmorRendererStr_2);
    }

    return PowerArmorRendererStr_f;
}

// src: renderer name string
inline const BSFixedString& HUDRainRendererName()
{
    const unsigned int initialized = DAT_145adba08;
    if (!(initialized & 1)) {
        DAT_145adba08 = initialized | 1;
        BSFixedString_ctor(&HUDRainRendererStr_f, "HUDRainRenderer");
        atexit(QHUDRainRenderer_2_destroy_HUDRainRendererStr_2);
    }

    return HUDRainRendererStr_f;
}

// src: PC_PDB_2019 0x14127aca0
BSEventNotifyControl PowerArmorGeometry::ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source)
{
    SimpleAnimationGraphManagerHolder::ClearAnimationGraphManager();
    Queued3D.Clear(true);
    this->GetRenderer(PowerArmorRendererName())->Release();
    spPADashDials = nullptr;
    this->GetRenderer(HUDRainRendererName())->Release();
    spdbHUDRain = nullptr;
    spPipboyPAGlass = nullptr;
    return kContinue;
}
}   // namespace f4m_14127aca0

// @f4 0x14127b470
// PowerArmorGeometry::HidePowerArmorGeometry   hudmenu.cpp:1278
namespace f4m_14127b480 {
class Widget_14127b480
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetVisible(bool visible);
};

struct Holder_14127b480;
struct Object_14127b480;

void* TESImageSpaceModifier_GetPowerArmorHudRain();
void ImageSpaceModifierInstanceForm_Stop(void* p);
Object_14127b480* QPowerArmorRenderer_f();
Object_14127b480* QHUDRainRenderer_f();
void* Interface3D_Renderer_GetByName(Object_14127b480* o);
void* Interface3D_Renderer_Create(Object_14127b480* o, uint32_t id, float f, uint32_t flags);
void Interface3D_Renderer_Disable(void* p);

struct Menu_14127b480
{
    char pad00[0xe8];
    void* member_e8;                    // 0xe8
    char pad_f0[0x110 - 0xf0];
    Widget_14127b480* widget110;        // 0x110
    Widget_14127b480* widget118;        // 0x118
    char pad120[0x168 - 0x120];
    Widget_14127b480* widget168;        // 0x168
    char pad170[3];
    uint8_t flag173;                    // 0x173
    uint8_t flag174;                    // 0x174

    void PowerArmorGeometry_HidePowerArmorGeometry();
};

void Menu_14127b480::PowerArmorGeometry_HidePowerArmorGeometry()
{
    if (!flag173 && member_e8)
    {
        flag174 = 0;
        if (widget110)
            widget110->SetVisible(true);
        if (widget118)
            widget118->SetVisible(true);
        if (widget168)
            widget168->SetVisible(true);
        ImageSpaceModifierInstanceForm_Stop(TESImageSpaceModifier_GetPowerArmorHudRain());
        Object_14127b480* a = QPowerArmorRenderer_f();
        void* r = Interface3D_Renderer_GetByName(a);
        if (!r)
            r = Interface3D_Renderer_Create(a, 6, 0.0f, 0);
        Interface3D_Renderer_Disable(r);
        Object_14127b480* b = QHUDRainRenderer_f();
        r = Interface3D_Renderer_GetByName(b);
        if (!r)
            r = Interface3D_Renderer_Create(b, 6, 0.0f, 0);
        Interface3D_Renderer_Disable(r);
    }
}
}   // namespace f4m_14127b480

// @f4 0x14127b560
// PowerArmorGeometry::BackgroundTaskFinishedLoading   hudmenu.cpp:1220
namespace f4m_14127b570 {
// IAnimationGraphManagerHolder_SetAnimationGraphTargets: external helper; called with (object, child, updateChildren).
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void* object, void* child, bool updateChildren);

// PowerArmorGeometry, virtual function slot 26.  src: RTTI
// Only the fields this function reads are modelled; the pointer at +0xe8 is
// the geometry's child object that gets propagated to the helper.
class PowerArmorGeometry {
public:
    void PowerArmorGeometry_BackgroundTaskFinishedLoading();

private:
    char reserved[0xe8];
    void* child;
};

void PowerArmorGeometry::PowerArmorGeometry_BackgroundTaskFinishedLoading() {
    void* childObject = child;
    if (childObject)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets(this, childObject, true);
}
}   // namespace f4m_14127b570

// @f4 0x14127b580
// PowerArmorGeometry::Update   hudmenu.cpp:1225
namespace f4m_14127b590 {
class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData(float t) : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned int flags;
    unsigned int renderObjects;
    unsigned int fadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class IAnimationGraphManagerHolder
{
public:
    bool UpdateAnimationGraphManager(float afDelta);
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    char pad[0x30 - sizeof(IAnimationGraphManagerHolder)];
};

extern unsigned __int64 DAT_145b5b6d8;
extern const float DAT_142c4b194;

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
public:
    void Update(float aDeltaTime);

private:
    void UpdateHUDRain();

public:
    char pad30[0xe8 - 0x30];
    NiAVObject* spPADashDials;
};

// src: PC_PDB_2019 0x14127b590
void PowerArmorGeometry::Update(float aDeltaTime)
{
    if (spPADashDials)
    {
        UpdateAnimationGraphManager(aDeltaTime);
        NiUpdateData updateData((float)DAT_145b5b6d8 * DAT_142c4b194);
        spPADashDials->Update(updateData);
        UpdateHUDRain();
    }
}
}   // namespace f4m_14127b590

// @f4 0x14127bf70
// PowerArmorGeometry::SetLight   hudmenu.cpp:1457
namespace f4m_14127bf80 {
extern "C" {
extern void* DAT_145adbc50;
extern void* DAT_1458cec18;
extern char DAT_145adbcd0[];
void* BSTGlobalEvent_EventSource_ctor_4(void* object, void* allocator);
void BSTEventSource_Notify_6(void* array, const bool* value);
}

struct FlagOwner {
    char earlierFields[0x172];
    bool flag;
};

void PowerArmorGeometry_SetLight(FlagOwner* self, bool value)
{
    if (self->flag == value)
        return;
    self->flag = value;
    void* registry = DAT_145adbc50;
    bool item = value;
    if (!registry) {
        registry = BSTGlobalEvent_EventSource_ctor_4(DAT_145adbcd0, (char*)DAT_1458cec18 + 0x10);
        DAT_145adbc50 = registry;
    }
    BSTEventSource_Notify_6((char*)registry + 0x10, &item);
}
}   // namespace f4m_14127bf80

// @f4 0x14127bfd0
// PowerArmorGeometry::GetRenderer   hudmenu.cpp:1579
namespace f4m_14127bfe0 {
unsigned __int64 Interface3D_Renderer_GetByName(unsigned __int64);
void Interface3D_Renderer_Create(unsigned __int64, unsigned int, float, unsigned int);

void PowerArmorGeometry_GetRenderer(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Interface3D_Renderer_GetByName(auiArg1);
	if (!r0)
	{
	Interface3D_Renderer_Create(auiArg1, (unsigned int)r0 + 6, 0.0f, 0);
	return;
	}
}
}   // namespace f4m_14127bfe0

// @f4 0x14127c240
// PowerArmorGeometry::UpdateHUDRain   hudmenu.cpp:1241
namespace f4m_14127c250 {
class BSFixedString;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class Sky;

struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiNode : public NiAVObject {};

struct TESWeather {
  char pad[0xa77];
  unsigned char ucWeatherFlags;
};

class Sky {
public:
  char pad[0x48];
  TESWeather *pCurrentWeather;
  static Sky *GetInstance();
};

extern bool Sky_IsRaining(Sky *self);
extern float Actor_IsPointDeepUnderWater(Actor const *self, NiPoint3 const &arPoint, TESObjectCELL *apCell, void *aphOutWaterHandle);
extern bool TESObjectREFR_GetInterior(TESObjectREFR const *self);
extern TESImageSpaceModifier *TESImageSpaceModifier_GetPowerArmorHudRain();
extern BSFixedString const &QHUDRainRenderer_f();
extern void *Interface3D_Renderer_GetByName(BSFixedString const &astrName);
extern void *Interface3D_Renderer_Create(BSFixedString const &astrName, int aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
extern void Interface3D_Renderer_Enable(void *self, bool aUnhideGeometries);
extern void Interface3D_Renderer_Disable(void *self);
extern void ProcessForwardableRequest(void *, void *);
extern ImageSpaceModifierInstanceForm *ImageSpaceModifierInstanceForm_TriggerIfNotActive(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
extern void ImageSpaceModifierInstanceForm_Stop(TESImageSpaceModifier *apMod);

extern Actor *pPlayer;
extern unsigned __int64 DAT_145b5b6d8;

static __forceinline void *GetHUDRainRenderer() {
  const BSFixedString &name = QHUDRainRenderer_f();
  void *pRenderer = Interface3D_Renderer_GetByName(name);
  if (!pRenderer)
    pRenderer = Interface3D_Renderer_Create(name, 6, 0.0f, false);
  return pRenderer;
}

class PowerArmorGeometry {
public:
  char pad[0x168];
  NiNode *spdbHUDRain;
  bool bHudRain;

private:
  void UpdateHUDRain();
};

// src: PC_PDB_2019 0x14127c250
void PowerArmorGeometry::UpdateHUDRain() {
  if (!spdbHUDRain)
    return;
  bool bRaining = Sky_IsRaining(Sky::GetInstance()) && Sky::GetInstance()->pCurrentWeather &&
                  (Sky::GetInstance()->pCurrentWeather->ucWeatherFlags & 0x80);
  bool bUnderwater = Actor_IsPointDeepUnderWater(pPlayer, pPlayer->data.Location, pPlayer->pParentCell, 0) >= 1.1f;
  if (!bHudRain) {
    if (!TESObjectREFR_GetInterior(pPlayer) && bRaining && !bUnderwater)
      bHudRain = true;
  }
  if (bHudRain) {
    if (TESObjectREFR_GetInterior(pPlayer) || !bRaining || bUnderwater)
      bHudRain = false;
  }
  TESImageSpaceModifier *pHudRain = TESImageSpaceModifier_GetPowerArmorHudRain();
  if (bHudRain) {
    Interface3D_Renderer_Enable(GetHUDRainRenderer(), false);
    spdbHUDRain->SetAppCulled(false);
    NiUpdateData updateData((float)DAT_145b5b6d8 * 0.001f, 1);
    ProcessForwardableRequest(spdbHUDRain, &updateData);
    ImageSpaceModifierInstanceForm_TriggerIfNotActive(pHudRain, 1.0f, 0);
  } else {
    Interface3D_Renderer_Disable(GetHUDRainRenderer());
    spdbHUDRain->SetAppCulled(true);
    ImageSpaceModifierInstanceForm_Stop(pHudRain);
  }
}
}   // namespace f4m_14127c250

// @f4 0x14127c530
// HUDPowerArmorLowBatterWarningText::~HUDPowerArmorLowBatterWarningText   hudmenu.cpp:1617
namespace f4m_14127c540 {
struct RuntimeVTable;
extern const RuntimeVTable DAT_142d87c98;
extern const RuntimeVTable DAT_142d87ce8;
extern const RuntimeVTable DAT_142d87d00;
extern const RuntimeVTable DAT_142d87c78;

struct PowerArmorLightSink
{
    const RuntimeVTable* dispatch;
};

struct DisplayObject {};
struct PowerArmorLightEventSource {};

struct PowerArmorHud
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    PowerArmorLightEventSource powerLightEvents;
};

struct LowBatteryWarningText
{
    const RuntimeVTable* dispatch;
    std::aligned_storage<0x48, 8>::type textData;
    const RuntimeVTable* navigationDispatch;
    std::aligned_storage<0xa0, 8>::type navigationData;
    PowerArmorLightSink lightSink;
    DisplayObject warningDisplay;
};

extern PowerArmorHud* DAT_145adbc50;
void BSTEventSource_UnregisterSink_11(PowerArmorLightEventSource* source, PowerArmorLightSink* sink);
void BSGFxDisplayObject_dtor(DisplayObject* display);
void HUDComponentBase_dtor(LowBatteryWarningText* warning);

void HUDPowerArmorLowBatterWarningText_dtor(LowBatteryWarningText* warning)
{
    warning->dispatch = &DAT_142d87c98;
    warning->navigationDispatch = &DAT_142d87ce8;
    warning->lightSink.dispatch = &DAT_142d87d00;

    if (DAT_145adbc50)
        BSTEventSource_UnregisterSink_11(&DAT_145adbc50->powerLightEvents, &warning->lightSink);

    BSGFxDisplayObject_dtor(&warning->warningDisplay);
    warning->lightSink.dispatch = &DAT_142d87c78;
    HUDComponentBase_dtor(warning);
}
}   // namespace f4m_14127c540

// @f4 0x14127c5b0
// HUDPowerArmorLowBatterWarningText::UpdateDisplayObject   hudmenu.cpp:1622
namespace f4m_14127c5c0 {
extern void* DAT_143730028;

void BSGFxObject_SetMemberString(void* target, const char* name, void* value);

class HUDPowerArmorLowBatterWarningText
{
public:
    void HUDPowerArmorLowBatterWarningText_UpdateDisplayObject();
    uint8_t HUDComponentBase_IsWidgetDisplayEnabled();
    void HUDComponentBase_EnableWidgetDisplay();
    void HUDComponentBase_DisableWidgetDisplay();
    void HUDComponentBase_UpdateDisplayObject();

    char pad00[0x108];
    char member108[0x48];
    uint8_t warningShown;       // 0x150
};

void HUDPowerArmorLowBatterWarningText::HUDPowerArmorLowBatterWarningText_UpdateDisplayObject()
{
    uint8_t wasShown = warningShown;
    if (wasShown != HUDComponentBase_IsWidgetDisplayEnabled())
    {
        if (wasShown)
        {
            BSGFxObject_SetMemberString(member108, "warningText", DAT_143730028);
            HUDComponentBase_EnableWidgetDisplay();
        }
        else
        {
            HUDComponentBase_DisableWidgetDisplay();
        }
    }
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace f4m_14127c5c0

// @f4 0x14127c630
// HUDPowerArmorLowBatterWarningText::ProcessEvent   hudmenu.cpp:1638
namespace f4m_14127c640 {
struct Object_14127c640
{
    uint32_t HUDPowerArmorLowBatterWarningText_ProcessEvent(const bool* value);

    uint8_t unk00[0x58];
    bool    flag; // 0x58
};

// Sets the flag from the value; always returns 0.
uint32_t Object_14127c640::HUDPowerArmorLowBatterWarningText_ProcessEvent(const bool* value)
{
    flag = *value;
    return 0;
}
}   // namespace f4m_14127c640

// @f4 0x14127c640
// HUDStealthMeter::HUDStealthMeter   hudmenu.cpp:1023
namespace f4m_14127c650 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	unsigned int uf8;
};
extern void* DAT_142d87d18[];
void FlashStealth_ctor(Object* apThis);
extern void* DAT_142d87d68[];

Object* HUDStealthMeter_ctor(Object* apThis)
{
	FlashStealth_ctor(apThis);
	apThis->pVtable = DAT_142d87d18;
	apThis->uf8 = 0;
	apThis->pVtable50 = DAT_142d87d68;
	return apThis;
}
}   // namespace f4m_14127c650

// @f4 0x14127c680
// HUDStealthMeter::ProcessHUDMessage   hudmenu.cpp:1028
namespace f4m_14127c690 {
extern void* HUDCRC32_HDT_SHOW_STEALTH_METER;
extern void* HUDCRC32_HDT_HIDE_STEALTH_METER;

const char* BSFixedStringCS_QString(const void* value);
void BSCRC32_GenerateCRC(uint32_t* result, const char* text, int mode, uint32_t seed);
bool HUDComponentBase_IsWidgetDisplayEnabled(void* obj);
void HUDComponentBase_EnableWidgetDisplay(void* obj);
void HUDComponentBase_DisableWidgetDisplay();
void FlashStealth_SetStealthMeterValues(void* obj, const char* text, float value, bool changed, uint8_t flag);

struct HUDDataBase
{
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[8];
    uint8_t pad28[0x14];
    uint8_t flag;
    uint8_t pad3D[0xB];
    float value;
};

struct HUDStealthMeter
{
    uint8_t pad00[0xF8];
    uint32_t LastTextCRC;

    bool ProcessHUDMessage(const HUDDataBase& arHUDDataBase);
};

// src: PC_PDB_2019 0x14127c690
bool HUDStealthMeter::ProcessHUDMessage(const HUDDataBase& arHUDDataBase)
{
    void* messageType = arHUDDataBase.MessageType;
    if (messageType == HUDCRC32_HDT_SHOW_STEALTH_METER)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC(&crc, BSFixedStringCS_QString((const uint8_t*)&arHUDDataBase + 0x28), 0, 0);

        bool enabled = HUDComponentBase_IsWidgetDisplayEnabled(this);
        uint32_t oldCRC = LastTextCRC;
        bool changed;
        if (enabled && oldCRC == crc)
            changed = false;
        else
            changed = true;

        LastTextCRC = crc;
        HUDComponentBase_EnableWidgetDisplay(this);
        FlashStealth_SetStealthMeterValues(this, BSFixedStringCS_QString((const uint8_t*)&arHUDDataBase + 0x28), arHUDDataBase.value, changed, arHUDDataBase.flag);
        return true;
    }
    if (messageType == HUDCRC32_HDT_HIDE_STEALTH_METER)
    {
        HUDComponentBase_DisableWidgetDisplay();
        return true;
    }
    return false;
}
}   // namespace f4m_14127c690

// @f4 0x14127c760
// HUDLocationText::HUDLocationText   hudmenu.cpp:1058
namespace f4m_14127c770 {
extern "C" void FlashLocationText_ctor(void* self);
extern "C" void* DAT_142d87d88;
extern "C" void* DAT_142d87dd8;

struct HUDLocationText_14127c770 {
    void* vtable;
    uint8_t unk08[0x48];
    void* vtable50;
    uint8_t unk58[0xb8];
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint32_t unk140;
};

extern "C" HUDLocationText_14127c770* HUDLocationText_ctor(HUDLocationText_14127c770* self)
{
    FlashLocationText_ctor(self);
    self->vtable = &DAT_142d87d88;
    self->vtable50 = &DAT_142d87dd8;
    void** p = &self->unk110;
    p[0] = nullptr;
    p[1] = reinterpret_cast<void*>(p);
    p[2] = nullptr;
    p[3] = nullptr;
    p[4] = nullptr;
    p[5] = nullptr;
    *reinterpret_cast<uint32_t*>(p + 6) = 0;
    return self;
}
}   // namespace f4m_14127c770

// @f4 0x14127caa0
// ExplosiveIndicators::ExplosiveIndicators   hudmenu.cpp:1649
namespace f4m_14127cab0 {
extern "C" void FlashExplosiveIndicators_ctor(void* self);
extern "C" void BSTValueEventSink_ctor(void* self);
extern "C" void* DAT_142d87e28;
extern "C" void* DAT_142d87e78;

extern "C" void* ExplosiveIndicators_ctor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FlashExplosiveIndicators_ctor(p);
    *reinterpret_cast<void**>(p) = &DAT_142d87e28;
    *reinterpret_cast<void**>(p + 0x50) = &DAT_142d87e78;
    BSTValueEventSink_ctor(p + 0x110);
    return self;
}
}   // namespace f4m_14127cab0

// @f4 0x14127cae0
// ExplosiveIndicators::UpdateDisplayObject   hudmenu.cpp:1657
namespace f4m_14127caf0 {
// The Scaleform object a HUD component draws itself through; its members are not used here.
class BSGFxShaderFXTarget {
public:
	virtual ~BSGFxShaderFXTarget();

private:
	uint8_t m_scaleformTarget[0xA8];
};

// The HUD's shared base for its components.  src: modding community (CommonLibF4)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
	virtual void UpdateDisplayObject();   // 0x140a22b10

	uint64_t unkB0;       // 0xB0
	uint64_t unkB8;       // 0xB8
	bool     unkC0;       // 0xC0
	uint64_t unkC8[4];    // 0xC8  the component's HUD modes
	float    unkE8;       // 0xE8
	float    unkEC;       // 0xEC
	bool     unkF0;       // 0xF0
	bool     unkF1;       // 0xF1
	bool     unkF2;       // 0xF2
};

// The base classes' destructors, which the shared header does not declare yet.
void BSTArrayBase_dtor(BSTArrayBase* base);               // 0x141b10fc0
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // 0x141b11250

// The engine's dynamic array of T.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	BSTArray() {}                      // 0x141b10fd0
	BSTArray(const BSTArray& other);   // 0x140a28840
};

// One directional hit indicator's data.
struct HUDExplosiveIndicatorData;

// The hit indicators the component currently holds.  src: PC_PDB_2019 (declaration of ProcessActiveExplosives)
class Unknown140a32570
	: public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	Unknown140a32570() {}
	Unknown140a32570(const Unknown140a32570& other) throw();
};

class HUDExplosiveIndicatorDataArray
	: public BSTArrayHeapAllocator, public BSTArrayBase {};

// The HUD's directional hit indicators, before the results of a hit are known.
class FlashExplosiveIndicators : public HUDComponentBase {
protected:
	void ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray& hits);   // 0x140b35790

	HUDExplosiveIndicatorDataArray m_activeHits;   // 0xF8
};

// The directional hit indicators: the hit data, and the last hit result.  src: PC_PDB_2019
class ExplosiveIndicators : public FlashExplosiveIndicators {
public:
	virtual void UpdateDisplayObject();   // 0x14127cc30

	uint8_t  unk110[0x8];                                 // 0x110  the last DirectionalHitIndicatorResultEvent
	Unknown140a32570 m_indicatorData;  // 0x118
	bool     m_bIndicatorsChanged;                        // 0x130
	uint32_t unk134;                                      // 0x134
	bool     m_bShowIndicators;                           // 0x138
	uint32_t unk13C;                                      // 0x13C
	BSSpinLock m_lock;                                    // 0x140
};

static_assert(sizeof(HUDComponentBase) == 0xF8, "HUDComponentBase layout");
static_assert(sizeof(FlashExplosiveIndicators) == 0x110, "FlashExplosiveIndicators layout");
static_assert(sizeof(ExplosiveIndicators) == 0x148, "ExplosiveIndicators layout");

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);   // shows the component's widget
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);   // hides the component's widget

// The hit data one update carries: the array itself, whether it was copied out at all, and the
// indicator flag the update consumed.
struct ExplosiveUpdate {
	Unknown140a32570 data;   // 0x00
	bool bHaveData;                             // 0x18
	__declspec(align(8)) bool bShow;            // 0x20
};

// src: PC_PDB_2019 0x14127cc30
void ExplosiveIndicators::UpdateDisplayObject()
{
	ExplosiveUpdate update;

	{
		BSAutoLock<BSSpinLock> lock(m_lock);

		update.bHaveData = false;
		if (m_bIndicatorsChanged) {
			new (&update.data) Unknown140a32570(m_indicatorData);
			update.bHaveData = true;
		}

		update.bShow = m_bShowIndicators;
		m_bShowIndicators = false;
	}

	if (update.bShow) {
		if (update.bHaveData) {
			HUDComponentBase_EnableWidgetDisplay(this);
			ProcessActiveExplosives(*reinterpret_cast<const HUDExplosiveIndicatorDataArray*>(&update.data));
		} else {
			HUDComponentBase_DisableWidgetDisplay(this);
		}
	}

	HUDComponentBase::UpdateDisplayObject();

	if (update.bHaveData) {
		if (update.data.data) {
			update.data.Deallocate();
			update.data.size = 0;
		}
		BSTArrayBase_dtor(&update.data);
		BSTArrayHeapAllocator_dtor(&update.data);
	}
}
}   // namespace f4m_14127caf0

// @f4 0x14127cbe0
// DirectionalHitIndicators::DirectionalHitIndicators   hudmenu.cpp:1681
namespace f4m_14127cbf0 {
struct Member110
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xb8];
	Member110 k110;
};
void FlashDirectionalHitIndicators_ctor(Object* apThis);
extern void* DAT_142d87ec8[];
extern void* DAT_142d87f18[];
void BSTValueEventSink_ctor_2(void* apThis);

Object* DirectionalHitIndicators_ctor(Object* apThis)
{
	FlashDirectionalHitIndicators_ctor(apThis);
	apThis->pVtable = DAT_142d87ec8;
	apThis->pVtable50 = DAT_142d87f18;
	BSTValueEventSink_ctor_2(&apThis->k110);
	return apThis;
}
}   // namespace f4m_14127cbf0

// @f4 0x14127cd20
// HUDFlashLightWidget::HUDFlashLightWidget   hudmenu.cpp:1710
namespace f4m_14127cd30 {
struct Object;

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
};

extern void* DAT_142d87f38[];
extern void* DAT_142d87f88[];
unsigned __int64 nsHUDModes_QFlashLightWidgetModesA();
void HUDComponentBase_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTValueEventSink_ctor_3(void*);

Object* HUDFlashLightWidget_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = nsHUDModes_QFlashLightWidgetModesA();
	unsigned __int64 v0 = r0;
	HUDComponentBase_ctor(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d87f38;
	apThis->pVtable50 = DAT_142d87f88;
	BSTValueEventSink_ctor_3(&apThis->kf8);
	return apThis;
}
}   // namespace f4m_14127cd30

// @f4 0x14127cd90
// HUDFlashLightWidget::UpdateDisplayObject   hudmenu.cpp:1715
namespace f4m_14127cda0 {
struct EventLock
{
    long ownerThread;
    volatile long depth;

    void Unlock()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(EventLock* lock, uint32_t spinCount);

struct LockScope
{
    EventLock* lock;

    void Enter(EventLock* stateLock)
    {
        lock = stateLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct OptionalFlag
{
    bool value;
    bool available;

    OptionalFlag(const OptionalFlag& source) : available(false)
    {
        if (source.available)
        {
            new (&value) bool(source.value);
            available = true;
        }
    }
};

struct HUDPerkVaultBoy
{
    uint8_t menuState[0x100];
    OptionalFlag visibility;
    bool visibilityChanged;
    EventLock lock;

    void HUDFlashLightWidget_UpdateDisplayObject();
};

void HUDComponentBase_EnableWidgetDisplay(HUDPerkVaultBoy* menu);
void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* menu);
void HUDComponentBase_UpdateDisplayObject(HUDPerkVaultBoy* menu);

void HUDPerkVaultBoy::HUDFlashLightWidget_UpdateDisplayObject()
{
    LockScope scope;
    scope.Enter(&lock);
    struct VisibilityChange
    {
        OptionalFlag visible;
        bool changed;
    };
    const VisibilityChange snapshot = {visibility, visibilityChanged};

    visibilityChanged = false;
    scope.Leave();

    if (snapshot.changed)
    {
        if (snapshot.visible.available && snapshot.visible.value)
            HUDComponentBase_EnableWidgetDisplay(this);
        else
            HUDComponentBase_DisableWidgetDisplay(this);
    }
    return HUDComponentBase_UpdateDisplayObject(this);
}
}   // namespace f4m_14127cda0

// @f4 0x14127ce60
// <lambda_f600a51af6337de5be4f816386e0f838>::operator()   aiprocess.h:1380
namespace f4m_14127ce70 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f600a51a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14127ce70

// @f4 0x14127ce90
// <lambda_e804d53788a5748d3654ca7603dd18e4>::operator()   aiprocess.h:1395
namespace f4m_14127cea0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e804d537_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14127cea0

// @f4 0x14127ceb0
// `anonymous namespace'::QfHUD_HPDial   hudmenu.cpp:203
namespace f4m_14127cec0 {
extern int DAT_145adb848;
extern unsigned char fHUD_HPDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_HPDial_2_destroy_fHUD_HPDialStr();

void* QfHUD_HPDial_f()
{
    if ((DAT_145adb848 & 1) == 0)
    {
        DAT_145adb848 = DAT_145adb848 | 1;
        BSFixedString_ctor(fHUD_HPDialStr_f, "fHUD_HPDial");
        atexit_f(QfHUD_HPDial_2_destroy_fHUD_HPDialStr);
    }
    return fHUD_HPDialStr_f;
}
}   // namespace f4m_14127cec0

// @f4 0x14127cf10
// `anonymous namespace'::QfHUD_PowerDial   hudmenu.cpp:204
namespace f4m_14127cf20 {
extern int DAT_145adb858;
extern unsigned char fHUD_PowerDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_PowerDial_2_destroy_fHUD_PowerDialStr();

void* QfHUD_PowerDial_f()
{
    if ((DAT_145adb858 & 1) == 0)
    {
        DAT_145adb858 = DAT_145adb858 | 1;
        BSFixedString_ctor(fHUD_PowerDialStr_f, "fHUD_PowerDial");
        atexit_f(QfHUD_PowerDial_2_destroy_fHUD_PowerDialStr);
    }
    return fHUD_PowerDialStr_f;
}
}   // namespace f4m_14127cf20

// @f4 0x14127cf70
// `anonymous namespace'::QfHUD_RadioDial   hudmenu.cpp:205
namespace f4m_14127cf80 {
extern int DAT_145adb868;
extern unsigned char fHUD_RadioDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_RadioDial_2_destroy_fHUD_RadioDialStr();

void* QfHUD_RadioDial_f()
{
    if ((DAT_145adb868 & 1) == 0)
    {
        DAT_145adb868 = DAT_145adb868 | 1;
        BSFixedString_ctor(fHUD_RadioDialStr_f, "fHUD_RadioDial");
        atexit_f(QfHUD_RadioDial_2_destroy_fHUD_RadioDialStr);
    }
    return fHUD_RadioDialStr_f;
}
}   // namespace f4m_14127cf80

// @f4 0x14127cfd0
// `anonymous namespace'::QfHUD_RadsDial   hudmenu.cpp:206
namespace f4m_14127cfe0 {
extern int DAT_145adb878;
extern unsigned char fHUD_RadsDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_RadsDial_2_destroy_fHUD_RadsDialStr();

void* QfHUD_RadsDial_f()
{
    if ((DAT_145adb878 & 1) == 0)
    {
        DAT_145adb878 = DAT_145adb878 | 1;
        BSFixedString_ctor(fHUD_RadsDialStr_f, "fHUD_RadsDial");
        atexit_f(QfHUD_RadsDial_2_destroy_fHUD_RadsDialStr);
    }
    return fHUD_RadsDialStr_f;
}
}   // namespace f4m_14127cfe0

// @f4 0x14127d030
// `anonymous namespace'::QfHUD_CompassDial   hudmenu.cpp:207
namespace f4m_14127d040 {
extern int DAT_145adb888;
extern unsigned char fHUD_CompassDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_CompassDial_2_destroy_fHUD_CompassDialStr();

void* QfHUD_CompassDial_f()
{
    if ((DAT_145adb888 & 1) == 0)
    {
        DAT_145adb888 = DAT_145adb888 | 1;
        BSFixedString_ctor(fHUD_CompassDialStr_f, "fHUD_CompassDial");
        atexit_f(QfHUD_CompassDial_2_destroy_fHUD_CompassDialStr);
    }
    return fHUD_CompassDialStr_f;
}
}   // namespace f4m_14127d040

// @f4 0x14127d090
// `anonymous namespace'::QfHUD_MaxPowerDial   hudmenu.cpp:208
namespace f4m_14127d0a0 {
extern int DAT_145adb898;
extern unsigned char fHUD_MaxPowerDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_MaxPowerDial_2_destroy_fHUD_MaxPowerDialStr();

void* QfHUD_MaxPowerDial_f()
{
    if ((DAT_145adb898 & 1) == 0)
    {
        DAT_145adb898 = DAT_145adb898 | 1;
        BSFixedString_ctor(fHUD_MaxPowerDialStr_f, "fHUD_MaxPowerDial");
        atexit_f(QfHUD_MaxPowerDial_2_destroy_fHUD_MaxPowerDialStr);
    }
    return fHUD_MaxPowerDialStr_f;
}
}   // namespace f4m_14127d0a0

// @f4 0x14127d0f0
// `anonymous namespace'::QfHUD_FatigueDial   hudmenu.cpp:209
namespace f4m_14127d100 {
extern int DAT_145adb8a8;
extern unsigned char fHUD_FatigueDialStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_FatigueDial_2_destroy_fHUD_FatigueDialStr();

void* QfHUD_FatigueDial_f()
{
    if ((DAT_145adb8a8 & 1) == 0)
    {
        DAT_145adb8a8 = DAT_145adb8a8 | 1;
        BSFixedString_ctor(fHUD_FatigueDialStr_f, "fHUD_FatigueDial");
        atexit_f(QfHUD_FatigueDial_2_destroy_fHUD_FatigueDialStr);
    }
    return fHUD_FatigueDialStr_f;
}
}   // namespace f4m_14127d100

// @f4 0x14127d150
// `anonymous namespace'::QfHUD_ClipCounterHunds   hudmenu.cpp:210
namespace f4m_14127d160 {
extern int DAT_145adb8b8;
extern unsigned char fHUD_ClipCounterHundsStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_ClipCounterHunds_2_destroy_fHUD_ClipCounterHundsStr();

void* QfHUD_ClipCounterHunds_f()
{
    if ((DAT_145adb8b8 & 1) == 0)
    {
        DAT_145adb8b8 = DAT_145adb8b8 | 1;
        BSFixedString_ctor(fHUD_ClipCounterHundsStr_f, "fHUD_ClipCounterHunds");
        atexit_f(QfHUD_ClipCounterHunds_2_destroy_fHUD_ClipCounterHundsStr);
    }
    return fHUD_ClipCounterHundsStr_f;
}
}   // namespace f4m_14127d160

// @f4 0x14127d1b0
// `anonymous namespace'::QfHUD_ClipCounterTens   hudmenu.cpp:211
namespace f4m_14127d1c0 {
extern const char* fHUD_ClipCounterTensStr_f;
extern uint32_t DAT_145adb8c8;
void BSFixedString_ctor(const char** string, const char* value);
void QfHUD_ClipCounterTens_2_destroy_fHUD_ClipCounterTensStr();
int atexit_f(void (*callback)());

// src: string fHUD_ClipCounterTens; REASONED returns the cached HUD number variable name.
const char** GetHudClipCounterTensName() {
    const uint32_t initialized = DAT_145adb8c8;
    if ((initialized & 1) == 0) {
        DAT_145adb8c8 = initialized | 1;
        BSFixedString_ctor(&fHUD_ClipCounterTensStr_f, "fHUD_ClipCounterTens");
        atexit_f(QfHUD_ClipCounterTens_2_destroy_fHUD_ClipCounterTensStr);
    }
    return &fHUD_ClipCounterTensStr_f;
}
}   // namespace f4m_14127d1c0

// @f4 0x14127d210
// `anonymous namespace'::QfHUD_ClipCounterOnes   hudmenu.cpp:212
namespace f4m_14127d220 {
extern int DAT_145adb8d8;
extern unsigned char fHUD_ClipCounterOnesStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_ClipCounterOnes_2_destroy_fHUD_ClipCounterOnesStr();

void* QfHUD_ClipCounterOnes_f()
{
    if ((DAT_145adb8d8 & 1) == 0)
    {
        DAT_145adb8d8 = DAT_145adb8d8 | 1;
        BSFixedString_ctor(fHUD_ClipCounterOnesStr_f, "fHUD_ClipCounterOnes");
        atexit_f(QfHUD_ClipCounterOnes_2_destroy_fHUD_ClipCounterOnesStr);
    }
    return fHUD_ClipCounterOnesStr_f;
}
}   // namespace f4m_14127d220

// @f4 0x14127d270
// `anonymous namespace'::QfHUD_AmmoCounterHunds   hudmenu.cpp:213
namespace f4m_14127d280 {
extern int DAT_145adb8e8;
extern unsigned char fHUD_AmmoCounterHundsStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_AmmoCounterHunds_2_destroy_fHUD_AmmoCounterHundsStr();

void* QfHUD_AmmoCounterHunds_f()
{
    if ((DAT_145adb8e8 & 1) == 0)
    {
        DAT_145adb8e8 = DAT_145adb8e8 | 1;
        BSFixedString_ctor(fHUD_AmmoCounterHundsStr_f, "fHUD_AmmoCounterHunds");
        atexit_f(QfHUD_AmmoCounterHunds_2_destroy_fHUD_AmmoCounterHundsStr);
    }
    return fHUD_AmmoCounterHundsStr_f;
}
}   // namespace f4m_14127d280

// @f4 0x14127d2d0
// `anonymous namespace'::QfHUD_AmmoCounterTens   hudmenu.cpp:214
namespace f4m_14127d2e0 {
extern int DAT_145adb8f8;
extern unsigned char fHUD_AmmoCounterTensStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_AmmoCounterTens_2_destroy_fHUD_AmmoCounterTensStr();

void* QfHUD_AmmoCounterTens_f()
{
    if ((DAT_145adb8f8 & 1) == 0)
    {
        DAT_145adb8f8 = DAT_145adb8f8 | 1;
        BSFixedString_ctor(fHUD_AmmoCounterTensStr_f, "fHUD_AmmoCounterTens");
        atexit_f(QfHUD_AmmoCounterTens_2_destroy_fHUD_AmmoCounterTensStr);
    }
    return fHUD_AmmoCounterTensStr_f;
}
}   // namespace f4m_14127d2e0

// @f4 0x14127d330
// `anonymous namespace'::QfHUD_AmmoCounterOnes   hudmenu.cpp:215
namespace f4m_14127d340 {
extern int DAT_145adb908;
extern unsigned char fHUD_AmmoCounterOnesStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_AmmoCounterOnes_2_destroy_fHUD_AmmoCounterOnesStr();

void* QfHUD_AmmoCounterOnes_f()
{
    if ((DAT_145adb908 & 1) == 0)
    {
        DAT_145adb908 = DAT_145adb908 | 1;
        BSFixedString_ctor(fHUD_AmmoCounterOnesStr_f, "fHUD_AmmoCounterOnes");
        atexit_f(QfHUD_AmmoCounterOnes_2_destroy_fHUD_AmmoCounterOnesStr);
    }
    return fHUD_AmmoCounterOnesStr_f;
}
}   // namespace f4m_14127d340

// @f4 0x14127d390
// `anonymous namespace'::QfHUD_RadsCounterTens   hudmenu.cpp:216
namespace f4m_14127d3a0 {
extern int DAT_145adb918;
extern unsigned char fHUD_RadsCounterTensStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_RadsCounterTens_2_destroy_fHUD_RadsCounterTensStr();

void* QfHUD_RadsCounterTens_f()
{
    if ((DAT_145adb918 & 1) == 0)
    {
        DAT_145adb918 = DAT_145adb918 | 1;
        BSFixedString_ctor(fHUD_RadsCounterTensStr_f, "fHUD_RadsCounterTens");
        atexit_f(QfHUD_RadsCounterTens_2_destroy_fHUD_RadsCounterTensStr);
    }
    return fHUD_RadsCounterTensStr_f;
}
}   // namespace f4m_14127d3a0

// @f4 0x14127d3f0
// `anonymous namespace'::QfHUD_RadsCounterOnes   hudmenu.cpp:217
namespace f4m_14127d400 {
extern int DAT_145adb928;
extern unsigned char fHUD_RadsCounterOnesStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_RadsCounterOnes_2_destroy_fHUD_RadsCounterOnesStr();

void* QfHUD_RadsCounterOnes_f()
{
    if ((DAT_145adb928 & 1) == 0)
    {
        DAT_145adb928 = DAT_145adb928 | 1;
        BSFixedString_ctor(fHUD_RadsCounterOnesStr_f, "fHUD_RadsCounterOnes");
        atexit_f(QfHUD_RadsCounterOnes_2_destroy_fHUD_RadsCounterOnesStr);
    }
    return fHUD_RadsCounterOnesStr_f;
}
}   // namespace f4m_14127d400

// @f4 0x14127d450
// `anonymous namespace'::QfHUD_cArmLColor   hudmenu.cpp:219
namespace f4m_14127d460 {
extern int DAT_145adb938;
extern unsigned char fHUD_cArmLColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cArmLColor_2_destroy_fHUD_cArmLColorStr();

void* QfHUD_cArmLColor_f()
{
    if ((DAT_145adb938 & 1) == 0)
    {
        DAT_145adb938 = DAT_145adb938 | 1;
        BSFixedString_ctor(fHUD_cArmLColorStr_f, "fHUD_cArmLColor");
        atexit_f(QfHUD_cArmLColor_2_destroy_fHUD_cArmLColorStr);
    }
    return fHUD_cArmLColorStr_f;
}
}   // namespace f4m_14127d460

// @f4 0x14127d4b0
// `anonymous namespace'::QfHUD_cArmLLamp   hudmenu.cpp:220
namespace f4m_14127d4c0 {
extern int DAT_145adb948;
extern unsigned char fHUD_cArmLLampStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cArmLLamp_2_destroy_fHUD_cArmLLampStr();

void* QfHUD_cArmLLamp_f()
{
    if ((DAT_145adb948 & 1) == 0)
    {
        DAT_145adb948 = DAT_145adb948 | 1;
        BSFixedString_ctor(fHUD_cArmLLampStr_f, "fHUD_cArmLLamp");
        atexit_f(QfHUD_cArmLLamp_2_destroy_fHUD_cArmLLampStr);
    }
    return fHUD_cArmLLampStr_f;
}
}   // namespace f4m_14127d4c0

// @f4 0x14127d510
// `anonymous namespace'::QfHUD_cArmRColor   hudmenu.cpp:221
namespace f4m_14127d520 {
extern int DAT_145adb958;
extern unsigned char fHUD_cArmRColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cArmRColor_2_destroy_fHUD_cArmRColorStr();

void* QfHUD_cArmRColor_f()
{
    if ((DAT_145adb958 & 1) == 0)
    {
        DAT_145adb958 = DAT_145adb958 | 1;
        BSFixedString_ctor(fHUD_cArmRColorStr_f, "fHUD_cArmRColor");
        atexit_f(QfHUD_cArmRColor_2_destroy_fHUD_cArmRColorStr);
    }
    return fHUD_cArmRColorStr_f;
}
}   // namespace f4m_14127d520

// @f4 0x14127d570
// `anonymous namespace'::QfHUD_cArmRLamp   hudmenu.cpp:222
namespace f4m_14127d580 {
extern int DAT_145adb968;
extern unsigned char fHUD_cArmRLampStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cArmRLamp_2_destroy_fHUD_cArmRLampStr();

void* QfHUD_cArmRLamp_f()
{
    if ((DAT_145adb968 & 1) == 0)
    {
        DAT_145adb968 = DAT_145adb968 | 1;
        BSFixedString_ctor(fHUD_cArmRLampStr_f, "fHUD_cArmRLamp");
        atexit_f(QfHUD_cArmRLamp_2_destroy_fHUD_cArmRLampStr);
    }
    return fHUD_cArmRLampStr_f;
}
}   // namespace f4m_14127d580

// @f4 0x14127d5d0
// `anonymous namespace'::QfHUD_cHeadColor   hudmenu.cpp:223
namespace f4m_14127d5e0 {
extern int DAT_145adb978;
extern unsigned char fHUD_cHeadColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cHeadColor_2_destroy_fHUD_cHeadColorStr();

void* QfHUD_cHeadColor_f()
{
    if ((DAT_145adb978 & 1) == 0)
    {
        DAT_145adb978 = DAT_145adb978 | 1;
        BSFixedString_ctor(fHUD_cHeadColorStr_f, "fHUD_cHeadColor");
        atexit_f(QfHUD_cHeadColor_2_destroy_fHUD_cHeadColorStr);
    }
    return fHUD_cHeadColorStr_f;
}
}   // namespace f4m_14127d5e0

// @f4 0x14127d630
// `anonymous namespace'::QfHUD_cHeadLamp   hudmenu.cpp:224
namespace f4m_14127d640 {
extern int DAT_145adb988;
extern unsigned char fHUD_cHeadLampStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cHeadLamp_2_destroy_fHUD_cHeadLampStr();

void* QfHUD_cHeadLamp_f()
{
    if ((DAT_145adb988 & 1) == 0)
    {
        DAT_145adb988 = DAT_145adb988 | 1;
        BSFixedString_ctor(fHUD_cHeadLampStr_f, "fHUD_cHeadLamp");
        atexit_f(QfHUD_cHeadLamp_2_destroy_fHUD_cHeadLampStr);
    }
    return fHUD_cHeadLampStr_f;
}
}   // namespace f4m_14127d640

// @f4 0x14127d690
// `anonymous namespace'::QfHUD_cLegLColor   hudmenu.cpp:225
namespace f4m_14127d6a0 {
extern int DAT_145adb998;
extern unsigned char fHUD_cLegLColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cLegLColor_2_destroy_fHUD_cLegLColorStr();

void* QfHUD_cLegLColor_f()
{
    if ((DAT_145adb998 & 1) == 0)
    {
        DAT_145adb998 = DAT_145adb998 | 1;
        BSFixedString_ctor(fHUD_cLegLColorStr_f, "fHUD_cLegLColor");
        atexit_f(QfHUD_cLegLColor_2_destroy_fHUD_cLegLColorStr);
    }
    return fHUD_cLegLColorStr_f;
}
}   // namespace f4m_14127d6a0

// @f4 0x14127d6f0
// `anonymous namespace'::QfHUD_cLegLLamp   hudmenu.cpp:226
namespace f4m_14127d700 {
extern int DAT_145adb9a8;
extern unsigned char fHUD_cLegLLampStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cLegLLamp_2_destroy_fHUD_cLegLLampStr();

void* QfHUD_cLegLLamp_f()
{
    if ((DAT_145adb9a8 & 1) == 0)
    {
        DAT_145adb9a8 = DAT_145adb9a8 | 1;
        BSFixedString_ctor(fHUD_cLegLLampStr_f, "fHUD_cLegLLamp");
        atexit_f(QfHUD_cLegLLamp_2_destroy_fHUD_cLegLLampStr);
    }
    return fHUD_cLegLLampStr_f;
}
}   // namespace f4m_14127d700

// @f4 0x14127d750
// `anonymous namespace'::QfHUD_cLegRColor   hudmenu.cpp:227
namespace f4m_14127d760 {
extern int DAT_145adb9b8;
extern unsigned char fHUD_cLegRColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cLegRColor_2_destroy_fHUD_cLegRColorStr();

void* QfHUD_cLegRColor_f()
{
    if ((DAT_145adb9b8 & 1) == 0)
    {
        DAT_145adb9b8 = DAT_145adb9b8 | 1;
        BSFixedString_ctor(fHUD_cLegRColorStr_f, "fHUD_cLegRColor");
        atexit_f(QfHUD_cLegRColor_2_destroy_fHUD_cLegRColorStr);
    }
    return fHUD_cLegRColorStr_f;
}
}   // namespace f4m_14127d760

// @f4 0x14127d7b0
// `anonymous namespace'::QfHUD_cLegRLamp   hudmenu.cpp:228
namespace f4m_14127d7c0 {
// QfHUD_cLegRLamp_f: returns the type name string "fHUD_cLegRLamp", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t DAT_145adb9c8;
extern BSFixedString fHUD_cLegRLampStr_f;

BSFixedString* BSFixedString_ctor(BSFixedString* a_string, const char* a_text);
void QfHUD_cLegRLamp_2_destroy_fHUD_cLegRLampStr();
int atexit_f(void (*a_function)());

const BSFixedString* QfHUD_cLegRLamp_f()
{
    if (!(DAT_145adb9c8 & 1)) {
        DAT_145adb9c8 |= 1;
        BSFixedString_ctor(&fHUD_cLegRLampStr_f, "fHUD_cLegRLamp");
        atexit_f(QfHUD_cLegRLamp_2_destroy_fHUD_cLegRLampStr);
    }
    return &fHUD_cLegRLampStr_f;
}
}   // namespace f4m_14127d7c0

// @f4 0x14127d810
// `anonymous namespace'::QfHUD_cTorsoColor   hudmenu.cpp:229
namespace f4m_14127d820 {
extern int DAT_145adb9d8;
extern unsigned char fHUD_cTorsoColorStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QfHUD_cTorsoColor_2_destroy_fHUD_cTorsoColorStr();

void* QfHUD_cTorsoColor_f()
{
    if ((DAT_145adb9d8 & 1) == 0)
    {
        DAT_145adb9d8 = DAT_145adb9d8 | 1;
        BSFixedString_ctor(fHUD_cTorsoColorStr_f, "fHUD_cTorsoColor");
        atexit_f(QfHUD_cTorsoColor_2_destroy_fHUD_cTorsoColorStr);
    }
    return fHUD_cTorsoColorStr_f;
}
}   // namespace f4m_14127d820

// @f4 0x14127d870
// `anonymous namespace'::QfHUD_cTorsoLamp   hudmenu.cpp:230
namespace f4m_14127d880 {
struct StringHandle
{
    void* entry;
};

extern StringHandle fHUD_cTorsoLampStr_f;
extern uint32_t DAT_145adb9e8;

void BSFixedString_ctor(StringHandle* string, const char* text);
void QfHUD_cTorsoLamp_2_destroy_fHUD_cTorsoLampStr();
int atexit_f(void (*cleanup)());

const StringHandle* QfHUD_cTorsoLamp_f()
{
    if (!(DAT_145adb9e8 & 1))
    {
        DAT_145adb9e8 |= 1;
        BSFixedString_ctor(&fHUD_cTorsoLampStr_f, "fHUD_cTorsoLamp");
        atexit_f(QfHUD_cTorsoLamp_2_destroy_fHUD_cTorsoLampStr);
    }
    return &fHUD_cTorsoLampStr_f;
}
}   // namespace f4m_14127d880

// @f4 0x14127d8d0
// `anonymous namespace'::QPowerArmorRenderer   hudmenu.cpp:232
namespace f4m_14127d8e0 {
extern int DAT_145adb9f8;
extern unsigned char PowerArmorRendererStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPowerArmorRenderer_2_destroy_PowerArmorRendererStr_2();

void* QPowerArmorRenderer_f()
{
    if ((DAT_145adb9f8 & 1) == 0)
    {
        DAT_145adb9f8 = DAT_145adb9f8 | 1;
        BSFixedString_ctor(PowerArmorRendererStr_f, "PowerArmorRenderer");
        atexit_f(QPowerArmorRenderer_2_destroy_PowerArmorRendererStr_2);
    }
    return PowerArmorRendererStr_f;
}
}   // namespace f4m_14127d8e0

// @f4 0x14127d930
// `anonymous namespace'::QHUDRainRenderer   hudmenu.cpp:234
namespace f4m_14127d940 {
extern int DAT_145adba08;
extern unsigned char HUDRainRendererStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QHUDRainRenderer_2_destroy_HUDRainRendererStr_2();

void* QHUDRainRenderer_f()
{
    if ((DAT_145adba08 & 1) == 0)
    {
        DAT_145adba08 = DAT_145adba08 | 1;
        BSFixedString_ctor(HUDRainRendererStr_f, "HUDRainRenderer");
        atexit_f(QHUDRainRenderer_2_destroy_HUDRainRendererStr_2);
    }
    return HUDRainRendererStr_f;
}
}   // namespace f4m_14127d940

// @f4 0x14127d990
// PowerArmorHUDUtils::InitPAHUDActorValuePointers   hudmenu.cpp:277
namespace f4m_14127d9a0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint64_t DAT_1438068e8;
extern "C" uint64_t DAT_143806908;
extern "C" uint64_t DAT_143806928;
extern "C" uint64_t DAT_143806948;
extern "C" uint64_t DAT_143806968;
extern "C" uint64_t DAT_143806988;

extern "C" void PowerArmorHUDUtils_InitPAHUDActorValuePointers()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_1438068e8 = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_143806908 = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_143806928 = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_143806948 = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_143806968 = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_143806988 = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace f4m_14127d9a0

// @f4 0x14127da20
// PowerArmorHUDUtils::UpdateModStatusIndicator   hudmenu.cpp:315
namespace f4m_14127da30 {
// src: PC_PDB_2019 0x14127da30

namespace PowerArmorHUDUtils { void UpdateModStatusIndicator(); }

struct LampSub {
    virtual void vt00();
    virtual float GetVariable(const BSFixedString& arName);
};

struct LampHolder {
    char pad00[0x58];
    LampSub sub;
};

struct IAnimationGraphManagerHolder {
    virtual void vt00();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt0A();
    virtual void vt0B();
    virtual void vt0C();
    virtual void vt0D();
    virtual void vt0E();
    virtual void vt0F();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual bool GetGraphVariable(const BSFixedString& arName, float& arValue);
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

struct ModIndicatorEntry {
    BSFixedString* pNameLamp;
    BSFixedString* pNameOld;
    BSFixedString* pNameNew;
    void* unk18;
};

extern ModIndicatorEntry DAT_1438068e8[6];

extern LampHolder* pPlayer;

extern IAnimationGraphManagerHolder* DAT_145a601b0;

extern float DAT_1438068d0;

void PowerArmorHUDUtils::UpdateModStatusIndicator()
{
    for (uint32_t i = 0; i < 6; i++) {
        float percent = pPlayer->sub.GetVariable(*DAT_1438068e8[i].pNameLamp);
        bool bValid = percent >= 0.0f && !(percent > 100.0f);

        float flamp = 0.0f;
        float fcolor = 0.0f;
        float flampOld = 0.0f;
        float fcolorOld = 0.0f;

        if (bValid) {
            if (percent > 0.0f) {
                flamp = 1.0f;
                if (!(percent >= DAT_1438068d0))
                    flampOld = 1.0f;
            }
        }

        DAT_145a601b0->GetGraphVariable(*DAT_1438068e8[i].pNameNew, fcolor);
        DAT_145a601b0->GetGraphVariable(*DAT_1438068e8[i].pNameOld, fcolorOld);

        DAT_145a601b0->SetGraphVariable(*DAT_1438068e8[i].pNameNew, flamp);
        DAT_145a601b0->SetGraphVariable(*DAT_1438068e8[i].pNameOld, flampOld);
    }
}
}   // namespace f4m_14127da30

// @f4 0x14127dc40
// PreloadPowerArmor::`anonymous namespace'::QEventSource   hudmenu.cpp:1188
namespace f4m_14127dc50 {
extern "C" void BSTArrayHeapAllocator_ctor(void* object);
extern "C" void BSTArrayBase_ctor(void* object);
extern "C" int atexit_f(void (*callback)());
extern "C" void QEventSource_2_destroy_evtSource();

extern "C" uint32_t evtSource_f;
extern "C" uint32_t DAT_145adba14;
extern "C" uint8_t DAT_145adba18[];
extern "C" uint8_t DAT_145adba28[];
extern "C" uint8_t DAT_145adba30[];
extern "C" uint8_t DAT_145adba40[];
extern "C" uint8_t DAT_145adba48[];
extern "C" uint8_t DAT_145adba58[];
extern "C" bool DAT_145adba60;
extern "C" uint32_t DAT_145adba68;

// The first word of the collection, viewed as a whole.  src: reasoned name
struct VolatileQword
{
    volatile uint64_t m_uiValue;
};

// The process-wide collection object returned to callers.  src: reasoned name
struct GlobalCollection
{
    uint64_t m_uiField00;      // 0x00
    uint8_t m_auArray1[0x18];  // 0x08
    uint8_t m_auArray2[0x18];  // 0x20
    uint8_t m_auArray3[0x18];  // 0x38
    bool m_bFlag;              // 0x50
};

// src: reasoned name — returns the collection, constructing it on first use.
GlobalCollection* GlobalCollection_Get()
{
    if ((DAT_145adba68 & 1) == 0)
    {
        DAT_145adba68 |= 1;

        evtSource_f = 0;
        DAT_145adba14 = 0;
        (void)((VolatileQword*)&evtSource_f)->m_uiValue;

        BSTArrayHeapAllocator_ctor(DAT_145adba18);
        BSTArrayBase_ctor(DAT_145adba28);
        BSTArrayHeapAllocator_ctor(DAT_145adba30);
        BSTArrayBase_ctor(DAT_145adba40);
        BSTArrayHeapAllocator_ctor(DAT_145adba48);
        BSTArrayBase_ctor(DAT_145adba58);

        DAT_145adba60 = false;
        atexit_f(QEventSource_2_destroy_evtSource);
    }

    return (GlobalCollection*)&evtSource_f;
}
}   // namespace f4m_14127dc50

// @f4 0x14127dce0
// ExitPowerArmor::`anonymous namespace'::QEventSource   hudmenu.cpp:1189
namespace f4m_14127dcf0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adbac8;
extern EventSource evtSource_2;
void QEventSource_2_destroy_evtSource_2();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ExitPowerArmor_QEventSource()
{
	if (!(DAT_145adbac8 & 1))
	{
		DAT_145adbac8 |= 1;
		evtSource_2.kLock.owningThread = 0;
		evtSource_2.kLock.lockCount = 0;
		(void)evtSource_2.kLock;
		InitArray(&evtSource_2.kSinks);
		InitArray(&evtSource_2.kPendingRegister);
		InitArray(&evtSource_2.kPendingUnregister);
		evtSource_2.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource_2);
	}
	return &evtSource_2;
}
}   // namespace f4m_14127dcf0

// @f4 0x14127dd90
// <lambda_a7986579d0b49e7dd8c1380fff46b274>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14127dda0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a7986579_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14127dda0

// @f4 0x14127de10
// <lambda_38394bd230e183d5e5b00c91de7aaa27>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14127de20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_38394bd2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14127de20

// @f4 0x14127dea0
// <lambda_2dd11a3b6ddcdcc818cc23ad57001d58>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14127deb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2dd11a3b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14127deb0

// @f4 0x14127def0
// <lambda_2dd11a3b6ddcdcc818cc23ad57001d58>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14127df00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2dd11a3b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14127df00

// @f4 0x14127df70
// <lambda_859ee5d415ea1c874e9de4e9cd6ea2b0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14127df80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_859ee5d4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14127df80

// @f4 0x14127df90
// <lambda_859ee5d415ea1c874e9de4e9cd6ea2b0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14127dfa0 {
struct Manager {
    void BSResource_EntryDB_Force(void* item);
};

extern Manager* DAT_1438ccfd8;

// Hands the item to the manager; always returns true.
bool lambda_859ee5d4(void* item)
{
    DAT_1438ccfd8->BSResource_EntryDB_Force(item);
    return true;
}
}   // namespace f4m_14127dfa0

// @f4 0x14127e000
// <lambda_b37a0710f88934dbd4c8ee60d942c819>::operator()   aiprocess.h:1441
namespace f4m_14127e010 {
struct EntryFilter14127e010 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_b37a0710_op_call(const EntryFilter14127e010* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_14127e010

// @f4 0x14127e040
// <lambda_481cd4d151b6f4dbf550c71c7c27c629>::operator()   aiprocess.h:1453
namespace f4m_14127e050 {
void BSTArray_Add_2(void* apArg1);

int lambda_481cd4d1_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14127e050

// @f4 0x14127e080
// <lambda_55fe4a420bb459c472c38111ea98a809>::operator()   aiprocess.h:1441
namespace f4m_14127e090 {
struct Form_14127e090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14127e090
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_14127e090** form);

struct Functor_14127e090
{
    const uint8_t* formType;
    Collector_14127e090** collector;

    uint32_t operator()(Form_14127e090** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_55fe4a42_op_call(Functor_14127e090* self, Form_14127e090** form)
{
    return (*self)(form);
}
}   // namespace f4m_14127e090

// @f4 0x14127e0b0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<HUDComponentBase *>   bstarray.inl:629
namespace f4m_14127e0c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14127e0c0

// @f4 0x14127e410
// HUDMenu::AddHUDObject<FlashHitIndicator>   hudmenu.h:116
namespace f4m_14127e420 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t unk08;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FlashHitIndicator_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void AddItem(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::AddItem(void* arg) {
    void* ownerSub = &owner88->unk08;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0xf8, 0, false);
    ItemBase* item = mem ? FlashHitIndicator_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e420

// @f4 0x14127e570
// HUDMenu::AddHUDObject<FlashVaultBoyCondition>   hudmenu.h:116
namespace f4m_14127e580 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FlashVaultBoyCondition_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x168, 0, false);
    ItemBase* item = mem ? FlashVaultBoyCondition_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e580

// @f4 0x14127e6d0
// HUDMenu::AddHUDObject<HUDActionPointMeter>   hudmenu.h:116
namespace f4m_14127e6e0 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);

template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t field_04;
    void* data;
    char localBuffer[Size - 8];

    void* Data() { return (capacity & 0x80000000) ? &data : data; }
};

struct HitIndicatorParent {
    char field_00[8];
    char field_08[1];
};

class HitIndicator {
public:
    virtual void* Destroy(uint32_t flags);
};

HitIndicator* HUDActionPointMeter_ctor(void* memory, void* parentField, void* arg);

struct IndicatorArray {
    BSTSmallArrayHeapAllocator<256> allocator;
    BSTArrayBase base;
};

struct ActiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HitIndicatorOwner {
    char field_00[0x70];
    ActiveArray active;
    HitIndicatorParent* parent;
    char field_90[0x60];
    IndicatorArray indicators;
};

void HUDMenu_AddHUDObject_2(HitIndicatorOwner* owner, void* arg)
{
    void* parentField = owner->parent->field_08;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x4e0, 0, false);
    HitIndicator* indicator = memory ? HUDActionPointMeter_ctor(memory, parentField, arg) : 0;

    IndicatorArray& list = owner->indicators;
    uint32_t index = list.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >(&list.allocator), list.allocator.capacity & 0x7fffffff, 8);
    HitIndicator** slot = &static_cast<HitIndicator**>(list.allocator.Data())[index];
    if (slot) {
        *slot = indicator;
    } else if (indicator) {
        indicator->Destroy(1);
    }
    HitIndicator* last = static_cast<HitIndicator**>(list.allocator.Data())[list.base.size - 1];

    ActiveArray& active = owner->active;
    uint32_t activeIndex = active.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&active.allocator), active.allocator.capacity, 8);
    if (activeIndex != 0xFFFFFFFF) {
        HitIndicator** activeSlot = &static_cast<HitIndicator**>(active.allocator.data)[activeIndex];
        if (activeSlot) {
            *activeSlot = last;
        }
    }
}
}   // namespace f4m_14127e6e0

// @f4 0x14127e830
// HUDMenu::AddHUDObject<HUDActiveEffectsDisplay>   hudmenu.h:116
namespace f4m_14127e840 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDActiveEffectsDisplay_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_3(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_3(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x218, 0, false);
    ItemBase* item = mem ? HUDActiveEffectsDisplay_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e840

// @f4 0x14127e990
// HUDMenu::AddHUDObject<HUDAmmoCounter>   hudmenu.h:116
namespace f4m_14127e9a0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDAmmoCounter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_4(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_4(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x230, 0, false);
    ItemBase* item = mem ? HUDAmmoCounter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e9a0

// @f4 0x14127eaf0
// HUDMenu::AddHUDObject<HUDCompass>   hudmenu.h:116
namespace f4m_14127eb00 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCompass_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_5(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_5(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x588, 0, false);
    ItemBase* item = mem ? HUDCompass_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127eb00

// @f4 0x14127ec50
// HUDMenu::AddHUDObject<HUDCriticalMeter>   hudmenu.h:116
namespace f4m_14127ec60 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCriticalMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_6(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_6(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x3e0, 0, false);
    ItemBase* item = mem ? HUDCriticalMeter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127ec60

// @f4 0x14127edb0
// HUDMenu::AddHUDObject<HUDCrosshair>   hudmenu.h:116
namespace f4m_14127edc0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCrosshair_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_7(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_7(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x630, 0, false);
    ItemBase* item = mem ? HUDCrosshair_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127edc0

// @f4 0x14127ef10
// HUDMenu::AddHUDObject<HUDEnemyHealthMeter>   hudmenu.h:116
namespace f4m_14127ef20 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDEnemyHealthMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_8(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_8(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x4d0, 0, false);
    ItemBase* item = mem ? HUDEnemyHealthMeter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127ef20

// @f4 0x14127f070
// HUDMenu::AddHUDObject<HUDExperienceMeter>   hudmenu.h:116
namespace f4m_14127f080 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDExperienceMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_9(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_9(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x3e8, 0, false);
    ItemBase* item = mem ? HUDExperienceMeter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127f080

// @f4 0x14127f1d0
// HUDMenu::AddHUDObject<HUDExplosiveAmmoCounter>   hudmenu.h:116
namespace f4m_14127f1e0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDExplosiveAmmoCounter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_10(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_10(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x1b0, 0, false);
    ItemBase* item = mem ? HUDExplosiveAmmoCounter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127f1e0

// @f4 0x14127f330
// HUDMenu::AddHUDObject<HUDFatigueWarning>   hudmenu.h:116
namespace f4m_14127f340 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDFatigueWarning_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_11(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_11(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x288, 0, false);
    ItemBase* item = mem ? HUDFatigueWarning_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127f340

// @f4 0x14127f490
// HUDMenu::AddHUDObject<HUDFlashLightWidget>   hudmenu.h:116
namespace f4m_14127f4a0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint64_t DAT_142d87f38;
extern uint64_t DAT_142d87f88;
extern uint64_t DAT_142d47ad8;
extern uint64_t DAT_142c4a948;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct InitParams_14127f4a0 {
    uint8_t unk00;                  
};

struct HudValueHolder_14127f4a0 {
    uint64_t unk00;                 
    uint64_t value;                 
};

struct Widget_14127f4a0 {
    void* vtable;                   
    uint8_t unk08[0x48];            
    void* colorSinkVtable;          
    uint8_t unk58[0xa0];            
    uint8_t lightSink;              
    uint8_t unkF9[0x17];            
};

const InitParams_14127f4a0& nsHUDModes_QFlashLightWidgetModesA();
void HUDComponentBase_ctor(Widget_14127f4a0* component, const uint64_t* value, const char* name,
                   const InitParams_14127f4a0& params);
void BSTValueEventSink_ctor_3(void* sink);

struct FunctorLocal_14127f4a0 {
    void* vtable;                   
    void* allocator;                
};

struct SmallArray_14127f4a0 {
    uint32_t capacity : 31;         
    uint32_t inlineStorage : 1;     
    uint8_t unk04[4];               
    Widget_14127f4a0** data;        
    uint8_t unk10[0xf8];            
    BSTArrayBase base;              
};

struct HeapArray_14127f4a0 {
    Widget_14127f4a0** data;        
    uint32_t capacity;              
    uint8_t unk0c[4];               
    BSTArrayBase base;              
};

static inline Widget_14127f4a0** GetSmallData_14127f4a0(SmallArray_14127f4a0* array)
{
    return array->inlineStorage
        ? reinterpret_cast<Widget_14127f4a0**>(&array->data)
        : array->data;
}

static inline void ReleaseWidget_14127f4a0(Widget_14127f4a0* widget)
{
    typedef void (*ReleaseFn)(Widget_14127f4a0*, int);
    ((ReleaseFn*)widget->vtable)[0](widget, 1);
}

class HUDMenu {
    template <class T> void AddHUDObject(char const* apMemberName);

public:
    uint8_t m_00[0x70];
    HeapArray_14127f4a0 m_HUDObjects;          // +0x70
    HudValueHolder_14127f4a0* m_pValue;        // +0x88
    uint8_t m_90[0x60];
    SmallArray_14127f4a0 m_HUDObjects2;        // +0xf0
};

class HUDFlashLightWidget;

// src: PC_PDB_2019 0x14127f4a0
template <class T>
void HUDMenu::AddHUDObject(char const* apMemberName)
{
    uint64_t* pValue = &m_pValue->value;
    const char* objectName = apMemberName;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Widget_14127f4a0* widget =
        (Widget_14127f4a0*)MemoryManager_Allocate(&DAT_1438cc980, 0x110, 0, false);
    if (widget)
    {
        const InitParams_14127f4a0& params = nsHUDModes_QFlashLightWidgetModesA();
        HUDComponentBase_ctor(widget, pValue, objectName, params);
        widget->vtable = &DAT_142d87f38;
        widget->colorSinkVtable = &DAT_142d87f88;
        BSTValueEventSink_ctor_3(&widget->lightSink);
    }
    else
        widget = 0;

    SmallArray_14127f4a0* widgets = &m_HUDObjects2;
    FunctorLocal_14127f4a0 functor;
    functor.vtable = &DAT_142d47ad8;
    functor.allocator = widgets;
    uint32_t index = widgets->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        widgets->capacity, 8);

    Widget_14127f4a0** slot = &GetSmallData_14127f4a0(widgets)[index];
    if (slot)
        *slot = widget;
    else if (widget)
        ReleaseWidget_14127f4a0(widget);

    Widget_14127f4a0* lastWidget = GetSmallData_14127f4a0(widgets)[widgets->base.size - 1];
    HeapArray_14127f4a0* objects = &m_HUDObjects;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = objects;
    uint32_t secondIndex = objects->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        objects->capacity, 8);
    if (secondIndex != 0xFFFFFFFF)
    {
        Widget_14127f4a0** secondSlot = &objects->data[secondIndex];
        if (secondSlot)
            *secondSlot = lastWidget;
    }
}

template void HUDMenu::AddHUDObject<HUDFlashLightWidget>(char const* apMemberName);
}   // namespace f4m_14127f4a0

// @f4 0x14127f610
// HUDMenu::AddHUDObject<HUDFloatingQuestMarkers>   hudmenu.h:116
namespace f4m_14127f620 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDFloatingQuestMarkers_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_12(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_12(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x118, 0, false);
    ItemBase* item = mem ? HUDFloatingQuestMarkers_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127f620

// @f4 0x14127f900
// HUDMenu::AddHUDObject<HUDMessages>   hudmenu.h:116
namespace f4m_14127f910 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDMessages_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_13(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_13(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x1e0, 0, false);
    ItemBase* item = mem ? HUDMessages_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127f910

// @f4 0x14127fa60
// HUDMenu::AddHUDObject<HUDObjectiveUpdates>   hudmenu.h:116
namespace f4m_14127fa70 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDObjectiveUpdates_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_14(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_14(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x270, 0, false);
    ItemBase* item = mem ? HUDObjectiveUpdates_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127fa70

// @f4 0x14127fbc0
// HUDMenu::AddHUDObject<HUDPerkVaultBoy>   hudmenu.h:116
namespace f4m_14127fbd0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPerkVaultBoy_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_15(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_15(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x150, 0, false);
    ItemBase* item = mem ? HUDPerkVaultBoy_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127fbd0

// @f4 0x14127fd20
// HUDMenu::AddHUDObject<HUDPlayerHealthMeter>   hudmenu.h:116
namespace f4m_14127fd30 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPlayerHealthMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_16(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_16(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x4f0, 0, false);
    ItemBase* item = mem ? HUDPlayerHealthMeter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127fd30

// @f4 0x14127fe80
// HUDMenu::AddHUDObject<HUDPowerArmorLowBatterWarningText>   hudmenu.h:116
namespace f4m_14127fe90 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPowerArmorLowBatterWarningText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_17(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_17(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x158, 0, false);
    ItemBase* item = mem ? HUDPowerArmorLowBatterWarningText_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127fe90

// @f4 0x14127ffe0
// HUDMenu::AddHUDObject<HUDQuestUpdates>   hudmenu.h:116
namespace f4m_14127fff0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuestUpdates_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_18(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_18(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x288, 0, false);
    ItemBase* item = mem ? HUDQuestUpdates_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127fff0

// @f4 0x141280140
// HUDMenu::AddHUDObject<HUDQuestVaultBoy>   hudmenu.h:116
namespace f4m_141280150 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuestVaultBoy_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_19(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_19(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x128, 0, false);
    ItemBase* item = mem ? HUDQuestVaultBoy_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_141280150

// @f4 0x1412802a0
// HUDMenu::AddHUDObject<HUDQuickContainer>   hudmenu.h:116
namespace f4m_1412802b0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuickContainer_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_20(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_20(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x7f8, 0, false);
    ItemBase* item = mem ? HUDQuickContainer_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_1412802b0

// @f4 0x141280400
// HUDMenu::AddHUDObject<HUDRadiationMeter>   hudmenu.h:116
namespace f4m_141280410 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDRadiationMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_21(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_21(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x360, 0, false);
    ItemBase* item = mem ? HUDRadiationMeter_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_141280410

// @f4 0x141280560
// HUDMenu::AddHUDObject<HUDRollover>   hudmenu.h:116
namespace f4m_141280570 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDRollover_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_22(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_22(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x5a8, 0, false);
    ItemBase* item = mem ? HUDRollover_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_141280570

// @f4 0x141280840
// HUDMenu::AddHUDObject<HUDSubtitleText>   hudmenu.h:116
namespace f4m_141280850 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDSubtitleText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_23(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_23(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x2d0, 0, false);
    ItemBase* item = mem ? HUDSubtitleText_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_141280850

// @f4 0x1412809a0
// HUDMenu::AddHUDObject<HUDTutorialText>   hudmenu.h:116
namespace f4m_1412809b0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDTutorialText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_24(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::HUDMenu_AddHUDObject_24(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x120, 0, false);
    ItemBase* item = mem ? HUDTutorialText_ctor(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_1412809b0

// @f4 0x141280bf0
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::ConstructItems<HUDModeType const &>   bstarray.inl:1352
namespace f4m_141280c00 {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void BSTArray_ConstructItems(FixedStringArray* array, uint32_t index, uint32_t count, const BSFixedString& value)
{
    BSFixedString* slot = array->data + index;
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(value);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_141280c00

// @f4 0x141280ca0
// Find<BSTEventSink<ExitPowerArmor::Event> *,ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *,BSTEventSink<ExitPowerArmor::Event> *>,BSTArrayHeapAllocator,BSTEventSink<ExitPowerArmor::Event> *>   bstarrayalg.h:197
namespace f4m_141280cb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280cb0

// @f4 0x141280cf0
// Find<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator,BSTEventSink<ExitPowerArmor::Event> *>   bstarrayalg.h:220
namespace f4m_141280d00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280d00

// @f4 0x141280d40
// Find<BSTEventSink<PreloadPowerArmor::Event> *,ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *,BSTEventSink<PreloadPowerArmor::Event> *>,BSTArrayHeapAllocator,BSTEventSink<PreloadPowerArmor:   bstarrayalg.h:197
namespace f4m_141280d50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280d50

// @f4 0x141280d90
// Find<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator,BSTEventSink<PreloadPowerArmor::Event> *>   bstarrayalg.h:220
namespace f4m_141280da0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280da0

// @f4 0x141280de0
// Find<BSTEventSink<PowerArmorLightData> *,ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *,BSTEventSink<PowerArmorLightData> *>,BSTArrayHeapAllocator,BSTEventSink<PowerArmorLightData> *>   bstarrayalg.h:197
namespace f4m_141280df0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280df0

// @f4 0x141280e30
// Find<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator,BSTEventSink<PowerArmorLightData> *>   bstarrayalg.h:220
namespace f4m_141280e40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280e40

// @f4 0x141280e80
// Find<BSTEventSink<RequestHUDModesEvent> *,ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *,BSTEventSink<RequestHUDModesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<RequestHUDModesEvent> *>   bstarrayalg.h:197
namespace f4m_141280e90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280e90

// @f4 0x141280ed0
// Find<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator,BSTEventSink<RequestHUDModesEvent> *>   bstarrayalg.h:220
namespace f4m_141280ee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280ee0

// @f4 0x141280f20
// Find<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *>,BSTArray   bstarrayalg.h:197
namespace f4m_141280f30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280f30

// @f4 0x141280f70
// Find<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *>   bstarrayalg.h:220
namespace f4m_141280f80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280f80

// @f4 0x141280fc0
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ForEach<<lambda_84043e36cae7d1849fbb5286e3c02f5d> >   bstobjectarena.h:433
namespace f4m_141280fd0 {
// src: PC_PDB_2019 0x141280fd0
// BSContainer::ForEachResult BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ForEach<lambda>(lambda&)
// const (Game/Interface/Menus/HUDMenu.cpp): visits the queued throttle messages in order (pages of 8) until the
// functor stops; the lambda here flags whether a message with the given key is queued.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (ThrottleMessageData, reduced)
struct ThrottleMessageData
{
    const void* pKey;   // 00
    char unk08[0x10];
};

// src: PC_PDB_2019 (BSTObjectArenaHeapAlloc)
class BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Objects[N];
        Page* pNext;
    };

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor) const
    {
        Page* page = pHead;
        const T* item = (const T*)pCurrHeadPos;
        const T* pageEnd = page->Objects + N;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        unsigned int count = Size;
        while (count--) {
            if (result != BSContainer::kContinue)
                break;
            result = aFunctor(*item);
            ++item;
            if (item >= pageEnd) {
                page = page->pNext;
                if (page) {
                    item = page->Objects;
                    pageEnd = page->Objects + N;
                }
            }
        }
        return result;
    }

    Page* pHead;           // 00
    Page** ppTail;         // 08
    Page* pCurr;           // 10
    Page* pAvail;          // 18
    char* pCurrAddPos;     // 20
    char* pCurrHeadPos;    // 28
    unsigned int Size;     // 30
};

// The HUDMenu lambda: records whether the message with the captured key is queued.
struct FindKeyLambda141280fd0
{
    BSContainer::ForEachResult operator()(const ThrottleMessageData& data)
    {
        *found = data.pKey == *key;
        return *found ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool* found;           // 00
    const void* const* key; // 08
};

template BSContainer::ForEachResult
BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::ForEach<FindKeyLambda141280fd0>(
    FindKeyLambda141280fd0& aFunctor) const;
}   // namespace f4m_141280fd0

// @f4 0x1412810b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1412810c0 {
extern unsigned char DAT_145adbcd0[];
extern void* DAT_145adbc50;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145adbc50 == 0)
    {
        DAT_145adbc50 = BSTGlobalEvent_EventSource_ctor_4(DAT_145adbcd0, apArg1);
    }
}
}   // namespace f4m_1412810c0

// @f4 0x1412810e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1412810f0 {
extern unsigned char DAT_145adbc60[];
extern void* DAT_145adbc48;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145adbc48 == 0)
    {
        DAT_145adbc48 = BSTGlobalEvent_EventSource_ctor_5(DAT_145adbc60, apArg1);
    }
}
}   // namespace f4m_1412810f0

// @f4 0x141281110
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_141281120 {
extern unsigned char DAT_145adbd40[];
extern void* DAT_145adbc58;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145adbc58 == 0)
    {
        DAT_145adbc58 = BSTGlobalEvent_EventSource_ctor_6(DAT_145adbd40, apArg1);
    }
}
}   // namespace f4m_141281120

// @f4 0x141281140
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_141281150 {
extern unsigned char DAT_145adbcd0[];
extern void* DAT_145adbc50;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145adbc50 == 0)
    {
        DAT_145adbc50 = BSTGlobalEvent_EventSource_ctor_4(DAT_145adbcd0, apArg1);
    }
}
}   // namespace f4m_141281150

// @f4 0x141281170
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_141281180 {
extern unsigned char DAT_145adbc60[];
extern void* DAT_145adbc48;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145adbc48 == 0)
    {
        DAT_145adbc48 = BSTGlobalEvent_EventSource_ctor_5(DAT_145adbc60, apArg1);
    }
}
}   // namespace f4m_141281180

// @f4 0x1412811a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >   bstsingleton.h:111
namespace f4m_1412811b0 {
extern unsigned char DAT_145adbd40[];
extern void* DAT_145adbc58;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145adbc58 == 0)
    {
        DAT_145adbc58 = BSTGlobalEvent_EventSource_ctor_6(DAT_145adbd40, apArg1);
    }
}
}   // namespace f4m_1412811b0

// @f4 0x1412811d0
// IsInArray<BSTEventSink<ExitPowerArmor::Event> *,ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *,BSTEventSink<ExitPowerArmor::Event> *>,BSTArrayHeapAllocator,BSTEventSink<ExitPowerArmor::Event>   bstarrayalg.h:305
namespace f4m_1412811e0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event>*, BSTEventSink<ExitPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkExitPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkExitPowerArmor_Event* a, const BSTEventSinkExitPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& array, BSTEventSinkExitPowerArmor_Event*& key, BSTEventSinkExitPowerArmor_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkExitPowerArmor_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412811e0

// @f4 0x141281230
// IsInArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator,BSTEventSink<ExitPowerArmor::Event> *>   bstarrayalg.h:310
namespace f4m_141281240 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& array, BSTEventSinkExitPowerArmor_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkExitPowerArmor_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281240

// @f4 0x141281290
// IsInArray<BSTEventSink<PreloadPowerArmor::Event> *,ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *,BSTEventSink<PreloadPowerArmor::Event> *>,BSTArrayHeapAllocator,BSTEventSink<PreloadPowerA   bstarrayalg.h:305
namespace f4m_1412812a0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event>*, BSTEventSink<PreloadPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkPreloadPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkPreloadPowerArmor_Event* a, const BSTEventSinkPreloadPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& array, BSTEventSinkPreloadPowerArmor_Event*& key, BSTEventSinkPreloadPowerArmor_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPreloadPowerArmor_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412812a0

// @f4 0x1412812f0
// IsInArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator,BSTEventSink<PreloadPowerArmor::Event> *>   bstarrayalg.h:310
namespace f4m_141281300 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& array, BSTEventSinkPreloadPowerArmor_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPreloadPowerArmor_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281300

// @f4 0x141281350
// IsInArray<BSTEventSink<PowerArmorLightData> *,ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *,BSTEventSink<PowerArmorLightData> *>,BSTArrayHeapAllocator,BSTEventSink<PowerArmorLightData> *>   bstarrayalg.h:305
namespace f4m_141281360 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PowerArmorLightData>*, BSTEventSink<PowerArmorLightData>*>: tells whether two items are the same.
struct BSTEventSinkPowerArmorLightDataEqualFunctor {
    bool operator()(const BSTEventSinkPowerArmorLightData* a, const BSTEventSinkPowerArmorLightData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& array, BSTEventSinkPowerArmorLightData*& key, BSTEventSinkPowerArmorLightDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPowerArmorLightData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281360

// @f4 0x1412813b0
// IsInArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator,BSTEventSink<PowerArmorLightData> *>   bstarrayalg.h:310
namespace f4m_1412813c0 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& array, BSTEventSinkPowerArmorLightData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPowerArmorLightData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412813c0

// @f4 0x141281410
// IsInArray<BSTEventSink<RequestHUDModesEvent> *,ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *,BSTEventSink<RequestHUDModesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<RequestHUDModesEvent> *>   bstarrayalg.h:305
namespace f4m_141281420 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent>*, BSTEventSink<RequestHUDModesEvent>*>: tells whether two items are the same.
struct BSTEventSinkRequestHUDModesEventEqualFunctor {
    bool operator()(const BSTEventSinkRequestHUDModesEvent* a, const BSTEventSinkRequestHUDModesEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& array, BSTEventSinkRequestHUDModesEvent*& key, BSTEventSinkRequestHUDModesEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRequestHUDModesEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281420

// @f4 0x141281470
// IsInArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator,BSTEventSink<RequestHUDModesEvent> *>   bstarrayalg.h:310
namespace f4m_141281480 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& array, BSTEventSinkRequestHUDModesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRequestHUDModesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281480

// @f4 0x1412814d0
// IsInArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *>,BST   bstarrayalg.h:305
namespace f4m_1412814e0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPipboyLightEvent* a, const BSTEventSinkBSTValueRequestEventPipboyLightEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& array, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& key, BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412814e0

// @f4 0x141281530
// IsInArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *>   bstarrayalg.h:310
namespace f4m_141281540 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& array, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281540

// @f4 0x141281590
// BSTGlobalEvent::Notify<HUDModeEvent>   bstglobalevent.h:86
namespace f4m_1412815a0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a60e70;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a60e90;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a60e70)
        DAT_145a60e70 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60e90, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a60e70->part, item);
}
}   // namespace f4m_1412815a0

// @f4 0x1412815e0
// BSTGlobalEvent::Notify<HUDReinitializedEvent>   bstglobalevent.h:86
namespace f4m_1412815f0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a66358;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a66500;
Owner* BSTGlobalEvent_EventSource_ctor_7(Pool* pool, Part* part);
void BSTEventSource_Notify_7(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a66358)
        DAT_145a66358 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a66500, &DAT_1458cec18->part);
    BSTEventSource_Notify_7(&DAT_145a66358->part, item);
}
}   // namespace f4m_1412815f0

// @f4 0x141281630
// BSTGlobalEvent::Notify<PowerArmorLightData>   bstglobalevent.h:86
namespace f4m_141281640 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145adbc50;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adbcd0;
Owner* BSTGlobalEvent_EventSource_ctor_4(Pool* pool, Part* part);
void BSTEventSource_Notify_6(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_3(Item* item)
{
    if (!DAT_145adbc50)
        DAT_145adbc50 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145adbcd0, &DAT_1458cec18->part);
    BSTEventSource_Notify_6(&DAT_145adbc50->part, item);
}
}   // namespace f4m_141281640

// @f4 0x141281680
// BSTGlobalEvent::Notify<RequestHUDModesEvent>   bstglobalevent.h:86
namespace f4m_141281690 {
struct Manager141281690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source141281690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager141281690* DAT_145adbc48;
extern Source141281690* DAT_1458cec18;
extern char DAT_145adbc60[];
Manager141281690* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* source);
void BSTEventSource_Notify_8(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_4(void* item)
{
    Manager141281690* manager = DAT_145adbc48;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_5(DAT_145adbc60, DAT_1458cec18->data);
        DAT_145adbc48 = manager;
    }
    BSTEventSource_Notify_8(manager->items, item);
}
}   // namespace f4m_141281690

// @f4 0x1412816d0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadiationSourceCount> >   bstglobalevent.h:86
namespace f4m_1412816e0 {
struct Manager1412816e0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1412816e0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1412816e0* DAT_145a66000;
extern Source1412816e0* DAT_1458cec18;
extern char DAT_145a66010[];
Manager1412816e0* BSTGlobalEvent_EventSource_ctor_8(void* storage, void* source);
void BSTEventSource_Notify_9(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_5(void* item)
{
    Manager1412816e0* manager = DAT_145a66000;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_8(DAT_145a66010, DAT_1458cec18->data);
        DAT_145a66000 = manager;
    }
    BSTEventSource_Notify_9(manager->items, item);
}
}   // namespace f4m_1412816e0

// @f4 0x141281720
// BSTGlobalEvent::Notify<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >   bstglobalevent.h:86
namespace f4m_141281730 {
extern char* DAT_1458cec18;
extern char DAT_145a60f00[];
extern char* DAT_145a60e78;

char* BSTGlobalEvent_EventSource_ctor_9(char* a, char* b);
void BSTEventSource_Notify_10(char* obj, void* arg);

// Lazily creates the shared object, then invokes the worker on its data section.
void BSTGlobalEvent_Notify_6(void* arg)
{
    char* object = DAT_145a60e78;
    if (!object) {
        object = BSTGlobalEvent_EventSource_ctor_9(DAT_145a60f00, DAT_1458cec18 + 0x10);
        DAT_145a60e78 = object;
    }
    BSTEventSource_Notify_10(object + 0x10, arg);
}
}   // namespace f4m_141281730

// @f4 0x141281770
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >   bstglobalevent.h:86
namespace f4m_141281780 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61240;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61250;
Owner* BSTGlobalEvent_EventSource_ctor_10(Pool* pool, Part* part);
void BSTEventSource_Notify_11(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_7(Item* item)
{
    if (!DAT_145a61240)
        DAT_145a61240 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a61250, &DAT_1458cec18->part);
    BSTEventSource_Notify_11(&DAT_145a61240->part, item);
}
}   // namespace f4m_141281780

// @f4 0x1412817c0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PipboyLightEvent> >   bstglobalevent.h:86
namespace f4m_1412817d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145adbc58;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adbd40;
Owner* BSTGlobalEvent_EventSource_ctor_6(Pool* pool, Part* part);
void BSTEventSource_Notify_12(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_8(Item* item)
{
    if (!DAT_145adbc58)
        DAT_145adbc58 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145adbd40, &DAT_1458cec18->part);
    BSTEventSource_Notify_12(&DAT_145adbc58->part, item);
}
}   // namespace f4m_1412817d0

// @f4 0x141281950
// BSTGlobalEvent::RegisterSink<ExplosiveIndicatorResultEvent>   bstglobalevent.h:58
namespace f4m_141281960 {
// Looks up (once) the entry registered under the name held by DAT_1458cec18 and forwards the argument to its handler.

struct NameHolder
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	void* name;      // 10
};

struct EntryHandler
{
	void BSTEventSource_RegisterSink_3(void* a_argument);
};

struct RegisteredEntry
{
	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	EntryHandler handler;  // 10
};

struct EntryRegistry
{
	RegisteredEntry* BSTGlobalEvent_EventSource_ctor_11(void* const* a_name);  // find by name
};

extern EntryRegistry DAT_145a612c0;
extern NameHolder* DAT_1458cec18;
extern RegisteredEntry* DAT_145a61248;  // cached entry

void BSTGlobalEvent_RegisterSink(void* a_argument)
{
	RegisteredEntry* entry = DAT_145a61248;
	if (!entry) {
		entry = DAT_145a612c0.BSTGlobalEvent_EventSource_ctor_11(&DAT_1458cec18->name);
		DAT_145a61248 = entry;
	}
	entry->handler.BSTEventSource_RegisterSink_3(a_argument);
}
}   // namespace f4m_141281960

// @f4 0x1412819f0
// RemoveAllEqual<HUDModeType,ArrayEqualFunctor<HUDModeType,HUDModeType>,BSTArrayHeapAllocator,HUDModeType>   bstarrayalg.h:428
namespace f4m_141281a00 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* pData;
};

struct HUDModeType {
    BSFixedString ModeString;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return (T*)this->data; }
};

template <class T>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const T& b) const { return a.ModeString.pData == b.ModeString.pData; }
};

typedef BSTArrayT<HUDModeType, BSTArrayHeapAllocator> ModeArray;
struct Iter { HUDModeType* p; };

// src: PC_PDB_2019 0x141281a00
int RemoveAllEqual_f(ModeArray& arArray, const HUDModeType& arValue, const ArrayEqualFunctor<HUDModeType>& arFunctor)
{
    const unsigned int oldSize = arArray.size;
    Iter it = { arArray.size == 0 ? nullptr : arArray.GetData() };
    while (it.p != (arArray.size == 0 ? nullptr : arArray.GetData() + arArray.size))
    {
        if (arFunctor(*it.p, arValue))
        {
            HUDModeType* data = arArray.GetData();
            const unsigned int index = (unsigned int)(it.p - data);
            if (arArray.size == 1)
            {
                if (data)
                {
                    size_t n = arArray.size;
                    do {
                        data->~HUDModeType();
                        ++data;
                    } while (--n);
                    arArray.size = 0;
                }
            }
            else
            {
                data[index].~HUDModeType();
                arArray.MoveItems(arArray.data, index, index + 1, arArray.size - index - 1, sizeof(HUDModeType));
                --arArray.size;
            }
            it.p = arArray.size == 0 ? nullptr : arArray.GetData() + index;
        }
        else
        {
            ++it.p;
        }
    }
    return (int)(oldSize - arArray.size);
}
}   // namespace f4m_141281a00

// @f4 0x141281c20
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141281c30 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141281c30

// @f4 0x141281c40
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141281c50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c50

// @f4 0x141281c60
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141281c70 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c70

// @f4 0x141281c80
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141281c90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c90

// @f4 0x141281ca0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141281cb0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281cb0

// @f4 0x141281cc0
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,B   bstarray.inl:43
namespace f4m_141281cd0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_6(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_141281cd0

// @f4 0x141281f10
// BSTEventSource<ExitPowerArmor::Event>::BSTEventSource<ExitPowerArmor::Event>   bstevent.h:126
namespace f4m_141281f20 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F20();
};

// Starts unlocked with empty lists.
LockedLists141281F20::LockedLists141281F20() : flag(false)
{
}
}   // namespace f4m_141281f20

// @f4 0x141281f80
// BSTEventSource<PreloadPowerArmor::Event>::BSTEventSource<PreloadPowerArmor::Event>   bstevent.h:126
namespace f4m_141281f90 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F90();
};

// Starts unlocked with empty lists.
LockedLists141281F90::LockedLists141281F90() : flag(false)
{
}
}   // namespace f4m_141281f90

// @f4 0x141281ff0
// BSTEventSource<PowerArmorLightData>::BSTEventSource<PowerArmorLightData>   bstevent.h:126
namespace f4m_141282000 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141282000 {
    Array_141282000()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_141282000();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141282000 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141282000 {
    Object_141282000* BSTEventSource_ctor();

    Lock_141282000  lock;    // 00
    Array_141282000 first;   // 08
    Array_141282000 second;  // 20
    Array_141282000 third;   // 38
    bool            flag;    // 50
};

Object_141282000* Object_141282000::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141282000::Array_141282000();
    second.Array_141282000::Array_141282000();
    third.Array_141282000::Array_141282000();
    flag = false;
    return this;
}
}   // namespace f4m_141282000

// @f4 0x141282060
// BSTEventSource<RequestHUDModesEvent>::BSTEventSource<RequestHUDModesEvent>   bstevent.h:126
namespace f4m_141282070 {
// BSTEventSource_ctor_2: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141282070 {
    Array_141282070()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_141282070();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141282070 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141282070 {
    Object_141282070* BSTEventSource_ctor_2();

    Lock_141282070  lock;    // 00
    Array_141282070 first;   // 08
    Array_141282070 second;  // 20
    Array_141282070 third;   // 38
    bool            flag;    // 50
};

Object_141282070* Object_141282070::BSTEventSource_ctor_2()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141282070::Array_141282070();
    second.Array_141282070::Array_141282070();
    third.Array_141282070::Array_141282070();
    flag = false;
    return this;
}
}   // namespace f4m_141282070

// @f4 0x1412820d0
// BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> >::BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> >   bstevent.h:126
namespace f4m_1412820e0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412820E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412820E0();
};

// Starts unlocked with empty lists.
LockedLists1412820E0::LockedLists1412820E0() : flag(false)
{
}
}   // namespace f4m_1412820e0

// @f4 0x141282160
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::BSTOptional<HUDDirectionalHitIndicatorDataArray>   bstoptional.h:142
namespace f4m_141282170 {
extern "C" {
    void BSTArray_ctor_7(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* BSTOptional_ctor(TargetObject* self, TargetObject* param) {
    self->flag_18 = 0;
    if (param->flag_18 != 0) {
        BSTArray_ctor_7(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace f4m_141282170

// @f4 0x141282190
// BSTOptional<HUDExplosiveIndicatorDataArray>::BSTOptional<HUDExplosiveIndicatorDataArray>   bstoptional.h:142
namespace f4m_1412821a0 {
extern "C" {
    void BSTArray_ctor_8(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* BSTOptional_ctor_2(TargetObject* self, TargetObject* param) {
    self->flag_18 = 0;
    if (param->flag_18 != 0) {
        BSTArray_ctor_8(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace f4m_1412821a0

// @f4 0x141282380
// BSTSmallArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,32>::BSTSmallArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,32>   bstsmallarray.inl:129
namespace f4m_141282390 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_141282390

// @f4 0x1412823b0
// BSTValueEventSink<CurrentRadiationSourceCount>::BSTValueEventSink<CurrentRadiationSourceCount>   bstvalueevent.h:192
namespace f4m_1412823c0 {
extern "C" const unsigned char DAT_142d87b48[];
extern "C" unsigned __int64 DAT_1458cec18;
extern "C" unsigned __int64 DAT_145a66000;
extern "C" unsigned __int64 DAT_145a66008;
extern "C" unsigned char DAT_145a66010[];
extern "C" unsigned char DAT_145a66080[];

extern "C" unsigned __int64 BSTGlobalEvent_EventSource_ctor_12(void* buffer, void* killer);
extern "C" unsigned __int64 BSTGlobalEvent_EventSource_ctor_8(void* buffer, void* killer);
extern "C" void BSTEventSource_RegisterSink_4(void* eventSource, void* sink);
extern "C" void BSTEventSource_Notify_9(void* eventSource, const void* event);

// BSTValueEventSink<CurrentRadiationSourceCount>  // src: PDB 1.10.155
#pragma pack(push, 4)
struct RadiationSourceCountSink {
    const void* volatile vftable;          // 0x00
    char gap08[4];                         // 0x08
    volatile bool optionalValueHasValue;   // 0x0c
    char gap0d[3];                         // 0x0d
    volatile bool eventReceived;           // 0x10
    char gap11[3];                         // 0x11
    union {
        BSSpinLock dataLock;               // 0x14
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
};
#pragma pack(pop)

// BSTValueEventSink<CurrentRadiationSourceCount>::BSTValueEventSink  // src: PDB 1.10.155
extern "C" RadiationSourceCountSink* RadiationSourceCountSinkConstructor(RadiationSourceCountSink* self)
{
    self->vftable = DAT_142d87b48;
    self->optionalValueHasValue = false;
    self->eventReceived = false;
    self->dataLockOwner = 0;
    self->dataLockCount = 0;
    (void)self->dataLockPair;

    unsigned __int64 radiationSource = DAT_145a66008;
    if (radiationSource == 0) {
        radiationSource = BSTGlobalEvent_EventSource_ctor_12(DAT_145a66080, (void*)(DAT_1458cec18 + 0x10));
        DAT_145a66008 = radiationSource;
    }
    BSTEventSource_RegisterSink_4((void*)(radiationSource + 0x10), self);

    unsigned __int64 requestSource = DAT_145a66000;
    RadiationSourceCountSink* sinkSlot = self;
    if (requestSource == 0) {
        requestSource = BSTGlobalEvent_EventSource_ctor_8(DAT_145a66010, (void*)(DAT_1458cec18 + 0x10));
        DAT_145a66000 = requestSource;
    }
    BSTEventSource_Notify_9((void*)(requestSource + 0x10), &sinkSlot);
    return self;
}
}   // namespace f4m_1412823c0

// @f4 0x141282460
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTValueEventSink<DirectionalHitIndicatorResultEvent>   bstvalueevent.h:192
namespace f4m_141282470 {
// vtable of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (src: RTTI)
extern const void* const DAT_142d87ea8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot141282470 {
    const void* const* vtable;
    SinkVtableSlot141282470() : vtable(DAT_142d87ea8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag141282470 {
    bool value;
    SinkFlag141282470() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock141282470 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock141282470() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<DirectionalHitIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_DirectionalHitIndicatorResultEvent {
public: // members
    BSTValueEventSink_DirectionalHitIndicatorResultEvent();

    SinkVtableSlot141282470 vtable;
    uint8_t value[24];
    SinkFlag141282470 hasValue;
    uint8_t pad21[7];
    SinkFlag141282470 pending;
    uint8_t pad29[7];
    SinkLock141282470 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60e80;
extern char* DAT_145a60e78;
extern uint8_t DAT_145a60f70[];
extern uint8_t DAT_145a60f00[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_13(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_5(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent* sink);
void BSTEventSource_Notify_10(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_DirectionalHitIndicatorResultEvent::BSTValueEventSink_DirectionalHitIndicatorResultEvent()
{
    char* source = DAT_145a60e80;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_13(DAT_145a60f70, DAT_1458cec18 + 0x10);
        DAT_145a60e80 = source;
    }
    BSTEventSource_RegisterSink_5(source + 0x10, this);
    BSTValueEventSink_DirectionalHitIndicatorResultEvent* self = this;
    char* requests = DAT_145a60e78;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_9(DAT_145a60f00, DAT_1458cec18 + 0x10);
        DAT_145a60e78 = requests;
    }
    BSTEventSource_Notify_10(requests + 0x10, &self);
}
}   // namespace f4m_141282470

// @f4 0x141282510
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTValueEventSink<ExplosiveIndicatorResultEvent>   bstvalueevent.h:192
namespace f4m_141282520 {
// vtable of BSTValueEventSink<ExplosiveIndicatorResultEvent> (src: RTTI)
extern const void* const DAT_142d87e08[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot141282520 {
    const void* const* vtable;
    SinkVtableSlot141282520() : vtable(DAT_142d87e08) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag141282520 {
    bool value;
    SinkFlag141282520() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock141282520 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock141282520() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ExplosiveIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExplosiveIndicatorResultEvent {
public: // members
    BSTValueEventSink_ExplosiveIndicatorResultEvent();

    SinkVtableSlot141282520 vtable;
    uint8_t value[24];
    SinkFlag141282520 hasValue;
    uint8_t pad21[7];
    SinkFlag141282520 pending;
    uint8_t pad29[7];
    SinkLock141282520 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61248;
extern char* DAT_145a61240;
extern uint8_t DAT_145a612c0[];
extern uint8_t DAT_145a61250[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_11(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_10(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_3(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent* sink);
void BSTEventSource_Notify_11(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExplosiveIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_ExplosiveIndicatorResultEvent::BSTValueEventSink_ExplosiveIndicatorResultEvent()
{
    char* source = DAT_145a61248;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_11(DAT_145a612c0, DAT_1458cec18 + 0x10);
        DAT_145a61248 = source;
    }
    BSTEventSource_RegisterSink_3(source + 0x10, this);
    BSTValueEventSink_ExplosiveIndicatorResultEvent* self = this;
    char* requests = DAT_145a61240;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_10(DAT_145a61250, DAT_1458cec18 + 0x10);
        DAT_145a61240 = requests;
    }
    BSTEventSource_Notify_11(requests + 0x10, &self);
}
}   // namespace f4m_141282520

// @f4 0x1412825c0
// BSTValueEventSink<PipboyLightEvent>::BSTValueEventSink<PipboyLightEvent>   bstvalueevent.h:192
namespace f4m_1412825d0 {
// Value event PipboyLightEvent.  src: RTTI
class PipboyLightEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a66340;
extern GlobalEventSourceHolder* DAT_145adbc58;
extern char DAT_145a663b0[];
extern char DAT_145adbd40[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_14(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_6(void* buffer, void* manager);
void BSTEventSource_RegisterSink_6(void* source, BSTEventSink<PipboyLightEvent>* sink);
void BSTEventSource_Notify_12(void* source, BSTValueRequestEvent<PipboyLightEvent>* event);

template <>
BSTValueEventSink<PipboyLightEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a66340;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_14(DAT_145a663b0, DAT_1458cec18 + 0x10);
        DAT_145a66340 = holder;
    }
    BSTEventSource_RegisterSink_6(holder->source, this);

    BSTValueRequestEvent<PipboyLightEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145adbc58;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_6(DAT_145adbd40, DAT_1458cec18 + 0x10);
        DAT_145adbc58 = requestHolder;
    }
    BSTEventSource_Notify_12(requestHolder->source, &request);
}
}   // namespace f4m_1412825d0

// @f4 0x1412828c0
// TMenuFactory<HUDMenu,&g_pHUDMenuNameA>::TMenuFactory<HUDMenu,&g_pHUDMenuNameA>   tmenufactory.h:39
namespace f4m_1412828d0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the HUDMenu creator with the UI, creating the UI on first use.  src: STRING "HUDMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "HUDMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412828d0

// @f4 0x141282920
// TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>::TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>   tmenufactory.h:39
namespace f4m_141282930 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_2(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PowerArmorHUDMenu creator with the UI, creating the UI on first use.  src: STRING "PowerArmorHUDMenu"
Registration* TMenuFactory_ctor_2(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PowerArmorHUDMenu", TMenuFactory_CreateMenu_2, argument);
    return registration;
}
}   // namespace f4m_141282930

// @f4 0x141282a20
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_141282a30 {
extern "C" void BSTArray_ctor_7(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* BSTValueEventSink_BSTEventValueData_ctor(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_ctor_7(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a30

// @f4 0x141282a70
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_141282a80 {
extern "C" void BSTArray_ctor_8(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* BSTValueEventSink_BSTEventValueData_ctor_2(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_ctor_8(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a80

// @f4 0x141282b30
// PowerArmorHUDUtils::MainStatusHandler::MainStatusHandler   hudmenu.cpp:289
namespace f4m_141282b40 {
extern void* DAT_142d88588[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** PowerArmorHUDUtils_MainStatusHandler_ctor(void** apThis)
{
	*apThis = DAT_142d88588;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace f4m_141282b40

// @f4 0x141282b80
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141282b90 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExitPowerArmor_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141282b90

// @f4 0x141282bc0
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141282bd0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141282bd0

// @f4 0x141282c00
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141282c10 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPowerArmorLightDataPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141282c10

// @f4 0x141282c40
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141282c50 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRequestHUDModesEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141282c50

// @f4 0x141282c80
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141282c90 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141282c90

// @f4 0x141282cc0
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::~BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,   bstarray.inl:155
namespace f4m_141282cd0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArrayBase_dtor(void* base);

class Object {
public:
    virtual ~Object();
};

struct PtrArray {
    uint32_t capacity;
    uint32_t pad04;
    Object** data;
    uint8_t inlineRest[0xf8];
    uint32_t size;

    uint32_t IsInline() const { return capacity >> 31; }
    Object** Data() { return IsInline() ? (Object**)&data : data; }
};

void BSTArray_dtor(PtrArray* self)
{
    if (self->Data()) {
        uint32_t count = self->size;
        Object** item = self->Data();
        if (count) {
            size_t n = count;
            do {
                if (*item)
                    delete *item;
                ++item;
                --n;
            } while (n);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace f4m_141282cd0

// @f4 0x141282f50
// BSTEventSource<ExitPowerArmor::Event>::~BSTEventSource<ExitPowerArmor::Event>
namespace f4m_141282f60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141282f60

// @f4 0x141282ff0
// BSTEventSource<PreloadPowerArmor::Event>::~BSTEventSource<PreloadPowerArmor::Event>
namespace f4m_141283000 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141283000

// @f4 0x141283090
// BSTEventSource<PowerArmorLightData>::~BSTEventSource<PowerArmorLightData>
namespace f4m_1412830a0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_1412830a0

// @f4 0x141283130
// BSTEventSource<RequestHUDModesEvent>::~BSTEventSource<RequestHUDModesEvent>
namespace f4m_141283140 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141283140

// @f4 0x1412831d0
// BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> >::~BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> >
namespace f4m_1412831e0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ArrayTriple
{
    void* unk00;
    HeapArray first;   // 0x08
    HeapArray second;  // 0x20
    HeapArray third;   // 0x38

    void BSTEventSource_dtor_5();
};

// Destroys the three arrays, last one first.
void ArrayTriple::BSTEventSource_dtor_5()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace f4m_1412831e0

// @f4 0x141283340
// BSTValueEventSink<CurrentRadiationSourceCount>::~BSTValueEventSink<CurrentRadiationSourceCount>   bstvalueevent.h:201
namespace f4m_141283350 {
// BSTValueEventSink<CurrentRadiationSourceCount>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadiationSourceCount {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadiationSourceCount> and of its base BSTEventSink<CurrentRadiationSourceCount> (src: RTTI)
extern const void* const DAT_142d87b48[];
extern const void* const DAT_142d87b30[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66008;
// BSTEventSource<CurrentRadiationSourceCount>::UnregisterSink
void BSTEventSource_UnregisterSink_9(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadiationSourceCount> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadiationSourceCount(BSTValueEventSink_CurrentRadiationSourceCount* sink)
{
    sink->vtable = DAT_142d87b48;
    if (DAT_145a66008) {
        BSTEventSource_UnregisterSink_9(DAT_145a66008 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d87b30;
}
}   // namespace f4m_141283350

// @f4 0x141283490
// BSTValueEventSink<PipboyLightEvent>::~BSTValueEventSink<PipboyLightEvent>   bstvalueevent.h:201
namespace f4m_1412834a0 {
// BSTValueEventSink<PipboyLightEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PipboyLightEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PipboyLightEvent> and of its base BSTEventSink<PipboyLightEvent> (src: RTTI)
extern const void* const DAT_142d87b18[];
extern const void* const DAT_142d87b00[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66340;
// BSTEventSource<PipboyLightEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_10(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PipboyLightEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PipboyLightEvent(BSTValueEventSink_PipboyLightEvent* sink)
{
    sink->vtable = DAT_142d87b18;
    if (DAT_145a66340) {
        BSTEventSource_UnregisterSink_10(DAT_145a66340 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d87b00;
}
}   // namespace f4m_1412834a0

// @f4 0x1412834e0
// BSTGlobalEvent::EventSource<PowerArmorLightData>::~EventSource<PowerArmorLightData>
namespace f4m_1412834f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adbc50;

struct EventSource1412834f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1412834f0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145adbc50 = NULL;
}
}   // namespace f4m_1412834f0

// @f4 0x141283510
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>::~EventSource<RequestHUDModesEvent>
namespace f4m_141283520 {
// A listener singleton that sinks BSTGlobalEvent::KillSDMEvent notifications.
// src: RTTI (the BSTEventSink<KillSDMEvent> vftable) and the matching destroy
// routine at 0x140a8cdc0 in the executable.
struct KillSDMEventListener {
    void* vfptr;            // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
};

// The vftable installed into the listener when it is reset.  src: RTTI symbol.
extern "C" char DAT_142c4b900[];

// Releases the listener's arrays, restores its base vftable and clears the
// singleton pointer.  src: reasoned name from the sibling destroy routine.
extern "C" void BSTEventSource_dtor_4(void* arrays);

// The singleton instance pointer maintained by this listener.
extern "C" void* DAT_145adbc48;

void KillSDMEventListener_DestroyInstance(KillSDMEventListener* listener)
{
    BSTEventSource_dtor_4(&listener->unk10);
    listener->vfptr = DAT_142c4b900;
    DAT_145adbc48 = nullptr;
}
}   // namespace f4m_141283520

// @f4 0x141283540
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >::~EventSource<BSTValueRequestEvent<PipboyLightEvent> >
namespace f4m_141283550 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adbc58;

struct EventSource141283550 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_5(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource141283550::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_5(source);
    vftable = DAT_142c4b900;
    DAT_145adbc58 = NULL;
}
}   // namespace f4m_141283550

// @f4 0x1412835a0
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_1412835b0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// An array that may be absent: destroys the array if present and marks it empty.
struct OptionalArray
{
    HeapArray value;
    bool hasValue;

    void BSTValueEventSink_BSTEventValueData_dtor();
};

void OptionalArray::BSTValueEventSink_BSTEventValueData_dtor()
{
    if (hasValue) {
        value.Destroy();
        hasValue = false;
    }
}
}   // namespace f4m_1412835b0

// @f4 0x1412835e0
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_1412835f0 {
void BSTArrayHeapAllocator_Deallocate();
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor_2(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        if (value2 != 0) {
            BSTArrayHeapAllocator_Deallocate();
            *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
        }
        BSTArrayBase_dtor((arg0 + 0x10));
        BSTArrayHeapAllocator_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0;
    }
}
}   // namespace f4m_1412835f0

// @f4 0x141283630
// DirectionalHitIndicators::~DirectionalHitIndicators
namespace f4m_141283640 {
struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
	Member110 k110;
};
void BSTValueEventSink_dtor(void* apThis);
void BSTArray_dtor_7(void* apThis);
void HUDComponentBase_dtor(Object* apThis);

void DirectionalHitIndicators_dtor(Object* apThis)
{
	BSTValueEventSink_dtor(&apThis->k110);
	BSTArray_dtor_7(&apThis->kf8);
	HUDComponentBase_dtor(apThis);
}
}   // namespace f4m_141283640

// @f4 0x141283660
// ExplosiveIndicators::~ExplosiveIndicators
namespace f4m_141283670 {
struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
	Member110 k110;
};
void BSTValueEventSink_dtor_2(void* apThis);
void BSTArray_dtor_8(void* apThis);
void HUDComponentBase_dtor(Object* apThis);

void ExplosiveIndicators_dtor(Object* apThis)
{
	BSTValueEventSink_dtor_2(&apThis->k110);
	BSTArray_dtor_8(&apThis->kf8);
	HUDComponentBase_dtor(apThis);
}
}   // namespace f4m_141283670

// @f4 0x141283690
// HUDFlashLightWidget::~HUDFlashLightWidget
namespace f4m_1412836a0 {
// Destructor of a record holding a value event sink for PipboyLightEvent (+0xf8) after another part (+0, destroyed by
// HUDComponentBase_dtor). The sink unregisters from the global PipboyLightEvent source (DAT_145a66340, sink list at +0x10,
// BSTEventSource_UnregisterSink_10) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<PipboyLightEvent>, BSTValueEventSink<PipboyLightEvent>)

// src: RTTI (PipboyLightEvent)
class PipboyLightEvent
{
public:
    bool lightOn;
};

struct EventSource1412836a0
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource1412836a0* DAT_145a66340;   // the PipboyLightEvent source
void BSTEventSource_UnregisterSink_10(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource1412836a0* source = DAT_145a66340;
        if (source)
            BSTEventSource_UnregisterSink_10(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart1412836a0
{
    ~FirstPart1412836a0() throw() { HUDComponentBase_dtor(); }
    void HUDComponentBase_dtor() throw();

    char unk00[0xf8];
};

struct Record1412836a0
{
    ~Record1412836a0();

    FirstPart1412836a0 first;                        // 00
    BSTValueEventSink<PipboyLightEvent> lightSink;   // f8
};

Record1412836a0::~Record1412836a0()
{
}
}   // namespace f4m_1412836a0

// @f4 0x141283700
// HUDLocationText::~HUDLocationText
namespace f4m_141283710 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct OwnedMember
{
    uint8_t data[8];
};

// Object with a string name at 0x108 and a member object at 0x110, built on a base at 0x00.
struct NamedObject
{
    uint8_t base[0x108];
    FixedString name;     // 0x108
    OwnedMember member;   // 0x110

    void HUDLocationText_dtor();
};

void BSTObjectArena_dtor(OwnedMember* member);
void BSFixedString_dtor(FixedString* string);
void HUDComponentBase_dtor(NamedObject* object);

// Destructor body: destroys the members in reverse order, then the base.
void NamedObject::HUDLocationText_dtor()
{
    BSTObjectArena_dtor(&member);
    BSFixedString_dtor(&name);
    HUDComponentBase_dtor(this);
}
}   // namespace f4m_141283710

// @f4 0x141283750
// PowerArmorHUDUtils::MainStatusHandler::~MainStatusHandler   hudmenu.cpp:295
namespace f4m_141283760 {
extern void* DAT_142d88588[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void PowerArmorHUDUtils_MainStatusHandler_dtor(void** apThis)
{
	*apThis = DAT_142d88588;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_141283760

// @f4 0x1412837c0
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::operator=   bstoptional.h:200
namespace f4m_1412837d0 {
extern "C" void BSTArray_CopyTo(void* self, void* other);
extern "C" void BSTArray_ctor_7(void* self, void* other);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct FUN_1412837d0_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1412837d0_Struct* BSTOptional_op_assign(FUN_1412837d0_Struct* self, FUN_1412837d0_Struct* other)
{
    if (other == self) {
        return self;
    }
    if (other->unk18 != 0) {
        if (self->unk18 != 0) {
            BSTArray_CopyTo(other, self);
            return self;
        }
        BSTArray_ctor_7(self, other);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        BSTArrayBase_dtor(&self->unk10);
        BSTArrayHeapAllocator_dtor(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace f4m_1412837d0

// @f4 0x141283840
// BSTOptional<HUDExplosiveIndicatorDataArray>::operator=   bstoptional.h:200
namespace f4m_141283850 {
extern "C" void BSTArray_CopyTo_2(void* self, void* other);
extern "C" void BSTArray_ctor_8(void* self, void* other);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct FUN_1412837d0_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1412837d0_Struct* BSTOptional_op_assign_2(FUN_1412837d0_Struct* self, FUN_1412837d0_Struct* other)
{
    if (other == self) {
        return self;
    }
    if (other->unk18 != 0) {
        if (self->unk18 != 0) {
            BSTArray_CopyTo_2(other, self);
            return self;
        }
        BSTArray_ctor_8(self, other);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        BSTArrayBase_dtor(&self->unk10);
        BSTArrayHeapAllocator_dtor(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace f4m_141283850

// @f4 0x1412838c0
// std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >::operator=   memory:1381
namespace f4m_1412838d0 {
struct _1412838d0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _1412838d0_Ptr {
    _1412838d0_Base* p;

    // src: reasoned name
    _1412838d0_Ptr* __fastcall MoveAssign(_1412838d0_Ptr* rhs);
};

_1412838d0_Ptr* __fastcall _1412838d0_Ptr::MoveAssign(_1412838d0_Ptr* rhs) {
    if (this != rhs) {
        _1412838d0_Base* np = rhs->p;
        rhs->p = 0;
        _1412838d0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_1412838d0

// @f4 0x141283ce0
// BSTEventSink<CurrentRadiationSourceCount>::`scalar deleting destructor'
namespace f4m_141283cf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadiationSourceCount;

// src: RTTI (BSTEventSink<CurrentRadiationSourceCount>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadiationSourceCount>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283cf0

// @f4 0x141283d30
// BSTEventSink<ExitPowerArmor::Event>::`scalar deleting destructor'
namespace f4m_141283d40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ExitPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ExitPowerArmor@@@@)
template <>
class BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ExitPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ExitPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ExitPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141283d40

// @f4 0x141283d80
// BSTEventSink<PreloadPowerArmor::Event>::`scalar deleting destructor'
namespace f4m_141283d90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PreloadPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PreloadPowerArmor@@@@)
template <>
class BSTEventSink<PreloadPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PreloadPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PreloadPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PreloadPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141283d90

// @f4 0x141283dd0
// BSTEventSink<PowerArmorLightData>::`scalar deleting destructor'
namespace f4m_141283de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PowerArmorLightData;

// src: RTTI (BSTEventSink<PowerArmorLightData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<PowerArmorLightData>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283de0

// @f4 0x141283e20
// BSTEventSink<RequestHUDModesEvent>::`scalar deleting destructor'
namespace f4m_141283e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct RequestHUDModesEvent;

// src: RTTI (BSTEventSink<RequestHUDModesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<RequestHUDModesEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283e30

// @f4 0x141283e70
// BSTEventSink<DirectionalHitIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_141283e80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class DirectionalHitIndicatorResultEvent;

// src: RTTI (BSTEventSink<DirectionalHitIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<DirectionalHitIndicatorResultEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283e80

// @f4 0x141283ec0
// BSTEventSink<ExplosiveIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_141283ed0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ExplosiveIndicatorResultEvent;

// src: RTTI (BSTEventSink<ExplosiveIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<ExplosiveIndicatorResultEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283ed0

// @f4 0x141283f10
// BSTEventSink<PipboyLightEvent>::`scalar deleting destructor'
namespace f4m_141283f20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PipboyLightEvent;

// src: RTTI (BSTEventSink<PipboyLightEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<PipboyLightEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283f20

// @f4 0x141283f60
// BSTValueEventSink<CurrentRadiationSourceCount>::`scalar deleting destructor'
namespace f4m_141283f70 {
extern const void* const DAT_142d87b48[];
extern unsigned char* DAT_145a66008;
void BSTEventSource_UnregisterSink_9(void* source, void* sink);
extern const void* const DAT_142d87b30[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfCurrentRadiationSourceCount; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d87b48;
    if (DAT_145a66008) {
        BSTEventSource_UnregisterSink_9(DAT_145a66008 + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 12;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = DAT_142d87b30;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141283f70

// @f4 0x141283ff0
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_141284000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSink_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSink_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141284000

// @f4 0x141284050
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_141284060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSink_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSink_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141284060

// @f4 0x1412840b0
// BSTValueEventSink<PipboyLightEvent>::`scalar deleting destructor'
namespace f4m_1412840c0 {
extern const void* const DAT_142d87b18[];
extern unsigned char* DAT_145a66340;
void BSTEventSource_UnregisterSink_10(void* source, void* sink);
extern const void* const DAT_142d87b00[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfPipboyLightEvent(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d87b18;
    if (DAT_145a66340) {
        BSTEventSource_UnregisterSink_10(DAT_145a66340 + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 9;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = DAT_142d87b00;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412840c0

// @f4 0x141284140
// BSTGlobalEvent::EventSource<PowerArmorLightData>::`scalar deleting destructor'
namespace f4m_141284150 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145adbc50;

struct EventSource141284150 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource141284150* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource141284150* EventSource141284150::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145adbc50 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141284150

// @f4 0x1412841b0
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>::`scalar deleting destructor'
namespace f4m_1412841c0 {
extern void* DAT_145adbc48;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRequestHUDModesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRequestHUDModesEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145adbc48 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412841c0

// @f4 0x141284220
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >::`scalar deleting destructor'
namespace f4m_141284230 {
extern void* DAT_145adbc58;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_5(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_5(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145adbc58 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141284230

// @f4 0x141284290
// std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >::`scalar deleting destructor'
namespace f4m_1412842a0 {
struct OwnedObject
{
    virtual ~OwnedObject();
};

struct ObjectOwner
{
    OwnedObject* object;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ObjectOwner* std_unique_ptr_scalar_deleting_destructor(ObjectOwner* owner, uint32_t deletionFlags)
{
    delete owner->object;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_1412842a0

// @f4 0x141284300
// DirectionalHitIndicators::`scalar deleting destructor'
namespace f4m_141284310 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
	Member110 k110;
};
void BSTValueEventSink_dtor(void* apThis);
void BSTArray_dtor_7(void* apThis);
void HUDComponentBase_dtor(Object* apThis);

Object* DirectionalHitIndicators_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTValueEventSink_dtor(&apThis->k110);
	BSTArray_dtor_7(&apThis->kf8);
	HUDComponentBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141284310

// @f4 0x141284370
// ExplosiveIndicators::`scalar deleting destructor'
namespace f4m_141284380 {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

struct IndicatorList
{
	~IndicatorList() { BSTArray_dtor_8(); }
	void BSTArray_dtor_8() throw();

	uint8_t storage[0x18];
};

struct IndicatorMap
{
	~IndicatorMap() { BSTValueEventSink_dtor_2(); }
	void BSTValueEventSink_dtor_2() throw();

	uint8_t storage[0x30];
};

// The base class part (its destructor is called by address).
struct IndicatorsBase
{
	~IndicatorsBase() { HUDComponentBase_dtor(); }

	void HUDComponentBase_dtor() throw();  // base class destructor

	uint8_t storage[0xF8];
};

// src: RTTI owner (ExplosiveIndicators, virtual function slot 0) - scalar deleting destructor
struct ExplosiveIndicators : IndicatorsBase
{
	ExplosiveIndicators* ExplosiveIndicators_scalar_deleting_destructor(uint32_t a_flags);

	IndicatorList list;        // 0F8
	IndicatorMap  map;         // 110
};

ExplosiveIndicators* ExplosiveIndicators::ExplosiveIndicators_scalar_deleting_destructor(uint32_t a_flags)
{
	this->~ExplosiveIndicators();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_141284380

// @f4 0x1412843e0
// HUDFlashLightWidget::`scalar deleting destructor'
namespace f4m_1412843f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDFlashLightWidget_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDFlashLightWidget_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDFlashLightWidget_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412843f0

// @f4 0x141284440
// HUDLocationText::`scalar deleting destructor'
namespace f4m_141284450 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Pooled string handle; its destructor releases the pool entry.
struct BSFixedString
{
    const char* data;
    void BSFixedString_dtor();
};

// Queue of pending location texts.
struct LocationTextQueue
{
    void* head;
    void BSTObjectArena_dtor();
};

// HUDLocationText  // src: RTTI
// Its own members start at +0x108, after the HUD component base (destroyed by HUDComponentBase_dtor).
struct HUDLocationText
{
    const void* const* vtable;

    void HUDComponentBase_dtor();
    HUDLocationText* HUDLocationText_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the two members in reverse order, runs the base destructor, then frees the block
// when asked.
HUDLocationText* HUDLocationText::HUDLocationText_scalar_deleting_destructor(uint32_t flags)
{
    reinterpret_cast<LocationTextQueue*>(reinterpret_cast<char*>(this) + 0x110)->BSTObjectArena_dtor();
    reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(this) + 0x108)->BSFixedString_dtor();
    HUDComponentBase_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141284450

// @f4 0x1412844b0
// HUDMenu::`scalar deleting destructor'
namespace f4m_1412844c0 {
extern "C" void HUDMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *HUDMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::HUDMenu_scalar_deleting_destructor(unsigned int flag)
{
    HUDMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1412844c0

// @f4 0x1412844f0
// HUDPowerArmorLowBatterWarningText::`scalar deleting destructor'
namespace f4m_141284500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDPowerArmorLowBatterWarningText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPowerArmorLowBatterWarningText_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDPowerArmorLowBatterWarningText_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141284500

// @f4 0x141284550
// HUDStealthMeter::`scalar deleting destructor'
namespace f4m_141284560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDComponentBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDStealthMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDComponentBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141284560

// @f4 0x1412845b0
// PowerArmorHUDUtils::MainStatusHandler::`scalar deleting destructor'
namespace f4m_1412845c0 {
// The sink that tracks the power-armor status shown in the HUD, registered for MainStatus stage events. // src: RTTI
namespace PowerArmorHUDUtils {
class MainStatusHandler {
public:
    void* vftable;
};
}

extern const unsigned char DAT_142d88588[];  // MainStatusHandler vtable // src: RTTI
extern const unsigned char DAT_142c4df38[];  // BSTEventSink<MainStatus::StageEvent> vtable // src: RTTI
extern unsigned char DAT_1438cc980[];        // memory manager instance buffer
extern unsigned DAT_1438cce00;               // init fence

// MainStatus::UnregisterForStageEvents // src: PDB 1.10.155
void MainStatus_UnregisterForStageEvents(PowerArmorHUDUtils::MainStatusHandler* handler);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* initState, unsigned* initFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void* MemoryManager_Deallocate(unsigned char* memory, void* memoryBlock, bool zeroFill);

// Scalar deleting destructor (virtual slot 0): restores the handler vtable, unregisters the sink from the
// main-status stage events, drops back to the base vtable, and frees the handler through the memory manager
// when the caller set the deleting flag. // src: PDB 1.10.155
PowerArmorHUDUtils::MainStatusHandler* PowerArmorHUDUtils_MainStatusHandler_scalar_deleting_destructor(PowerArmorHUDUtils::MainStatusHandler* handler, int flags)
{
    handler->vftable = (void*)DAT_142d88588;
    MainStatus_UnregisterForStageEvents(handler);
    handler->vftable = (void*)DAT_142c4df38;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, handler, false);
    }
    return handler;
}
}   // namespace f4m_1412845c0

// @f4 0x141284620
// PowerArmorGeometry::`scalar deleting destructor'
namespace f4m_141284630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PowerArmorGeometry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PowerArmorGeometry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PowerArmorGeometry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141284630

// @f4 0x141284680
// PowerArmorHUDMenu::`scalar deleting destructor'
namespace f4m_141284690 {
extern "C" void PowerArmorHUDMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PowerArmorHUDMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::PowerArmorHUDMenu_scalar_deleting_destructor(unsigned int flag)
{
    PowerArmorHUDMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_141284690

// @f4 0x1412846c0
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412846d0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkExitPowerArmor_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::Add(BSTEventSinkExitPowerArmor_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkExitPowerArmor_Event**>(data)[index]) BSTEventSinkExitPowerArmor_Event*(item);
    }
    return index;
}
}   // namespace f4m_1412846d0

// @f4 0x141284720
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141284730 {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141284730

// @f4 0x141284780
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141284790 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPowerArmorLightData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::Add(BSTEventSinkPowerArmorLightData* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPowerArmorLightData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPowerArmorLightData**>(data)[index]) BSTEventSinkPowerArmorLightData*(item);
    }
    return index;
}
}   // namespace f4m_141284790

// @f4 0x1412847e0
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412847f0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRequestHUDModesEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::Add(BSTEventSinkRequestHUDModesEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRequestHUDModesEvent**>(data)[index]) BSTEventSinkRequestHUDModesEvent*(item);
    }
    return index;
}
}   // namespace f4m_1412847f0

// @f4 0x141284840
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141284850 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(data)[index]) BSTEventSinkBSTValueRequestEventPipboyLightEvent*(item);
    }
    return index;
}
}   // namespace f4m_141284850

// @f4 0x1412848a0
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::Add   bstarray.inl:602
namespace f4m_1412848b0 {
// BSTSmallArrayHeapAllocator<256> storage: capacity/flag word, then either the
// inline element buffer or the heap block, then the shared array base.  // src: PDB 1.10.155
struct HudComponentArray {
    uint32_t Core;  // bit 31: using the inline buffer; bits 0..30: capacity
    uint32_t pad;
    union {
        void* pExternal;
        uint64_t Buffer[32];
    };
    BSTArrayBase base;  // offset 0x108
};

// A component reference held by the array.  // src: PDB 1.10.155
struct HudComponentBase;
struct HudComponentPtr {
    HudComponentBase* pObject;
};

extern const unsigned char DAT_142d47ad8[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct HudComponentArrayFunctor {
    const void* vftable;
    HudComponentArray* allocator;

    HudComponentArrayFunctor(HudComponentArray* a) : vftable(DAT_142d47ad8), allocator(a) {}
};

// BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256>>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_5(HudComponentArray* array, HudComponentPtr* value)
{
    uint32_t core = array->Core;
    HudComponentArrayFunctor functor(array);
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, sizeof(HudComponentBase*));

    HudComponentBase** data;
    if (array->Core & 0x80000000u)
        data = reinterpret_cast<HudComponentBase**>(array->Buffer);
    else
        data = static_cast<HudComponentBase**>(array->pExternal);

    HudComponentBase** slot = data + index;
    if (slot != nullptr) {
        HudComponentBase* component = value->pObject;
        value->pObject = nullptr;
        *slot = component;
    }
    return index;
}
}   // namespace f4m_1412848b0

// @f4 0x141284920
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141284930 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_Add_6(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedString_ctor_2(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_141284930

// @f4 0x1412849a0
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412849b0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace f4m_1412849b0

// @f4 0x1412849e0
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412849f0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPreloadPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace f4m_1412849f0

// @f4 0x141284a20
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141284a30 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace f4m_141284a30

// @f4 0x141284a60
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141284a70 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace f4m_141284a70

// @f4 0x141284aa0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141284ab0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace f4m_141284ab0

// @f4 0x141284ae0
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::AddUninitialized   bstarray.inl:731
namespace f4m_141284af0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141284af0

// @f4 0x141284b20
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141284b30 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExitPowerArmor_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b30

// @f4 0x141284b50
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141284b60 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b60

// @f4 0x141284b80
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141284b90 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPowerArmorLightDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b90

// @f4 0x141284bb0
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141284bc0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRequestHUDModesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284bc0

// @f4 0x141284be0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141284bf0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284bf0

// @f4 0x141284c10
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_141284c20 {
// src: PC_PDB_2019 0x141284c20
// void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory)
// (Game/Interface/Menus/HUDMenu.cpp): deletes the owned components and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (HUDComponentBase, reduced)
class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
};

template void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory);
}   // namespace f4m_141284c20

// @f4 0x141284ca0
// BSTValueEventSink<CurrentRadiationSourceCount>::CopyEventData   bstvalueevent.h:238
namespace f4m_141284cb0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct CurrentRadiationSourceCount : public BSTValueEvent<uint32_t> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<uint32_t> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x141284cb0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData
BSTValueEventSink<CurrentRadiationSourceCount>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_141284cb0

// @f4 0x141284f00
// BSTValueEventSink<PipboyLightEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_141284f10 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_141284f10<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_141284f10 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_141284f10::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_141284f10

// @f4 0x141285030
// TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_141285040 {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;

struct UIMessage;
struct PowerArmorHUDMenu;

struct MemoryHeap {
    void** vtable;
};

void* PowerArmorHUDMenu_ctor(void* pMenu, const UIMessage* pMessage);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>::CreateMenu  // src: PDB 1.10.155
PowerArmorHUDMenu* TMenuFactory_CreateMenu_2(const UIMessage* arMessage)
{
    AllocationTagScope scope(0x42);
    MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
    PowerArmorHUDMenu* result = (PowerArmorHUDMenu*)((void* (__fastcall*)(MemoryHeap*, unsigned int, void*))heap->vtable[10])(heap, 240, nullptr);
    if (result != nullptr)
    {
        result = (PowerArmorHUDMenu*)PowerArmorHUDMenu_ctor(result, arMessage);
        etMemContextS = scope.saved;
        return result;
    }
    etMemContextS = scope.saved;
    return result;
}
}   // namespace f4m_141285040

// @f4 0x1412850f0
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141285100 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141285100

// @f4 0x141285100
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141285110 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141285110

// @f4 0x141285110
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141285120 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_141285120

// @f4 0x141285120
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141285130 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_141285130

// @f4 0x141285130
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141285140 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_141285140

// @f4 0x141285140
// BSTArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_141285150 {
struct Element
{
    virtual ~Element();
};

struct ElementStorage
{
    uint32_t capacityAndFlags;
    union
    {
        Element** allocation;
        Element* inlineElements[1];
    };

    Element** Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineElements : allocation;
    }
};

void BSTArray_DestructItems_6(ElementStorage* storage, uint32_t first, uint32_t count)
{
    Element** cursor = storage->Data() + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            delete *cursor;
            ++cursor;
        } while (--remaining);
    }
}
}   // namespace f4m_141285150

// @f4 0x141285220
// BSTSingletonSDM<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141285230 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a601b0;
extern SingletonSource DAT_145adbad0;
Singleton* PowerArmorGeometry_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_145a601b0)
        DAT_145a601b0 = PowerArmorGeometry_ctor(&DAT_145adbad0);
}
}   // namespace f4m_141285230

// @f4 0x141285250
// BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry> > >::InitSDM   bstsingleton.h:101
namespace f4m_141285260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a601b0;
extern SingletonSource DAT_145adbad0;
Singleton* PowerArmorGeometry_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_145a601b0)
        DAT_145a601b0 = PowerArmorGeometry_ctor(&DAT_145adbad0);
}
}   // namespace f4m_141285260

// @f4 0x141285280
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141285290 {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* g_145adbc50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDM::KillSDM()
{
    if (g_145adbc50) {
        g_145adbc50->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        g_145adbc50 = nullptr;
    }
}
}   // namespace f4m_141285290

// @f4 0x1412852b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1412852c0 {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* g_145adbc48;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDM::KillSDM()
{
    if (g_145adbc48) {
        g_145adbc48->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        g_145adbc48 = nullptr;
    }
}
}   // namespace f4m_1412852c0

// @f4 0x1412852e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1412852f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* g_145adbc58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM::KillSDM()
{
    if (g_145adbc58) {
        g_145adbc58->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        g_145adbc58 = nullptr;
    }
}
}   // namespace f4m_1412852f0

// @f4 0x141285310
// BSTSingletonSDM<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141285320 {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* g_145a601b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer>
struct PowerArmorGeometrySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDM::KillSDM()
{
    if (g_145a601b0) {
        g_145a601b0->~PowerArmorGeometry();
        g_145a601b0 = nullptr;
    }
}
}   // namespace f4m_141285320

// @f4 0x141285340
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141285350 {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* g_145adbc50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase::KillSDM()
{
    if (g_145adbc50) {
        g_145adbc50->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        g_145adbc50 = nullptr;
    }
}
}   // namespace f4m_141285350

// @f4 0x141285370
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141285380 {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* g_145adbc48;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase::KillSDM()
{
    if (g_145adbc48) {
        g_145adbc48->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        g_145adbc48 = nullptr;
    }
}
}   // namespace f4m_141285380

// @f4 0x1412853a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >   bstsingleton.h:128
namespace f4m_1412853b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* g_145adbc58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase::KillSDM()
{
    if (g_145adbc58) {
        g_145adbc58->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        g_145adbc58 = nullptr;
    }
}
}   // namespace f4m_1412853b0

// @f4 0x1412853d0
// BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry> > >::KillSDM   bstsingleton.h:128
namespace f4m_1412853e0 {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* g_145a601b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>
struct PowerArmorGeometrySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDMBase::KillSDM()
{
    if (g_145a601b0) {
        g_145a601b0->~PowerArmorGeometry();
        g_145a601b0 = nullptr;
    }
}
}   // namespace f4m_1412853e0

// @f4 0x141285410
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141285420 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExitPowerArmor_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace f4m_141285420

// @f4 0x141285440
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141285450 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace f4m_141285450

// @f4 0x141285470
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141285480 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPowerArmorLightDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace f4m_141285480

// @f4 0x1412854a0
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412854b0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRequestHUDModesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace f4m_1412854b0

// @f4 0x1412854d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412854e0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace f4m_1412854e0

// @f4 0x141285500
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141285510 {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HUDModeTypeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(HUDModeType) */);
}
}   // namespace f4m_141285510

// @f4 0x141285530
// BSTEventSource<ExitPowerArmor::Event>::Notify   bstevent.h:207
namespace f4m_141285540 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285540Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141285540Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141285540;
class Unknown141285540;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285540 {
public:
    virtual ~UnknownSink141285540();
    virtual int ProcessEvent(const UnknownEvent141285540* event, Unknown141285540* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285540 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285540*> sinks;
    BSTArray<UnknownSink141285540*> pendingRegisters;
    BSTArray<UnknownSink141285540*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent141285540* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285540::BSTEventSource_Notify_5(const UnknownEvent141285540* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141285540

// @f4 0x141285830
// BSTEventSource<PreloadPowerArmor::Event>::Notify   bstevent.h:207
namespace f4m_141285840 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285840Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141285840Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141285840;
class Unknown141285840;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285840 {
public:
    virtual ~UnknownSink141285840();
    virtual int ProcessEvent(const UnknownEvent141285840* event, Unknown141285840* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285840 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285840*> sinks;
    BSTArray<UnknownSink141285840*> pendingRegisters;
    BSTArray<UnknownSink141285840*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent141285840* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285840::BSTEventSource_Notify_4(const UnknownEvent141285840* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141285840

// @f4 0x141285b30
// BSTEventSource<HUDModeEvent>::Notify   bstevent.h:207
namespace f4m_141285b40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285b40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141285b40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141285b40;
class Unknown141285b40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285b40 {
public:
    virtual ~UnknownSink141285b40();
    virtual int ProcessEvent(const UnknownEvent141285b40* event, Unknown141285b40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285b40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285b40*> sinks;
    BSTArray<UnknownSink141285b40*> pendingRegisters;
    BSTArray<UnknownSink141285b40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent141285b40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285b40::BSTEventSource_Notify_2(const UnknownEvent141285b40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141285b40

// @f4 0x141285e30
// BSTEventSource<HUDReinitializedEvent>::Notify   bstevent.h:207
namespace f4m_141285e40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141285e40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141285e40;
class Unknown141285e40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285e40 {
public:
    virtual ~UnknownSink141285e40();
    virtual int ProcessEvent(const UnknownEvent141285e40* event, Unknown141285e40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285e40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285e40*> sinks;
    BSTArray<UnknownSink141285e40*> pendingRegisters;
    BSTArray<UnknownSink141285e40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_7(const UnknownEvent141285e40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285e40::BSTEventSource_Notify_7(const UnknownEvent141285e40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141285e40

// @f4 0x141286130
// BSTEventSource<PowerArmorLightData>::Notify   bstevent.h:207
namespace f4m_141286140 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141286140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141286140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141286140;
class Unknown141286140;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141286140 {
public:
    virtual ~UnknownSink141286140();
    virtual int ProcessEvent(const UnknownEvent141286140* event, Unknown141286140* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141286140 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141286140*> sinks;
    BSTArray<UnknownSink141286140*> pendingRegisters;
    BSTArray<UnknownSink141286140*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_6(const UnknownEvent141286140* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141286140::BSTEventSource_Notify_6(const UnknownEvent141286140* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141286140

// @f4 0x141286430
// BSTEventSource<RequestHUDModesEvent>::Notify   bstevent.h:207
namespace f4m_141286440 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141286440Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141286440Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141286440;
class Unknown141286440;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141286440 {
public:
    virtual ~UnknownSink141286440();
    virtual int ProcessEvent(const UnknownEvent141286440* event, Unknown141286440* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141286440 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141286440*> sinks;
    BSTArray<UnknownSink141286440*> pendingRegisters;
    BSTArray<UnknownSink141286440*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_8(const UnknownEvent141286440* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141286440::BSTEventSource_Notify_8(const UnknownEvent141286440* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141286440

// @f4 0x141286730
// BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::Notify   bstevent.h:207
namespace f4m_141286740 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141286740Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141286740Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141286740;
class Unknown141286740;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141286740 {
public:
    virtual ~UnknownSink141286740();
    virtual int ProcessEvent(const UnknownEvent141286740* event, Unknown141286740* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141286740 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141286740*> sinks;
    BSTArray<UnknownSink141286740*> pendingRegisters;
    BSTArray<UnknownSink141286740*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_9(const UnknownEvent141286740* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141286740::BSTEventSource_Notify_9(const UnknownEvent141286740* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141286740

// @f4 0x141286a30
// BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::Notify   bstevent.h:207
namespace f4m_141286a40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141286a40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141286a40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141286a40;
class Unknown141286a40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141286a40 {
public:
    virtual ~UnknownSink141286a40();
    virtual int ProcessEvent(const UnknownEvent141286a40* event, Unknown141286a40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141286a40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141286a40*> sinks;
    BSTArray<UnknownSink141286a40*> pendingRegisters;
    BSTArray<UnknownSink141286a40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_10(const UnknownEvent141286a40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141286a40::BSTEventSource_Notify_10(const UnknownEvent141286a40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141286a40

// @f4 0x141286d30
// BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::Notify   bstevent.h:207
namespace f4m_141286d40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141286d40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141286d40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141286d40;
class Unknown141286d40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141286d40 {
public:
    virtual ~UnknownSink141286d40();
    virtual int ProcessEvent(const UnknownEvent141286d40* event, Unknown141286d40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141286d40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141286d40*> sinks;
    BSTArray<UnknownSink141286d40*> pendingRegisters;
    BSTArray<UnknownSink141286d40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_11(const UnknownEvent141286d40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141286d40::BSTEventSource_Notify_11(const UnknownEvent141286d40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141286d40

// @f4 0x141287030
// BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> >::Notify   bstevent.h:207
namespace f4m_141287040 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141287040Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141287040Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141287040;
class Unknown141287040;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141287040 {
public:
    virtual ~UnknownSink141287040();
    virtual int ProcessEvent(const UnknownEvent141287040* event, Unknown141287040* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141287040 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141287040*> sinks;
    BSTArray<UnknownSink141287040*> pendingRegisters;
    BSTArray<UnknownSink141287040*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_12(const UnknownEvent141287040* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141287040::BSTEventSource_Notify_12(const UnknownEvent141287040* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141287040

// @f4 0x141287350
// BSTValueEventSink<CurrentRadiationSourceCount>::OnEventReceived   bstvalueevent.h:294
namespace f4m_141287360 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            uint32_t remaining = lockCount - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct OptionalUInt32 {
    uint32_t value;
    bool hasValue;

    OptionalUInt32& operator=(const OptionalUInt32& other)
    {
        if (&other != this) {
            if (other.hasValue) {
                if (hasValue) {
                    value = other.value;
                } else {
                    value = other.value;
                    hasValue = true;
                }
            } else if (hasValue) {
                hasValue = false;
            }
        }
        return *this;
    }
};

struct LockedOptionalValue {
    void SetValue_141287360(const OptionalUInt32& newValue);

    void* vtable;
    OptionalUInt32 current;
    bool dirty;
    BSSpinLock lock;
};

// src: reasoned name (assigns the optional value under the lock and marks it dirty)
void LockedOptionalValue::SetValue_141287360(const OptionalUInt32& newValue)
{
    BSAutoLock guard(&lock);
    current = newValue;
    dirty = true;
}
}   // namespace f4m_141287360

// @f4 0x1412874d0
// BSTValueEventSink<PipboyLightEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_1412874e0 {
// BSTValueEventSink_OnEventReceived: under the object's spin lock, copies an optional byte into the object's own and marks the object
// changed. The shared BSSpinLock (scoped lock and unlock after CommonLibF4's BSAutoLock); the object and the optional
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct OptionalByte
{
    OptionalByte& operator=(const OptionalByte& other)
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                if (hasValue)
                    value = other.value;
                else
                    Emplace(other.value);
            }
            else if (hasValue)
            {
                Reset();
            }
        }
        return *this;
    }

    void Emplace(uint8_t newValue)
    {
        value = newValue;
        hasValue = true;
    }

    void Reset() { hasValue = false; }

    uint8_t value;
    bool hasValue;
};

struct LockedSetting
{
    void BSTValueEventSink_OnEventReceived(const OptionalByte& newValue);

    uint8_t unknown000[8];
    OptionalByte value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::BSTValueEventSink_OnEventReceived(const OptionalByte& newValue)
{
    AutoLock guard(lock);
    value = newValue;
    changed = true;
}
}   // namespace f4m_1412874e0

// @f4 0x141287570
// BSTValueEventSink<CurrentRadiationSourceCount>::ProcessEvent   bstvalueevent.h:210
namespace f4m_141287580 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_141287580

// @f4 0x141287580
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_141287590 {
struct RequestQueue;
struct Request;

void BSTValueEventSink_OnEventReceived_3(RequestQueue* queue, const Request& request);

uint32_t BSTValueEventSink_ProcessEvent_2(RequestQueue* queue, const Request& request)
{
    BSTValueEventSink_OnEventReceived_3(queue, request);
    return 0;
}
}   // namespace f4m_141287590

// @f4 0x141287590
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_1412875a0 {
void BSTValueEventSink_OnEventReceived_4();

int BSTValueEventSink_ProcessEvent_3()
{
    BSTValueEventSink_OnEventReceived_4();
    return 0;
}
}   // namespace f4m_1412875a0

// @f4 0x1412875a0
// BSTValueEventSink<PipboyLightEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_1412875b0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent_4()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_1412875b0

// @f4 0x1412875b0
// BSTGlobalEvent::EventSource<PowerArmorLightData>::ProcessEvent   bstglobalevent.h:123
namespace f4m_1412875c0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145adbc50;
void BSTEventSource_UnregisterSink_12(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_12(target, source);
    if (DAT_145adbc50) {
        DAT_145adbc50->Destroy(false);
        DAT_145adbc50 = nullptr;
    }
    return 0;
}
}   // namespace f4m_1412875c0

// @f4 0x1412875f0
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_141287600 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct RequestHUDModesEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_12(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<RequestHUDModesEvent >* g_145adbc48;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<RequestHUDModesEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_12(this);
    if (g_145adbc48) {
        g_145adbc48->~EventSource();
        g_145adbc48 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_141287600

// @f4 0x141287630
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_141287640 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PipboyLightEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_12(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent > >* g_145adbc58;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_12(this);
    if (g_145adbc58) {
        g_145adbc58->~EventSource();
        g_145adbc58 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_141287640

// @f4 0x141287670
// PowerArmorHUDUtils::MainStatusHandler::ProcessEvent   hudmenu.cpp:304
namespace f4m_141287680 {
void PowerArmorHUDUtils_InitPAHUDActorValuePointers(void* object, const uint32_t& value);

int PowerArmorHUDUtils_MainStatusHandler_ProcessEvent(void* object, const uint32_t& value)
{
    if (value == 2)
        PowerArmorHUDUtils_InitPAHUDActorValuePointers(object, value);
    return 0;
}
}   // namespace f4m_141287680

// @f4 0x1412878c0
// BSTEventSource<CurrentRadiationSourceCount>::RegisterSink   bstevent.h:131
namespace f4m_1412878d0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1412878d0

// @f4 0x141287a70
// BSTEventSource<ExitPowerArmor::Event>::RegisterSink   bstevent.h:131
namespace f4m_141287a80 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_141287a80

// @f4 0x141287c20
// BSTEventSource<PreloadPowerArmor::Event>::RegisterSink   bstevent.h:131
namespace f4m_141287c30 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_141287c30

// @f4 0x141287dd0
// BSTEventSource<PowerArmorLightData>::RegisterSink   bstevent.h:131
namespace f4m_141287de0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_7(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_141287de0

// @f4 0x141287f80
// BSTEventSource<RequestHUDModesEvent>::RegisterSink   bstevent.h:131
namespace f4m_141287f90 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_8(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_8(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141287f90

// @f4 0x141288130
// BSTEventSource<DirectionalHitIndicatorResultEvent>::RegisterSink   bstevent.h:131
namespace f4m_141288140 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_5(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_141288140

// @f4 0x1412882e0
// BSTEventSource<ExplosiveIndicatorResultEvent>::RegisterSink   bstevent.h:131
namespace f4m_1412882f0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_3(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_1412882f0

// @f4 0x141288490
// BSTEventSource<PipboyLightEvent>::RegisterSink   bstevent.h:131
namespace f4m_1412884a0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_6(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_1412884a0

// @f4 0x141288640
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141288650 {
struct FixedString
{
    const char* text;
};

void BSFixedString_dtor(FixedString* string);
void BSTArrayBase_MoveItems(uint32_t* count, void* entries, uint32_t destinationIndex,
                   uint32_t sourceIndex, uint32_t countToMove, uint32_t stride);

inline void DestroyStrings(FixedString* string, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            BSFixedString_dtor(string);
            ++string;
        } while (--remaining);
    }
}

struct StringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void BSTArray_Remove(uint32_t first, uint32_t length);
};

void StringArray::BSTArray_Remove(uint32_t first, uint32_t length)
{
    if (length == count)
    {
        if (entries)
        {
            DestroyStrings(entries, count);
            count = 0;
        }
    }
    else
    {
        DestroyStrings(entries + first, length);
        BSTArrayBase_MoveItems(&count, entries, first, first + length, count - first - length, sizeof(FixedString));
        count -= length;
    }
}
}   // namespace f4m_141288650

// @f4 0x141288700
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141288710 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class HUDModeType
{
    uint64_t unk00;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141288710
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<HUDModeType> BSTArray<HUDModeType, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<HUDModeType>);
}   // namespace f4m_141288710

// @f4 0x141288770
// BSTArray<BSTEventSink<ExitPowerArmor::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141288780 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141288780

// @f4 0x1412887d0
// BSTArray<BSTEventSink<PreloadPowerArmor::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1412887e0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1412887e0

// @f4 0x141288830
// BSTArray<BSTEventSink<PowerArmorLightData> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141288840 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141288840

// @f4 0x141288890
// BSTArray<BSTEventSink<RequestHUDModesEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1412888a0 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1412888a0

// @f4 0x1412888f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141288900 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141288900

// @f4 0x141288950
// BSTEventSource<CurrentRadiationSourceCount>::UnregisterSink   bstevent.h:166
namespace f4m_141288960 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_9(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_6(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_141288960

// @f4 0x141288af0
// BSTEventSource<ExitPowerArmor::Event>::UnregisterSink   bstevent.h:166
namespace f4m_141288b00 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141288b00

// @f4 0x141288c90
// BSTEventSource<PreloadPowerArmor::Event>::UnregisterSink   bstevent.h:166
namespace f4m_141288ca0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141288ca0

// @f4 0x141288e30
// BSTEventSource<PowerArmorLightData>::UnregisterSink   bstevent.h:166
namespace f4m_141288e40 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_11(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_11(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141288e40

// @f4 0x141288fd0
// BSTEventSource<RequestHUDModesEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141288fe0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141288fe0

// @f4 0x141289170
// BSTEventSource<DirectionalHitIndicatorResultEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141289180 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_7(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_13(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_13(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141289180

// @f4 0x141289310
// BSTEventSource<ExplosiveIndicatorResultEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141289320 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_8(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_14(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_14(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_8(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141289320

// @f4 0x1412894b0
// BSTEventSource<PipboyLightEvent>::UnregisterSink   bstevent.h:166
namespace f4m_1412894c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_9(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_10(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_9(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1412894c0

// @f4 0x141289a90
// std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >::reset   memory:1432
namespace f4m_141289aa0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_141289aa0

// @f4 0x142ac8c70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac8c80 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac8c80

// @f4 0x142ac8ca0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac8cb0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac8cb0

// @f4 0x142ac8cb0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac8cc0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac8cc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac8cc0

// @f4 0x142ac8d00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac8d10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac8d10

// @f4 0x142ac8d10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac8d20 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac8d20

// @f4 0x142ac8d20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac8d30 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac8d30

// @f4 0x142ac8d30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac8d40 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ac8d40

// @f4 0x142ac8d40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac8d50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac8d50

// @f4 0x142ac8d60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac8d70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac8d70

// @f4 0x142ac8d80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac8d90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac8d90

// @f4 0x142ac8d90
// `anonymous namespace'::`dynamic initializer for 'HealthMeterFunc''   hudmenu.cpp:195
namespace f4m_142ac8da0 {
class BSFixedString;

extern BSFixedString HealthMeterFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_HealthMeterFunc();
extern int atexit_f(void (*cleanup)());

void init_HealthMeterFunc()
{
    BSFixedString_ctor(&HealthMeterFunc_f, "SetHealthMeterPercent");
    atexit_f(destroy_HealthMeterFunc);
}
}   // namespace f4m_142ac8da0

// @f4 0x142ac8dc0
// `anonymous namespace'::`dynamic initializer for 'MagickaFlashFunc''   hudmenu.cpp:198
namespace f4m_142ac8dd0 {
class BSFixedString;

extern BSFixedString MagickaFlashFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_MagickaFlashFunc();
extern int atexit_f(void (*cleanup)());

void init_MagickaFlashFunc()
{
    BSFixedString_ctor(&MagickaFlashFunc_f, "StartMagickaBlinking");
    atexit_f(destroy_MagickaFlashFunc);
}
}   // namespace f4m_142ac8dd0

// @f4 0x142ac8df0
// `anonymous namespace'::`dynamic initializer for 'MagickaMeterFunc''   hudmenu.cpp:196
namespace f4m_142ac8e00 {
class BSFixedString;

extern BSFixedString MagickaMeterFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_MagickaMeterFunc();
extern int atexit_f(void (*cleanup)());

void init_MagickaMeterFunc()
{
    BSFixedString_ctor(&MagickaMeterFunc_f, "SetMagickaMeterPercent");
    atexit_f(destroy_MagickaMeterFunc);
}
}   // namespace f4m_142ac8e00

// @f4 0x142ac8e20
// `anonymous namespace'::`dynamic initializer for 'StaminaFlashFunc''   hudmenu.cpp:199
namespace f4m_142ac8e30 {
class BSFixedString;

extern BSFixedString StaminaFlashFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StaminaFlashFunc();
extern int atexit_f(void (*cleanup)());

void init_StaminaFlashFunc()
{
    BSFixedString_ctor(&StaminaFlashFunc_f, "StartStaminaBlinking");
    atexit_f(destroy_StaminaFlashFunc);
}
}   // namespace f4m_142ac8e30

// @f4 0x142ac8e50
// `anonymous namespace'::`dynamic initializer for 'StaminaHideFunc''   hudmenu.cpp:200
namespace f4m_142ac8e60 {
class BSFixedString;

extern BSFixedString StaminaHideFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StaminaHideFunc();
extern int atexit_f(void (*cleanup)());

void init_StaminaHideFunc()
{
    BSFixedString_ctor(&StaminaHideFunc_f, "FadeOutStamina");
    atexit_f(destroy_StaminaHideFunc);
}
}   // namespace f4m_142ac8e60

// @f4 0x142ac8e80
// `anonymous namespace'::`dynamic initializer for 'StaminaMeterFunc''   hudmenu.cpp:197
namespace f4m_142ac8e90 {
class BSFixedString;

extern BSFixedString StaminaMeterFunc_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StaminaMeterFunc();
extern int atexit_f(void (*cleanup)());

void init_StaminaMeterFunc()
{
    BSFixedString_ctor(&StaminaMeterFunc_f, "SetStaminaMeterPercent");
    atexit_f(destroy_StaminaMeterFunc);
}
}   // namespace f4m_142ac8e90

// @f4 0x142ac8eb0
// PowerArmorHUDUtils::`dynamic initializer for 'StatusHandler''   hudmenu.cpp:312
namespace f4m_142ac8ec0 {
extern unsigned char PowerArmorHUDUtils_StatusHandler[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_f(void (*)());
void PowerArmorHUDUtils_destroy_StatusHandler();

void PowerArmorHUDUtils_init_StatusHandler()
{
    MainStatus_RegisterForStageEvents(PowerArmorHUDUtils_StatusHandler);
    atexit_f(PowerArmorHUDUtils_destroy_StatusHandler);
}
}   // namespace f4m_142ac8ec0

// @f4 0x142ac8f30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac8f40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac8f40

// @f4 0x142ac8f50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac8f60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac8f60

// @f4 0x142ac8f70
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac8f80 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac8f80

// @f4 0x142ac90e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac90f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac90f0

// @f4 0x142ac9100
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac9110 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac9110

// @f4 0x142ac93c0
// `dynamic initializer for 'g_HUDMenuFactory''   hudmenu.cpp:65
namespace f4m_142ac93d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_HUDMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "HUDMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac93d0

// @f4 0x142ac9400
// `dynamic initializer for 'g_PowerArmorHUDMenuFactory''   hudmenu.cpp:66
namespace f4m_142ac9410 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu_2();

uint64_t init_g_PowerArmorHUDMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "PowerArmorHUDMenu", (void*)&TMenuFactory_CreateMenu_2, 0);
}
}   // namespace f4m_142ac9410

// @f4 0x142ac9560
// `dynamic initializer for 'iHUDColorAltWarningR''   hudmenu.cpp:82
namespace f4m_142ac9570 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting iHUDColorAltWarningR_f;   // INISetting "iHUDColorAltWarningR:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iHUDColorAltWarningR();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorAltWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at iHUDColorAltWarningR_f)
void InitINISetting_iHUDColorAltWarningR_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&iHUDColorAltWarningR_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iHUDColorAltWarningR);
}
}   // namespace f4m_142ac9570

// @f4 0x142ac95c0
// `dynamic initializer for 'iHUDColorB''   hudmenu.cpp:78
namespace f4m_142ac95d0 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

struct Setting142ac95d0;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac95d0 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac95d0* setting);
};
extern SettingCollection142ac95d0* SettingT_pCollection_2;
extern Setting142ac95d0 iHUDColorB_f;
extern uint32_t DAT_143806768;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutB_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_InitCollection_2();
void destroy_iHUDColorB();
int atexit_f(void (*function)());

// Static initializer: give the setting at iHUDColorB_f its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorB()
{
    DAT_143806768 = DefaultGameMenuColors_FalloutB_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->AddSetting(&iHUDColorB_f);
    etMemContextS = savedContext;
    atexit_f(destroy_iHUDColorB);
}
}   // namespace f4m_142ac95d0

// @f4 0x142ac9630
// `dynamic initializer for 'iHUDColorG''   hudmenu.cpp:77
namespace f4m_142ac9640 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

struct Setting142ac9640;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac9640 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac9640* setting);
};
extern SettingCollection142ac9640* SettingT_pCollection_2;
extern Setting142ac9640 iHUDColorG_f;
extern uint32_t DAT_143806750;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutG_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_InitCollection_2();
void destroy_iHUDColorG();
int atexit_f(void (*function)());

// Static initializer: give the setting at iHUDColorG_f its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorG()
{
    DAT_143806750 = DefaultGameMenuColors_FalloutG_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->AddSetting(&iHUDColorG_f);
    etMemContextS = savedContext;
    atexit_f(destroy_iHUDColorG);
}
}   // namespace f4m_142ac9640

// @f4 0x142ac96a0
// `dynamic initializer for 'iHUDColorR''   hudmenu.cpp:76
namespace f4m_142ac96b0 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

struct Setting142ac96b0;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac96b0 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac96b0* setting);
};
extern SettingCollection142ac96b0* SettingT_pCollection_2;
extern Setting142ac96b0 iHUDColorR_f;
extern uint32_t DAT_143806738;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutR_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_InitCollection_2();
void destroy_iHUDColorR();
int atexit_f(void (*function)());

// Static initializer: give the setting at iHUDColorR_f its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorR()
{
    DAT_143806738 = DefaultGameMenuColors_FalloutR_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->AddSetting(&iHUDColorR_f);
    etMemContextS = savedContext;
    atexit_f(destroy_iHUDColorR);
}
}   // namespace f4m_142ac96b0

// @f4 0x142ac97d0
// `dynamic initializer for 'iHUDColorWarningR''   hudmenu.cpp:79
namespace f4m_142ac97e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting iHUDColorWarningR_f;   // INISetting "iHUDColorWarningR:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iHUDColorWarningR();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at iHUDColorWarningR_f)
void InitINISetting_iHUDColorWarningR_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&iHUDColorWarningR_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iHUDColorWarningR);
}
}   // namespace f4m_142ac97e0

// @f4 0x142ac9890
// `dynamic initializer for 'iHUDElementDisplayTimeShort''   hudmenu.cpp:100
namespace f4m_142ac98a0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection_3;   // the GameSettingCollection singleton
extern Setting iHUDElementDisplayTimeShort_f;   // GameSetting "iHUDElementDisplayTimeShort"
void SettingT_InitCollection_3();   // creates the GameSettingCollection singleton on first use
void destroy_iHUDElementDisplayTimeShort();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "iHUDElementDisplayTimeShort": registers it with the GameSettingCollection.
// src: STRING "iHUDElementDisplayTimeShort" (the key of the setting at iHUDElementDisplayTimeShort_f)
void InitGameSetting_iHUDElementDisplayTimeShort()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_3();
    SettingT_pCollection_3->Add(&iHUDElementDisplayTimeShort_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iHUDElementDisplayTimeShort);
}
}   // namespace f4m_142ac98a0

// @f4 0x142ac98f0
// PowerArmorHUDUtils::`dynamic initializer for 'powerArmorHUDStatusA''   hudmenu.cpp:261
namespace f4m_142ac9900 {
// Fills the table of HUD body-part colour entries (head, torso, arms, legs): each entry takes its part
// from the owner BSTSingletonImplicit_QInstance returns and points at the two setting names (fHUD_c*Color, fHUD_c*Lamp),
// which are function-local static strings constructed once and destroyed at exit.

// The object BSTSingletonImplicit_QInstance returns: it holds one part per body region.
struct BodyPartOwner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    void* head;   // 0x198
    void* torso;   // 0x1a0
    void* leftArm;   // 0x1a8
    void* rightArm;   // 0x1b0
    void* leftLeg;   // 0x1b8
    void* rightLeg;   // 0x1c0
};

// One entry of the table.
struct BodyPartColorEntry
{
    void* part;                      // 0x00
    BSFixedString* colorSetting;     // 0x08
    BSFixedString* lampSetting;      // 0x10
    int32_t unk18;                   // 0x18
};

extern BSFixedString fHUD_cHeadColorStr_f;
extern uint32_t DAT_145adb978;
void QfHUD_cHeadColor_2_destroy_fHUD_cHeadColorStr();
extern BSFixedString fHUD_cHeadLampStr_f;
extern uint32_t DAT_145adb988;
void QfHUD_cHeadLamp_2_destroy_fHUD_cHeadLampStr();
extern BSFixedString fHUD_cTorsoColorStr_f;
extern uint32_t DAT_145adb9d8;
void QfHUD_cTorsoColor_2_destroy_fHUD_cTorsoColorStr();
extern BSFixedString fHUD_cTorsoLampStr_f;
extern uint32_t DAT_145adb9e8;
void QfHUD_cTorsoLamp_2_destroy_fHUD_cTorsoLampStr();
extern BSFixedString fHUD_cArmLColorStr_f;
extern uint32_t DAT_145adb938;
void QfHUD_cArmLColor_2_destroy_fHUD_cArmLColorStr();
extern BSFixedString fHUD_cArmLLampStr_f;
extern uint32_t DAT_145adb948;
void QfHUD_cArmLLamp_2_destroy_fHUD_cArmLLampStr();
extern BSFixedString fHUD_cArmRColorStr_f;
extern uint32_t DAT_145adb958;
void QfHUD_cArmRColor_2_destroy_fHUD_cArmRColorStr();
extern BSFixedString fHUD_cArmRLampStr_f;
extern uint32_t DAT_145adb968;
void QfHUD_cArmRLamp_2_destroy_fHUD_cArmRLampStr();
extern BSFixedString fHUD_cLegLColorStr_f;
extern uint32_t DAT_145adb998;
void QfHUD_cLegLColor_2_destroy_fHUD_cLegLColorStr();
extern BSFixedString fHUD_cLegLLampStr_f;
extern uint32_t DAT_145adb9a8;
void QfHUD_cLegLLamp_2_destroy_fHUD_cLegLLampStr();
extern BSFixedString fHUD_cLegRColorStr_f;
extern uint32_t DAT_145adb9b8;
void QfHUD_cLegRColor_2_destroy_fHUD_cLegRColorStr();
extern BSFixedString fHUD_cLegRLampStr_f;
extern uint32_t DAT_145adb9c8;
void QfHUD_cLegRLamp_2_destroy_fHUD_cLegRLampStr_2();
extern BodyPartColorEntry DAT_1438068e8[6];

BodyPartOwner* BSTSingletonImplicit_QInstance();
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
int atexit_f(void (*function)());

void PowerArmorHUDUtils_init_powerArmorHUDStatusA()
{
    DAT_1438068e8[0].part = BSTSingletonImplicit_QInstance()->head;
    if (!(DAT_145adb978 & 1))
    {
        DAT_145adb978 |= 1;
        BSFixedString_ctor(&fHUD_cHeadColorStr_f, "fHUD_cHeadColor");
        atexit_f(QfHUD_cHeadColor_2_destroy_fHUD_cHeadColorStr);
    }
    DAT_1438068e8[0].colorSetting = &fHUD_cHeadColorStr_f;
    if (!(DAT_145adb988 & 1))
    {
        DAT_145adb988 |= 1;
        BSFixedString_ctor(&fHUD_cHeadLampStr_f, "fHUD_cHeadLamp");
        atexit_f(QfHUD_cHeadLamp_2_destroy_fHUD_cHeadLampStr);
    }
    DAT_1438068e8[0].lampSetting = &fHUD_cHeadLampStr_f;
    DAT_1438068e8[0].unk18 = 0;
    DAT_1438068e8[1].part = BSTSingletonImplicit_QInstance()->torso;
    if (!(DAT_145adb9d8 & 1))
    {
        DAT_145adb9d8 |= 1;
        BSFixedString_ctor(&fHUD_cTorsoColorStr_f, "fHUD_cTorsoColor");
        atexit_f(QfHUD_cTorsoColor_2_destroy_fHUD_cTorsoColorStr);
    }
    DAT_1438068e8[1].colorSetting = &fHUD_cTorsoColorStr_f;
    if (!(DAT_145adb9e8 & 1))
    {
        DAT_145adb9e8 |= 1;
        BSFixedString_ctor(&fHUD_cTorsoLampStr_f, "fHUD_cTorsoLamp");
        atexit_f(QfHUD_cTorsoLamp_2_destroy_fHUD_cTorsoLampStr);
    }
    DAT_1438068e8[1].lampSetting = &fHUD_cTorsoLampStr_f;
    DAT_1438068e8[1].unk18 = 6;
    DAT_1438068e8[2].part = BSTSingletonImplicit_QInstance()->leftArm;
    if (!(DAT_145adb938 & 1))
    {
        DAT_145adb938 |= 1;
        BSFixedString_ctor(&fHUD_cArmLColorStr_f, "fHUD_cArmLColor");
        atexit_f(QfHUD_cArmLColor_2_destroy_fHUD_cArmLColorStr);
    }
    DAT_1438068e8[2].colorSetting = &fHUD_cArmLColorStr_f;
    if (!(DAT_145adb948 & 1))
    {
        DAT_145adb948 |= 1;
        BSFixedString_ctor(&fHUD_cArmLLampStr_f, "fHUD_cArmLLamp");
        atexit_f(QfHUD_cArmLLamp_2_destroy_fHUD_cArmLLampStr);
    }
    DAT_1438068e8[2].lampSetting = &fHUD_cArmLLampStr_f;
    DAT_1438068e8[2].unk18 = 8;
    DAT_1438068e8[3].part = BSTSingletonImplicit_QInstance()->rightArm;
    if (!(DAT_145adb958 & 1))
    {
        DAT_145adb958 |= 1;
        BSFixedString_ctor(&fHUD_cArmRColorStr_f, "fHUD_cArmRColor");
        atexit_f(QfHUD_cArmRColor_2_destroy_fHUD_cArmRColorStr);
    }
    DAT_1438068e8[3].colorSetting = &fHUD_cArmRColorStr_f;
    if (!(DAT_145adb968 & 1))
    {
        DAT_145adb968 |= 1;
        BSFixedString_ctor(&fHUD_cArmRLampStr_f, "fHUD_cArmRLamp");
        atexit_f(QfHUD_cArmRLamp_2_destroy_fHUD_cArmRLampStr);
    }
    DAT_1438068e8[3].lampSetting = &fHUD_cArmRLampStr_f;
    DAT_1438068e8[3].unk18 = 10;
    DAT_1438068e8[4].part = BSTSingletonImplicit_QInstance()->leftLeg;
    if (!(DAT_145adb998 & 1))
    {
        DAT_145adb998 |= 1;
        BSFixedString_ctor(&fHUD_cLegLColorStr_f, "fHUD_cLegLColor");
        atexit_f(QfHUD_cLegLColor_2_destroy_fHUD_cLegLColorStr);
    }
    DAT_1438068e8[4].colorSetting = &fHUD_cLegLColorStr_f;
    if (!(DAT_145adb9a8 & 1))
    {
        DAT_145adb9a8 |= 1;
        BSFixedString_ctor(&fHUD_cLegLLampStr_f, "fHUD_cLegLLamp");
        atexit_f(QfHUD_cLegLLamp_2_destroy_fHUD_cLegLLampStr);
    }
    DAT_1438068e8[4].lampSetting = &fHUD_cLegLLampStr_f;
    DAT_1438068e8[4].unk18 = 13;
    DAT_1438068e8[5].part = BSTSingletonImplicit_QInstance()->rightLeg;
    if (!(DAT_145adb9b8 & 1))
    {
        DAT_145adb9b8 |= 1;
        BSFixedString_ctor(&fHUD_cLegRColorStr_f, "fHUD_cLegRColor");
        atexit_f(QfHUD_cLegRColor_2_destroy_fHUD_cLegRColorStr);
    }
    DAT_1438068e8[5].colorSetting = &fHUD_cLegRColorStr_f;
    if (!(DAT_145adb9c8 & 1))
    {
        DAT_145adb9c8 |= 1;
        BSFixedString_ctor(&fHUD_cLegRLampStr_f, "fHUD_cLegRLamp");
        atexit_f(QfHUD_cLegRLamp_2_destroy_fHUD_cLegRLampStr_2);
    }
    DAT_1438068e8[5].lampSetting = &fHUD_cLegRLampStr_f;
}
}   // namespace f4m_142ac9900

// @f4 0x142ac9d90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac9da0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb834;
extern float DAT_145adb838;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb834 = fBS2HkScaleSC_f;
	DAT_145adb838 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac9da0

// @f4 0x142ac9dc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac9dd0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb824;
extern float DAT_145adb828;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb824 = fHk2BSScaleSC;
	DAT_145adb828 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac9dd0

// @f4 0x142bf1a50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf1a60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf1a60

// @f4 0x142bf1ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf1ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf1ac0

// @f4 0x142bf1ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf1ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf1ad0

// @f4 0x142bf1ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf1ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf1ae0

// @f4 0x142bf1ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf1af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf1af0

// @f4 0x142bf1af0
// ``anonymous namespace'::QHUDRainRenderer'::`2'::`dynamic atexit destructor for 'HUDRainRendererStr''
namespace f4m_142bf1b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDRainRendererStr_f;
void BSFixedString_dtor(void *object);

void QHUDRainRenderer_2_destroy_HUDRainRendererStr_2() { BSFixedString_dtor(&HUDRainRendererStr_f); }
}   // namespace f4m_142bf1b00

// @f4 0x142bf1b00
// `anonymous namespace'::`dynamic atexit destructor for 'HealthMeterFunc''
namespace f4m_142bf1b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HealthMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_HealthMeterFunc() { BSFixedString_dtor(&HealthMeterFunc_f); }
}   // namespace f4m_142bf1b10

// @f4 0x142bf1b10
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaFlashFunc''
namespace f4m_142bf1b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaFlashFunc() { BSFixedString_dtor(&MagickaFlashFunc_f); }
}   // namespace f4m_142bf1b20

// @f4 0x142bf1b20
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaMeterFunc''
namespace f4m_142bf1b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaMeterFunc() { BSFixedString_dtor(&MagickaMeterFunc_f); }
}   // namespace f4m_142bf1b30

// @f4 0x142bf1b30
// ``anonymous namespace'::QPowerArmorRenderer'::`2'::`dynamic atexit destructor for 'PowerArmorRendererStr''
namespace f4m_142bf1b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorRendererStr_f;
void BSFixedString_dtor(void *object);

void QPowerArmorRenderer_2_destroy_PowerArmorRendererStr_2() { BSFixedString_dtor(&PowerArmorRendererStr_f); }
}   // namespace f4m_142bf1b40

// @f4 0x142bf1b40
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaFlashFunc''
namespace f4m_142bf1b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaFlashFunc() { BSFixedString_dtor(&StaminaFlashFunc_f); }
}   // namespace f4m_142bf1b50

// @f4 0x142bf1b50
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaHideFunc''
namespace f4m_142bf1b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaHideFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaHideFunc() { BSFixedString_dtor(&StaminaHideFunc_f); }
}   // namespace f4m_142bf1b60

// @f4 0x142bf1b60
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaMeterFunc''
namespace f4m_142bf1b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaMeterFunc() { BSFixedString_dtor(&StaminaMeterFunc_f); }
}   // namespace f4m_142bf1b70

// @f4 0x142bf1b70
// PowerArmorHUDUtils::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142bf1b80 {
template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Main status events.  src: RTTI
namespace MainStatus
{
struct StageEvent;
}

namespace PowerArmorHUDUtils
{
class MainStatusHandler;
}

void MainStatus_UnregisterForStageEvents(PowerArmorHUDUtils::MainStatusHandler* handler) throw();

namespace PowerArmorHUDUtils
{
// Listens for main status stage changes for the power armor HUD.  src: RTTI
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent>
{
public:
    virtual ~MainStatusHandler() { MainStatus_UnregisterForStageEvents(this); }
    virtual int ProcessEvent(const MainStatus::StageEvent& event, BSTEventSource<MainStatus::StageEvent>* source);
};
}

extern PowerArmorHUDUtils::MainStatusHandler PowerArmorHUDUtils_StatusHandler;

// At-exit destructor of the HUD's main status handler.
void PowerArmorHUDUtils_destroy_StatusHandler()
{
    PowerArmorHUDUtils_StatusHandler.PowerArmorHUDUtils::MainStatusHandler::~MainStatusHandler();
}
}   // namespace f4m_142bf1b80

// @f4 0x142bf1bf0
// `ExitPowerArmor::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bf1c00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adbaa8;
extern ElementArray DAT_145adba90;
extern ElementArray DAT_145adba78;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource_2() {
    DestroyArray(&DAT_145adbaa8);
    DestroyArray(&DAT_145adba90);
    DestroyArray(&DAT_145adba78);
}
}   // namespace f4m_142bf1c00

// @f4 0x142bf1ce0
// `PreloadPowerArmor::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bf1cf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adba48;
extern ElementArray DAT_145adba30;
extern ElementArray DAT_145adba18;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145adba48);
    DestroyArray(&DAT_145adba30);
    DestroyArray(&DAT_145adba18);
}
}   // namespace f4m_142bf1cf0

// @f4 0x142bf1dd0
// ``anonymous namespace'::QfHUD_AmmoCounterHunds'::`2'::`dynamic atexit destructor for 'fHUD_AmmoCounterHundsStr''
namespace f4m_142bf1de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterHundsStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_AmmoCounterHunds_2_destroy_fHUD_AmmoCounterHundsStr() { BSFixedString_dtor(&fHUD_AmmoCounterHundsStr_f); }
}   // namespace f4m_142bf1de0

// @f4 0x142bf1de0
// ``anonymous namespace'::QfHUD_AmmoCounterOnes'::`2'::`dynamic atexit destructor for 'fHUD_AmmoCounterOnesStr''
namespace f4m_142bf1df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterOnesStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_AmmoCounterOnes_2_destroy_fHUD_AmmoCounterOnesStr() { BSFixedString_dtor(&fHUD_AmmoCounterOnesStr_f); }
}   // namespace f4m_142bf1df0

// @f4 0x142bf1df0
// ``anonymous namespace'::QfHUD_AmmoCounterTens'::`2'::`dynamic atexit destructor for 'fHUD_AmmoCounterTensStr''
namespace f4m_142bf1e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterTensStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_AmmoCounterTens_2_destroy_fHUD_AmmoCounterTensStr() { BSFixedString_dtor(&fHUD_AmmoCounterTensStr_f); }
}   // namespace f4m_142bf1e00

// @f4 0x142bf1e00
// ``anonymous namespace'::QfHUD_ClipCounterHunds'::`2'::`dynamic atexit destructor for 'fHUD_ClipCounterHundsStr''
namespace f4m_142bf1e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterHundsStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_ClipCounterHunds_2_destroy_fHUD_ClipCounterHundsStr() { BSFixedString_dtor(&fHUD_ClipCounterHundsStr_f); }
}   // namespace f4m_142bf1e10

// @f4 0x142bf1e10
// ``anonymous namespace'::QfHUD_ClipCounterOnes'::`2'::`dynamic atexit destructor for 'fHUD_ClipCounterOnesStr''
namespace f4m_142bf1e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterOnesStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_ClipCounterOnes_2_destroy_fHUD_ClipCounterOnesStr() { BSFixedString_dtor(&fHUD_ClipCounterOnesStr_f); }
}   // namespace f4m_142bf1e20

// @f4 0x142bf1e20
// ``anonymous namespace'::QfHUD_ClipCounterTens'::`2'::`dynamic atexit destructor for 'fHUD_ClipCounterTensStr''
namespace f4m_142bf1e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterTensStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_ClipCounterTens_2_destroy_fHUD_ClipCounterTensStr() { BSFixedString_dtor(&fHUD_ClipCounterTensStr_f); }
}   // namespace f4m_142bf1e30

// @f4 0x142bf1e30
// ``anonymous namespace'::QfHUD_CompassDial'::`2'::`dynamic atexit destructor for 'fHUD_CompassDialStr''
namespace f4m_142bf1e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_CompassDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_CompassDial_2_destroy_fHUD_CompassDialStr() { BSFixedString_dtor(&fHUD_CompassDialStr_f); }
}   // namespace f4m_142bf1e40

// @f4 0x142bf1e40
// ``anonymous namespace'::QfHUD_FatigueDial'::`2'::`dynamic atexit destructor for 'fHUD_FatigueDialStr''
namespace f4m_142bf1e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_FatigueDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_FatigueDial_2_destroy_fHUD_FatigueDialStr() { BSFixedString_dtor(&fHUD_FatigueDialStr_f); }
}   // namespace f4m_142bf1e50

// @f4 0x142bf1e50
// ``anonymous namespace'::QfHUD_HPDial'::`2'::`dynamic atexit destructor for 'fHUD_HPDialStr''
namespace f4m_142bf1e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_HPDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_HPDial_2_destroy_fHUD_HPDialStr() { BSFixedString_dtor(&fHUD_HPDialStr_f); }
}   // namespace f4m_142bf1e60

// @f4 0x142bf1e60
// ``anonymous namespace'::QfHUD_MaxPowerDial'::`2'::`dynamic atexit destructor for 'fHUD_MaxPowerDialStr''
namespace f4m_142bf1e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_MaxPowerDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_MaxPowerDial_2_destroy_fHUD_MaxPowerDialStr() { BSFixedString_dtor(&fHUD_MaxPowerDialStr_f); }
}   // namespace f4m_142bf1e70

// @f4 0x142bf1e70
// ``anonymous namespace'::QfHUD_PowerDial'::`2'::`dynamic atexit destructor for 'fHUD_PowerDialStr''
namespace f4m_142bf1e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_PowerDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_PowerDial_2_destroy_fHUD_PowerDialStr() { BSFixedString_dtor(&fHUD_PowerDialStr_f); }
}   // namespace f4m_142bf1e80

// @f4 0x142bf1e80
// ``anonymous namespace'::QfHUD_RadioDial'::`2'::`dynamic atexit destructor for 'fHUD_RadioDialStr''
namespace f4m_142bf1e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadioDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_RadioDial_2_destroy_fHUD_RadioDialStr() { BSFixedString_dtor(&fHUD_RadioDialStr_f); }
}   // namespace f4m_142bf1e90

// @f4 0x142bf1e90
// ``anonymous namespace'::QfHUD_RadsCounterOnes'::`2'::`dynamic atexit destructor for 'fHUD_RadsCounterOnesStr''
namespace f4m_142bf1ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsCounterOnesStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_RadsCounterOnes_2_destroy_fHUD_RadsCounterOnesStr() { BSFixedString_dtor(&fHUD_RadsCounterOnesStr_f); }
}   // namespace f4m_142bf1ea0

// @f4 0x142bf1ea0
// ``anonymous namespace'::QfHUD_RadsCounterTens'::`2'::`dynamic atexit destructor for 'fHUD_RadsCounterTensStr''
namespace f4m_142bf1eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsCounterTensStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_RadsCounterTens_2_destroy_fHUD_RadsCounterTensStr() { BSFixedString_dtor(&fHUD_RadsCounterTensStr_f); }
}   // namespace f4m_142bf1eb0

// @f4 0x142bf1eb0
// ``anonymous namespace'::QfHUD_RadsDial'::`2'::`dynamic atexit destructor for 'fHUD_RadsDialStr''
namespace f4m_142bf1ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsDialStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_RadsDial_2_destroy_fHUD_RadsDialStr() { BSFixedString_dtor(&fHUD_RadsDialStr_f); }
}   // namespace f4m_142bf1ec0

// @f4 0x142bf1ec0
// ``anonymous namespace'::QfHUD_cArmLColor'::`2'::`dynamic atexit destructor for 'fHUD_cArmLColorStr''
namespace f4m_142bf1ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmLColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cArmLColor_2_destroy_fHUD_cArmLColorStr() { BSFixedString_dtor(&fHUD_cArmLColorStr_f); }
}   // namespace f4m_142bf1ed0

// @f4 0x142bf1ed0
// ``anonymous namespace'::QfHUD_cArmLLamp'::`2'::`dynamic atexit destructor for 'fHUD_cArmLLampStr''
namespace f4m_142bf1ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmLLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cArmLLamp_2_destroy_fHUD_cArmLLampStr() { BSFixedString_dtor(&fHUD_cArmLLampStr_f); }
}   // namespace f4m_142bf1ee0

// @f4 0x142bf1ee0
// ``anonymous namespace'::QfHUD_cArmRColor'::`2'::`dynamic atexit destructor for 'fHUD_cArmRColorStr''
namespace f4m_142bf1ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmRColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cArmRColor_2_destroy_fHUD_cArmRColorStr() { BSFixedString_dtor(&fHUD_cArmRColorStr_f); }
}   // namespace f4m_142bf1ef0

// @f4 0x142bf1ef0
// ``anonymous namespace'::QfHUD_cArmRLamp'::`2'::`dynamic atexit destructor for 'fHUD_cArmRLampStr''
namespace f4m_142bf1f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmRLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cArmRLamp_2_destroy_fHUD_cArmRLampStr() { BSFixedString_dtor(&fHUD_cArmRLampStr_f); }
}   // namespace f4m_142bf1f00

// @f4 0x142bf1f00
// ``anonymous namespace'::QfHUD_cHeadColor'::`2'::`dynamic atexit destructor for 'fHUD_cHeadColorStr''
namespace f4m_142bf1f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cHeadColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cHeadColor_2_destroy_fHUD_cHeadColorStr() { BSFixedString_dtor(&fHUD_cHeadColorStr_f); }
}   // namespace f4m_142bf1f10

// @f4 0x142bf1f10
// ``anonymous namespace'::QfHUD_cHeadLamp'::`2'::`dynamic atexit destructor for 'fHUD_cHeadLampStr''
namespace f4m_142bf1f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cHeadLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cHeadLamp_2_destroy_fHUD_cHeadLampStr() { BSFixedString_dtor(&fHUD_cHeadLampStr_f); }
}   // namespace f4m_142bf1f20

// @f4 0x142bf1f20
// ``anonymous namespace'::QfHUD_cLegLColor'::`2'::`dynamic atexit destructor for 'fHUD_cLegLColorStr''
namespace f4m_142bf1f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegLColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cLegLColor_2_destroy_fHUD_cLegLColorStr() { BSFixedString_dtor(&fHUD_cLegLColorStr_f); }
}   // namespace f4m_142bf1f30

// @f4 0x142bf1f30
// ``anonymous namespace'::QfHUD_cLegLLamp'::`2'::`dynamic atexit destructor for 'fHUD_cLegLLampStr''
namespace f4m_142bf1f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegLLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cLegLLamp_2_destroy_fHUD_cLegLLampStr() { BSFixedString_dtor(&fHUD_cLegLLampStr_f); }
}   // namespace f4m_142bf1f40

// @f4 0x142bf1f40
// ``anonymous namespace'::QfHUD_cLegRColor'::`2'::`dynamic atexit destructor for 'fHUD_cLegRColorStr''
namespace f4m_142bf1f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegRColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cLegRColor_2_destroy_fHUD_cLegRColorStr() { BSFixedString_dtor(&fHUD_cLegRColorStr_f); }
}   // namespace f4m_142bf1f50

// @f4 0x142bf1f50
// ``anonymous namespace'::QfHUD_cLegRLamp'::`2'::`dynamic atexit destructor for 'fHUD_cLegRLampStr''
namespace f4m_142bf1f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegRLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cLegRLamp_2_destroy_fHUD_cLegRLampStr_2() { BSFixedString_dtor(&fHUD_cLegRLampStr_f); }
}   // namespace f4m_142bf1f60

// @f4 0x142bf1f60
// ``anonymous namespace'::QfHUD_cTorsoColor'::`2'::`dynamic atexit destructor for 'fHUD_cTorsoColorStr''
namespace f4m_142bf1f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoColorStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cTorsoColor_2_destroy_fHUD_cTorsoColorStr() { BSFixedString_dtor(&fHUD_cTorsoColorStr_f); }
}   // namespace f4m_142bf1f70

// @f4 0x142bf1f70
// ``anonymous namespace'::QfHUD_cTorsoLamp'::`2'::`dynamic atexit destructor for 'fHUD_cTorsoLampStr''
namespace f4m_142bf1f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoLampStr_f;
void BSFixedString_dtor(void *object);

void QfHUD_cTorsoLamp_2_destroy_fHUD_cTorsoLampStr() { BSFixedString_dtor(&fHUD_cTorsoLampStr_f); }
}   // namespace f4m_142bf1f80

// @f4 0x142bf2180
// `dynamic atexit destructor for 'fUIPowerArmorGeometry_TranslateZ''
namespace f4m_142bf2190 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fUIPowerArmorGeometry_TranslateZ_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUIPowerArmorGeometry_TranslateZ:Interface" (the key of the setting at fUIPowerArmorGeometry_TranslateZ_f)
void DestroyINISetting_fUIPowerArmorGeometry_TranslateZ_Interface()
{
	fUIPowerArmorGeometry_TranslateZ_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fUIPowerArmorGeometry_TranslateZ_f));
	Setting_dtor(&fUIPowerArmorGeometry_TranslateZ_f);
}
}   // namespace f4m_142bf2190

// @f4 0x142bf2280
// `dynamic atexit destructor for 'iHUDColorAltWarningR''
namespace f4m_142bf2290 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* iHUDColorAltWarningR_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at iHUDColorAltWarningR_f)
void DestroyINISetting_iHUDColorAltWarningR_Interface()
{
	iHUDColorAltWarningR_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorAltWarningR_f));
	Setting_dtor(&iHUDColorAltWarningR_f);
}
}   // namespace f4m_142bf2290

// @f4 0x142bf22c0
// `dynamic atexit destructor for 'iHUDColorB''
namespace f4m_142bf22d0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection_2;
extern void* iHUDColorB_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorB:Interface" (the key of the setting at iHUDColorB_f)
void DestroyINIPrefSetting_iHUDColorB_Interface()
{
	iHUDColorB_f = DAT_142c556f0;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&iHUDColorB_f));
	Setting_dtor(&iHUDColorB_f);
}
}   // namespace f4m_142bf22d0

// @f4 0x142bf2300
// `dynamic atexit destructor for 'iHUDColorG''
namespace f4m_142bf2310 {
class INIPrefSettingCollection;

// src: RTTI
template <class Collection>
class SettingT
{
public:
    // Only installs the vtable.
    SettingT() {}
    virtual void unk00();
};

struct Collection_142bf2310
{
    virtual void unk00();
    virtual void unk01();
    virtual void Add(SettingT<INIPrefSettingCollection>* setting); // slot 2
};

extern SettingT<INIPrefSettingCollection> iHUDColorG_f;
extern Collection_142bf2310*              SettingT_pCollection_2;

void SettingT_InitCollection_2();
void Setting_dtor(SettingT<INIPrefSettingCollection>* setting);

// Start-up initialiser: constructs the setting and adds it to the INI preference collection.
void destroy_iHUDColorG()
{
    iHUDColorG_f.SettingT<INIPrefSettingCollection>::SettingT();
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&iHUDColorG_f);
    Setting_dtor(&iHUDColorG_f);
}
}   // namespace f4m_142bf2310

// @f4 0x142bf2340
// `dynamic atexit destructor for 'iHUDColorR''
namespace f4m_142bf2350 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection_2;
extern void* iHUDColorR_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorR:Interface" (the key of the setting at iHUDColorR_f)
void DestroyINIPrefSetting_iHUDColorR_Interface()
{
	iHUDColorR_f = DAT_142c556f0;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&iHUDColorR_f));
	Setting_dtor(&iHUDColorR_f);
}
}   // namespace f4m_142bf2350

// @f4 0x142bf2400
// `dynamic atexit destructor for 'iHUDColorWarningR''
namespace f4m_142bf2410 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* iHUDColorWarningR_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at iHUDColorWarningR_f)
void DestroyINISetting_iHUDColorWarningR_Interface()
{
	iHUDColorWarningR_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorWarningR_f));
	Setting_dtor(&iHUDColorWarningR_f);
}
}   // namespace f4m_142bf2410

// @f4 0x142bf2480
// `dynamic atexit destructor for 'iHUDElementDisplayTimeShort''
namespace f4m_142bf2490 {
class Setting;

void SettingT_InitCollection_3();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_3;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_3();
        SettingT_pCollection_3->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iHUDElementDisplayTimeShort".
extern SettingT<GameSettingCollection> iHUDElementDisplayTimeShort_f;

// Exit-time destructor of the game setting "iHUDElementDisplayTimeShort".  src: STRING "iHUDElementDisplayTimeShort" (the setting's key)
void DestroyGameSetting_iHUDElementDisplayTimeShort()
{
    iHUDElementDisplayTimeShort_f.~SettingT();
}
}   // namespace f4m_142bf2490
