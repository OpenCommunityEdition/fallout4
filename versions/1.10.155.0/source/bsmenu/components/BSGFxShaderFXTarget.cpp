#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1420f16c0
// BSGFxShaderFXTarget::~BSGFxShaderFXTarget   bsgfxshaderfxtarget.cpp:85
namespace f4m_1420f16d0 {
struct ApplyColorUpdateEvent;

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};

template <class T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct ApplyColorUpdateEventSource {
    void* unk00;
    void* unk08;
    BSTEventSource<ApplyColorUpdateEvent> source;
};

extern ApplyColorUpdateEventSource* DAT_146577df0;

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject() throw();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

extern void BSTArrayBase_dtor(BSTArrayBase* apBase);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

struct ShaderFXObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~ShaderFXObjectArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget() throw();

    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    ShaderFXObjectArray shaderFXObjects;
};

// src: PC_PDB_2019 0x1420f16d0
BSGFxShaderFXTarget::~BSGFxShaderFXTarget() throw()
{
    if (DAT_146577df0)
        DAT_146577df0->source.UnregisterSink(this);

}
}   // namespace f4m_1420f16d0

// @f4 0x1420f1be0
// BSGFxShaderFXTarget::AppendShaderFXInfos   bsgfxshaderfxtarget.cpp:240
namespace f4m_1420f1bf0 {
template <class T> class BSTArray;
struct UIShaderFXInfo;
class BSGFxShaderFXTarget;

void BSGFxShaderFXTarget_GetColorQuads(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* colorFX);
void BSGFxShaderFXTarget_GetBackgroundQuads(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* backgroundFX);

// A Scaleform display object that takes shader effects.  src: modding community (F4SE BSGFxShaderFXTarget)
class BSGFxShaderFXTarget {
public:
    void AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX);
};

// Adds this object's color effects and its background effects to the two lists.  src: modding community (F4SE 0.6.23)
void BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX)
{
    BSGFxShaderFXTarget_GetColorQuads(this, colorFX);
    BSGFxShaderFXTarget_GetBackgroundQuads(this, backgroundFX);
}
}   // namespace f4m_1420f1bf0

// @f4 0x1420f1c10
// BSGFxShaderFXTarget::EnableShadedBackground   bsgfxshaderfxtarget.cpp:177
namespace f4m_1420f1c20 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b1a0;

struct Pair_1420f1c20
{
    float x, y;
    void Set(float t, float one) { x = t; y = one - t; }
};

struct Obj_1420f1c20;
void BSGFxShaderFXTarget_ApplyBackgroundColorFromType(Obj_1420f1c20* self) throw();

struct Obj_1420f1c20
{
    char pad00[0x58];
    Pair_1420f1c20 p1;  // 0x58
    Pair_1420f1c20 p2;  // 0x60
    char pad68[0x24];
    uint32_t flags;     // 0x8c
    char pad90[0x1c];
    int mode;           // 0xac

    void BSGFxShaderFXTarget_EnableShadedBackground(int mode, float f);
};

void Obj_1420f1c20::BSGFxShaderFXTarget_EnableShadedBackground(int m, float f)
{
    mode = m;
    BSGFxShaderFXTarget_ApplyBackgroundColorFromType(this);
    float one = DAT_142c48d60;
    float t = (one - f) * DAT_142c4b1a0;
    p1.Set(t, one);
    p2.Set(t, one);
    flags |= 1;
}
}   // namespace f4m_1420f1c20

// @f4 0x1420f1c80
// BSGFxShaderFXTarget::EnableShadedBackground   bsgfxshaderfxtarget.cpp:199
namespace f4m_1420f1c90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    uint8_t pad78[0x14];
    int m8c; // +0x8c
    uint8_t pad90[0x1c];
    int mac; // +0xac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


int BSGFxShaderFXTarget_EnableShadedBackground_2(Object* apArg1, Object2* apArg2, float apArg3)
{
    apArg1->mac = 4;
    apArg1->m68 = apArg2->m0;
    apArg1->m6c = apArg2->m4;
    int value = apArg2->m8;
    apArg1->m74 = 0;
    apArg1->m70 = value;
    (&apArg1->m58)[0] = (1.0f - apArg3) * 0.5f;
    apArg1->m5c = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m60 = (1.0f - apArg3) * 0.5f;
    (&apArg1->m64)[0] = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m8c |= 1;
    return value;
}
}   // namespace f4m_1420f1c90

// @f4 0x1420f1ce0
// BSGFxShaderFXTarget::EnableVerticalGradient   bsgfxshaderfxtarget.cpp:218
namespace f4m_1420f1cf0 {
// Reasoned: sets flag 4 (0x8c); outside state 4 (0xac) also runs BSGFxShaderFXTarget_ApplyBackgroundColorFromType.
struct FUN_1420f1cf0_Object
{
    void BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
    void BSGFxShaderFXTarget_EnableVerticalGradient();

    uint8_t  unk00[0x8c];
    uint32_t flags; // 0x8c
    uint8_t  unk90[0x1c];
    int32_t  state; // 0xac
};

void FUN_1420f1cf0_Object::BSGFxShaderFXTarget_EnableVerticalGradient()
{
    flags |= 4;
    if (state != 4)
        BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
}
}   // namespace f4m_1420f1cf0

// @f4 0x1420f1d00
// BSGFxShaderFXTarget::SetBackgroundEnabled   bsgfxshaderfxtarget.cpp:231
namespace f4m_1420f1d10 {
uint64_t BSGFxShaderFXTarget_ApplyBackgroundColorFromType();

void BSGFxShaderFXTarget_SetBackgroundEnabled(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) | 1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
        if (!(value2 == 4)) {
            BSGFxShaderFXTarget_ApplyBackgroundColorFromType();
            return;
        }
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) & 0xfffffffeu);
    return;
}
}   // namespace f4m_1420f1d10

// @f4 0x1420f1d30
// BSGFxShaderFXTarget::SetToHUDColor   bsgfxshaderfxtarget.cpp:248
namespace f4m_1420f1d40 {
// A position or direction.
struct Vector3
{
    float x;
    float y;
    float z;
};

extern const float DAT_142c48d60;

struct MotionController;

void BSGFxShaderFXTarget_GetColorMultipliersFromType(MotionController* controller, Vector3* target);
void BSGFxShaderFXTarget_EnableColorMultipliers(MotionController* controller, const Vector3* target, float blend);

// Motion state holder.
struct MotionController
{
    uint8_t unk00[0xa8];
    uint32_t mode;  // 0xa8

    void BSGFxShaderFXTarget_SetToHUDColor(bool active);
};

// Switches between the active (5) and idle (2) modes, then re-applies the current target.
void MotionController::BSGFxShaderFXTarget_SetToHUDColor(bool active)
{
    mode = active ? 5 : 2;
    Vector3 target;
    BSGFxShaderFXTarget_GetColorMultipliersFromType(this, &target);
    BSGFxShaderFXTarget_EnableColorMultipliers(this, &target, DAT_142c48d60);
}
}   // namespace f4m_1420f1d40

// @f4 0x1420f1d80
// BSGFxShaderFXTarget::CreateAndSetFiltersToHUD   bsgfxshaderfxtarget.cpp:465
namespace f4m_1420f1d90 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};

struct Localm28
{
	char pad00[0x10];
};

void BSGFxShaderFXTarget_GetColorMultipliersFromType(Object*, void*);
void BSGFxShaderFXTarget_EnableColorMultipliers(Object*, void*, float);

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(Object* apThis, unsigned int auiArg1, float afArg2)
{
	Localm28 kLocalm28;
	apThis->ua8 = (unsigned int)auiArg1;
	BSGFxShaderFXTarget_GetColorMultipliersFromType(apThis, &kLocalm28);
	BSGFxShaderFXTarget_EnableColorMultipliers(apThis, &kLocalm28, afArg2);
}
}   // namespace f4m_1420f1d90

// @f4 0x1420f1dd0
// BSGFxShaderFXTarget::CreateAndSetFiltersToColor   bsgfxshaderfxtarget.cpp:406
namespace f4m_1420f1de0 {
struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};
void BSGFxShaderFXTarget_EnableColorMultipliers(Object* apThis);

void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(Object* apThis)
{
	apThis->ua8 = 7;
	BSGFxShaderFXTarget_EnableColorMultipliers(apThis);
}
}   // namespace f4m_1420f1de0

// @f4 0x1420f1df0
// BSGFxShaderFXTarget::CreateAndSetFiltersToColor   bsgfxshaderfxtarget.cpp:415
namespace f4m_1420f1e00 {
extern float DAT_142c5b73c;

struct Color4f_1420f1e00 {
    float r;
    float g;
    float b;
    float a;
};

void BSGFxShaderFXTarget_EnableColorMultipliers(void* target, Color4f_1420f1e00* color, float alpha);

struct ColorTarget_1420f1e00 {
    uint8_t unk00[0xa8];
    int mode;
};

void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_2(ColorTarget_1420f1e00* target, uint8_t r, uint8_t g, uint8_t b, float alpha)
{
    float scale = DAT_142c5b73c;
    Color4f_1420f1e00 color;
    color.r = (float)r * scale;
    target->mode = 7;
    color.g = (float)g * scale;
    color.b = (float)b * scale;
    BSGFxShaderFXTarget_EnableColorMultipliers(target, &color, alpha);
}
}   // namespace f4m_1420f1e00

// @f4 0x1420f1e60
// BSGFxShaderFXTarget::SetUseAlphaForDropshadow   bsgfxshaderfxtarget.cpp:423
namespace f4m_1420f1e70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8CMask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[35] |= 0x8;
    } else {
        fields[35] &= ~0x8;
    }
}
}   // namespace f4m_1420f1e70

// @f4 0x1420f1fc0
// BSGFxShaderFXTarget::ProcessEvent   bsgfxshaderfxtarget.cpp:479
namespace f4m_1420f1fd0 {
class NiColor
{
public:
    NiColor() {}
    float r, g, b;
};

class BSTEventSource;
struct ShaderFXEvent;

class FXTargetBase
{
public:
    virtual ~FXTargetBase();
    char pad8[0x48];
};

class ShaderFXEventSink
{
public:
    virtual ~ShaderFXEventSink();
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
};

class BSGFxShaderFXTarget : public FXTargetBase, public ShaderFXEventSink
{
public:
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
    NiColor BSGFxShaderFXTarget_GetColorMultipliersFromType();
private:
    void EnableColorMultipliers(const NiColor& arColor, float afStrength);
    void ApplyBackgroundColorFromType();
public:
    char pad58[0x88 - 0x58];
    float fColorStrength;
    uint32_t uiFlags;
    char pad90[0xa8 - 0x90];
    uint32_t eColorType;
    uint32_t eBackgroundType;

    bool IsColorEnabled() const { return (uiFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1420f1fd0
int BSGFxShaderFXTarget::ProcessEvent(const ShaderFXEvent&, BSTEventSource*)
{
    if (IsColorEnabled() && eColorType != 7)
        EnableColorMultipliers(BSGFxShaderFXTarget_GetColorMultipliersFromType(), fColorStrength);
    if ((uiFlags & 1) && eBackgroundType != 4)
        ApplyBackgroundColorFromType();
    return 0;
}
}   // namespace f4m_1420f1fd0

// @f4 0x1420f2030
// BSGFxShaderFXTarget::GetFlashObjectShadedBackgroundSettings   bsgfxshaderfxtarget.cpp:395
namespace f4m_1420f2040 {
extern "C" bool BSGFxObject_HasMember(void* self, const char* name);
extern "C" bool BSGFxObject_GetMemberBool(void* self, const char* name);
extern "C" void BSGFxShaderFXTarget_EnableShadedBackground(void* self, int a, float b);
extern "C" float DAT_142c48d60;

struct Cls_1420f2040 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void BSGFxShaderFXTarget_GetFlashObjectShadedBackgroundSettings(Cls_1420f2040* self)
{
    if ((self->unk10 & 0x8f) == 0xa) {
        if (BSGFxObject_HasMember(&self->unk08, "bUseShadedBackground")) {
            if (BSGFxObject_GetMemberBool(&self->unk08, "bUseShadedBackground")) {
                BSGFxShaderFXTarget_EnableShadedBackground(self, 1, DAT_142c48d60);
            }
        }
    }
}
}   // namespace f4m_1420f2040

// @f4 0x1420f20c0
// BSGFxShaderFXTarget::GetColorBoundRects   bsgfxshaderfxtarget.cpp:302
namespace f4m_1420f20d0 {
// src: PC_PDB_2019 0x1420f20d0
template <class T> class NiRect
{
public:
    T m_left, m_right, m_top, m_bottom;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Allocator, unsigned int N> class BSTObjectArena : public Allocator
{
public:
    template <class A0, class A1> void Emplace(A0 aA0, A1 aA1)
    {
        new (Reserve()) T(aA0, aA1);
    }
private:
    void* Reserve();
public:
    char pad00[0x40];
};

template <class T> class BSTArray_1420f20d0
{
public:
    unsigned int size() const { return uiSize; }
    bool empty() const { return uiSize == 0; }
    T* begin() const { return uiSize == 0 ? 0 : pData; }
    T* end() const { return uiSize == 0 ? 0 : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class BSGFxDisplayObject
{
protected:
    float GetBlendedAlpha() const;
    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    struct ShaderFXBounds
    {
        ShaderFXBounds(const NiRect<float>& arRect, float afAlpha) : kRect(arRect), fAlpha(afAlpha) {}
        NiRect<float> kRect;
        float fAlpha;
    };
    bool ShouldProvideQuads() const;
private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const;
    char pad50[0x40];
    BSTArray_1420f20d0<BSGFxShaderFXTarget*> ShaderFXObjectsA; // +0x90
};

void BSGFxShaderFXTarget::GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const
{
    if (ShouldProvideQuads())
    {
        if (!ShaderFXObjectsA.empty())
        {
            for (auto pChild : ShaderFXObjectsA)
                pChild->GetColorBoundRects(arOutArena);
        }
        else
        {
            arOutArena.Emplace(GetScreenSpaceBounds(), GetBlendedAlpha());
        }
    }
}
}   // namespace f4m_1420f20d0

// @f4 0x1420f2710
// BSGFxShaderFXTarget::GetBackgroundQuads   bsgfxshaderfxtarget.cpp:280
namespace f4m_1420f2720 {
// src: PC_PDB_2019 (NiRect<float>, 16 bytes)
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 (NiColorA, 16 bytes)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (struct UIShaderColors, 0x38 bytes); member names reasoned
struct UIShaderColors
{
    NiColorA kColor;            // 0x00
    NiColorA kBackgroundColor;  // 0x10
    NiColorA kColorAdd;         // 0x20
    float fBrightness;          // 0x30
    unsigned int uiFlags;       // 0x34 (bit 0: the target draws a background)
};

// src: PC_PDB_2019 (struct UIShaderFXInfo, 0x50 bytes, 16-byte aligned like its array's allocator)
struct __declspec(align(16)) UIShaderFXInfo
{
    UIShaderFXInfo(NiRect<float> aRect, UIShaderColors aColors) : kRenderQuad(aRect), kShaderColors(aColors) {}

    NiRect<float> kRenderQuad;      // 0x00
    UIShaderColors kShaderColors;   // 0x10
};

// src: PC_PDB_2019 (class names; the functor's vtable is bound in the shared symbol map)
template <int N>
struct BSTAlignedHeapArrayAllocator
{
    struct AllocatorFunctor;

    // the shared kit's name for BSTAlignedHeapArrayAllocator<16>::Allocator
    class BSTAlignedHeapArrayAllocator_Allocator
    {
    public:
        typedef AllocatorFunctor functor_type;

        void* pBuffer;
        unsigned int iAllocSize;
    };

    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator_Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator_Allocator* pAllocator;
    };
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2)
    {
        typename Allocator::functor_type kFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kFunctor, this->iAllocSize, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->pBuffer) + uiIndex) T(aArg1, aArg2);
        return uiIndex;
    }
};

// src: PC_PDB_2019 (class BSGFxDisplayObject, 0x50 bytes); only what is used here is declared
class BSGFxDisplayObject
{
protected:
    float GetAlphaNormalized() const;

    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    bool ShouldProvideQuads() const;

private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const;

    void* pApplyColorUpdateSink;                                  // 0x50 (BSTEventSink<ApplyColorUpdateEvent>)
    UIShaderColors ShaderFX;                                      // 0x58
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x90
    unsigned int eHUDColorType;                                   // 0xA8
    unsigned int eBackgroundColorType;                            // 0xAC
};

// src: PC_PDB_2019 0x1420f2720
void BSGFxShaderFXTarget::GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const
{
    if (!ShouldProvideQuads())
        return;
    if (ShaderFX.uiFlags & 1)
    {
        UIShaderColors copyShaderFX = ShaderFX;
        copyShaderFX.kBackgroundColor.a = GetAlphaNormalized();
        arBackgroundFXInfosA.Add(GetScreenSpaceBounds(), copyShaderFX);
    }
    else
    {
        for (BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>::const_iterator kIter = ShaderFXObjectsA.begin(), kEnd = ShaderFXObjectsA.end(); kIter != kEnd; ++kIter)
            (*kIter)->GetBackgroundQuads(arBackgroundFXInfosA);
    }
}
}   // namespace f4m_1420f2720

// @f4 0x1420f2bd0
// BSGFxShaderFXTarget::ApplyBackgroundColorFromType   bsgfxshaderfxtarget.cpp:151
namespace f4m_1420f2be0 {
extern "C" float DAT_146577dcc;
extern "C" float DAT_146577dd0;
extern "C" float DAT_146577dd4;
extern "C" float DAT_146577dd8;
extern "C" float DAT_146577ddc;
extern "C" float DAT_146577de0;
extern "C" float DAT_146577de4;
extern "C" float DAT_146577de8;
extern "C" float DAT_146577dec;

struct Target {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38,
             unk40, unk48, unk50, unk58, unk60;
    float f68;
    float f6c;
    float f70;
    uint32_t f74;
    uint64_t unk78, unk80, unk88, unk90, unk98, unka0;
    uint32_t unka8;
    uint32_t uac;
};

void BSGFxShaderFXTarget_ApplyBackgroundColorFromType(Target* p) {
    int v = (int)p->uac;
    if (!v) return;
    --v;
    switch (v) {
    case 0:
        p->f68 = DAT_146577de4;
        p->f6c = DAT_146577de8;
        p->f70 = DAT_146577dec;
        p->f74 = 0;
        break;
    case 1:
        p->f68 = DAT_146577dcc;
        p->f6c = DAT_146577dd0;
        p->f70 = DAT_146577dd4;
        p->f74 = 0;
        break;
    case 2:
        p->f68 = DAT_146577dd8;
        p->f6c = DAT_146577ddc;
        p->f70 = DAT_146577de0;
        p->f74 = v - 2;
        break;
    }
}
}   // namespace f4m_1420f2be0

// @f4 0x1420f2c80
// BSGFxShaderFXTarget::GetColorMultipliersFromType   bsgfxshaderfxtarget.cpp:430
namespace f4m_1420f2c90 {
#pragma pack(push, 4)
typedef struct {
    union { struct { unsigned int x; unsigned int y; }; unsigned long long xy; };
    unsigned int z;
} Result;
#pragma pack(pop)
struct Obj { char pad[0xa8]; int kind; };
extern "C" {
extern const unsigned int NiColor_WHITE, DAT_143848c24, DAT_143848c28;
extern const Result BSGFxShaderFXTarget_GameColors;
extern const unsigned int DAT_146577d98, DAT_146577d9c, DAT_146577da0, DAT_146577da4;
extern const Result DAT_146577da8;
extern const unsigned int DAT_146577db0, DAT_146577db4, DAT_146577db8, DAT_146577dbc;
extern const Result DAT_146577dc0;
extern const unsigned int DAT_146577dc8;
}
// src: reasoned from switch table and field layout.
Result* BSGFxShaderFXTarget_GetColorMultipliersFromType(Obj* self, Result* out)
{
    out->x = 0; out->y = 0; out->z = 0;
    switch ((int)self->kind) {
    case 0: out->x = out->x; break;
    case 1: out->x=NiColor_WHITE; out->y=DAT_143848c24; out->z=DAT_143848c28; break;
    case 2: out->xy=BSGFxShaderFXTarget_GameColors.xy; out->z=DAT_146577d98; break;
    case 3: out->x=DAT_146577d9c; out->y=DAT_146577da0; out->z=DAT_146577da4; break;
    case 4: out->xy=DAT_146577da8.xy; out->z=DAT_146577db0; break;
    case 5: out->x=DAT_146577db4; out->y=DAT_146577db8; out->z=DAT_146577dbc; break;
    case 6: out->xy=DAT_146577dc0.xy; out->z=DAT_146577dc8; break;
    case 7: out->x = out->x; break;
    default: break;
    }
    return out;
}
}   // namespace f4m_1420f2c90

// @f4 0x1420f2d80
// ShaderFXUtils::TransformQuad   bsgfxshaderfxtarget.cpp:327
namespace f4m_1420f2d90 {
// src: modding community (NiRect<float>)
struct NiRectF_1420f2d90
{
    NiRectF_1420f2d90(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;   // 0x00
    float right;  // 0x04
    float top;    // 0x08
    float bottom; // 0x0C
};

// Offsets the rectangle (x by dx, y by dy) and scales the result (x by sx, y by sy).
NiRectF_1420f2d90 ShaderFXUtils_TransformQuad(const NiRectF_1420f2d90& rect, float dx, float dy, float sx, float sy)
{
    return NiRectF_1420f2d90((dx + rect.left) * sx, (dx + rect.right) * sx, (dy + rect.top) * sy, (dy + rect.bottom) * sy);
}
}   // namespace f4m_1420f2d90

// @f4 0x1420f2dd0
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::Add<NiRect<float>,float>   bstobjectarena.h:207
namespace f4m_1420f2de0 {
// The 0x14-byte entry appended to the arena.  src: reasoned name
struct Quad
{
    uint32_t m_auData[4];
};

struct ArenaEntry
{
    Quad m_kData;    // 0x00
    float m_fValue;  // 0x10
};

// The arena the entries are allocated from.  src: reasoned name
struct Arena
{
    uint8_t m_auUnk000[0x38];
    int32_t m_iCount;      // 0x38
};

// Allocates one entry slot and advances the arena cursor.  src: reasoned name
extern "C" ArenaEntry* BSTObjectArena_Reserve(Arena* pArena);

// Appends one entry and returns its index.  src: reasoned name
int32_t BSTObjectArena_Add(Arena* pArena, const ArenaEntry* pEntry, float fValue)
{
    ArenaEntry* pNew = BSTObjectArena_Reserve(pArena);
    if (pNew != NULL)
    {
        pNew->m_kData = pEntry->m_kData;
        pNew->m_fValue = fValue;
    }
    return pArena->m_iCount - 1;
}
}   // namespace f4m_1420f2de0

// @f4 0x1420f2e30
// BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add<NiRect<float>,UIShaderColors>   bstarray.inl:641
namespace f4m_1420f2e40 {
template <class T>
class NiRect {
public:
    T m_left;     // 00
    T m_right;    // 04
    T m_top;      // 08
    T m_bottom;   // 0c
};

class NiColorA {
public:
    float r, g, b, a;
};

struct UIShaderColors {
    NiRect<float> BackgroundQuad;   // 00
    NiColorA BackgroundColor;       // 10
    NiColorA ColorMultipliers;      // 20
    float ColorBrightness;          // 30
    int EnabledStates;              // 34
};

struct UIShaderFXInfo {
    UIShaderFXInfo(const NiRect<float>& aRect, const UIShaderColors& aColors) : RenderedRect(aRect), ShaderColors(aColors) {}
    NiRect<float> RenderedRect;     // 00
    UIShaderColors ShaderColors;    // 10
    uint64_t unk48;                 // 48
};

template <int ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* pBuffer;        // 00
        uint32_t uiBufferSize;   // 08
    };
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* pAllocator;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    uint32_t Add(P0 aP0, P1 aP1);
    template <class P0, class P1>
    static void ConstructItem(T* apItem, P0 aP0, P1 aP1) { new (apItem) T(aP0, aP1); }
};

// src: PC_PDB_2019 0x1420f2e40
template <>
template <>
uint32_t BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add<NiRect<float>, UIShaderColors>(NiRect<float> aP0, UIShaderColors aP1) {
    uint32_t uiCapacity = uiBufferSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(UIShaderFXInfo));
    if (uiIndex != 0xffffffff)
        ConstructItem(&static_cast<UIShaderFXInfo*>(pBuffer)[uiIndex], aP0, aP1);
    return uiIndex;
}
}   // namespace f4m_1420f2e40

// @f4 0x1420f2fc0
// Find<BSTEventSink<ApplyColorUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *,BSTEventSink<ApplyColorUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ApplyColorUpdateEvent> *>   bstarrayalg.h:197
namespace f4m_1420f2fd0 {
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
}   // namespace f4m_1420f2fd0

// @f4 0x1420f3010
// Find<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ApplyColorUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_1420f3020 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkApplyColorUpdateEventPtrArray& array, BSTEventSinkApplyColorUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkApplyColorUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1420f3020

// @f4 0x1420f3060
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1420f3070 {
extern unsigned char DAT_146577e00[];
extern void* DAT_146577df0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_146577df0 == 0)
    {
        DAT_146577df0 = BSTGlobalEvent_EventSource_ctor(DAT_146577e00, apArg1);
    }
}
}   // namespace f4m_1420f3070

// @f4 0x1420f3090
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> > > >::InitSDM<BSTGlobalEvent::Kill   bstsingleton.h:111
namespace f4m_1420f30a0 {
extern unsigned char DAT_146577e00[];
extern void* DAT_146577df0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_146577df0 == 0)
    {
        DAT_146577df0 = BSTGlobalEvent_EventSource_ctor(DAT_146577e00, apArg1);
    }
}
}   // namespace f4m_1420f30a0

// @f4 0x1420f30c0
// IsInArray<BSTEventSink<ApplyColorUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *,BSTEventSink<ApplyColorUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ApplyColorUpdateEvent>   bstarrayalg.h:305
namespace f4m_1420f30d0 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_1420f30d0

// @f4 0x1420f3120
// IsInArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ApplyColorUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_1420f3130 {
// A BSTArray of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_2(void* const& item) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::IsInArray_2(void* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void**>(data)[i] == item)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace f4m_1420f3130

// @f4 0x1420f3180
// BSTGlobalEvent::Notify<ApplyColorUpdateEvent>   bstglobalevent.h:86
namespace f4m_1420f3190 {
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

extern Owner* DAT_146577df0;
extern Owner* DAT_1458cec18;
extern Pool DAT_146577e00;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_146577df0)
        DAT_146577df0 = BSTGlobalEvent_EventSource_ctor(&DAT_146577e00, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_146577df0->part, item);
}
}   // namespace f4m_1420f3190

// @f4 0x1420f3240
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1420f3250 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1420f3250

// @f4 0x1420f3290
// BSTEventSource<ApplyColorUpdateEvent>::BSTEventSource<ApplyColorUpdateEvent>   bstevent.h:126
namespace f4m_1420f32a0 {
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
struct LockedLists1420F32A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1420F32A0();
};

// Starts unlocked with empty lists.
LockedLists1420F32A0::LockedLists1420F32A0() : flag(false)
{
}
}   // namespace f4m_1420f32a0

// @f4 0x1420f3300
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1420f3310 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1420f3310

// @f4 0x1420f3580
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1420f3590 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkApplyColorUpdateEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1420f3590

// @f4 0x1420f35f0
// BSTEventSource<ApplyColorUpdateEvent>::~BSTEventSource<ApplyColorUpdateEvent>
namespace f4m_1420f3600 {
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
}   // namespace f4m_1420f3600

// @f4 0x1420f3690
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1420f36a0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_1420f36a0 {
    uint32_t data[5];
};

struct Page_1420f36a0 {
    Item_1420f36a0 items[32];
    Page_1420f36a0* next;
};

struct ChunkQueue_1420f36a0 {
    uint64_t unk00;
    Page_1420f36a0* head;
    Page_1420f36a0** tailNext;
    Page_1420f36a0* tail;
    Page_1420f36a0* freeList;
    Item_1420f36a0* headPtr;
    Item_1420f36a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1420f36a0* cur, Page_1420f36a0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1420f36a0();
};

// Drains remaining 20-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1420f36a0::~ChunkQueue_1420f36a0() {
    while (count != 0) {
        Page_1420f36a0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1420f36a0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1420f36a0

// @f4 0x1420f37e0
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::~EventSource<ApplyColorUpdateEvent>
namespace f4m_1420f37f0 {
struct RegisteredObject1420f37f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_146577df0;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject1420f37f0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_146577df0 = nullptr;
}
}   // namespace f4m_1420f37f0

// @f4 0x1420f38d0
// BSTEventSink<ApplyColorUpdateEvent>::`scalar deleting destructor'
namespace f4m_1420f38e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ApplyColorUpdateEvent;

// src: RTTI (BSTEventSink<ApplyColorUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<ApplyColorUpdateEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1420f38e0

// @f4 0x1420f3920
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::`scalar deleting destructor'
namespace f4m_1420f3930 {
// Deleting destructor of the global apply-color-update event source: tears down the source's sink lists, clears the
// singleton pointer and frees the object when asked to.  src: RTTI (vtable names)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern void* DAT_146577df0;  // the singleton instance

template <class T>
struct BSTSingletonSDM
{
	BSTSingletonSDM() { DAT_146577df0 = static_cast<T*>(this); }
	~BSTSingletonSDM() { DAT_146577df0 = 0; }

	bool unk00;  // 00
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
};

// The event source's lock and sink lists; BSTEventSource_dtor releases them.
struct EventSourceData
{
	EventSourceData() {}
	~EventSourceData() { BSTEventSource_dtor(); }

	void BSTEventSource_dtor() throw();

	uint64_t lock;      // 00
	uint64_t unk08;     // 08
};

struct ApplyColorUpdateEvent;

class BSTGlobalEvent
{
public:
	struct KillSDMEvent;

	template <class T>
	class EventSource;
};

template <class T>
class BSTGlobalEvent::EventSource : public BSTSingletonSDM<EventSource<T> >, public BSTEventSink<KillSDMEvent>
{
public:
	EventSource() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}

	EventSourceData source;  // 10
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource();
}   // namespace f4m_1420f3930

// @f4 0x1420f3990
// BSGFxShaderFXTarget::`scalar deleting destructor'
namespace f4m_1420f39a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGFxShaderFXTarget_dtor(void*, int);

void* BSGFxShaderFXTarget_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGFxShaderFXTarget_dtor(apArg1, apArg2);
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
}   // namespace f4m_1420f39a0

// @f4 0x1420f39f0
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1420f3a00 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkApplyColorUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::Add(BSTEventSinkApplyColorUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkApplyColorUpdateEvent**>(data)[index]) BSTEventSinkApplyColorUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_1420f3a00

// @f4 0x1420f3a50
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1420f3a60 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace f4m_1420f3a60

// @f4 0x1420f3a90
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1420f3aa0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1420f3aa0

// @f4 0x1420f3b00
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1420f3b10 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void BSTArray_Clear(Array* array, bool releaseStorage)
{
    if (array->storage.entries)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
}
}   // namespace f4m_1420f3b10

// @f4 0x1420f3b30
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1420f3b40 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[20];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void BSTObjectArena_Clear(bool freePages);
};

void BSTObjectArena::BSTObjectArena_Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_1420f3b40

// @f4 0x1420f3c90
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1420f3ca0 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSGFxShaderFXTarget::ShaderFXBounds (20 bytes, read from the page size).  src: reasoned
struct BSGFxShaderFXTarget_ShaderFXBoundsItem {
    uint8_t bytes[0x14];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSGFxShaderFXTarget_ShaderFXBoundsItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSGFxShaderFXTarget_ShaderFXBoundsItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1420f3ca0

// @f4 0x1420f3da0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1420f3db0 {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* g_146577df0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM::KillSDM()
{
    if (g_146577df0) {
        g_146577df0->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        g_146577df0 = nullptr;
    }
}
}   // namespace f4m_1420f3db0

// @f4 0x1420f3dd0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1420f3de0 {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* g_146577df0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase::KillSDM()
{
    if (g_146577df0) {
        g_146577df0->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        g_146577df0 = nullptr;
    }
}
}   // namespace f4m_1420f3de0

// @f4 0x1420f3e00
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1420f3e10 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkApplyColorUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace f4m_1420f3e10

// @f4 0x1420f3e30
// BSTEventSource<ApplyColorUpdateEvent>::Notify   bstevent.h:207
namespace f4m_1420f3e40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1420f3e40Functor {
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
        Unknown1420f3e40Functor functor;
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

class UnknownEvent1420f3e40;
class Unknown1420f3e40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1420f3e40 {
public:
    virtual ~UnknownSink1420f3e40();
    virtual int ProcessEvent(const UnknownEvent1420f3e40* event, Unknown1420f3e40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1420f3e40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1420f3e40*> sinks;
    BSTArray<UnknownSink1420f3e40*> pendingRegisters;
    BSTArray<UnknownSink1420f3e40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1420f3e40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1420f3e40::BSTEventSource_Notify(const UnknownEvent1420f3e40* event)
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
}   // namespace f4m_1420f3e40

// @f4 0x1420f4150
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_1420f4160 {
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

struct ApplyColorUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >* g_146577df0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_146577df0) {
        g_146577df0->~EventSource();
        g_146577df0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1420f4160

// @f4 0x1420f4200
// BSTEventSource<ApplyColorUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_1420f4210 {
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
	lists->lock.Unlock();
}
}   // namespace f4m_1420f4210

// @f4 0x1420f43b0
// BSTArray<BSTEventSink<ApplyColorUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1420f43c0 {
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
}   // namespace f4m_1420f43c0

// @f4 0x1420f4410
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1420f4420 {
struct Block_1420f4420 {
    uint64_t raw[0x280 / 8];
    Block_1420f4420* next;
};

struct BlockQueue_1420f4420 {
    uint64_t unk00;
    Block_1420f4420* head;
    Block_1420f4420** tailPtr;
    Block_1420f4420* tail;
    Block_1420f4420* freeList;
    uint64_t unk28;
    Block_1420f4420* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block_1420f4420* blk);
    void BSTObjectArena_RemoveHeadPage(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_1420f4420::BSTObjectArena_RemoveHeadPage(bool freeBlock) {
    Block_1420f4420* blk = head;
    Block_1420f4420* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_1420f4420

// @f4 0x1420f4490
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1420f44a0 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x280];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x280) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x288);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x14;
    return slot;
}
}   // namespace f4m_1420f44a0

// @f4 0x1420f4540
// BSTEventSource<ApplyColorUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_1420f4550 {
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

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_2(EventSinkLists* source, void* sink)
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
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1420f4550

// @f4 0x1420f4710
// BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1420f4720 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280_1420f4720(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1420f4720

// @f4 0x142b15260
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b15270 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15270()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b15270
