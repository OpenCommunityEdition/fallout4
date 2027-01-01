#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include "Setting.h"
#include <stdlib.h>
#include <stdint.h>

// @f4 0x140a4eee0
// HUDModes::HUDModes   hudmodes.cpp:491
namespace f4m_140a4eef0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* QString() const;

    const char* pString;
};

// A HUD mode: its name.  src: PC_PDB_2019 (HUDModeType layout)
class HUDModeType {
public:
    explicit HUDModeType(const char* apModeString) : ModeString(apModeString) {}

    BSFixedString ModeString;
};

// When the power armor HUD may be shown.  src: PC_PDB_2019 (enum name)
enum POWER_ARMOR_HUD_VISIBILITY_RULE {
};

// What a HUDModes is built from.  src: PC_PDB_2019 (HUDModeInitParams layout)
struct HUDModeInitParams {
    const HUDModeType* pValidHUDModes;
    uint32_t NumHUDModes;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4eef0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140a4eef0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<HUDModeType> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a4eef0Array {
public:

    void InitialReserve(uint32_t auiCount)
    {
        Unknown140a4eef0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, auiCount, sizeof(HUDModeType));
    }

    void Add(const HUDModeType& arItem)
    {
        Unknown140a4eef0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(HUDModeType));
        functor.vtable = DAT_142c496c8;
        new (static_cast<HUDModeType*>(allocator.data) + index) HUDModeType(arItem);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The HUD modes an element is shown in.  src: PC_PDB_2019 (HUDModes layout)
class HUDModes {
public:
    HUDModes(const HUDModeInitParams& arInitParams);

    Unknown140a4eef0Array ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// Copies the valid modes and the power armor rule of the parameters.  src: PC_PDB_2019 0x140a4eef0
HUDModes::HUDModes(const HUDModeInitParams& arInitParams)
{
    uint32_t uiReserve = arInitParams.NumHUDModes;
    BSTArrayHeapAllocator_ctor(&ValidHUDModesA.allocator);
    BSTArrayBase_ctor(&ValidHUDModesA.base);
    ValidHUDModesA.InitialReserve(uiReserve);
    ePowerArmorHUDVisibilityRule = arInitParams.ePowerArmorHUDVisibilityRule;
    bCanBeVisible = false;
    for (uint32_t i = 0; i < arInitParams.NumHUDModes; ++i) {
        ValidHUDModesA.Add(HUDModeType(arInitParams.pValidHUDModes[i].ModeString.QString()));
    }
}
}   // namespace f4m_140a4eef0

// @f4 0x140a4efe0
// HUDModes::Init   hudmodes.cpp:502
namespace f4m_140a4eff0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* QString() const;

    const char* data;
};

// A named HUD mode.  src: PC_PDB_2019 (HUDModeType layout)
class HUDModeType {
public:
    HUDModeType(const char* apName) : ModeString(apName) {}

    BSFixedString ModeString;
};

// When the power armor HUD may show.  src: PC_PDB_2019 (POWER_ARMOR_HUD_VISIBILITY_RULE)
enum POWER_ARMOR_HUD_VISIBILITY_RULE {
};

// The setup of a HUD element's modes.  src: PC_PDB_2019 (HUDModeInitParams layout)
struct HUDModeInitParams {
    const HUDModeType* pValidHUDModes;
    uint32_t NumHUDModes;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4eff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown140a4eff0Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<HUDModeType> on the heap allocator.
class Unknown140a4eff0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            HUDModeType* item = static_cast<HUDModeType*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~HUDModeType();
                ++item;
            }
            size = 0;
        }
    }

    void SetAllocSize(uint32_t newSize)
    {
        Unknown140a4eff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(this, functor, capacity, newSize, sizeof(HUDModeType));
    }

    void Add(const HUDModeType& item)
    {
        Unknown140a4eff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
        functor.vtable = DAT_142c496c8;
        new (static_cast<HUDModeType*>(data) + index) HUDModeType(item);
    }
};

// The HUD modes an element shows in.  src: PC_PDB_2019 (HUDModes layout)
class HUDModes {
public:
    void Init(const HUDModeInitParams& arInitParams);

    Unknown140a4eff0Array ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// src: PC_PDB_2019 0x140a4eff0
void HUDModes::Init(const HUDModeInitParams& arInitParams)
{
    ValidHUDModesA.Clear();
    ValidHUDModesA.SetAllocSize(arInitParams.NumHUDModes);
    ePowerArmorHUDVisibilityRule = arInitParams.ePowerArmorHUDVisibilityRule;
    for (uint32_t i = 0; i < arInitParams.NumHUDModes; ++i) {
        ValidHUDModesA.Add(HUDModeType(arInitParams.pValidHUDModes[i].ModeString.QString()));
    }
}
}   // namespace f4m_140a4eff0

// @f4 0x140a4f100
// HUDModes::PowerArmorCanBeVisible   hudmodes.cpp:528
namespace f4m_140a4f110 {
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

class HUDModeType : public BSFixedString {
public:
    explicit HUDModeType(const char* name) : BSFixedString(name) {}
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

template<class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& items, const T& value, uint32_t start = 0)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t i = start; i < items.size && found == uint32_t(-1); ++i) {
        if (items[i] == value)
            found = i;
    }
    return found;
}

typedef BSTArray<HUDModeType> HUDModeArray;
enum POWER_ARMOR_HUD_VISIBILITY_RULE { kRule1 = 1 };

struct HUDModeInitParams {
    HUDModeInitParams(const HUDModeType* modes, uint32_t count, POWER_ARMOR_HUD_VISIBILITY_RULE rule)
        : pModes(modes), uiCount(count), eRule(rule) {}
    // Member names inferred from HUDModes construction.
    const HUDModeType* pModes;
    uint32_t uiCount;
    POWER_ARMOR_HUD_VISIBILITY_RULE eRule;
};

extern const HUDModeType pPowerArmorGeometryModesA[9]; // Nine modes in the geometry configuration.

namespace nsHUDModes {
    inline const HUDModeInitParams& QPowerArmorGeometryModesA()
    {
        static const HUDModeInitParams PowerArmorGeometryModesSC(pPowerArmorGeometryModesA, 9, kRule1);
        return PowerArmorGeometryModesSC;
    }
}

namespace HUDMode {
    inline const HUDModeType& QPowerArmor()
    {
        static const HUDModeType PowerArmorMode("PowerArmor");
        return PowerArmorMode;
    }
}

class HUDModes {
public:
    explicit HUDModes(const HUDModeInitParams&);
    ~HUDModes();
    bool HiddenByDialogueCamera(const HUDModeArray&) const;
    static bool PowerArmorCanBeVisible(const HUDModeArray& arModesA);
private:
    // Inferred accessor name.
    bool IsValidMode(const HUDModeType& mode) const
    {
        return Find(ValidHUDModesA, mode) != uint32_t(-1);
    }

    HUDModeArray ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

const HUDModeType& GetTopMode(const HUDModeArray&);

// src: PC_PDB_2019 0x140a4f110
bool HUDModes::PowerArmorCanBeVisible(const HUDModeArray& arModesA)
{
    static HUDModes PowerArmorModesS(nsHUDModes::QPowerArmorGeometryModesA());
    return !PowerArmorModesS.HiddenByDialogueCamera(arModesA)
        && Find(arModesA, HUDMode::QPowerArmor()) != uint32_t(-1)
        && PowerArmorModesS.IsValidMode(GetTopMode(arModesA));
}
}   // namespace f4m_140a4f110

// @f4 0x140a4f250
// HUDModes::HiddenByDialogueCamera   hudmodes.cpp:522
namespace f4m_140a4f260 {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*))
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

// src: PC_PDB_2019 (HUDModeType: a mode name)
class HUDModeType
{
public:
    bool operator==(const BSFixedString& arName) const { return kName.pData == arName.pData; }

    BSFixedString kName;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

extern unsigned int DAT_145a62238;    // $S9: the first-use flags of DialogueCameraModeMode
extern BSFixedString DialogueCameraModeMode_f;   // DialogueCameraModeMode ("DialogueCameraMode"); src: PC_PDB_2019 data names
void __cdecl QDialogueCameraMode_2_destroy_DialogueCameraModeMode();         // destroys it at exit

// The name of the dialogue camera HUD mode, made on first use.
inline const BSFixedString& GetDialogueCameraModeName()
{
    if (!(DAT_145a62238 & 1))
    {
        DAT_145a62238 |= 1;
        new (&DialogueCameraModeMode_f) BSFixedString("DialogueCameraMode");
        atexit(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    return DialogueCameraModeMode_f;
}

// src: PC_PDB_2019 (HUDModes layout)
class HUDModes
{
public:
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const;

    BSTArray<HUDModeType> ValidHUDModesA;   // 0x00
};

// Whether the new modes bring in the dialogue camera while the current ones do not.
// src: PC_PDB_2019 0x140a4f260
bool HUDModes::HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const
{
    return arModesA.GetItemIndex(GetDialogueCameraModeName()) != (uint32_t)-1
        && ValidHUDModesA.GetItemIndex(GetDialogueCameraModeName()) == (uint32_t)-1;
}
}   // namespace f4m_140a4f260

// @f4 0x140a4f380
// HUDModes::OnHUDModesChanged   hudmodes.cpp:536
namespace f4m_140a4f390 {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*))
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

// src: PC_PDB_2019 (HUDModeType: a mode name)
class HUDModeType
{
public:
    bool operator==(const BSFixedString& arName) const { return kName.pData == arName.pData; }

    BSFixedString kName;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
    const T& Last() const { return (*this)[size - 1]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

extern unsigned int DAT_145a621d8;   // $S3: the first-use flags of AllMode
extern HUDModeType AllMode_f;    // AllMode, used when no mode is set; src: PC_PDB_2019 data names
extern const char DAT_142d16da4[];   // "All"
void __cdecl QAll_2_destroy_AllMode();        // destroys it at exit

// The mode that applies when the mode stack is empty, made on first use.
inline const HUDModeType& GetAllMode()
{
    if (!(DAT_145a621d8 & 1))
    {
        DAT_145a621d8 |= 1;
        new (&AllMode_f.kName) BSFixedString(DAT_142d16da4);
        atexit(QAll_2_destroy_AllMode);
    }
    return AllMode_f;
}

// src: PC_PDB_2019 (the enum type); the enumerator names are assumed from how the rules are used
enum POWER_ARMOR_HUD_VISIBILITY_RULE
{
    POWER_ARMOR_HUD_VISIBILITY_RULE_IGNORE = 0,
    POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_IN_POWER_ARMOR = 1,
    POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_OUTSIDE_POWER_ARMOR = 2,
};

// src: PC_PDB_2019 (HUDModes layout)
class HUDModes
{
public:
    void OnHUDModesChanged(const BSTArray<HUDModeType>& arModesA);
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const;
    static bool PowerArmorCanBeVisible(const BSTArray<HUDModeType>& arModesA);

    BSTArray<HUDModeType> ValidHUDModesA;                            // 0x00
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;    // 0x18
    bool bCanBeVisible;                                              // 0x1c
};

// Recomputes whether the HUD can be visible for the new mode stack.
// src: PC_PDB_2019 0x140a4f390
void HUDModes::OnHUDModesChanged(const BSTArray<HUDModeType>& arModesA)
{
    const HUDModeType& rMode = arModesA.GetSize() == 0 ? GetAllMode() : arModesA.Last();
    bCanBeVisible = ValidHUDModesA.GetItemIndex(rMode.kName) != (uint32_t)-1 && !HiddenByDialogueCamera(arModesA);
    switch (ePowerArmorHUDVisibilityRule)
    {
    case POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_IN_POWER_ARMOR:
        bCanBeVisible = bCanBeVisible && PowerArmorCanBeVisible(arModesA);
        break;
    case POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_OUTSIDE_POWER_ARMOR:
        bCanBeVisible = bCanBeVisible && !PowerArmorCanBeVisible(arModesA);
        break;
    }
}
}   // namespace f4m_140a4f390

// @f4 0x140a50ab0
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140a50ac0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019
class HUDModeType {
public:
    BSFixedString value;
};

// src: PC_PDB_2019 0x140a50ac0
template <>
uint32_t BSTArray<HUDModeType, BSTArrayHeapAllocator>::Add(HUDModeType&& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
    functor.vtable = DAT_142c496c8;
    new (static_cast<HUDModeType*>(data) + index) HUDModeType(value);
    return index;
}
}   // namespace f4m_140a50ac0

// @f4 0x142a7aea0
// `anonymous namespace'::`dynamic initializer for 'pActionPointsMeterModesA''   hudmodes.cpp:292
namespace f4m_142a7aeb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders. The function-local statics it uses are written out as the compiler generates them (guard
// bit, construction, registration), for the same reason.
// init_pActionPointsMeterModesA: fills a static array of seven names, each a copy of the static name its accessor builds on first use,
// and registers the array's destructor to run at exit. BSFixedString's constructors are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const void* data;
};

int atexit_f(void (*function)());   // atexit

extern const char DAT_142d16da4[];       // the first name's text

extern uint32_t DAT_145a621d8;           // guard bits and objects of the static names
extern BSFixedString AllMode_f;
extern uint32_t DAT_145a621c8;
extern BSFixedString ActivateTypeModeMode;
extern uint32_t DAT_145a62248;
extern BSFixedString DialogueModeMode;
extern uint32_t DAT_145a62398;
extern BSFixedString VATSMode;
extern uint32_t DAT_145a622a8;
extern BSFixedString IronSightsMode;
extern uint32_t DAT_145a62348;
extern BSFixedString ScopeMenuMode;
extern uint32_t DAT_145a62218;
extern BSFixedString CharGen_WalkingToVaultMode;

void QAll_2_destroy_AllMode();   // the static names' destructors, run at exit
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QDialogueMode_2_destroy_DialogueModeMode();
void QVATS_2_destroy_VATSMode();
void QIronSights_2_destroy_IronSightsMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();

static inline const BSFixedString& StaticName(uint32_t& guard, BSFixedString& name, const char* text, void (*destroy)())
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        new (&name) BSFixedString(text);
        atexit_f(destroy);
    }
    return name;
}

extern BSFixedString pActionPointsMeterModesA_f[7];   // the array of names
void destroy_pActionPointsMeterModesA();                     // its destructor, run at exit

void init_pActionPointsMeterModesA()
{
    new (&pActionPointsMeterModesA_f[0]) BSFixedString(StaticName(DAT_145a621d8, AllMode_f, DAT_142d16da4, QAll_2_destroy_AllMode));
    new (&pActionPointsMeterModesA_f[1]) BSFixedString(StaticName(DAT_145a621c8, ActivateTypeModeMode, "ActivateTypeMode", QActivateTypeMode_2_destroy_ActivateTypeModeMode));
    new (&pActionPointsMeterModesA_f[2]) BSFixedString(StaticName(DAT_145a62248, DialogueModeMode, "DialogueMode", QDialogueMode_2_destroy_DialogueModeMode));
    new (&pActionPointsMeterModesA_f[3]) BSFixedString(StaticName(DAT_145a62398, VATSMode, "VATS", QVATS_2_destroy_VATSMode));
    new (&pActionPointsMeterModesA_f[4]) BSFixedString(StaticName(DAT_145a622a8, IronSightsMode, "IronSights", QIronSights_2_destroy_IronSightsMode));
    new (&pActionPointsMeterModesA_f[5]) BSFixedString(StaticName(DAT_145a62348, ScopeMenuMode, "ScopeMenu", QScopeMenu_2_destroy_ScopeMenuMode));
    new (&pActionPointsMeterModesA_f[6]) BSFixedString(StaticName(DAT_145a62218, CharGen_WalkingToVaultMode, "CharGen_WalkingToVault", QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode));
    atexit_f(destroy_pActionPointsMeterModesA);
}
}   // namespace f4m_142a7aeb0
