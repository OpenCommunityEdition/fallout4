#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiPoint2.h"

// @f4 0x140a23a00
// HUDCrosshair::HUDCrosshair   hudcrosshair.cpp:61
namespace f4m_140a23a10 {
class GFxValue
{
public:
    void* unk00;                     
    uint32_t flags;                  
    uint32_t unk0c;                  
    void* object;                    
    uint8_t unk18[0x8];              
};

struct BSFixedStringCS_140a23a10
{
    uint64_t unk00;                  
};

struct FXCrosshairBase_140a23a10
{
    uint8_t unk00[0x4d0];            
};

struct CrosshairModeSink_140a23a10
{
    uint8_t unk00[0x20];             
};

struct RolloverSink_140a23a10
{
    uint8_t unk00[0x18];             
};

struct PointerArray_140a23a10
{
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

struct DisplayInfo_140a23a10
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct NiPoint2_140a23a10
{
    float x;
    float y;
};

struct Movie_140a23a10
{
    virtual void unk00();            
    virtual void unk08();            
    virtual void unk10();            
    virtual void unk18();            
    virtual void unk20();            
    virtual void unk28();            
    virtual void unk30();            
    virtual void unk38();            
    virtual void unk40();            
    virtual void unk48();            
    virtual void unk50();            
    virtual void unk58();            
    virtual void unk60();            
    virtual void unk68();            
    virtual void unk70();            
    virtual void unk78();            
    virtual void unk80();            
    virtual void unk88();            
    virtual void getDisplayInfo(DisplayInfo_140a23a10* info); 
};

struct Timer_140a23a10
{
    uint8_t unk00[0x1d0];            
};

struct Crosshair_140a23a10
{
    void* unk00;                     
    GFxValue value;        
    uint8_t unk28[0x28];             
    void* eventSinkVtable;           
    uint8_t unk58[0x38];             
    PointerArray_140a23a10 pointerArray; 
    uint8_t unka8[0x50];             
    FXCrosshairBase_140a23a10 fxBase; 
    CrosshairModeSink_140a23a10 crosshairModeSink; 
    RolloverSink_140a23a10 rolloverSink;           
    BSFixedStringCS_140a23a10 fixedString;         
    uint64_t unk608;                 
    uint64_t unk610;                 
    float unk618;                    
    float unk61c;                    
    float unk620;                    
    float unk624;                    
    float unk628;                    
    uint8_t unk62c;                  
};

extern "C" {
    extern void* DAT_142d150f8[];
    extern void* DAT_142d15148[];
    extern char DAT_142d151d0[];
    extern char DAT_142c4ffe0[];
    extern void* DAT_142c4a948[];
}
extern uint32_t DAT_145a60cf8;
extern BSFixedStringCS_140a23a10 NoneStr;
extern void QCSNone_2_destroy_NoneStr();
extern uint32_t DAT_146541f70;
extern float DAT_14375fe98;
extern float DAT_142c4b7a8;
extern uint8_t DAT_143782760;

const void* nsHUDModes_QCrosshairModesA(Crosshair_140a23a10* self, const GFxValue& value, const char* name);
void HUDComponentBase_ctor(Crosshair_140a23a10* self, const GFxValue& value, const char* name, const void* params);
GFxValue* GetChildElement(GFxValue* parent, GFxValue& result, const char* name);
void HUDCrosshair_FXCrosshairBase_ctor(FXCrosshairBase_140a23a10* fxBase, GFxValue* value);
void Value_ObjectInterface_ObjectRelease(void* iface, GFxValue* value, void* object);
void BSTValueEventSink_ctor(CrosshairModeSink_140a23a10* sink);
void BSTValueEventSink_ctor_2(RolloverSink_140a23a10* sink);
void BSFixedStringCS_ctor(BSFixedStringCS_140a23a10* string, const char* text);
void atexit_f(void (*fn)());
void BSFixedStringCS_ctor_2(BSFixedStringCS_140a23a10* dest, const BSFixedStringCS_140a23a10* source);
Movie_140a23a10* BSGFxObject_GetParentMovie(GFxValue* value);
void HUDComponentBase_SetWidgetDisplayEnabled(Crosshair_140a23a10* self, uint8_t mode);
void BSGFxDisplayObjectScopedUpdate_ctor(Timer_140a23a10* timer, FXCrosshairBase_140a23a10* fxBase);
void BSGFxDisplayObjectScopedUpdate_SetAlpha(Timer_140a23a10* timer, float scale);
void BSGFxDisplayObjectScopedUpdate_dtor(Timer_140a23a10* timer);

Crosshair_140a23a10* HUDCrosshair_ctor(Crosshair_140a23a10* self, const GFxValue& value, const char* name)
{
    const void* params = nsHUDModes_QCrosshairModesA(self, value, name);
    HUDComponentBase_ctor(self, value, name, params);

    FXCrosshairBase_140a23a10* fxBase = &self->fxBase;
    self->unk00 = DAT_142d150f8;
    self->eventSinkVtable = DAT_142d15148;

    {
        GFxValue child;
        GFxValue* childValue = GetChildElement(&self->value, child, DAT_142d151d0);
        HUDCrosshair_FXCrosshairBase_ctor(fxBase, childValue);
        unsigned int childFlags = child.flags >> 6;
        bool isRef = (childFlags & 1) != 0;
        if (isRef)
            Value_ObjectInterface_ObjectRelease(child.unk00, &child, child.object);
    }

    BSTValueEventSink_ctor(&self->crosshairModeSink);
    BSTValueEventSink_ctor_2(&self->rolloverSink);

    if ((DAT_145a60cf8 & 1) == 0)
    {
        DAT_145a60cf8 |= 1;
        BSFixedStringCS_ctor(&NoneStr, DAT_142c4ffe0);
        atexit_f(QCSNone_2_destroy_NoneStr);
    }
    BSFixedStringCS_ctor_2(&self->fixedString, &NoneStr);

    uint64_t scaleBase = DAT_146541f70;
    float scale = static_cast<float>(scaleBase);
    self->unk61c = 10.0f;
    self->unk618 = scale;
    self->unk620 = 100.0f;
    self->unk624 = 10.0f;

    float currentScale = DAT_14375fe98;
    float maxScale = DAT_142c4b7a8;
    float resultScale;
    if (currentScale > maxScale)
        resultScale = maxScale;
    else if (currentScale < 0.0f)
        resultScale = 0.0f;
    else
        resultScale = currentScale;
    self->unk628 = resultScale;

    self->unk62c = DAT_143782760;

    Movie_140a23a10* movie = BSGFxObject_GetParentMovie(&self->value);
    DisplayInfo_140a23a10 display;
    movie->getDisplayInfo(&display);
    NiPoint2_140a23a10 bottomRight = { display.unk08, display.unk0c };
    NiPoint2_140a23a10 topLeft = { display.unk00, display.unk04 };
    self->unk608 = *reinterpret_cast<uint64_t*>(&topLeft);
    self->unk610 = *reinterpret_cast<uint64_t*>(&bottomRight);

    HUDComponentBase_SetWidgetDisplayEnabled(self, self->unk62c);

    {
        PointerArray_140a23a10* array = &self->pointerArray;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
        if (index != 0xffffffff)
        {
            void** data = static_cast<void**>(array->allocator.data);
            void** slot = &data[index];
            if (slot)
                *slot = fxBase;
        }
    }

    Timer_140a23a10 timer;
    BSGFxDisplayObjectScopedUpdate_ctor(&timer, fxBase);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(&timer, self->unk628);
    BSGFxDisplayObjectScopedUpdate_dtor(&timer);

    return self;
}
}   // namespace f4m_140a23a10

// @f4 0x140a23db0
// HUDCrosshair::UpdateCrosshairAlpha   hudcrosshair.cpp:126
namespace f4m_140a23dc0 {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* self, void* src);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetAlpha(void* self, float value);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* self);
extern "C" float DAT_14375fe98;
extern "C" float DAT_142c4b7a8;

struct Cls_140a23dc0 {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0x530];
    float unk628;
};

extern "C" void HUDCrosshair_UpdateCrosshairAlpha(Cls_140a23dc0* self)
{
    float xmm1 = DAT_14375fe98;
    if (xmm1 == self->unk628) {
        return;
    }
    float xmm0 = DAT_142c4b7a8;
    if (!(xmm1 > xmm0)) {
        xmm0 = 0.0f;
        if (!(xmm1 < xmm0)) {
            xmm0 = xmm1;
        }
    }
    self->unk628 = xmm0;
    uint8_t local[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(local, &self->unk_f8);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(local, self->unk628);
    BSGFxDisplayObjectScopedUpdate_dtor(local);
}
}   // namespace f4m_140a23dc0

// @f4 0x140a24000
// HUDCrosshair::UpdateSpreadReticleRadius   hudcrosshair.cpp:205
namespace f4m_140a24010 {
// src: PDB 1.10.155
struct BSSceneGraph
{
    char pad_0000[0x15c];
    float fCurrentFOV;                      // 0x15c
};

// src: PDB 1.10.155
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140a24010
class BSFixedStringCS : public BSFixedString
{
};

class BSGFxObject
{
public:
    void SetMemberFloat(const char* memberName, float value);

    char pad_0000[8];
};

class AimModel
{
public:
    void GetFireConeRadiusExtents(float& fMaxRadius, float& fMinRadius) const;
    float GetFireConeRadius() const;
};

// src: PC_PDB_2019 0x140a24010
class HUDCrosshair
{
public:
    void UpdateSpreadReticleRadius();

private:
    char pad_0000[0x100];
    BSGFxObject CrosshairBase_mc;               // 0x100
    char pad_0108[0x600 - 0x108];
    BSFixedStringCS CurrentReticleState;        // 0x600
    NiPoint2 TopLeft;                           // 0x608
    NiPoint2 BottomRight;                       // 0x610
    float fScreenWidth;                         // 0x618
    float fMinRadius;                           // 0x61c
    float fMaxRadius;                           // 0x620
    float fOldRadius;                           // 0x624
};

extern const float DAT_142c48d60;               // 1.0f
extern const char DAT_142d151c0[];              // "Standard"
extern const char DAT_142d151e8[];              // "requestedRadius"
extern float RAD_TO_DEG_f;                     // RAD_TO_DEG
extern BGSEquipIndex BGSEquipIndex_DEFAULT;             // BGSEquipIndex::DEFAULT
extern BSFixedStringCS StandardStr;           // the "Standard" reticle state name
extern unsigned DAT_145a60d08;                  // its initialization guard
extern BSSceneGraph* Main_spWorldRoot;             // Main::spWorldRoot's scene graph
extern Actor* pPlayer;                    // the player
extern unsigned DAT_146541f68;                  // BSGraphics::gState.uiBackBufferWidth

extern AimModel* Actor_GetAimModel(Actor* pActor, BGSEquipIndex equipIndex);
extern void BSFixedStringCS_ctor(BSFixedStringCS* pString, const char* pcName);
extern void QCSStandard_2_destroy_StandardStr();

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// src: PC_PDB_2019 0x140a24010
void HUDCrosshair::UpdateSpreadReticleRadius()
{
    if ((DAT_145a60d08 & 1) == 0)
    {
        DAT_145a60d08 |= 1;
        BSFixedStringCS_ctor(&StandardStr, DAT_142d151c0);
        atexit(QCSStandard_2_destroy_StandardStr);
    }

    if (this->CurrentReticleState.pData == StandardStr.pData)
    {
        float fDegreesPerPixel = (float)DAT_146541f68 / Main_spWorldRoot->fCurrentFOV;

        float fminRadius = 0.0f;
        float fmaxRadius = 0.0f;

        AimModel* pAimModel = Actor_GetAimModel(pPlayer, BGSEquipIndex_DEFAULT);

        if (!pAimModel)
            return;

        pAimModel->GetFireConeRadiusExtents(fmaxRadius, fminRadius);

        fmaxRadius = fmaxRadius * (RAD_TO_DEG_f * fDegreesPerPixel);
        fminRadius = fminRadius * (RAD_TO_DEG_f * fDegreesPerPixel);

        float fRadius = pAimModel->GetFireConeRadius() * (RAD_TO_DEG_f * fDegreesPerPixel);

        if (fRadius != this->fOldRadius)
        {
            float width = this->BottomRight.x - this->TopLeft.x;
            float k = DAT_142c48d60 / this->fScreenWidth;
            this->fMinRadius = Lerp(this->TopLeft.x, width, k * fminRadius);
            this->fMaxRadius = Lerp(this->TopLeft.x, width, k * fmaxRadius);
            float fRequestedRadius = Lerp(this->TopLeft.x, width, k * fRadius);

            if (fRequestedRadius > this->fMaxRadius)
                fRequestedRadius = this->fMaxRadius;
            else if (fRequestedRadius < this->fMinRadius)
                fRequestedRadius = this->fMinRadius;

            this->CrosshairBase_mc.SetMemberFloat(DAT_142d151e8, fRequestedRadius);

            this->fOldRadius = fRadius;
        }
    }
}
}   // namespace f4m_140a24010

// @f4 0x140a241f0
// HUDCrosshair::SetExtents   hudcrosshair.cpp:98
namespace f4m_140a24200 {
class NiPoint2
{
public:
    float x;
    float y;
};

class HUDCrosshair
{
public:
    void SetExtents(float afMaxRadius, float afMinRadius);
    uint8_t unk000[0x608];
    NiPoint2 TopLeft;          // 608
    NiPoint2 BottomRight;      // 610
    float fScreenWidth;        // 618
    float fMinRadius;          // 61c
    float fMaxRadius;          // 620
};

inline float Lerp(float a, float b, float t) { return (b - a) * t + a; }

// src: PC_PDB_2019 0x140a24200
void HUDCrosshair::SetExtents(float afMaxRadius, float afMinRadius)
{
    float fMax = afMaxRadius / fScreenWidth;
    float fMin = afMinRadius / fScreenWidth;
    fMinRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMin);
    fMaxRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMax);
}
}   // namespace f4m_140a24200
