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
