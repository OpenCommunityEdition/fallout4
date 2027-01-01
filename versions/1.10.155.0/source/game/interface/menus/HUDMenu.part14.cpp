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
