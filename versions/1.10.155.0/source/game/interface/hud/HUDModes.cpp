#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140a4edd0
// ContainsHUDMode   hudmodes.cpp:512
namespace f4m_140a4ede0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool ContainsHUDMode_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a4ede0

// @f4 0x140a4ee30
// GetTopMode   hudmodes.cpp:517
namespace f4m_140a4ee40 {
extern "C" void BSFixedString_ctor(void* self, const char* str);
extern "C" void atexit_f(void* self);
extern "C" uint32_t DAT_145a621d8;
extern "C" char AllMode_f;
extern "C" char DAT_142d16da4;
extern "C" char QAll_2_destroy_AllMode;

struct Cls_140a4ee40 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" void* GetTopMode_f(Cls_140a4ee40* self)
{
    uint32_t count = self->size;
    if (count == 0) {
        uint32_t flags = DAT_145a621d8;
        if ((flags & 1) == 0) {
            DAT_145a621d8 = flags | 1;
            BSFixedString_ctor(&AllMode_f, &DAT_142d16da4);
            atexit_f(&QAll_2_destroy_AllMode);
        }
        return &AllMode_f;
    }
    void** data = static_cast<void**>(self->data);
    return &data[count - 1];
}
}   // namespace f4m_140a4ee40

// @f4 0x140a4eea0
// HUDModes::HUDModes   hudmodes.cpp:483
namespace f4m_140a4eeb0 {
// The allocator constructor at 0x141b10fd0: clears the block pointer and capacity.  src: shared header note
extern "C" void* BSTArrayHeapAllocator_ctor(void* allocator);

// The array-base constructor at 0x141b10d00: clears the element count.  src: shared header note
extern "C" void* BSTArrayBase_ctor(void* base);

// The object built here: a heap-backed array header, then a count and a flag.  src: reasoned name
struct ArrayHolder {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
    char pad14[4];               // 0x14
    uint32_t field18;            // 0x18
    uint8_t field1c;             // 0x1c
};

// Initializes the array header and clears the holder's count and flag.  src: reasoned name
void* InitArrayHolder(ArrayHolder* self)
{
    BSTArrayHeapAllocator_ctor(&self->heap);
    BSTArrayBase_ctor(&self->base);
    self->field18 = 0;
    self->field1c = 0;
    return self;
}
}   // namespace f4m_140a4eeb0

// @f4 0x140a4f490
// nsHUDModes::GetCharGenHUDMode   hudmodes.cpp:556
namespace f4m_140a4f4a0 {
class BSFixedString
{
public:
    BSFixedString(char const* text);
};

class HUDModeType
{
public:
    BSFixedString ModeString;
};

extern HUDModeType InvalidMode_f;
extern unsigned int DAT_145a623f8;
extern void* QInvalid_2_destroy_InvalidMode;

namespace HUDMode
{
    HUDModeType const& QCharGen_Init();
    HUDModeType const& QCharGen_WalkingToVault();
    HUDModeType const& QEndingVideo();
}

namespace nsHUDModes
{
    HUDModeType const& GetCharGenHUDMode(unsigned int aModeIndex);
}

// src: PC_PDB_2019 0x140a4f4a0
HUDModeType const& nsHUDModes::GetCharGenHUDMode(unsigned int aModeIndex)
{
    unsigned int state = DAT_145a623f8;
    if (!(state & 1u)) {
        DAT_145a623f8 = state | 1u;
        InvalidMode_f.ModeString.BSFixedString::BSFixedString("Invalid");
        atexit((void (*)(void))&QInvalid_2_destroy_InvalidMode);
    }

    HUDModeType const* mode = &InvalidMode_f;
    switch (aModeIndex) {
    case 1:
        mode = &HUDMode::QCharGen_Init();
        break;
    case 2:
        mode = &HUDMode::QCharGen_WalkingToVault();
        break;
    case 3:
        mode = &HUDMode::QEndingVideo();
        break;
    }
    return *mode;
}
}   // namespace f4m_140a4f4a0

// @f4 0x140a4f510
// nsHUDModes::QHealthMeterModesA   hudmodes.cpp:465
namespace f4m_140a4f520 {
extern int DAT_145a62da8;
extern int DAT_145a62dac;
extern int DAT_145a62db0;
extern unsigned char pHealthMeterModesA_f[];
extern void* HealthMeterModesSC;

void* nsHUDModes_QHealthMeterModesA()
{
    if ((DAT_145a62db0 & 1) == 0)
    {
        DAT_145a62da8 = 8;
        DAT_145a62dac = 2;
        DAT_145a62db0 = DAT_145a62db0 | 1;
        HealthMeterModesSC = pHealthMeterModesA_f;
    }
    return &HealthMeterModesSC;
}
}   // namespace f4m_140a4f520

// @f4 0x140a4f560
// nsHUDModes::QActionPointsMeterModesA   hudmodes.cpp:451
namespace f4m_140a4f570 {
extern int DAT_145a62c58;
extern int DAT_145a62c5c;
extern int DAT_145a62c60;
extern unsigned char pActionPointsMeterModesA_f[];
extern void* ActionPointsMeterModesSC;

void* nsHUDModes_QActionPointsMeterModesA()
{
    if ((DAT_145a62c60 & 1) == 0)
    {
        DAT_145a62c58 = 7;
        DAT_145a62c5c = 2;
        DAT_145a62c60 = DAT_145a62c60 | 1;
        ActionPointsMeterModesSC = pActionPointsMeterModesA_f;
    }
    return &ActionPointsMeterModesSC;
}
}   // namespace f4m_140a4f570

// @f4 0x140a4f5b0
// nsHUDModes::QActiveEffectsWidgetModesA   hudmodes.cpp:452
namespace f4m_140a4f5c0 {
extern unsigned char pActiveEffectsWidgetModesA_f[];
extern void* ActiveEffectsWidgetModesSC;
extern uint64_t DAT_145a62c70;
extern uint32_t DAT_145a62c78;

void* nsHUDModes_QActiveEffectsWidgetModesA()
{
    if ((DAT_145a62c78 & 1) == 0) {
        DAT_145a62c70 = 9;
        DAT_145a62c78 |= 1;
        ActiveEffectsWidgetModesSC = pActiveEffectsWidgetModesA_f;
    }
    return &ActiveEffectsWidgetModesSC;
}
}   // namespace f4m_140a4f5c0

// @f4 0x140a4f5f0
// nsHUDModes::QAmmoTextModesA   hudmodes.cpp:453
namespace f4m_140a4f600 {
extern int DAT_145a62c88;
extern int DAT_145a62c8c;
extern int DAT_145a62c90;
extern unsigned char pAmmoTextModesA_f[];
extern void* AmmoTextModesSC;

void* nsHUDModes_QAmmoTextModesA()
{
    if ((DAT_145a62c90 & 1) == 0)
    {
        DAT_145a62c88 = 8;
        DAT_145a62c8c = 2;
        DAT_145a62c90 = DAT_145a62c90 | 1;
        AmmoTextModesSC = pAmmoTextModesA_f;
    }
    return &AmmoTextModesSC;
}
}   // namespace f4m_140a4f600

// @f4 0x140a4f640
// nsHUDModes::QCompassModesA   hudmodes.cpp:454
namespace f4m_140a4f650 {
extern int DAT_145a62ca0;
extern int DAT_145a62ca4;
extern int DAT_145a62ca8;
extern unsigned char pCompassModesA_f[];
extern void* CompassModesSC;

void* nsHUDModes_QCompassModesA()
{
    if ((DAT_145a62ca8 & 1) == 0)
    {
        DAT_145a62ca0 = 4;
        DAT_145a62ca4 = 2;
        DAT_145a62ca8 = DAT_145a62ca8 | 1;
        CompassModesSC = pCompassModesA_f;
    }
    return &CompassModesSC;
}
}   // namespace f4m_140a4f650

// @f4 0x140a4f690
// nsHUDModes::QCritMeterModesA   hudmodes.cpp:455
namespace f4m_140a4f6a0 {
extern unsigned char pCritMeterModesA_f[];
extern void* CritMeterModesSC;
extern uint64_t DAT_145a62cb8;
extern uint32_t DAT_145a62cc0;

void* nsHUDModes_QCritMeterModesA()
{
    if ((DAT_145a62cc0 & 1) == 0) {
        DAT_145a62cb8 = 3;
        DAT_145a62cc0 |= 1;
        CritMeterModesSC = pCritMeterModesA_f;
    }
    return &CritMeterModesSC;
}
}   // namespace f4m_140a4f6a0

// @f4 0x140a4f6d0
// nsHUDModes::QCrosshairModesA   hudmodes.cpp:456
namespace f4m_140a4f6e0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62cd8;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView CrosshairModesSC;   // the view
extern const char pCrosshairModesA_f[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QCrosshairModesA()
{
    if (!(DAT_145a62cd8 & 1)) {
        DAT_145a62cd8 |= 1;
        CrosshairModesSC.table = pCrosshairModesA_f;
        CrosshairModesSC.count = 0xa ;
    }
    return &CrosshairModesSC;
}
}   // namespace f4m_140a4f6e0

// @f4 0x140a4f710
// nsHUDModes::QDefaultModesA   hudmodes.cpp:457
namespace f4m_140a4f720 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62cf0;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DefaultModesSC;   // the view
extern const char pDefaultModesA_f[];      // the table (0x1  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QDefaultModesA()
{
    if (!(DAT_145a62cf0 & 1)) {
        DAT_145a62cf0 |= 1;
        DefaultModesSC.table = pDefaultModesA_f;
        DefaultModesSC.count = 0x1 ;
    }
    return &DefaultModesSC;
}
}   // namespace f4m_140a4f720

// @f4 0x140a4f750
// nsHUDModes::QDirectionalHitIndicatorsModesA   hudmodes.cpp:458
namespace f4m_140a4f760 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d08;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DirectionalHitIndicatorsModesSC;   // the view
extern const char pDirectionalHitIndicatorsModesA_f[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QDirectionalHitIndicatorsModesA()
{
    if (!(DAT_145a62d08 & 1)) {
        DAT_145a62d08 |= 1;
        DirectionalHitIndicatorsModesSC.table = pDirectionalHitIndicatorsModesA_f;
        DirectionalHitIndicatorsModesSC.count = 0x5 ;
    }
    return &DirectionalHitIndicatorsModesSC;
}
}   // namespace f4m_140a4f760

// @f4 0x140a4f790
// nsHUDModes::QEnemyHealthMeterModesA   hudmodes.cpp:459
namespace f4m_140a4f7a0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d20;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView EnemyHealthMeterModesSC;   // the view
extern const char pEnemyHealthMeterModesA_f[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QEnemyHealthMeterModesA()
{
    if (!(DAT_145a62d20 & 1)) {
        DAT_145a62d20 |= 1;
        EnemyHealthMeterModesSC.table = pEnemyHealthMeterModesA_f;
        EnemyHealthMeterModesSC.count = 0xa
;
    }
    return &EnemyHealthMeterModesSC;
}
}   // namespace f4m_140a4f7a0

// @f4 0x140a4f7d0
// nsHUDModes::QExperienceMeterModesA   hudmodes.cpp:460
namespace f4m_140a4f7e0 {
extern unsigned char pExperienceMeterModesA_f[];
extern void* ExperienceMeterModesSC;
extern uint64_t DAT_145a62d30;
extern uint32_t DAT_145a62d38;

void* nsHUDModes_QExperienceMeterModesA()
{
    if ((DAT_145a62d38 & 1) == 0) {
        DAT_145a62d30 = 14;
        DAT_145a62d38 |= 1;
        ExperienceMeterModesSC = pExperienceMeterModesA_f;
    }
    return &ExperienceMeterModesSC;
}
}   // namespace f4m_140a4f7e0

// @f4 0x140a4f810
// nsHUDModes::QExplosiveIndicatorsModesA   hudmodes.cpp:461
namespace f4m_140a4f820 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d50;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView ExplosiveIndicatorsModesSC;   // the view
extern const char pExplosiveIndicatorsModesA_f[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QExplosiveIndicatorsModesA()
{
    if (!(DAT_145a62d50 & 1)) {
        DAT_145a62d50 |= 1;
        ExplosiveIndicatorsModesSC.table = pExplosiveIndicatorsModesA_f;
        ExplosiveIndicatorsModesSC.count = 0x5
;
    }
    return &ExplosiveIndicatorsModesSC;
}
}   // namespace f4m_140a4f820

// @f4 0x140a4f850
// nsHUDModes::QExplosiveAmmoTextModesA   hudmodes.cpp:462
namespace f4m_140a4f860 {
extern unsigned char pExplosiveAmmoTextModesA_f[];
extern void* ExplosiveAmmoTextModesSC;
extern uint64_t DAT_145a62d60;
extern uint32_t DAT_145a62d68;

void* nsHUDModes_QExplosiveAmmoTextModesA()
{
    if ((DAT_145a62d68 & 1) == 0) {
        DAT_145a62d60 = 9;
        DAT_145a62d68 |= 1;
        ExplosiveAmmoTextModesSC = pExplosiveAmmoTextModesA_f;
    }
    return &ExplosiveAmmoTextModesSC;
}
}   // namespace f4m_140a4f860

// @f4 0x140a4f890
// nsHUDModes::QFQMModesA   hudmodes.cpp:463
namespace f4m_140a4f8a0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d80;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView FQMModesSC;   // the view
extern const char pFQMModesA_f[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QFQMModesA()
{
    if (!(DAT_145a62d80 & 1)) {
        DAT_145a62d80 |= 1;
        FQMModesSC.table = pFQMModesA_f;
        FQMModesSC.count = 0xa
;
    }
    return &FQMModesSC;
}
}   // namespace f4m_140a4f8a0

// @f4 0x140a4f8d0
// nsHUDModes::QFlashLightWidgetModesA   hudmodes.cpp:464
namespace f4m_140a4f8e0 {
extern int DAT_145a62d90;
extern int DAT_145a62d94;
extern int DAT_145a62d98;
extern unsigned char pFlashLightWidgetModesA_f[];
extern void* FlashLightWidgetModesSC;

void* nsHUDModes_QFlashLightWidgetModesA()
{
    if ((DAT_145a62d98 & 1) == 0)
    {
        DAT_145a62d90 = 8;
        DAT_145a62d94 = 2;
        DAT_145a62d98 = DAT_145a62d98 | 1;
        FlashLightWidgetModesSC = pFlashLightWidgetModesA_f;
    }
    return &FlashLightWidgetModesSC;
}
}   // namespace f4m_140a4f8e0

// @f4 0x140a4f920
// nsHUDModes::QHitIndicatorModesA   hudmodes.cpp:466
namespace f4m_140a4f930 {
extern unsigned char pHitIndicatorModesA_f[];
extern void* HitIndicatorModesSC;
extern uint64_t DAT_145a62dc0;
extern uint32_t DAT_145a62dc8;

void* nsHUDModes_QHitIndicatorModesA()
{
    if ((DAT_145a62dc8 & 1) == 0) {
        DAT_145a62dc0 = 4;
        DAT_145a62dc8 |= 1;
        HitIndicatorModesSC = pHitIndicatorModesA_f;
    }
    return &HitIndicatorModesSC;
}
}   // namespace f4m_140a4f930

// @f4 0x140a4f960
// nsHUDModes::QLocationTextModesA   hudmodes.cpp:467
namespace f4m_140a4f970 {
extern unsigned char pLocationTextModesA_f[];
extern void* LocationTextModesSC;
extern uint64_t DAT_145a62dd8;
extern uint32_t DAT_145a62de0;

void* nsHUDModes_QLocationTextModesA()
{
    if ((DAT_145a62de0 & 1) == 0) {
        DAT_145a62dd8 = 7;
        DAT_145a62de0 |= 1;
        LocationTextModesSC = pLocationTextModesA_f;
    }
    return &LocationTextModesSC;
}
}   // namespace f4m_140a4f970

// @f4 0x140a4f9a0
// nsHUDModes::QMessagesModesA   hudmodes.cpp:468
namespace f4m_140a4f9b0 {
extern unsigned char pMessagesModesA_f[];
extern void* MessagesModesSC;
extern uint64_t DAT_145a62df0;
extern uint32_t DAT_145a62df8;

void* nsHUDModes_QMessagesModesA()
{
    if ((DAT_145a62df8 & 1) == 0) {
        DAT_145a62df0 = 21;
        DAT_145a62df8 |= 1;
        MessagesModesSC = pMessagesModesA_f;
    }
    return &MessagesModesSC;
}
}   // namespace f4m_140a4f9b0

// @f4 0x140a4f9e0
// nsHUDModes::QPowerArmorGeometryModesA   hudmodes.cpp:469
namespace f4m_140a4f9f0 {
extern int DAT_145a62e08;
extern int DAT_145a62e0c;
extern int DAT_145a62e10;
extern unsigned char pPowerArmorGeometryModesA_f[];
extern void* PowerArmorGeometryModesSC;

void* nsHUDModes_QPowerArmorGeometryModesA()
{
    if ((DAT_145a62e10 & 1) == 0)
    {
        DAT_145a62e08 = 9;
        DAT_145a62e0c = 1;
        DAT_145a62e10 = DAT_145a62e10 | 1;
        PowerArmorGeometryModesSC = pPowerArmorGeometryModesA_f;
    }
    return &PowerArmorGeometryModesSC;
}
}   // namespace f4m_140a4f9f0

// @f4 0x140a4fa30
// nsHUDModes::QQuestUpdateModesA   hudmodes.cpp:471
namespace f4m_140a4fa40 {
extern unsigned char pQuestUpdateModesA_f[];
extern void* QuestUpdateModesSC;
extern uint64_t DAT_145a62e38;
extern uint32_t DAT_145a62e40;

void* nsHUDModes_QQuestUpdateModesA()
{
    if ((DAT_145a62e40 & 1) == 0) {
        DAT_145a62e38 = 20;
        DAT_145a62e40 |= 1;
        QuestUpdateModesSC = pQuestUpdateModesA_f;
    }
    return &QuestUpdateModesSC;
}
}   // namespace f4m_140a4fa40

// @f4 0x140a4fa70
// nsHUDModes::QPerkVaultBoyModesA   hudmodes.cpp:470
namespace f4m_140a4fa80 {
extern unsigned char pPerkVaultBoyModesA_f[];
extern void* PerkVaultBoyModesSC;
extern uint64_t DAT_145a62e20;
extern uint32_t DAT_145a62e28;

void* nsHUDModes_QPerkVaultBoyModesA()
{
    if ((DAT_145a62e28 & 1) == 0) {
        DAT_145a62e20 = 20;
        DAT_145a62e28 |= 1;
        PerkVaultBoyModesSC = pPerkVaultBoyModesA_f;
    }
    return &PerkVaultBoyModesSC;
}
}   // namespace f4m_140a4fa80

// @f4 0x140a4fab0
// nsHUDModes::QRadiationMeterModesA   hudmodes.cpp:472
namespace f4m_140a4fac0 {
extern int DAT_145a62e50;
extern int DAT_145a62e54;
extern int DAT_145a62e58;
extern unsigned char pRadiationMeterModesA_f[];
extern void* RadiationMeterModesSC;

void* nsHUDModes_QRadiationMeterModesA()
{
    if ((DAT_145a62e58 & 1) == 0)
    {
        DAT_145a62e50 = 0xa;
        DAT_145a62e54 = 2;
        DAT_145a62e58 = DAT_145a62e58 | 1;
        RadiationMeterModesSC = pRadiationMeterModesA_f;
    }
    return &RadiationMeterModesSC;
}
}   // namespace f4m_140a4fac0

// @f4 0x140a4fb00
// nsHUDModes::QActivatePromptModesA   hudmodes.cpp:473
namespace f4m_140a4fb10 {
// Returns the static ten-entry table descriptor, filling it on first use.
// src: reasoned name unknown; kept as the placeholder.

struct TableView140a4fb10 {
    void* entries;
    uint64_t count;
};

extern uint32_t DAT_145a62e70;              // first-use guard
extern TableView140a4fb10 ActivatePromptModesSC;    // the descriptor
extern uint8_t pActivatePromptModesA_f[];             // the table

TableView140a4fb10* nsHUDModes_QActivatePromptModesA()
{
    if (!(DAT_145a62e70 & 1)) {
        DAT_145a62e70 |= 1;
        ActivatePromptModesSC.count = 10;
        ActivatePromptModesSC.entries = pActivatePromptModesA_f;
    }
    return &ActivatePromptModesSC;
}
}   // namespace f4m_140a4fb10

// @f4 0x140a4fb40
// nsHUDModes::QStealthMeterModesA   hudmodes.cpp:474
namespace f4m_140a4fb50 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62e88;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView StealthMeterModesSC;   // the view
extern const char pStealthMeterModesA_f[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* nsHUDModes_QStealthMeterModesA()
{
    if (!(DAT_145a62e88 & 1)) {
        DAT_145a62e88 |= 1;
        StealthMeterModesSC.table = pStealthMeterModesA_f;
        StealthMeterModesSC.count = 0x5
;
    }
    return &StealthMeterModesSC;
}
}   // namespace f4m_140a4fb50

// @f4 0x140a4fb80
// nsHUDModes::QSubtitlesModesA   hudmodes.cpp:475
namespace f4m_140a4fb90 {
extern unsigned char pSubtitlesModesA_f[];
extern void* SubtitlesModesSC;
extern uint64_t DAT_145a62e98;
extern uint32_t DAT_145a62ea0;

void* nsHUDModes_QSubtitlesModesA()
{
    if ((DAT_145a62ea0 & 1) == 0) {
        DAT_145a62e98 = 15;
        DAT_145a62ea0 |= 1;
        SubtitlesModesSC = pSubtitlesModesA_f;
    }
    return &SubtitlesModesSC;
}
}   // namespace f4m_140a4fb90

// @f4 0x140a4fbc0
// nsHUDModes::QTutorialTextModesA   hudmodes.cpp:476
namespace f4m_140a4fbd0 {
extern unsigned char pTutorialTextModesA_f[];
extern void* TutorialTextModesSC;
extern uint64_t DAT_145a62eb0;
extern uint32_t DAT_145a62eb8;

void* nsHUDModes_QTutorialTextModesA()
{
    if ((DAT_145a62eb8 & 1) == 0) {
        DAT_145a62eb0 = 21;
        DAT_145a62eb8 |= 1;
        TutorialTextModesSC = pTutorialTextModesA_f;
    }
    return &TutorialTextModesSC;
}
}   // namespace f4m_140a4fbd0

// @f4 0x140a4fc00
// nsHUDModes::QVaultBoyConditionImageModesA   hudmodes.cpp:477
namespace f4m_140a4fc10 {
extern int DAT_145a62ec8;
extern int DAT_145a62ecc;
extern int DAT_145a62ed0;
extern unsigned char pVaultBoyConditionImageModesA_f[];
extern void* VaultBoyConditionImageModesSC;

void* nsHUDModes_QVaultBoyConditionImageModesA()
{
    if ((DAT_145a62ed0 & 1) == 0)
    {
        DAT_145a62ec8 = 6;
        DAT_145a62ecc = 2;
        DAT_145a62ed0 = DAT_145a62ed0 | 1;
        VaultBoyConditionImageModesSC = pVaultBoyConditionImageModesA_f;
    }
    return &VaultBoyConditionImageModesSC;
}
}   // namespace f4m_140a4fc10

// @f4 0x140a4fc50
// HUDMode::QActivateTypeMode   hudmodes.cpp:23
namespace f4m_140a4fc60 {
extern int DAT_145a621c8;
extern unsigned char ActivateTypeModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

void* HUDMode_QActivateTypeMode()
{
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    return ActivateTypeModeMode_f;
}
}   // namespace f4m_140a4fc60

// @f4 0x140a4fcb0
// HUDMode::QAll   hudmodes.cpp:24
namespace f4m_140a4fcc0 {
extern int DAT_145a621d8;
extern unsigned char AllMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QAll_2_destroy_AllMode_2();

void* HUDMode_QAll()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    return AllMode_f;
}
}   // namespace f4m_140a4fcc0

// @f4 0x140a4fd10
// HUDMode::QAutoVanity   hudmodes.cpp:25
namespace f4m_140a4fd20 {
extern int DAT_145a621e8;
extern unsigned char AutoVanityMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QAutoVanity_2_destroy_AutoVanityMode();

void* HUDMode_QAutoVanity()
{
    if ((DAT_145a621e8 & 1) == 0)
    {
        DAT_145a621e8 = DAT_145a621e8 | 1;
        BSFixedString_ctor(AutoVanityMode_f, "AutoVanity");
        atexit_f(QAutoVanity_2_destroy_AutoVanityMode);
    }
    return AutoVanityMode_f;
}
}   // namespace f4m_140a4fd20

// @f4 0x140a4fd70
// HUDMode::QBookMode   hudmodes.cpp:26
namespace f4m_140a4fd80 {
extern int DAT_145a621f8;
extern unsigned char BookModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBookMode_2_destroy_BookModeMode();

void* HUDMode_QBookMode()
{
    if ((DAT_145a621f8 & 1) == 0)
    {
        DAT_145a621f8 = DAT_145a621f8 | 1;
        BSFixedString_ctor(BookModeMode_f, "BookMode");
        atexit_f(QBookMode_2_destroy_BookModeMode);
    }
    return BookModeMode_f;
}
}   // namespace f4m_140a4fd80

// @f4 0x140a4fdd0
// HUDMode::QCharGen_Init   hudmodes.cpp:27
namespace f4m_140a4fde0 {
extern int DAT_145a62208;
extern unsigned char CharGen_InitMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCharGen_Init_2_destroy_CharGen_InitMode();

void* HUDMode_QCharGen_Init()
{
    if ((DAT_145a62208 & 1) == 0)
    {
        DAT_145a62208 = DAT_145a62208 | 1;
        BSFixedString_ctor(CharGen_InitMode_f, "CharGen_Init");
        atexit_f(QCharGen_Init_2_destroy_CharGen_InitMode);
    }
    return CharGen_InitMode_f;
}
}   // namespace f4m_140a4fde0

// @f4 0x140a4fe30
// HUDMode::QCharGen_WalkingToVault   hudmodes.cpp:28
namespace f4m_140a4fe40 {
extern int DAT_145a62218;
extern unsigned char CharGen_WalkingToVaultMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();

void* HUDMode_QCharGen_WalkingToVault()
{
    if ((DAT_145a62218 & 1) == 0)
    {
        DAT_145a62218 = DAT_145a62218 | 1;
        BSFixedString_ctor(CharGen_WalkingToVaultMode_f, "CharGen_WalkingToVault");
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    return CharGen_WalkingToVaultMode_f;
}
}   // namespace f4m_140a4fe40

// @f4 0x140a4fe90
// HUDMode::QContainerMode   hudmodes.cpp:29
namespace f4m_140a4fea0 {
extern int DAT_145a62228;
extern unsigned char ContainerModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QContainerMode_2_destroy_ContainerModeMode();

void* HUDMode_QContainerMode()
{
    if ((DAT_145a62228 & 1) == 0)
    {
        DAT_145a62228 = DAT_145a62228 | 1;
        BSFixedString_ctor(ContainerModeMode_f, "ContainerMode");
        atexit_f(QContainerMode_2_destroy_ContainerModeMode);
    }
    return ContainerModeMode_f;
}
}   // namespace f4m_140a4fea0

// @f4 0x140a4fef0
// HUDMode::QDialogueCameraMode   hudmodes.cpp:30
namespace f4m_140a4ff00 {
extern int DAT_145a62238;
extern unsigned char DialogueCameraModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();

void* HUDMode_QDialogueCameraMode()
{
    if ((DAT_145a62238 & 1) == 0)
    {
        DAT_145a62238 = DAT_145a62238 | 1;
        BSFixedString_ctor(DialogueCameraModeMode_f, "DialogueCameraMode");
        atexit_f(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    return DialogueCameraModeMode_f;
}
}   // namespace f4m_140a4ff00

// @f4 0x140a4ff50
// HUDMode::QDialogueMode   hudmodes.cpp:31
namespace f4m_140a4ff60 {
extern int DAT_145a62248;
extern unsigned char DialogueModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueMode_2_destroy_DialogueModeMode();

void* HUDMode_QDialogueMode()
{
    if ((DAT_145a62248 & 1) == 0)
    {
        DAT_145a62248 = DAT_145a62248 | 1;
        BSFixedString_ctor(DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    return DialogueModeMode_f;
}
}   // namespace f4m_140a4ff60

// @f4 0x140a4ffb0
// HUDMode::QFavor   hudmodes.cpp:32
namespace f4m_140a4ffc0 {
extern int DAT_145a62258;
extern unsigned char FavorMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QFavor_2_destroy_FavorMode();

void* HUDMode_QFavor()
{
    if ((DAT_145a62258 & 1) == 0)
    {
        DAT_145a62258 = DAT_145a62258 | 1;
        BSFixedString_ctor(FavorMode_f, "Favor");
        atexit_f(QFavor_2_destroy_FavorMode);
    }
    return FavorMode_f;
}
}   // namespace f4m_140a4ffc0

// @f4 0x140a50010
// HUDMode::QFurnitureEnterExit   hudmodes.cpp:33
namespace f4m_140a50020 {
extern int DAT_145a62268;
extern unsigned char FurnitureEnterExitMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();

void* HUDMode_QFurnitureEnterExit()
{
    if ((DAT_145a62268 & 1) == 0)
    {
        DAT_145a62268 = DAT_145a62268 | 1;
        BSFixedString_ctor(FurnitureEnterExitMode_f, "FurnitureEnterExit");
        atexit_f(QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    }
    return FurnitureEnterExitMode_f;
}
}   // namespace f4m_140a50020

// @f4 0x140a50070
// HUDMode::QHolotape   hudmodes.cpp:34
namespace f4m_140a50080 {
extern int DAT_145a62278;
extern unsigned char HolotapeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QHolotape_2_destroy_HolotapeMode();

void* HUDMode_QHolotape()
{
    if ((DAT_145a62278 & 1) == 0)
    {
        DAT_145a62278 = DAT_145a62278 | 1;
        BSFixedString_ctor(HolotapeMode_f, "Holotape");
        atexit_f(QHolotape_2_destroy_HolotapeMode);
    }
    return HolotapeMode_f;
}
}   // namespace f4m_140a50080

// @f4 0x140a500d0
// HUDMode::QInsideMemory   hudmodes.cpp:36
namespace f4m_140a500e0 {
extern int DAT_145a62298;
extern unsigned char InsideMemoryMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QInsideMemory_2_destroy_InsideMemoryMode();

void* HUDMode_QInsideMemory()
{
    if ((DAT_145a62298 & 1) == 0)
    {
        DAT_145a62298 = DAT_145a62298 | 1;
        BSFixedString_ctor(InsideMemoryMode_f, "InsideMemory");
        atexit_f(QInsideMemory_2_destroy_InsideMemoryMode);
    }
    return InsideMemoryMode_f;
}
}   // namespace f4m_140a500e0

// @f4 0x140a50130
// HUDMode::QInspectMode   hudmodes.cpp:35
namespace f4m_140a50140 {
extern int DAT_145a62288;
extern unsigned char InspectModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QInspectMode_2_destroy_InspectModeMode();

void* HUDMode_QInspectMode()
{
    if ((DAT_145a62288 & 1) == 0)
    {
        DAT_145a62288 = DAT_145a62288 | 1;
        BSFixedString_ctor(InspectModeMode_f, "InspectMode");
        atexit_f(QInspectMode_2_destroy_InspectModeMode);
    }
    return InspectModeMode_f;
}
}   // namespace f4m_140a50140

// @f4 0x140a50190
// HUDMode::QIronSights   hudmodes.cpp:37
namespace f4m_140a501a0 {
extern int DAT_145a622a8;
extern unsigned char IronSightsMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QIronSights_2_destroy_IronSightsMode();

void* HUDMode_QIronSights()
{
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    return IronSightsMode_f;
}
}   // namespace f4m_140a501a0

// @f4 0x140a501f0
// HUDMode::QLoading   hudmodes.cpp:38
namespace f4m_140a50200 {
extern int DAT_145a622b8;
extern unsigned char LoadingMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLoading_2_destroy_LoadingMode();

void* HUDMode_QLoading()
{
    if ((DAT_145a622b8 & 1) == 0)
    {
        DAT_145a622b8 = DAT_145a622b8 | 1;
        BSFixedString_ctor(LoadingMode_f, "Loading");
        atexit_f(QLoading_2_destroy_LoadingMode);
    }
    return LoadingMode_f;
}
}   // namespace f4m_140a50200

// @f4 0x140a50250
// HUDMode::QLockpickingMode   hudmodes.cpp:39
namespace f4m_140a50260 {
extern int DAT_145a622c8;
extern unsigned char LockpickingModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLockpickingMode_2_destroy_LockpickingModeMode();

void* HUDMode_QLockpickingMode()
{
    if ((DAT_145a622c8 & 1) == 0)
    {
        DAT_145a622c8 = DAT_145a622c8 | 1;
        BSFixedString_ctor(LockpickingModeMode_f, "LockpickingMode");
        atexit_f(QLockpickingMode_2_destroy_LockpickingModeMode);
    }
    return LockpickingModeMode_f;
}
}   // namespace f4m_140a50260

// @f4 0x140a502b0
// HUDMode::QLooksMenu   hudmodes.cpp:40
namespace f4m_140a502c0 {
extern int DAT_145a622d8;
extern unsigned char LooksMenuMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLooksMenu_2_destroy_LooksMenuMode();

void* HUDMode_QLooksMenu()
{
    if ((DAT_145a622d8 & 1) == 0)
    {
        DAT_145a622d8 = DAT_145a622d8 | 1;
        BSFixedString_ctor(LooksMenuMode_f, "LooksMenu");
        atexit_f(QLooksMenu_2_destroy_LooksMenuMode);
    }
    return LooksMenuMode_f;
}
}   // namespace f4m_140a502c0

// @f4 0x140a50310
// HUDMode::QMessageMode   hudmodes.cpp:41
namespace f4m_140a50320 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a622e8;
extern FixedString MessageModeMode_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QMessageMode_2_destroy_MessageModeMode();

// The "MessageMode" name, built on first use and released at exit.
const FixedString* HUDMode_QMessageMode()
{
    if (!(DAT_145a622e8 & 1))
    {
        DAT_145a622e8 |= 1;
        BSFixedString_ctor(&MessageModeMode_f, "MessageMode");
        atexit_f(QMessageMode_2_destroy_MessageModeMode);
    }
    return &MessageModeMode_f;
}
}   // namespace f4m_140a50320

// @f4 0x140a50370
// HUDMode::QMovementDisabled   hudmodes.cpp:42
namespace f4m_140a50380 {
extern int DAT_145a622f8;
extern unsigned char MovementDisabledMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMovementDisabled_2_destroy_MovementDisabledMode();

void* HUDMode_QMovementDisabled()
{
    if ((DAT_145a622f8 & 1) == 0)
    {
        DAT_145a622f8 = DAT_145a622f8 | 1;
        BSFixedString_ctor(MovementDisabledMode_f, "MovementDisabled");
        atexit_f(QMovementDisabled_2_destroy_MovementDisabledMode);
    }
    return MovementDisabledMode_f;
}
}   // namespace f4m_140a50380

// @f4 0x140a503d0
// HUDMode::QNone   hudmodes.cpp:43
namespace f4m_140a503e0 {
extern int DAT_145a62308;
extern unsigned char NoneMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QNone_2_destroy_NoneMode();

void* HUDMode_QNone()
{
    if ((DAT_145a62308 & 1) == 0)
    {
        DAT_145a62308 = DAT_145a62308 | 1;
        BSFixedString_ctor(NoneMode_f, "None");
        atexit_f(QNone_2_destroy_NoneMode);
    }
    return NoneMode_f;
}
}   // namespace f4m_140a503e0

// @f4 0x140a50430
// HUDMode::QPauseMode   hudmodes.cpp:44
namespace f4m_140a50440 {
extern int DAT_145a62318;
extern unsigned char PauseModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPauseMode_2_destroy_PauseModeMode();

void* HUDMode_QPauseMode()
{
    if ((DAT_145a62318 & 1) == 0)
    {
        DAT_145a62318 = DAT_145a62318 | 1;
        BSFixedString_ctor(PauseModeMode_f, "PauseMode");
        atexit_f(QPauseMode_2_destroy_PauseModeMode);
    }
    return PauseModeMode_f;
}
}   // namespace f4m_140a50440

// @f4 0x140a50490
// HUDMode::QPipboy   hudmodes.cpp:45
namespace f4m_140a504a0 {
extern int DAT_145a62328;
extern unsigned char PipboyMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPipboy_2_destroy_PipboyMode();

void* HUDMode_QPipboy()
{
    if ((DAT_145a62328 & 1) == 0)
    {
        DAT_145a62328 = DAT_145a62328 | 1;
        BSFixedString_ctor(PipboyMode_f, "Pipboy");
        atexit_f(QPipboy_2_destroy_PipboyMode);
    }
    return PipboyMode_f;
}
}   // namespace f4m_140a504a0

// @f4 0x140a504f0
// HUDMode::QPowerArmor   hudmodes.cpp:46
namespace f4m_140a50500 {
extern int DAT_145a62338;
extern unsigned char PowerArmorMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPowerArmor_2_destroy_PowerArmorMode();

void* HUDMode_QPowerArmor()
{
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    return PowerArmorMode_f;
}
}   // namespace f4m_140a50500

// @f4 0x140a50550
// HUDMode::QScopeMenu   hudmodes.cpp:47
namespace f4m_140a50560 {
extern int DAT_145a62348;
extern unsigned char ScopeMenuMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QScopeMenu_2_destroy_ScopeMenuMode();

void* HUDMode_QScopeMenu()
{
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    return ScopeMenuMode_f;
}
}   // namespace f4m_140a50560

// @f4 0x140a505b0
// HUDMode::QSitWaitMode   hudmodes.cpp:48
namespace f4m_140a505c0 {
extern int DAT_145a62358;
extern unsigned char SitWaitModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSitWaitMode_2_destroy_SitWaitModeMode();

void* HUDMode_QSitWaitMode()
{
    if ((DAT_145a62358 & 1) == 0)
    {
        DAT_145a62358 = DAT_145a62358 | 1;
        BSFixedString_ctor(SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    return SitWaitModeMode_f;
}
}   // namespace f4m_140a505c0

// @f4 0x140a50610
// HUDMode::QSleepWaitMode   hudmodes.cpp:49
namespace f4m_140a50620 {
extern int DAT_145a62368;
extern unsigned char SleepWaitModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSleepWaitMode_2_destroy_SleepWaitModeMode();

void* HUDMode_QSleepWaitMode()
{
    if ((DAT_145a62368 & 1) == 0)
    {
        DAT_145a62368 = DAT_145a62368 | 1;
        BSFixedString_ctor(SleepWaitModeMode_f, "SleepWaitMode");
        atexit_f(QSleepWaitMode_2_destroy_SleepWaitModeMode);
    }
    return SleepWaitModeMode_f;
}
}   // namespace f4m_140a50620

// @f4 0x140a50670
// HUDMode::QSpecialMode   hudmodes.cpp:50
namespace f4m_140a50680 {
extern int DAT_145a62378;
extern unsigned char SpecialModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSpecialMode_2_destroy_SpecialModeMode();

void* HUDMode_QSpecialMode()
{
    if ((DAT_145a62378 & 1) == 0)
    {
        DAT_145a62378 = DAT_145a62378 | 1;
        BSFixedString_ctor(SpecialModeMode_f, "SpecialMode");
        atexit_f(QSpecialMode_2_destroy_SpecialModeMode);
    }
    return SpecialModeMode_f;
}
}   // namespace f4m_140a50680

// @f4 0x140a506d0
// HUDMode::QTerminalMode   hudmodes.cpp:51
namespace f4m_140a506e0 {
extern int DAT_145a62388;
extern unsigned char TerminalModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTerminalMode_2_destroy_TerminalModeMode();

void* HUDMode_QTerminalMode()
{
    if ((DAT_145a62388 & 1) == 0)
    {
        DAT_145a62388 = DAT_145a62388 | 1;
        BSFixedString_ctor(TerminalModeMode_f, "TerminalMode");
        atexit_f(QTerminalMode_2_destroy_TerminalModeMode);
    }
    return TerminalModeMode_f;
}
}   // namespace f4m_140a506e0

// @f4 0x140a50730
// HUDMode::QVATS   hudmodes.cpp:52
namespace f4m_140a50740 {
extern int DAT_145a62398;
extern unsigned char VATSMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVATS_2_destroy_VATSMode();

void* HUDMode_QVATS()
{
    if ((DAT_145a62398 & 1) == 0)
    {
        DAT_145a62398 = DAT_145a62398 | 1;
        BSFixedString_ctor(VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    return VATSMode_f;
}
}   // namespace f4m_140a50740

// @f4 0x140a50790
// HUDMode::QVATSPlayback   hudmodes.cpp:53
namespace f4m_140a507a0 {
extern int DAT_145a623a8;
extern unsigned char VATSPlaybackMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVATSPlayback_2_destroy_VATSPlaybackMode();

void* HUDMode_QVATSPlayback()
{
    if ((DAT_145a623a8 & 1) == 0)
    {
        DAT_145a623a8 = DAT_145a623a8 | 1;
        BSFixedString_ctor(VATSPlaybackMode_f, "VATSPlayback");
        atexit_f(QVATSPlayback_2_destroy_VATSPlaybackMode);
    }
    return VATSPlaybackMode_f;
}
}   // namespace f4m_140a507a0

// @f4 0x140a507f0
// HUDMode::QVertibirdMode   hudmodes.cpp:54
namespace f4m_140a50800 {
extern int DAT_145a623b8;
extern unsigned char VertibirdModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVertibirdMode_2_destroy_VertibirdModeMode();

void* HUDMode_QVertibirdMode()
{
    if ((DAT_145a623b8 & 1) == 0)
    {
        DAT_145a623b8 = DAT_145a623b8 | 1;
        BSFixedString_ctor(VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    return VertibirdModeMode_f;
}
}   // namespace f4m_140a50800

// @f4 0x140a50850
// HUDMode::QWorkshopMode   hudmodes.cpp:55
namespace f4m_140a50860 {
extern int DAT_145a623c8;
extern unsigned char WorkshopModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QWorkshopMode_2_destroy_WorkshopModeMode();

void* HUDMode_QWorkshopMode()
{
    if ((DAT_145a623c8 & 1) == 0)
    {
        DAT_145a623c8 = DAT_145a623c8 | 1;
        BSFixedString_ctor(WorkshopModeMode_f, "WorkshopMode");
        atexit_f(QWorkshopMode_2_destroy_WorkshopModeMode);
    }
    return WorkshopModeMode_f;
}
}   // namespace f4m_140a50860

// @f4 0x140a508b0
// HUDMode::QWorkshopCaravanMode   hudmodes.cpp:56
namespace f4m_140a508c0 {
extern int DAT_145a623d8;
extern unsigned char WorkshopCaravanModeMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QWorkshopCaravanMode_2_destroy_WorkshopCaravanModeMode();

void* HUDMode_QWorkshopCaravanMode()
{
    if ((DAT_145a623d8 & 1) == 0)
    {
        DAT_145a623d8 = DAT_145a623d8 | 1;
        BSFixedString_ctor(WorkshopCaravanModeMode_f, "WorkshopCaravanMode");
        atexit_f(QWorkshopCaravanMode_2_destroy_WorkshopCaravanModeMode);
    }
    return WorkshopCaravanModeMode_f;
}
}   // namespace f4m_140a508c0

// @f4 0x140a50910
// HUDMode::QEndingVideo   hudmodes.cpp:57
namespace f4m_140a50920 {
extern int DAT_145a623e8;
extern unsigned char EndingVideoMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QEndingVideo_2_destroy_EndingVideoMode();

void* HUDMode_QEndingVideo()
{
    if ((DAT_145a623e8 & 1) == 0)
    {
        DAT_145a623e8 = DAT_145a623e8 | 1;
        BSFixedString_ctor(EndingVideoMode_f, "EndingVideo");
        atexit_f(QEndingVideo_2_destroy_EndingVideoMode);
    }
    return EndingVideoMode_f;
}
}   // namespace f4m_140a50920

// @f4 0x140a50970
// HUDMode::QInvalid   hudmodes.cpp:58
namespace f4m_140a50980 {
extern int DAT_145a623f8;
extern unsigned char InvalidMode_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QInvalid_2_destroy_InvalidMode_2();

void* HUDMode_QInvalid()
{
    if ((DAT_145a623f8 & 1) == 0)
    {
        DAT_145a623f8 = DAT_145a623f8 | 1;
        BSFixedString_ctor(InvalidMode_f, "Invalid");
        atexit_f(QInvalid_2_destroy_InvalidMode_2);
    }
    return InvalidMode_f;
}
}   // namespace f4m_140a50980

// @f4 0x140a509e0
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::BSTArray<HUDModeType,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140a509f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140a509f0

// @f4 0x140a50a40
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::BSTArray<HUDModeType,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a50a50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a50a50

// @f4 0x140a50a70
// HUDModeType::HUDModeType   hudmodes.h:33
namespace f4m_140a50a80 {
void BSFixedString_ctor_2(void* apThis);

void* HUDModeType_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140a50a80

// @f4 0x140a50a90
// HUDModeType::HUDModeType   hudmodes.h:32
namespace f4m_140a50aa0 {
void BSFixedString_ctor(void*);

void* HUDModeType_ctor_2(void* apArg1)
{
    BSFixedString_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_140a50aa0

// @f4 0x140a50b30
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a50b40 {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HUDModeTypeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(HUDModeType) */);
}
}   // namespace f4m_140a50b40

// @f4 0x140a50b80
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a50b90 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140a50b90

// @f4 0x140a50bd0
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140a50be0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace f4m_140a50be0

// @f4 0x142a7b0a0
// `anonymous namespace'::`dynamic initializer for 'pActivatePromptModesA''   hudmodes.cpp:169
namespace f4m_142a7b0b0 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pActivatePromptModesA();
extern FixedString pActivatePromptModesA_f[10];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString CharGen_InitMode_f;
extern unsigned DAT_145a62208;
extern void QCharGen_Init_2_destroy_CharGen_InitMode();

extern FixedString CharGen_WalkingToVaultMode_f;
extern unsigned DAT_145a62218;
extern void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();

extern FixedString InsideMemoryMode_f;
extern unsigned DAT_145a62298;
extern void QInsideMemory_2_destroy_InsideMemoryMode();

void init_pActivatePromptModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[4], &PowerArmorMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[5], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[6], &ScopeMenuMode_f);

    if (!(DAT_145a62208 & 1)) {
        DAT_145a62208 |= 1;
        BSFixedString_ctor(&CharGen_InitMode_f, "CharGen_Init");
        atexit_f(QCharGen_Init_2_destroy_CharGen_InitMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[7], &CharGen_InitMode_f);

    if (!(DAT_145a62218 & 1)) {
        DAT_145a62218 |= 1;
        BSFixedString_ctor(&CharGen_WalkingToVaultMode_f, "CharGen_WalkingToVault");
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[8], &CharGen_WalkingToVaultMode_f);

    if (!(DAT_145a62298 & 1)) {
        DAT_145a62298 |= 1;
        BSFixedString_ctor(&InsideMemoryMode_f, "InsideMemory");
        atexit_f(QInsideMemory_2_destroy_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pActivatePromptModesA_f[9], &InsideMemoryMode_f);

    atexit_f(destroy_pActivatePromptModesA);
}
}   // namespace f4m_142a7b0b0

// @f4 0x142a7b370
// `anonymous namespace'::`dynamic initializer for 'pActiveEffectsWidgetModesA''   hudmodes.cpp:303
namespace f4m_142a7b380 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pActiveEffectsWidgetModesA();
extern FixedString pActiveEffectsWidgetModesA_f[9];

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

void init_pActiveEffectsWidgetModesA()
{
    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[0], &ActivateTypeModeMode_f);

    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[1], &AllMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[2], &DialogueModeMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[3], &IronSightsMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[4], &PowerArmorMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[5], &ScopeMenuMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[6], &SitWaitModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[7], &VATSMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pActiveEffectsWidgetModesA_f[8], &VertibirdModeMode_f);

    atexit_f(destroy_pActiveEffectsWidgetModesA);
}
}   // namespace f4m_142a7b380

// @f4 0x142a7b600
// `anonymous namespace'::`dynamic initializer for 'pAmmoTextModesA''   hudmodes.cpp:316
namespace f4m_142a7b610 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pAmmoTextModesA();
extern FixedString pAmmoTextModesA_f[8];

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

void init_pAmmoTextModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[5], &VATSMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pAmmoTextModesA_f[7], &ScopeMenuMode_f);

    atexit_f(destroy_pAmmoTextModesA);
}
}   // namespace f4m_142a7b610

// @f4 0x142a7b840
// `anonymous namespace'::`dynamic initializer for 'pCompassModesA''   hudmodes.cpp:210
namespace f4m_142a7b850 {
// Callees
void __fastcall BSFixedString_ctor(void* dst, const char* text);  // BSFixedString ctor from const char*
void __fastcall BSFixedString_ctor_2(void* dst, const void* src);   // BSFixedString copy ctor
void __fastcall atexit_f(void* func);                   // atexit

// Mode name literals
extern const char DAT_142d16da4[];  // "All"
extern const char DAT_142d16d90[];  // "ActivateTypeMode"
extern const char DAT_142d16e60[];  // "IronSights"
extern const char DAT_142d16dd8[];  // "CharGen_WalkingToVault"

// Mode string storage and its once-only guard
extern unsigned char AllMode_f[];
extern unsigned DAT_145a621d8;
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned DAT_145a621c8;
extern unsigned char IronSightsMode_f[];
extern unsigned DAT_145a622a8;
extern unsigned char CharGen_WalkingToVaultMode_f[];
extern unsigned DAT_145a62218;

// Entries of the mode table this initializer fills
extern unsigned char pCompassModesA_f[];
extern unsigned char DAT_145a627a8[];
extern unsigned char DAT_145a627b0[];
extern unsigned char DAT_145a627b8[];

// Per-mode destructors registered with atexit, and the table's own destructor
extern void QAll_2_destroy_AllMode_2(void);
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode(void);
extern void QIronSights_2_destroy_IronSightsMode(void);
extern void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode(void);
extern void destroy_pCompassModesA(void);

// Dynamic initializer for the compass HUD mode table (pCompassModesA).  // src: PDB 1.10.155
void __fastcall init_pCompassModesA(void)
{
    // All
    if ((DAT_145a621d8 & 1) == 0) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(AllMode_f, DAT_142d16da4);
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pCompassModesA_f, AllMode_f);

    // ActivateTypeMode
    if ((DAT_145a621c8 & 1) == 0) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, DAT_142d16d90);
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a627a8, ActivateTypeModeMode_f);

    // IronSights
    if ((DAT_145a622a8 & 1) == 0) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(IronSightsMode_f, DAT_142d16e60);
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a627b0, IronSightsMode_f);

    // CharGen_WalkingToVault
    if ((DAT_145a62218 & 1) == 0) {
        DAT_145a62218 |= 1;
        BSFixedString_ctor(CharGen_WalkingToVaultMode_f, DAT_142d16dd8);
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(DAT_145a627b8, CharGen_WalkingToVaultMode_f);

    // Register the table's destructor; the epilogue folds into this tail call.
    atexit_f(destroy_pCompassModesA);
}
}   // namespace f4m_142a7b850

// @f4 0x142a7b970
// `anonymous namespace'::`dynamic initializer for 'pCritMeterModesA''   hudmodes.cpp:423
namespace f4m_142a7b980 {
// Static initializer: sets the three camera state names ("All", "VATS", "VATSPlayback") from their lazily created
// constant strings, then registers the names' exit-time teardown.

struct BSFixedString
{
	void BSFixedString_ctor(const char* a_text);             // construct from text
	void BSFixedString_ctor_2(const BSFixedString& a_other);   // assign

	void* data;  // 00
};

int atexit_f(void (*a_func)());

extern uint32_t DAT_145a621d8;
extern BSFixedString AllMode_f;
void QAll_2_destroy_AllMode_2();
extern uint32_t DAT_145a62398;
extern BSFixedString VATSMode_f;
void QVATS_2_destroy_VATSMode();
extern uint32_t DAT_145a623a8;
extern BSFixedString VATSPlaybackMode_f;
void QVATSPlayback_2_destroy_VATSPlaybackMode();

extern BSFixedString pCritMeterModesA_f;
extern BSFixedString DAT_145a626f0;
extern BSFixedString DAT_145a626f8;
void destroy_pCritMeterModesA();

void init_pCritMeterModesA()
{
	uint32_t guard = DAT_145a621d8;
	if (!(guard & 1)) {
		DAT_145a621d8 = guard | 1;
		AllMode_f.BSFixedString_ctor("All");
		atexit_f(QAll_2_destroy_AllMode_2);
	}
	pCritMeterModesA_f.BSFixedString_ctor_2(AllMode_f);

	guard = DAT_145a62398;
	if (!(guard & 1)) {
		DAT_145a62398 = guard | 1;
		VATSMode_f.BSFixedString_ctor("VATS");
		atexit_f(QVATS_2_destroy_VATSMode);
	}
	DAT_145a626f0.BSFixedString_ctor_2(VATSMode_f);

	guard = DAT_145a623a8;
	if (!(guard & 1)) {
		DAT_145a623a8 = guard | 1;
		VATSPlaybackMode_f.BSFixedString_ctor("VATSPlayback");
		atexit_f(QVATSPlayback_2_destroy_VATSPlaybackMode);
	}
	DAT_145a626f8.BSFixedString_ctor_2(VATSPlaybackMode_f);

	atexit_f(destroy_pCritMeterModesA);
}
}   // namespace f4m_142a7b980

// @f4 0x142a7ba60
// `anonymous namespace'::`dynamic initializer for 'pCrosshairModesA''   hudmodes.cpp:111
namespace f4m_142a7ba70 {
// Forward declarations for callees
void __fastcall BSFixedString_ctor(void* dst, const char* src);  // BSFixedString ctor from const char*
void __fastcall BSFixedString_ctor_2(void* dst, const void* src);  // BSFixedString copy ctor
void __fastcall atexit_f(void* func);  // atexit wrapper

// String literals
extern const char DAT_142d16d90[];  // "ActivateTypeMode"
extern const char DAT_142d16da4[];  // "All"
extern const char DAT_142d16dc8[];  // "CharGen_Init"
extern const char DAT_142d16dd8[];  // "CharGen_WalkingToVault"
extern const char DAT_142d16e50[];  // "InsideMemory"
extern const char DAT_142d16e60[];  // "IronSights"
extern const char DAT_142d16ed8[];  // "PowerArmor"
extern const char DAT_142d16ef8[];  // "SitWaitMode"
extern const char DAT_142d16f50[];  // "VertibirdMode"
extern const char DAT_142d16f60[];  // "WorkshopMode"

// Guard flags
extern unsigned DAT_145a621c8;
extern unsigned DAT_145a621d8;
extern unsigned DAT_145a62208;
extern unsigned DAT_145a62218;
extern unsigned DAT_145a62298;
extern unsigned DAT_145a622a8;
extern unsigned DAT_145a62338;
extern unsigned DAT_145a62358;
extern unsigned DAT_145a623b8;
extern unsigned DAT_145a623c8;

// Local BSFixedString buffers (8 bytes each)
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned char AllMode_f[];
extern unsigned char CharGen_InitMode_f[];
extern unsigned char CharGen_WalkingToVaultMode_f[];
extern unsigned char InsideMemoryMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char SitWaitModeMode_f[];
extern unsigned char VertibirdModeMode_f[];
extern unsigned char WorkshopModeMode_f[];

// Target array entries (pCrosshairModesA)
extern unsigned char pCrosshairModesA_f[];
extern unsigned char DAT_145a62548[];
extern unsigned char DAT_145a62550[];
extern unsigned char DAT_145a62558[];
extern unsigned char DAT_145a62560[];
extern unsigned char DAT_145a62568[];
extern unsigned char DAT_145a62570[];
extern unsigned char DAT_145a62578[];
extern unsigned char DAT_145a62580[];
extern unsigned char DAT_145a62588[];

// Destructor functions
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode(void);
extern void QAll_2_destroy_AllMode_2(void);
extern void QCharGen_Init_2_destroy_CharGen_InitMode(void);
extern void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode(void);
extern void QInsideMemory_2_destroy_InsideMemoryMode(void);
extern void QIronSights_2_destroy_IronSightsMode(void);
extern void QPowerArmor_2_destroy_PowerArmorMode(void);
extern void QSitWaitMode_2_destroy_SitWaitModeMode(void);
extern void QVertibirdMode_2_destroy_VertibirdModeMode(void);
extern void QWorkshopMode_2_destroy_WorkshopModeMode(void);
extern void destroy_pCrosshairModesA(void);

void __fastcall init_pCrosshairModesA(void)
{
    // All
    if ((DAT_145a621d8 & 1) == 0) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(AllMode_f, DAT_142d16da4);
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pCrosshairModesA_f, AllMode_f);

    // ActivateTypeMode
    if ((DAT_145a621c8 & 1) == 0) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, DAT_142d16d90);
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62548, ActivateTypeModeMode_f);

    // SitWaitMode
    if ((DAT_145a62358 & 1) == 0) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(SitWaitModeMode_f, DAT_142d16ef8);
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62550, SitWaitModeMode_f);

    // VertibirdMode
    if ((DAT_145a623b8 & 1) == 0) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(VertibirdModeMode_f, DAT_142d16f50);
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62558, VertibirdModeMode_f);

    // IronSights
    if ((DAT_145a622a8 & 1) == 0) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(IronSightsMode_f, DAT_142d16e60);
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62560, IronSightsMode_f);

    // PowerArmor
    if ((DAT_145a62338 & 1) == 0) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(PowerArmorMode_f, DAT_142d16ed8);
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a62568, PowerArmorMode_f);

    // WorkshopMode
    if ((DAT_145a623c8 & 1) == 0) {
        DAT_145a623c8 |= 1;
        BSFixedString_ctor(WorkshopModeMode_f, DAT_142d16f60);
        atexit_f(QWorkshopMode_2_destroy_WorkshopModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62570, WorkshopModeMode_f);

    // CharGen_Init
    if ((DAT_145a62208 & 1) == 0) {
        DAT_145a62208 |= 1;
        BSFixedString_ctor(CharGen_InitMode_f, DAT_142d16dc8);
        atexit_f(QCharGen_Init_2_destroy_CharGen_InitMode);
    }
    BSFixedString_ctor_2(DAT_145a62578, CharGen_InitMode_f);

    // CharGen_WalkingToVault
    if ((DAT_145a62218 & 1) == 0) {
        DAT_145a62218 |= 1;
        BSFixedString_ctor(CharGen_WalkingToVaultMode_f, DAT_142d16dd8);
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(DAT_145a62580, CharGen_WalkingToVaultMode_f);

    // InsideMemory
    if ((DAT_145a62298 & 1) == 0) {
        DAT_145a62298 |= 1;
        BSFixedString_ctor(InsideMemoryMode_f, DAT_142d16e50);
        atexit_f(QInsideMemory_2_destroy_InsideMemoryMode);
    }
    BSFixedString_ctor_2(DAT_145a62588, InsideMemoryMode_f);

    // Register atexit for the array itself (tail call)
    atexit_f(destroy_pCrosshairModesA);
}
}   // namespace f4m_142a7ba70

// @f4 0x142a7bd30
// `anonymous namespace'::`dynamic initializer for 'pDefaultModesA''   hudmodes.cpp:66
namespace f4m_142a7bd40 {
extern int DAT_145a621d8;
extern unsigned char AllMode_f[];
extern unsigned char pDefaultModesA_f[];
void BSFixedString_ctor(void*, const char*);
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void QAll_2_destroy_AllMode_2();
void destroy_pDefaultModesA();

void init_pDefaultModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pDefaultModesA_f, AllMode_f);
    atexit_f(destroy_pDefaultModesA);
}
}   // namespace f4m_142a7bd40

// @f4 0x142a7bd90
// `anonymous namespace'::`dynamic initializer for 'pDirectionalHitIndicatorsModesA''   hudmodes.cpp:439
namespace f4m_142a7bda0 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned char AllMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char pDirectionalHitIndicatorsModesA_f[];
extern unsigned char DAT_145a62a50[];
extern unsigned char DAT_145a62a58[];
extern unsigned char DAT_145a62a60[];
extern unsigned char DAT_145a62a68[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QIronSights_2_destroy_IronSightsMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void destroy_pDirectionalHitIndicatorsModesA();

void init_pDirectionalHitIndicatorsModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pDirectionalHitIndicatorsModesA_f, AllMode_f);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62a50, ActivateTypeModeMode_f);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a62a58, PowerArmorMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62a60, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a62a68, ScopeMenuMode_f);
    atexit_f(destroy_pDirectionalHitIndicatorsModesA);
}
}   // namespace f4m_142a7bda0

// @f4 0x142a7bf00
// `anonymous namespace'::`dynamic initializer for 'pEnemyHealthMeterModesA''   hudmodes.cpp:97
namespace f4m_142a7bf10 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pEnemyHealthMeterModesA();

extern FixedString pEnemyHealthMeterModesA_f[10];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VATSPlaybackMode_f;
extern unsigned DAT_145a623a8;
extern void QVATSPlayback_2_destroy_VATSPlaybackMode();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

void init_pEnemyHealthMeterModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[5], &VATSMode_f);

    if (!(DAT_145a623a8 & 1)) {
        DAT_145a623a8 |= 1;
        BSFixedString_ctor(&VATSPlaybackMode_f, "VATSPlayback");
        atexit_f(QVATSPlayback_2_destroy_VATSPlaybackMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[6], &VATSPlaybackMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[7], &PowerArmorMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[8], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pEnemyHealthMeterModesA_f[9], &ScopeMenuMode_f);

    atexit_f(destroy_pEnemyHealthMeterModesA);
}
}   // namespace f4m_142a7bf10

// @f4 0x142a7c1d0
// `anonymous namespace'::`dynamic initializer for 'pExperienceMeterModesA''   hudmodes.cpp:405
namespace f4m_142a7c1e0 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pExperienceMeterModesA();

extern FixedString pExperienceMeterModesA_f[14];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VATSPlaybackMode_f;
extern unsigned DAT_145a623a8;
extern void QVATSPlayback_2_destroy_VATSPlaybackMode();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString DialogueCameraModeMode_f;
extern unsigned DAT_145a62238;
extern void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();

extern FixedString TerminalModeMode_f;
extern unsigned DAT_145a62388;
extern void QTerminalMode_2_destroy_TerminalModeMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString InspectModeMode_f;
extern unsigned DAT_145a62288;
extern void QInspectMode_2_destroy_InspectModeMode();

extern FixedString WorkshopModeMode_f;
extern unsigned DAT_145a623c8;
extern void QWorkshopMode_2_destroy_WorkshopModeMode();

void init_pExperienceMeterModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[0], &AllMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[1], &VATSMode_f);

    if (!(DAT_145a623a8 & 1)) {
        DAT_145a623a8 |= 1;
        BSFixedString_ctor(&VATSPlaybackMode_f, "VATSPlayback");
        atexit_f(QVATSPlayback_2_destroy_VATSPlaybackMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[2], &VATSPlaybackMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[3], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[4], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[5], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[6], &DialogueModeMode_f);

    if (!(DAT_145a62238 & 1)) {
        DAT_145a62238 |= 1;
        BSFixedString_ctor(&DialogueCameraModeMode_f, "DialogueCameraMode");
        atexit_f(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[7], &DialogueCameraModeMode_f);

    if (!(DAT_145a62388 & 1)) {
        DAT_145a62388 |= 1;
        BSFixedString_ctor(&TerminalModeMode_f, "TerminalMode");
        atexit_f(QTerminalMode_2_destroy_TerminalModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[8], &TerminalModeMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[9], &PowerArmorMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[10], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[11], &ScopeMenuMode_f);

    if (!(DAT_145a62288 & 1)) {
        DAT_145a62288 |= 1;
        BSFixedString_ctor(&InspectModeMode_f, "InspectMode");
        atexit_f(QInspectMode_2_destroy_InspectModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[12], &InspectModeMode_f);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        BSFixedString_ctor(&WorkshopModeMode_f, "WorkshopMode");
        atexit_f(QWorkshopMode_2_destroy_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pExperienceMeterModesA_f[13], &WorkshopModeMode_f);

    atexit_f(destroy_pExperienceMeterModesA);
}
}   // namespace f4m_142a7c1e0

// @f4 0x142a7c5b0
// `anonymous namespace'::`dynamic initializer for 'pExplosiveAmmoTextModesA''   hudmodes.cpp:328
namespace f4m_142a7c5c0 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pExplosiveAmmoTextModesA();
extern FixedString pExplosiveAmmoTextModesA_f[9];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

void init_pExplosiveAmmoTextModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[5], &VATSMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[7], &ScopeMenuMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pExplosiveAmmoTextModesA_f[8], &PowerArmorMode_f);

    atexit_f(destroy_pExplosiveAmmoTextModesA);
}
}   // namespace f4m_142a7c5c0

// @f4 0x142a7c840
// `anonymous namespace'::`dynamic initializer for 'pExplosiveIndicatorsModesA''   hudmodes.cpp:430
namespace f4m_142a7c850 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned char AllMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char pExplosiveIndicatorsModesA_f[];
extern unsigned char DAT_145a629a0[];
extern unsigned char DAT_145a629a8[];
extern unsigned char DAT_145a629b0[];
extern unsigned char DAT_145a629b8[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QIronSights_2_destroy_IronSightsMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void destroy_pExplosiveIndicatorsModesA();

void init_pExplosiveIndicatorsModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pExplosiveIndicatorsModesA_f, AllMode_f);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a629a0, ActivateTypeModeMode_f);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a629a8, PowerArmorMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a629b0, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a629b8, ScopeMenuMode_f);
    atexit_f(destroy_pExplosiveIndicatorsModesA);
}
}   // namespace f4m_142a7c850

// @f4 0x142a7c9b0
// `anonymous namespace'::`dynamic initializer for 'pFQMModesA''   hudmodes.cpp:218
namespace f4m_142a7c9c0 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pFQMModesA();
extern FixedString pFQMModesA_f[10];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString CharGen_WalkingToVaultMode_f;
extern unsigned DAT_145a62218;
extern void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();

extern FixedString InsideMemoryMode_f;
extern unsigned DAT_145a62298;
extern void QInsideMemory_2_destroy_InsideMemoryMode();

extern FixedString WorkshopModeMode_f;
extern unsigned DAT_145a623c8;
extern void QWorkshopMode_2_destroy_WorkshopModeMode();

void init_pFQMModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[4], &PowerArmorMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[5], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[6], &ScopeMenuMode_f);

    if (!(DAT_145a62218 & 1)) {
        DAT_145a62218 |= 1;
        BSFixedString_ctor(&CharGen_WalkingToVaultMode_f, "CharGen_WalkingToVault");
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[7], &CharGen_WalkingToVaultMode_f);

    if (!(DAT_145a62298 & 1)) {
        DAT_145a62298 |= 1;
        BSFixedString_ctor(&InsideMemoryMode_f, "InsideMemory");
        atexit_f(QInsideMemory_2_destroy_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[8], &InsideMemoryMode_f);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        BSFixedString_ctor(&WorkshopModeMode_f, "WorkshopMode");
        atexit_f(QWorkshopMode_2_destroy_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pFQMModesA_f[9], &WorkshopModeMode_f);

    atexit_f(destroy_pFQMModesA);
}
}   // namespace f4m_142a7c9c0

// @f4 0x142a7cc80
// `anonymous namespace'::`dynamic initializer for 'pFlashLightWidgetModesA''   hudmodes.cpp:341
namespace f4m_142a7cc90 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pFlashLightWidgetModesA();
extern FixedString pFlashLightWidgetModesA_f[8];

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

void init_pFlashLightWidgetModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[5], &VATSMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pFlashLightWidgetModesA_f[7], &ScopeMenuMode_f);

    atexit_f(destroy_pFlashLightWidgetModesA);
}
}   // namespace f4m_142a7cc90

// @f4 0x142a7cec0
// `anonymous namespace'::`dynamic initializer for 'pHealthMeterModesA''   hudmodes.cpp:84
namespace f4m_142a7ced0 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pHealthMeterModesA();
extern FixedString pHealthMeterModesA_f[8];

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

void init_pHealthMeterModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[5], &VATSMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pHealthMeterModesA_f[7], &ScopeMenuMode_f);

    atexit_f(destroy_pHealthMeterModesA);
}
}   // namespace f4m_142a7ced0

// @f4 0x142a7d100
// `anonymous namespace'::`dynamic initializer for 'pHitIndicatorModesA''   hudmodes.cpp:193
namespace f4m_142a7d110 {
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char AllMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char pHitIndicatorModesA_f[];
extern unsigned char DAT_145a62788[];
extern unsigned char DAT_145a62790[];
extern unsigned char DAT_145a62798[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QAll_2_destroy_AllMode_2();
void QIronSights_2_destroy_IronSightsMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void destroy_pHitIndicatorModesA();

void init_pHitIndicatorModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pHitIndicatorModesA_f, AllMode_f);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a62788, PowerArmorMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62790, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a62798, ScopeMenuMode_f);
    atexit_f(destroy_pHitIndicatorModesA);
}
}   // namespace f4m_142a7d110

// @f4 0x142a7d230
// `anonymous namespace'::`dynamic initializer for 'pItemInfoListModesA''   hudmodes.cpp:183
namespace f4m_142a7d240 {
extern int DAT_145a621d8;
extern int DAT_145a62238;
extern int DAT_145a62248;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char AllMode_f[];
extern unsigned char DialogueCameraModeMode_f[];
extern unsigned char DialogueModeMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char pItemInfoListModesA_f[];
extern unsigned char DAT_145a62758[];
extern unsigned char DAT_145a62760[];
extern unsigned char DAT_145a62768[];
extern unsigned char DAT_145a62770[];
extern unsigned char DAT_145a62778[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QAll_2_destroy_AllMode_2();
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
void QDialogueMode_2_destroy_DialogueModeMode();
void QIronSights_2_destroy_IronSightsMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void destroy_pItemInfoListModesA();

void init_pItemInfoListModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pItemInfoListModesA_f, AllMode_f);
    if ((DAT_145a62248 & 1) == 0)
    {
        DAT_145a62248 = DAT_145a62248 | 1;
        BSFixedString_ctor(DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62758, DialogueModeMode_f);
    if ((DAT_145a62238 & 1) == 0)
    {
        DAT_145a62238 = DAT_145a62238 | 1;
        BSFixedString_ctor(DialogueCameraModeMode_f, "DialogueCameraMode");
        atexit_f(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62760, DialogueCameraModeMode_f);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a62768, PowerArmorMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62770, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a62778, ScopeMenuMode_f);
    atexit_f(destroy_pItemInfoListModesA);
}
}   // namespace f4m_142a7d240

// @f4 0x142a7d3f0
// `anonymous namespace'::`dynamic initializer for 'pLocationTextModesA''   hudmodes.cpp:281
namespace f4m_142a7d400 {
class BSFixedString;

void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*func)());

extern uint32_t DAT_145a621d8;
extern BSFixedString AllMode_f;
void QAll_2_destroy_AllMode_2();
extern BSFixedString pLocationTextModesA_f;
extern uint32_t DAT_145a621c8;
extern BSFixedString ActivateTypeModeMode_f;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
extern BSFixedString DAT_145a62480;
extern uint32_t DAT_145a62358;
extern BSFixedString SitWaitModeMode_f;
void QSitWaitMode_2_destroy_SitWaitModeMode();
extern BSFixedString DAT_145a62488;
extern uint32_t DAT_145a623b8;
extern BSFixedString VertibirdModeMode_f;
void QVertibirdMode_2_destroy_VertibirdModeMode();
extern BSFixedString DAT_145a62490;
extern uint32_t DAT_145a62248;
extern BSFixedString DialogueModeMode_f;
void QDialogueMode_2_destroy_DialogueModeMode();
extern BSFixedString DAT_145a62498;
extern uint32_t DAT_145a62238;
extern BSFixedString DialogueCameraModeMode_f;
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
extern BSFixedString DAT_145a624a0;
extern uint32_t DAT_145a62338;
extern BSFixedString PowerArmorMode_f;
void QPowerArmor_2_destroy_PowerArmorMode();
extern BSFixedString DAT_145a624a8;
void destroy_pLocationTextModesA();

// Copies seven guarded static mode-name strings (each created on first use) into this unit's strings and registers
// their cleanup.
void init_pLocationTextModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pLocationTextModesA_f, &AllMode_f);
    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&DAT_145a62480, &ActivateTypeModeMode_f);
    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&DAT_145a62488, &SitWaitModeMode_f);
    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&DAT_145a62490, &VertibirdModeMode_f);
    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&DAT_145a62498, &DialogueModeMode_f);
    if (!(DAT_145a62238 & 1)) {
        DAT_145a62238 |= 1;
        BSFixedString_ctor(&DialogueCameraModeMode_f, "DialogueCameraMode");
        atexit_f(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&DAT_145a624a0, &DialogueCameraModeMode_f);
    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&DAT_145a624a8, &PowerArmorMode_f);
    atexit_f(destroy_pLocationTextModesA);
}
}   // namespace f4m_142a7d400

// @f4 0x142a7d5f0
// `anonymous namespace'::`dynamic initializer for 'pMessagesModesA''   hudmodes.cpp:125
namespace f4m_142a7d600 {
// Builds a table of interface mode names (VATS, VATSPlayback, ActivateTypeMode, ...): each name is a function-local static
// string (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

// A pooled, reference-counted string handle.
struct BSFixedString;

extern const char DAT_142d16da4[];
extern BSFixedString AllMode_f;
extern uint32_t DAT_145a621d8;
void QAll_2_destroy_AllMode_2();
extern BSFixedString VATSMode_f;
extern uint32_t DAT_145a62398;
void QVATS_2_destroy_VATSMode();
extern BSFixedString VATSPlaybackMode_f;
extern uint32_t DAT_145a623a8;
void QVATSPlayback_2_destroy_VATSPlaybackMode();
extern BSFixedString ActivateTypeModeMode_f;
extern uint32_t DAT_145a621c8;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
extern BSFixedString SitWaitModeMode_f;
extern uint32_t DAT_145a62358;
void QSitWaitMode_2_destroy_SitWaitModeMode();
extern BSFixedString VertibirdModeMode_f;
extern uint32_t DAT_145a623b8;
void QVertibirdMode_2_destroy_VertibirdModeMode();
extern BSFixedString DialogueModeMode_f;
extern uint32_t DAT_145a62248;
void QDialogueMode_2_destroy_DialogueModeMode();
extern BSFixedString DialogueCameraModeMode_f;
extern uint32_t DAT_145a62238;
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
extern BSFixedString HolotapeMode_f;
extern uint32_t DAT_145a62278;
void QHolotape_2_destroy_HolotapeMode();
extern BSFixedString PipboyMode_f;
extern uint32_t DAT_145a62328;
void QPipboy_2_destroy_PipboyMode();
extern BSFixedString TerminalModeMode_f;
extern uint32_t DAT_145a62388;
void QTerminalMode_2_destroy_TerminalModeMode();
extern BSFixedString PowerArmorMode_f;
extern uint32_t DAT_145a62338;
void QPowerArmor_2_destroy_PowerArmorMode();
extern BSFixedString IronSightsMode_f;
extern uint32_t DAT_145a622a8;
void QIronSights_2_destroy_IronSightsMode();
extern BSFixedString ScopeMenuMode_f;
extern uint32_t DAT_145a62348;
void QScopeMenu_2_destroy_ScopeMenuMode();
extern BSFixedString WorkshopModeMode_f;
extern uint32_t DAT_145a623c8;
void QWorkshopMode_2_destroy_WorkshopModeMode();
extern BSFixedString InspectModeMode_f;
extern uint32_t DAT_145a62288;
void QInspectMode_2_destroy_InspectModeMode();
extern BSFixedString ContainerModeMode_f;
extern uint32_t DAT_145a62228;
void QContainerMode_2_destroy_ContainerModeMode();
extern BSFixedString CharGen_InitMode_f;
extern uint32_t DAT_145a62208;
void QCharGen_Init_2_destroy_CharGen_InitMode();
extern BSFixedString CharGen_WalkingToVaultMode_f;
extern uint32_t DAT_145a62218;
void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();
extern BSFixedString pMessagesModesA_f;
extern BSFixedString DAT_145a62598;
extern BSFixedString DAT_145a625a0;
extern BSFixedString DAT_145a625a8;
extern BSFixedString DAT_145a625b0;
extern BSFixedString DAT_145a625b8;
extern BSFixedString DAT_145a625c0;
extern BSFixedString DAT_145a625c8;
extern BSFixedString DAT_145a625d0;
extern BSFixedString DAT_145a625d8;
extern BSFixedString DAT_145a625e0;
extern BSFixedString DAT_145a625e8;
extern BSFixedString DAT_145a625f0;
extern BSFixedString DAT_145a625f8;
extern BSFixedString DAT_145a62600;
extern BSFixedString DAT_145a62608;
extern BSFixedString DAT_145a62610;
extern BSFixedString DAT_145a62618;
extern BSFixedString DAT_145a62620;
extern BSFixedString DAT_145a62628;
extern BSFixedString DAT_145a62630;

BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*function)());
void destroy_pMessagesModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor(&name, text);
        atexit_f(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pMessagesModesA()
{
    InstallName(pMessagesModesA_f, AllMode_f, DAT_145a621d8, DAT_142d16da4, QAll_2_destroy_AllMode_2);
    InstallName(DAT_145a62598, VATSMode_f, DAT_145a62398, "VATS", QVATS_2_destroy_VATSMode);
    InstallName(DAT_145a625a0, VATSPlaybackMode_f, DAT_145a623a8, "VATSPlayback", QVATSPlayback_2_destroy_VATSPlaybackMode);
    InstallName(DAT_145a625a8, ActivateTypeModeMode_f, DAT_145a621c8, "ActivateTypeMode", QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    InstallName(DAT_145a625b0, SitWaitModeMode_f, DAT_145a62358, "SitWaitMode", QSitWaitMode_2_destroy_SitWaitModeMode);
    InstallName(DAT_145a625b8, VertibirdModeMode_f, DAT_145a623b8, "VertibirdMode", QVertibirdMode_2_destroy_VertibirdModeMode);
    InstallName(DAT_145a625c0, DialogueModeMode_f, DAT_145a62248, "DialogueMode", QDialogueMode_2_destroy_DialogueModeMode);
    InstallName(DAT_145a625c8, DialogueCameraModeMode_f, DAT_145a62238, "DialogueCameraMode", QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    InstallName(DAT_145a625d0, VATSMode_f, DAT_145a62398, "VATS", QVATS_2_destroy_VATSMode);
    InstallName(DAT_145a625d8, VATSPlaybackMode_f, DAT_145a623a8, "VATSPlayback", QVATSPlayback_2_destroy_VATSPlaybackMode);
    InstallName(DAT_145a625e0, HolotapeMode_f, DAT_145a62278, "Holotape", QHolotape_2_destroy_HolotapeMode);
    InstallName(DAT_145a625e8, PipboyMode_f, DAT_145a62328, "Pipboy", QPipboy_2_destroy_PipboyMode);
    InstallName(DAT_145a625f0, TerminalModeMode_f, DAT_145a62388, "TerminalMode", QTerminalMode_2_destroy_TerminalModeMode);
    InstallName(DAT_145a625f8, PowerArmorMode_f, DAT_145a62338, "PowerArmor", QPowerArmor_2_destroy_PowerArmorMode);
    InstallName(DAT_145a62600, IronSightsMode_f, DAT_145a622a8, "IronSights", QIronSights_2_destroy_IronSightsMode);
    InstallName(DAT_145a62608, ScopeMenuMode_f, DAT_145a62348, "ScopeMenu", QScopeMenu_2_destroy_ScopeMenuMode);
    InstallName(DAT_145a62610, WorkshopModeMode_f, DAT_145a623c8, "WorkshopMode", QWorkshopMode_2_destroy_WorkshopModeMode);
    InstallName(DAT_145a62618, InspectModeMode_f, DAT_145a62288, "InspectMode", QInspectMode_2_destroy_InspectModeMode);
    InstallName(DAT_145a62620, ContainerModeMode_f, DAT_145a62228, "ContainerMode", QContainerMode_2_destroy_ContainerModeMode);
    InstallName(DAT_145a62628, CharGen_InitMode_f, DAT_145a62208, "CharGen_Init", QCharGen_Init_2_destroy_CharGen_InitMode);
    InstallName(DAT_145a62630, CharGen_WalkingToVaultMode_f, DAT_145a62218, "CharGen_WalkingToVault", QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    return atexit_f(destroy_pMessagesModesA);
}
}   // namespace f4m_142a7d600

// @f4 0x142a7dbb0
// `anonymous namespace'::`dynamic initializer for 'pPerkVaultBoyModesA''   hudmodes.cpp:232
namespace f4m_142a7dbc0 {
struct BSFixedString;
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode_f;
extern BSFixedString AllMode_f;
extern BSFixedString ContainerModeMode_f;
extern BSFixedString DialogueCameraModeMode_f;
extern BSFixedString DialogueModeMode_f;
extern BSFixedString FurnitureEnterExitMode_f;
extern BSFixedString HolotapeMode_f;
extern BSFixedString InsideMemoryMode_f;
extern BSFixedString IronSightsMode_f;
extern BSFixedString LockpickingModeMode_f;
extern BSFixedString MovementDisabledMode_f;
extern BSFixedString PipboyMode_f;
extern BSFixedString PowerArmorMode_f;
extern BSFixedString ScopeMenuMode_f;
extern BSFixedString SitWaitModeMode_f;
extern BSFixedString TerminalModeMode_f;
extern BSFixedString VATSMode_f;
extern BSFixedString VATSPlaybackMode_f;
extern BSFixedString VertibirdModeMode_f;
extern BSFixedString WorkshopModeMode_f;
extern BSFixedString pPerkVaultBoyModesA_f;
extern BSFixedString DAT_145a62818;
extern BSFixedString DAT_145a62820;
extern BSFixedString DAT_145a62828;
extern BSFixedString DAT_145a62830;
extern BSFixedString DAT_145a62838;
extern BSFixedString DAT_145a62840;
extern BSFixedString DAT_145a62848;
extern BSFixedString DAT_145a62850;
extern BSFixedString DAT_145a62858;
extern BSFixedString DAT_145a62860;
extern BSFixedString DAT_145a62868;
extern BSFixedString DAT_145a62870;
extern BSFixedString DAT_145a62878;
extern BSFixedString DAT_145a62880;
extern BSFixedString DAT_145a62888;
extern BSFixedString DAT_145a62890;
extern BSFixedString DAT_145a62898;
extern BSFixedString DAT_145a628a0;
extern BSFixedString DAT_145a628a8;
extern const char DAT_142d16da4[];
extern uint32_t DAT_145a621c8;
extern uint32_t DAT_145a621d8;
extern uint32_t DAT_145a62228;
extern uint32_t DAT_145a62238;
extern uint32_t DAT_145a62248;
extern uint32_t DAT_145a62268;
extern uint32_t DAT_145a62278;
extern uint32_t DAT_145a62298;
extern uint32_t DAT_145a622a8;
extern uint32_t DAT_145a622c8;
extern uint32_t DAT_145a622f8;
extern uint32_t DAT_145a62328;
extern uint32_t DAT_145a62338;
extern uint32_t DAT_145a62348;
extern uint32_t DAT_145a62358;
extern uint32_t DAT_145a62388;
extern uint32_t DAT_145a62398;
extern uint32_t DAT_145a623a8;
extern uint32_t DAT_145a623b8;
extern uint32_t DAT_145a623c8;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QContainerMode_2_destroy_ContainerModeMode();
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
void QDialogueMode_2_destroy_DialogueModeMode();
void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();
void QHolotape_2_destroy_HolotapeMode();
void QInsideMemory_2_destroy_InsideMemoryMode();
void QIronSights_2_destroy_IronSightsMode();
void QLockpickingMode_2_destroy_LockpickingModeMode();
void QMovementDisabled_2_destroy_MovementDisabledMode();
void QPipboy_2_destroy_PipboyMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void QSitWaitMode_2_destroy_SitWaitModeMode();
void QTerminalMode_2_destroy_TerminalModeMode();
void QVATS_2_destroy_VATSMode();
void QVATSPlayback_2_destroy_VATSPlaybackMode();
void QVertibirdMode_2_destroy_VertibirdModeMode();
void QWorkshopMode_2_destroy_WorkshopModeMode();
void destroy_pPerkVaultBoyModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor(&name, text);
        atexit_f(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pPerkVaultBoyModesA()
{
    InstallName(pPerkVaultBoyModesA_f, AllMode_f, DAT_145a621d8, DAT_142d16da4, QAll_2_destroy_AllMode_2);
    InstallName(DAT_145a62818, VATSMode_f, DAT_145a62398, "VATS", QVATS_2_destroy_VATSMode);
    InstallName(DAT_145a62820, VATSPlaybackMode_f, DAT_145a623a8, "VATSPlayback", QVATSPlayback_2_destroy_VATSPlaybackMode);
    InstallName(DAT_145a62828, ContainerModeMode_f, DAT_145a62228, "ContainerMode", QContainerMode_2_destroy_ContainerModeMode);
    InstallName(DAT_145a62830, DialogueModeMode_f, DAT_145a62248, "DialogueMode", QDialogueMode_2_destroy_DialogueModeMode);
    InstallName(DAT_145a62838, DialogueCameraModeMode_f, DAT_145a62238, "DialogueCameraMode", QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    InstallName(DAT_145a62840, ActivateTypeModeMode_f, DAT_145a621c8, "ActivateTypeMode", QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    InstallName(DAT_145a62848, SitWaitModeMode_f, DAT_145a62358, "SitWaitMode", QSitWaitMode_2_destroy_SitWaitModeMode);
    InstallName(DAT_145a62850, VertibirdModeMode_f, DAT_145a623b8, "VertibirdMode", QVertibirdMode_2_destroy_VertibirdModeMode);
    InstallName(DAT_145a62858, TerminalModeMode_f, DAT_145a62388, "TerminalMode", QTerminalMode_2_destroy_TerminalModeMode);
    InstallName(DAT_145a62860, MovementDisabledMode_f, DAT_145a622f8, "MovementDisabled", QMovementDisabled_2_destroy_MovementDisabledMode);
    InstallName(DAT_145a62868, LockpickingModeMode_f, DAT_145a622c8, "LockpickingMode", QLockpickingMode_2_destroy_LockpickingModeMode);
    InstallName(DAT_145a62870, PowerArmorMode_f, DAT_145a62338, "PowerArmor", QPowerArmor_2_destroy_PowerArmorMode);
    InstallName(DAT_145a62878, IronSightsMode_f, DAT_145a622a8, "IronSights", QIronSights_2_destroy_IronSightsMode);
    InstallName(DAT_145a62880, ScopeMenuMode_f, DAT_145a62348, "ScopeMenu", QScopeMenu_2_destroy_ScopeMenuMode);
    InstallName(DAT_145a62888, WorkshopModeMode_f, DAT_145a623c8, "WorkshopMode", QWorkshopMode_2_destroy_WorkshopModeMode);
    InstallName(DAT_145a62890, HolotapeMode_f, DAT_145a62278, "Holotape", QHolotape_2_destroy_HolotapeMode);
    InstallName(DAT_145a62898, PipboyMode_f, DAT_145a62328, "Pipboy", QPipboy_2_destroy_PipboyMode);
    InstallName(DAT_145a628a0, FurnitureEnterExitMode_f, DAT_145a62268, "FurnitureEnterExit", QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    InstallName(DAT_145a628a8, InsideMemoryMode_f, DAT_145a62298, "InsideMemory", QInsideMemory_2_destroy_InsideMemoryMode);
    return atexit_f(destroy_pPerkVaultBoyModesA);
}
}   // namespace f4m_142a7dbc0

// @f4 0x142a7e130
// `anonymous namespace'::`dynamic initializer for 'pPowerArmorGeometryModesA''   hudmodes.cpp:71
namespace f4m_142a7e140 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pPowerArmorGeometryModesA();
extern FixedString pPowerArmorGeometryModesA_f[9];

extern FixedString PowerArmorMode_f;
extern unsigned DAT_145a62338;
extern void QPowerArmor_2_destroy_PowerArmorMode();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString HolotapeMode_f;
extern unsigned DAT_145a62278;
extern void QHolotape_2_destroy_HolotapeMode();

extern FixedString MovementDisabledMode_f;
extern unsigned DAT_145a622f8;
extern void QMovementDisabled_2_destroy_MovementDisabledMode();

extern FixedString PipboyMode_f;
extern unsigned DAT_145a62328;
extern void QPipboy_2_destroy_PipboyMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString FurnitureEnterExitMode_f;
extern unsigned DAT_145a62268;
extern void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();

void init_pPowerArmorGeometryModesA()
{
    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[0], &PowerArmorMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[2], &DialogueModeMode_f);

    if (!(DAT_145a62278 & 1)) {
        DAT_145a62278 |= 1;
        BSFixedString_ctor(&HolotapeMode_f, "Holotape");
        atexit_f(QHolotape_2_destroy_HolotapeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[3], &HolotapeMode_f);

    if (!(DAT_145a622f8 & 1)) {
        DAT_145a622f8 |= 1;
        BSFixedString_ctor(&MovementDisabledMode_f, "MovementDisabled");
        atexit_f(QMovementDisabled_2_destroy_MovementDisabledMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[4], &MovementDisabledMode_f);

    if (!(DAT_145a62328 & 1)) {
        DAT_145a62328 |= 1;
        BSFixedString_ctor(&PipboyMode_f, "Pipboy");
        atexit_f(QPipboy_2_destroy_PipboyMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[5], &PipboyMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[7], &VertibirdModeMode_f);

    if (!(DAT_145a62268 & 1)) {
        DAT_145a62268 |= 1;
        BSFixedString_ctor(&FurnitureEnterExitMode_f, "FurnitureEnterExit");
        atexit_f(QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    }
    BSFixedString_ctor_2(&pPowerArmorGeometryModesA_f[8], &FurnitureEnterExitMode_f);

    atexit_f(destroy_pPowerArmorGeometryModesA);
}
}   // namespace f4m_142a7e140

// @f4 0x142a7e3c0
// `anonymous namespace'::`dynamic initializer for 'pQuestUpdateModesA''   hudmodes.cpp:257
namespace f4m_142a7e3d0 {
struct BSFixedString;
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode_f;
extern BSFixedString AllMode_f;
extern BSFixedString ContainerModeMode_f;
extern BSFixedString DialogueCameraModeMode_f;
extern BSFixedString DialogueModeMode_f;
extern BSFixedString FurnitureEnterExitMode_f;
extern BSFixedString HolotapeMode_f;
extern BSFixedString InsideMemoryMode_f;
extern BSFixedString IronSightsMode_f;
extern BSFixedString LockpickingModeMode_f;
extern BSFixedString MovementDisabledMode_f;
extern BSFixedString PipboyMode_f;
extern BSFixedString PowerArmorMode_f;
extern BSFixedString ScopeMenuMode_f;
extern BSFixedString SitWaitModeMode_f;
extern BSFixedString TerminalModeMode_f;
extern BSFixedString VATSMode_f;
extern BSFixedString VATSPlaybackMode_f;
extern BSFixedString VertibirdModeMode_f;
extern BSFixedString WorkshopModeMode_f;
extern BSFixedString pQuestUpdateModesA_f;
extern BSFixedString DAT_145a628b8;
extern BSFixedString DAT_145a628c0;
extern BSFixedString DAT_145a628c8;
extern BSFixedString DAT_145a628d0;
extern BSFixedString DAT_145a628d8;
extern BSFixedString DAT_145a628e0;
extern BSFixedString DAT_145a628e8;
extern BSFixedString DAT_145a628f0;
extern BSFixedString DAT_145a628f8;
extern BSFixedString DAT_145a62900;
extern BSFixedString DAT_145a62908;
extern BSFixedString DAT_145a62910;
extern BSFixedString DAT_145a62918;
extern BSFixedString DAT_145a62920;
extern BSFixedString DAT_145a62928;
extern BSFixedString DAT_145a62930;
extern BSFixedString DAT_145a62938;
extern BSFixedString DAT_145a62940;
extern BSFixedString DAT_145a62948;
extern const char DAT_142d16da4[];
extern uint32_t DAT_145a621c8;
extern uint32_t DAT_145a621d8;
extern uint32_t DAT_145a62228;
extern uint32_t DAT_145a62238;
extern uint32_t DAT_145a62248;
extern uint32_t DAT_145a62268;
extern uint32_t DAT_145a62278;
extern uint32_t DAT_145a62298;
extern uint32_t DAT_145a622a8;
extern uint32_t DAT_145a622c8;
extern uint32_t DAT_145a622f8;
extern uint32_t DAT_145a62328;
extern uint32_t DAT_145a62338;
extern uint32_t DAT_145a62348;
extern uint32_t DAT_145a62358;
extern uint32_t DAT_145a62388;
extern uint32_t DAT_145a62398;
extern uint32_t DAT_145a623a8;
extern uint32_t DAT_145a623b8;
extern uint32_t DAT_145a623c8;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QContainerMode_2_destroy_ContainerModeMode();
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
void QDialogueMode_2_destroy_DialogueModeMode();
void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();
void QHolotape_2_destroy_HolotapeMode();
void QInsideMemory_2_destroy_InsideMemoryMode();
void QIronSights_2_destroy_IronSightsMode();
void QLockpickingMode_2_destroy_LockpickingModeMode();
void QMovementDisabled_2_destroy_MovementDisabledMode();
void QPipboy_2_destroy_PipboyMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void QSitWaitMode_2_destroy_SitWaitModeMode();
void QTerminalMode_2_destroy_TerminalModeMode();
void QVATS_2_destroy_VATSMode();
void QVATSPlayback_2_destroy_VATSPlaybackMode();
void QVertibirdMode_2_destroy_VertibirdModeMode();
void QWorkshopMode_2_destroy_WorkshopModeMode();
void destroy_pQuestUpdateModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor(&name, text);
        atexit_f(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pQuestUpdateModesA()
{
    InstallName(pQuestUpdateModesA_f, AllMode_f, DAT_145a621d8, DAT_142d16da4, QAll_2_destroy_AllMode_2);
    InstallName(DAT_145a628b8, VATSMode_f, DAT_145a62398, "VATS", QVATS_2_destroy_VATSMode);
    InstallName(DAT_145a628c0, VATSPlaybackMode_f, DAT_145a623a8, "VATSPlayback", QVATSPlayback_2_destroy_VATSPlaybackMode);
    InstallName(DAT_145a628c8, ContainerModeMode_f, DAT_145a62228, "ContainerMode", QContainerMode_2_destroy_ContainerModeMode);
    InstallName(DAT_145a628d0, DialogueModeMode_f, DAT_145a62248, "DialogueMode", QDialogueMode_2_destroy_DialogueModeMode);
    InstallName(DAT_145a628d8, DialogueCameraModeMode_f, DAT_145a62238, "DialogueCameraMode", QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    InstallName(DAT_145a628e0, ActivateTypeModeMode_f, DAT_145a621c8, "ActivateTypeMode", QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    InstallName(DAT_145a628e8, SitWaitModeMode_f, DAT_145a62358, "SitWaitMode", QSitWaitMode_2_destroy_SitWaitModeMode);
    InstallName(DAT_145a628f0, VertibirdModeMode_f, DAT_145a623b8, "VertibirdMode", QVertibirdMode_2_destroy_VertibirdModeMode);
    InstallName(DAT_145a628f8, TerminalModeMode_f, DAT_145a62388, "TerminalMode", QTerminalMode_2_destroy_TerminalModeMode);
    InstallName(DAT_145a62900, MovementDisabledMode_f, DAT_145a622f8, "MovementDisabled", QMovementDisabled_2_destroy_MovementDisabledMode);
    InstallName(DAT_145a62908, LockpickingModeMode_f, DAT_145a622c8, "LockpickingMode", QLockpickingMode_2_destroy_LockpickingModeMode);
    InstallName(DAT_145a62910, PowerArmorMode_f, DAT_145a62338, "PowerArmor", QPowerArmor_2_destroy_PowerArmorMode);
    InstallName(DAT_145a62918, IronSightsMode_f, DAT_145a622a8, "IronSights", QIronSights_2_destroy_IronSightsMode);
    InstallName(DAT_145a62920, ScopeMenuMode_f, DAT_145a62348, "ScopeMenu", QScopeMenu_2_destroy_ScopeMenuMode);
    InstallName(DAT_145a62928, WorkshopModeMode_f, DAT_145a623c8, "WorkshopMode", QWorkshopMode_2_destroy_WorkshopModeMode);
    InstallName(DAT_145a62930, HolotapeMode_f, DAT_145a62278, "Holotape", QHolotape_2_destroy_HolotapeMode);
    InstallName(DAT_145a62938, PipboyMode_f, DAT_145a62328, "Pipboy", QPipboy_2_destroy_PipboyMode);
    InstallName(DAT_145a62940, FurnitureEnterExitMode_f, DAT_145a62268, "FurnitureEnterExit", QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    InstallName(DAT_145a62948, InsideMemoryMode_f, DAT_145a62298, "InsideMemory", QInsideMemory_2_destroy_InsideMemoryMode);
    return atexit_f(destroy_pQuestUpdateModesA);
}
}   // namespace f4m_142a7e3d0

// @f4 0x142a7e940
// `anonymous namespace'::`dynamic initializer for 'pRadiationMeterModesA''   hudmodes.cpp:388
namespace f4m_142a7e950 {
struct FixedString { const char* value; };

extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern FixedString* BSFixedString_ctor_2(FixedString* result, const FixedString* source);
extern int atexit_f(void (*callback)());
extern void destroy_pRadiationMeterModesA();

extern FixedString pRadiationMeterModesA_f[10];

extern FixedString AllMode_f;
extern unsigned DAT_145a621d8;
extern void QAll_2_destroy_AllMode_2();

extern FixedString ActivateTypeModeMode_f;
extern unsigned DAT_145a621c8;
extern void QActivateTypeMode_2_destroy_ActivateTypeModeMode();

extern FixedString SitWaitModeMode_f;
extern unsigned DAT_145a62358;
extern void QSitWaitMode_2_destroy_SitWaitModeMode();

extern FixedString VertibirdModeMode_f;
extern unsigned DAT_145a623b8;
extern void QVertibirdMode_2_destroy_VertibirdModeMode();

extern FixedString DialogueModeMode_f;
extern unsigned DAT_145a62248;
extern void QDialogueMode_2_destroy_DialogueModeMode();

extern FixedString VATSMode_f;
extern unsigned DAT_145a62398;
extern void QVATS_2_destroy_VATSMode();

extern FixedString IronSightsMode_f;
extern unsigned DAT_145a622a8;
extern void QIronSights_2_destroy_IronSightsMode();

extern FixedString ScopeMenuMode_f;
extern unsigned DAT_145a62348;
extern void QScopeMenu_2_destroy_ScopeMenuMode();

extern FixedString PipboyMode_f;
extern unsigned DAT_145a62328;
extern void QPipboy_2_destroy_PipboyMode();

extern FixedString WorkshopModeMode_f;
extern unsigned DAT_145a623c8;
extern void QWorkshopMode_2_destroy_WorkshopModeMode();

void init_pRadiationMeterModesA()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[0], &AllMode_f);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[1], &ActivateTypeModeMode_f);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[2], &SitWaitModeMode_f);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[3], &VertibirdModeMode_f);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[4], &DialogueModeMode_f);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[5], &VATSMode_f);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[6], &IronSightsMode_f);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[7], &ScopeMenuMode_f);

    if (!(DAT_145a62328 & 1)) {
        DAT_145a62328 |= 1;
        BSFixedString_ctor(&PipboyMode_f, "Pipboy");
        atexit_f(QPipboy_2_destroy_PipboyMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[8], &PipboyMode_f);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        BSFixedString_ctor(&WorkshopModeMode_f, "WorkshopMode");
        atexit_f(QWorkshopMode_2_destroy_WorkshopModeMode);
    }
    BSFixedString_ctor_2(&pRadiationMeterModesA_f[9], &WorkshopModeMode_f);

    atexit_f(destroy_pRadiationMeterModesA);
}
}   // namespace f4m_142a7e950

// @f4 0x142a7ec10
// `anonymous namespace'::`dynamic initializer for 'pStealthMeterModesA''   hudmodes.cpp:201
namespace f4m_142a7ec20 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned char AllMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char PowerArmorMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char pStealthMeterModesA_f[];
extern unsigned char DAT_145a62410[];
extern unsigned char DAT_145a62418[];
extern unsigned char DAT_145a62420[];
extern unsigned char DAT_145a62428[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QIronSights_2_destroy_IronSightsMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void destroy_pStealthMeterModesA();

void init_pStealthMeterModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pStealthMeterModesA_f, AllMode_f);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62410, ActivateTypeModeMode_f);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        BSFixedString_ctor(PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(DAT_145a62418, PowerArmorMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62420, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a62428, ScopeMenuMode_f);
    atexit_f(destroy_pStealthMeterModesA);
}
}   // namespace f4m_142a7ec20

// @f4 0x142a7ed80
// `anonymous namespace'::`dynamic initializer for 'pSubtitlesModesA''   hudmodes.cpp:150
namespace f4m_142a7ed90 {
// Builds the table of interface mode names (MovementDisabled, DialogueMode, VATS, ...): each name is a function-local static string
// (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

extern const char DAT_142d16da4[];
extern BSFixedString AllMode_f;
extern uint32_t DAT_145a621d8;
void QAll_2_destroy_AllMode_2();
extern BSFixedString MovementDisabledMode_f;
extern uint32_t DAT_145a622f8;
void QMovementDisabled_2_destroy_MovementDisabledMode();
extern BSFixedString CharGen_InitMode_f;
extern uint32_t DAT_145a62208;
void QCharGen_Init_2_destroy_CharGen_InitMode();
extern BSFixedString CharGen_WalkingToVaultMode_f;
extern uint32_t DAT_145a62218;
void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode();
extern BSFixedString DialogueModeMode_f;
extern uint32_t DAT_145a62248;
void QDialogueMode_2_destroy_DialogueModeMode();
extern BSFixedString DialogueCameraModeMode_f;
extern uint32_t DAT_145a62238;
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
extern BSFixedString ActivateTypeModeMode_f;
extern uint32_t DAT_145a621c8;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
extern BSFixedString SitWaitModeMode_f;
extern uint32_t DAT_145a62358;
void QSitWaitMode_2_destroy_SitWaitModeMode();
extern BSFixedString VertibirdModeMode_f;
extern uint32_t DAT_145a623b8;
void QVertibirdMode_2_destroy_VertibirdModeMode();
extern BSFixedString VATSMode_f;
extern uint32_t DAT_145a62398;
void QVATS_2_destroy_VATSMode();
extern BSFixedString PowerArmorMode_f;
extern uint32_t DAT_145a62338;
void QPowerArmor_2_destroy_PowerArmorMode();
extern BSFixedString IronSightsMode_f;
extern uint32_t DAT_145a622a8;
void QIronSights_2_destroy_IronSightsMode();
extern BSFixedString ScopeMenuMode_f;
extern uint32_t DAT_145a62348;
void QScopeMenu_2_destroy_ScopeMenuMode();
extern BSFixedString InsideMemoryMode_f;
extern uint32_t DAT_145a62298;
void QInsideMemory_2_destroy_InsideMemoryMode();
extern BSFixedString FurnitureEnterExitMode_f;
extern uint32_t DAT_145a62268;
void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();
extern BSFixedString pSubtitlesModesA_f[15];

BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*function)());
void destroy_pSubtitlesModesA();

int init_pSubtitlesModesA()
{
    if (!(DAT_145a621d8 & 1))
    {
        DAT_145a621d8 |= 1;
        BSFixedString_ctor(&AllMode_f, DAT_142d16da4);
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[0], &AllMode_f);
    if (!(DAT_145a622f8 & 1))
    {
        DAT_145a622f8 |= 1;
        BSFixedString_ctor(&MovementDisabledMode_f, "MovementDisabled");
        atexit_f(QMovementDisabled_2_destroy_MovementDisabledMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[1], &MovementDisabledMode_f);
    if (!(DAT_145a62208 & 1))
    {
        DAT_145a62208 |= 1;
        BSFixedString_ctor(&CharGen_InitMode_f, "CharGen_Init");
        atexit_f(QCharGen_Init_2_destroy_CharGen_InitMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[2], &CharGen_InitMode_f);
    if (!(DAT_145a62218 & 1))
    {
        DAT_145a62218 |= 1;
        BSFixedString_ctor(&CharGen_WalkingToVaultMode_f, "CharGen_WalkingToVault");
        atexit_f(QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[3], &CharGen_WalkingToVaultMode_f);
    if (!(DAT_145a62248 & 1))
    {
        DAT_145a62248 |= 1;
        BSFixedString_ctor(&DialogueModeMode_f, "DialogueMode");
        atexit_f(QDialogueMode_2_destroy_DialogueModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[4], &DialogueModeMode_f);
    if (!(DAT_145a62238 & 1))
    {
        DAT_145a62238 |= 1;
        BSFixedString_ctor(&DialogueCameraModeMode_f, "DialogueCameraMode");
        atexit_f(QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[5], &DialogueCameraModeMode_f);
    if (!(DAT_145a621c8 & 1))
    {
        DAT_145a621c8 |= 1;
        BSFixedString_ctor(&ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[6], &ActivateTypeModeMode_f);
    if (!(DAT_145a62358 & 1))
    {
        DAT_145a62358 |= 1;
        BSFixedString_ctor(&SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[7], &SitWaitModeMode_f);
    if (!(DAT_145a623b8 & 1))
    {
        DAT_145a623b8 |= 1;
        BSFixedString_ctor(&VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[8], &VertibirdModeMode_f);
    if (!(DAT_145a62398 & 1))
    {
        DAT_145a62398 |= 1;
        BSFixedString_ctor(&VATSMode_f, "VATS");
        atexit_f(QVATS_2_destroy_VATSMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[9], &VATSMode_f);
    if (!(DAT_145a62338 & 1))
    {
        DAT_145a62338 |= 1;
        BSFixedString_ctor(&PowerArmorMode_f, "PowerArmor");
        atexit_f(QPowerArmor_2_destroy_PowerArmorMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[10], &PowerArmorMode_f);
    if (!(DAT_145a622a8 & 1))
    {
        DAT_145a622a8 |= 1;
        BSFixedString_ctor(&IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[11], &IronSightsMode_f);
    if (!(DAT_145a62348 & 1))
    {
        DAT_145a62348 |= 1;
        BSFixedString_ctor(&ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[12], &ScopeMenuMode_f);
    if (!(DAT_145a62298 & 1))
    {
        DAT_145a62298 |= 1;
        BSFixedString_ctor(&InsideMemoryMode_f, "InsideMemory");
        atexit_f(QInsideMemory_2_destroy_InsideMemoryMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[13], &InsideMemoryMode_f);
    if (!(DAT_145a62268 & 1))
    {
        DAT_145a62268 |= 1;
        BSFixedString_ctor(&FurnitureEnterExitMode_f, "FurnitureEnterExit");
        atexit_f(QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    }
    BSFixedString_ctor_2(&pSubtitlesModesA_f[14], &FurnitureEnterExitMode_f);
    return atexit_f(destroy_pSubtitlesModesA);
}
}   // namespace f4m_142a7ed90

// @f4 0x142a7f1a0
// `anonymous namespace'::`dynamic initializer for 'pTutorialTextModesA''   hudmodes.cpp:353
namespace f4m_142a7f1b0 {
struct BSFixedString;
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
int atexit_f(void (*cleanup)());

extern BSFixedString ActivateTypeModeMode_f;
extern BSFixedString AllMode_f;
extern BSFixedString ContainerModeMode_f;
extern BSFixedString DialogueCameraModeMode_f;
extern BSFixedString DialogueModeMode_f;
extern BSFixedString FurnitureEnterExitMode_f;
extern BSFixedString InspectModeMode_f;
extern BSFixedString InsideMemoryMode_f;
extern BSFixedString IronSightsMode_f;
extern BSFixedString LockpickingModeMode_f;
extern BSFixedString LooksMenuMode_f;
extern BSFixedString PipboyMode_f;
extern BSFixedString PowerArmorMode_f;
extern BSFixedString ScopeMenuMode_f;
extern BSFixedString SitWaitModeMode_f;
extern BSFixedString TerminalModeMode_f;
extern BSFixedString VATSMode_f;
extern BSFixedString VATSPlaybackMode_f;
extern BSFixedString VertibirdModeMode_f;
extern BSFixedString WorkshopModeMode_f;
extern BSFixedString WorkshopCaravanModeMode_f;
extern BSFixedString pTutorialTextModesA_f;
extern BSFixedString DAT_145a62ab8;
extern BSFixedString DAT_145a62ac0;
extern BSFixedString DAT_145a62ac8;
extern BSFixedString DAT_145a62ad0;
extern BSFixedString DAT_145a62ad8;
extern BSFixedString DAT_145a62ae0;
extern BSFixedString DAT_145a62ae8;
extern BSFixedString DAT_145a62af0;
extern BSFixedString DAT_145a62af8;
extern BSFixedString DAT_145a62b00;
extern BSFixedString DAT_145a62b08;
extern BSFixedString DAT_145a62b10;
extern BSFixedString DAT_145a62b18;
extern BSFixedString DAT_145a62b20;
extern BSFixedString DAT_145a62b28;
extern BSFixedString DAT_145a62b30;
extern BSFixedString DAT_145a62b38;
extern BSFixedString DAT_145a62b40;
extern BSFixedString DAT_145a62b48;
extern BSFixedString DAT_145a62b50;
extern const char DAT_142d16da4[];
extern uint32_t DAT_145a621c8;
extern uint32_t DAT_145a621d8;
extern uint32_t DAT_145a62228;
extern uint32_t DAT_145a62238;
extern uint32_t DAT_145a62248;
extern uint32_t DAT_145a62268;
extern uint32_t DAT_145a62288;
extern uint32_t DAT_145a62298;
extern uint32_t DAT_145a622a8;
extern uint32_t DAT_145a622c8;
extern uint32_t DAT_145a622d8;
extern uint32_t DAT_145a62328;
extern uint32_t DAT_145a62338;
extern uint32_t DAT_145a62348;
extern uint32_t DAT_145a62358;
extern uint32_t DAT_145a62388;
extern uint32_t DAT_145a62398;
extern uint32_t DAT_145a623a8;
extern uint32_t DAT_145a623b8;
extern uint32_t DAT_145a623c8;
extern uint32_t DAT_145a623d8;
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QContainerMode_2_destroy_ContainerModeMode();
void QDialogueCameraMode_2_destroy_DialogueCameraModeMode();
void QDialogueMode_2_destroy_DialogueModeMode();
void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode();
void QInsideMemory_2_destroy_InsideMemoryMode();
void QInspectMode_2_destroy_InspectModeMode();
void QIronSights_2_destroy_IronSightsMode();
void QLockpickingMode_2_destroy_LockpickingModeMode();
void QLooksMenu_2_destroy_LooksMenuMode();
void QPipboy_2_destroy_PipboyMode();
void QPowerArmor_2_destroy_PowerArmorMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void QSitWaitMode_2_destroy_SitWaitModeMode();
void QTerminalMode_2_destroy_TerminalModeMode();
void QVATS_2_destroy_VATSMode();
void QVATSPlayback_2_destroy_VATSPlaybackMode();
void QVertibirdMode_2_destroy_VertibirdModeMode();
void QWorkshopCaravanMode_2_destroy_WorkshopCaravanModeMode();
void QWorkshopMode_2_destroy_WorkshopModeMode();
void destroy_pTutorialTextModesA();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        BSFixedString_ctor(&name, text);
        atexit_f(cleanup);
    }
    BSFixedString_ctor_2(&destination, &name);
}

int init_pTutorialTextModesA()
{
    InstallName(pTutorialTextModesA_f, AllMode_f, DAT_145a621d8, DAT_142d16da4, QAll_2_destroy_AllMode_2);
    InstallName(DAT_145a62ab8, VATSMode_f, DAT_145a62398, "VATS", QVATS_2_destroy_VATSMode);
    InstallName(DAT_145a62ac0, VATSPlaybackMode_f, DAT_145a623a8, "VATSPlayback", QVATSPlayback_2_destroy_VATSPlaybackMode);
    InstallName(DAT_145a62ac8, ActivateTypeModeMode_f, DAT_145a621c8, "ActivateTypeMode", QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    InstallName(DAT_145a62ad0, SitWaitModeMode_f, DAT_145a62358, "SitWaitMode", QSitWaitMode_2_destroy_SitWaitModeMode);
    InstallName(DAT_145a62ad8, VertibirdModeMode_f, DAT_145a623b8, "VertibirdMode", QVertibirdMode_2_destroy_VertibirdModeMode);
    InstallName(DAT_145a62ae0, ContainerModeMode_f, DAT_145a62228, "ContainerMode", QContainerMode_2_destroy_ContainerModeMode);
    InstallName(DAT_145a62ae8, DialogueModeMode_f, DAT_145a62248, "DialogueMode", QDialogueMode_2_destroy_DialogueModeMode);
    InstallName(DAT_145a62af0, DialogueCameraModeMode_f, DAT_145a62238, "DialogueCameraMode", QDialogueCameraMode_2_destroy_DialogueCameraModeMode);
    InstallName(DAT_145a62af8, InspectModeMode_f, DAT_145a62288, "InspectMode", QInspectMode_2_destroy_InspectModeMode);
    InstallName(DAT_145a62b00, LockpickingModeMode_f, DAT_145a622c8, "LockpickingMode", QLockpickingMode_2_destroy_LockpickingModeMode);
    InstallName(DAT_145a62b08, LooksMenuMode_f, DAT_145a622d8, "LooksMenu", QLooksMenu_2_destroy_LooksMenuMode);
    InstallName(DAT_145a62b10, PipboyMode_f, DAT_145a62328, "Pipboy", QPipboy_2_destroy_PipboyMode);
    InstallName(DAT_145a62b18, TerminalModeMode_f, DAT_145a62388, "TerminalMode", QTerminalMode_2_destroy_TerminalModeMode);
    InstallName(DAT_145a62b20, WorkshopModeMode_f, DAT_145a623c8, "WorkshopMode", QWorkshopMode_2_destroy_WorkshopModeMode);
    InstallName(DAT_145a62b28, WorkshopCaravanModeMode_f, DAT_145a623d8, "WorkshopCaravanMode", QWorkshopCaravanMode_2_destroy_WorkshopCaravanModeMode);
    InstallName(DAT_145a62b30, PowerArmorMode_f, DAT_145a62338, "PowerArmor", QPowerArmor_2_destroy_PowerArmorMode);
    InstallName(DAT_145a62b38, IronSightsMode_f, DAT_145a622a8, "IronSights", QIronSights_2_destroy_IronSightsMode);
    InstallName(DAT_145a62b40, ScopeMenuMode_f, DAT_145a62348, "ScopeMenu", QScopeMenu_2_destroy_ScopeMenuMode);
    InstallName(DAT_145a62b48, FurnitureEnterExitMode_f, DAT_145a62268, "FurnitureEnterExit", QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode);
    InstallName(DAT_145a62b50, InsideMemoryMode_f, DAT_145a62298, "InsideMemory", QInsideMemory_2_destroy_InsideMemoryMode);
    return atexit_f(destroy_pTutorialTextModesA);
}
}   // namespace f4m_142a7f1b0

// @f4 0x142a7f760
// `anonymous namespace'::`dynamic initializer for 'pVaultBoyConditionImageModesA''   hudmodes.cpp:378
namespace f4m_142a7f770 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62348;
extern int DAT_145a62358;
extern int DAT_145a623b8;
extern unsigned char ActivateTypeModeMode_f[];
extern unsigned char AllMode_f[];
extern unsigned char IronSightsMode_f[];
extern unsigned char ScopeMenuMode_f[];
extern unsigned char SitWaitModeMode_f[];
extern unsigned char VertibirdModeMode_f[];
extern unsigned char pVaultBoyConditionImageModesA_f[];
extern unsigned char DAT_145a62b60[];
extern unsigned char DAT_145a62b68[];
extern unsigned char DAT_145a62b70[];
extern unsigned char DAT_145a62b78[];
extern unsigned char DAT_145a62b80[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QActivateTypeMode_2_destroy_ActivateTypeModeMode();
void QAll_2_destroy_AllMode_2();
void QIronSights_2_destroy_IronSightsMode();
void QScopeMenu_2_destroy_ScopeMenuMode();
void QSitWaitMode_2_destroy_SitWaitModeMode();
void QVertibirdMode_2_destroy_VertibirdModeMode();
void destroy_pVaultBoyConditionImageModesA();

void init_pVaultBoyConditionImageModesA()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        BSFixedString_ctor(AllMode_f, "All");
        atexit_f(QAll_2_destroy_AllMode_2);
    }
    BSFixedString_ctor_2(pVaultBoyConditionImageModesA_f, AllMode_f);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        BSFixedString_ctor(ActivateTypeModeMode_f, "ActivateTypeMode");
        atexit_f(QActivateTypeMode_2_destroy_ActivateTypeModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62b60, ActivateTypeModeMode_f);
    if ((DAT_145a62358 & 1) == 0)
    {
        DAT_145a62358 = DAT_145a62358 | 1;
        BSFixedString_ctor(SitWaitModeMode_f, "SitWaitMode");
        atexit_f(QSitWaitMode_2_destroy_SitWaitModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62b68, SitWaitModeMode_f);
    if ((DAT_145a623b8 & 1) == 0)
    {
        DAT_145a623b8 = DAT_145a623b8 | 1;
        BSFixedString_ctor(VertibirdModeMode_f, "VertibirdMode");
        atexit_f(QVertibirdMode_2_destroy_VertibirdModeMode);
    }
    BSFixedString_ctor_2(DAT_145a62b70, VertibirdModeMode_f);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        BSFixedString_ctor(IronSightsMode_f, "IronSights");
        atexit_f(QIronSights_2_destroy_IronSightsMode);
    }
    BSFixedString_ctor_2(DAT_145a62b78, IronSightsMode_f);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        BSFixedString_ctor(ScopeMenuMode_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuMode);
    }
    BSFixedString_ctor_2(DAT_145a62b80, ScopeMenuMode_f);
    atexit_f(destroy_pVaultBoyConditionImageModesA);
}
}   // namespace f4m_142a7f770

// @f4 0x142bc9750
// `HUDMode::QActivateTypeMode'::`2'::`dynamic atexit destructor for 'ActivateTypeModeMode''
namespace f4m_142bc9760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivateTypeModeMode_f;
void BSFixedString_dtor(void *object);

void QActivateTypeMode_2_destroy_ActivateTypeModeMode() { BSFixedString_dtor(&ActivateTypeModeMode_f); }
}   // namespace f4m_142bc9760

// @f4 0x142bc9760
// `HUDMode::QAll'::`2'::`dynamic atexit destructor for 'AllMode''
namespace f4m_142bc9770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllMode_f;
void BSFixedString_dtor(void *object);

void QAll_2_destroy_AllMode_2() { BSFixedString_dtor(&AllMode_f); }
}   // namespace f4m_142bc9770

// @f4 0x142bc9770
// `HUDMode::QAutoVanity'::`2'::`dynamic atexit destructor for 'AutoVanityMode''
namespace f4m_142bc9780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AutoVanityMode_f;
void BSFixedString_dtor(void *object);

void QAutoVanity_2_destroy_AutoVanityMode() { BSFixedString_dtor(&AutoVanityMode_f); }
}   // namespace f4m_142bc9780

// @f4 0x142bc9780
// `HUDMode::QBookMode'::`2'::`dynamic atexit destructor for 'BookModeMode''
namespace f4m_142bc9790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BookModeMode_f;
void BSFixedString_dtor(void *object);

void QBookMode_2_destroy_BookModeMode() { BSFixedString_dtor(&BookModeMode_f); }
}   // namespace f4m_142bc9790

// @f4 0x142bc9790
// `HUDMode::QCharGen_Init'::`2'::`dynamic atexit destructor for 'CharGen_InitMode''
namespace f4m_142bc97a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CharGen_InitMode_f;
void BSFixedString_dtor(void *object);

void QCharGen_Init_2_destroy_CharGen_InitMode() { BSFixedString_dtor(&CharGen_InitMode_f); }
}   // namespace f4m_142bc97a0

// @f4 0x142bc97a0
// `HUDMode::QCharGen_WalkingToVault'::`2'::`dynamic atexit destructor for 'CharGen_WalkingToVaultMode''
namespace f4m_142bc97b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CharGen_WalkingToVaultMode_f;
void BSFixedString_dtor(void *object);

void QCharGen_WalkingToVault_2_destroy_CharGen_WalkingToVaultMode() { BSFixedString_dtor(&CharGen_WalkingToVaultMode_f); }
}   // namespace f4m_142bc97b0

// @f4 0x142bc97b0
// `HUDMode::QContainerMode'::`2'::`dynamic atexit destructor for 'ContainerModeMode''
namespace f4m_142bc97c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ContainerModeMode_f;
void BSFixedString_dtor(void *object);

void QContainerMode_2_destroy_ContainerModeMode() { BSFixedString_dtor(&ContainerModeMode_f); }
}   // namespace f4m_142bc97c0

// @f4 0x142bc97c0
// `HUDMode::QDialogueCameraMode'::`2'::`dynamic atexit destructor for 'DialogueCameraModeMode''
namespace f4m_142bc97d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueCameraModeMode_f;
void BSFixedString_dtor(void *object);

void QDialogueCameraMode_2_destroy_DialogueCameraModeMode() { BSFixedString_dtor(&DialogueCameraModeMode_f); }
}   // namespace f4m_142bc97d0

// @f4 0x142bc97d0
// `HUDMode::QDialogueMode'::`2'::`dynamic atexit destructor for 'DialogueModeMode''
namespace f4m_142bc97e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueModeMode_f;
void BSFixedString_dtor(void *object);

void QDialogueMode_2_destroy_DialogueModeMode() { BSFixedString_dtor(&DialogueModeMode_f); }
}   // namespace f4m_142bc97e0

// @f4 0x142bc97e0
// `HUDMode::QEndingVideo'::`2'::`dynamic atexit destructor for 'EndingVideoMode''
namespace f4m_142bc97f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EndingVideoMode_f;
void BSFixedString_dtor(void *object);

void QEndingVideo_2_destroy_EndingVideoMode() { BSFixedString_dtor(&EndingVideoMode_f); }
}   // namespace f4m_142bc97f0

// @f4 0x142bc97f0
// `HUDMode::QFavor'::`2'::`dynamic atexit destructor for 'FavorMode''
namespace f4m_142bc9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FavorMode_f;
void BSFixedString_dtor(void *object);

void QFavor_2_destroy_FavorMode() { BSFixedString_dtor(&FavorMode_f); }
}   // namespace f4m_142bc9800

// @f4 0x142bc9800
// `HUDMode::QFurnitureEnterExit'::`2'::`dynamic atexit destructor for 'FurnitureEnterExitMode''
namespace f4m_142bc9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureEnterExitMode_f;
void BSFixedString_dtor(void *object);

void QFurnitureEnterExit_2_destroy_FurnitureEnterExitMode() { BSFixedString_dtor(&FurnitureEnterExitMode_f); }
}   // namespace f4m_142bc9810

// @f4 0x142bc9810
// `HUDMode::QHolotape'::`2'::`dynamic atexit destructor for 'HolotapeMode''
namespace f4m_142bc9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMode_f;
void BSFixedString_dtor(void *object);

void QHolotape_2_destroy_HolotapeMode() { BSFixedString_dtor(&HolotapeMode_f); }
}   // namespace f4m_142bc9820

// @f4 0x142bc9820
// `HUDMode::QInsideMemory'::`2'::`dynamic atexit destructor for 'InsideMemoryMode''
namespace f4m_142bc9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InsideMemoryMode_f;
void BSFixedString_dtor(void *object);

void QInsideMemory_2_destroy_InsideMemoryMode() { BSFixedString_dtor(&InsideMemoryMode_f); }
}   // namespace f4m_142bc9830

// @f4 0x142bc9830
// `HUDMode::QInspectMode'::`2'::`dynamic atexit destructor for 'InspectModeMode''
namespace f4m_142bc9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectModeMode_f;
void BSFixedString_dtor(void *object);

void QInspectMode_2_destroy_InspectModeMode() { BSFixedString_dtor(&InspectModeMode_f); }
}   // namespace f4m_142bc9840

// @f4 0x142bc9840
// `HUDMode::QInvalid'::`2'::`dynamic atexit destructor for 'InvalidMode''
namespace f4m_142bc9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InvalidMode_f;
void BSFixedString_dtor(void *object);

void QInvalid_2_destroy_InvalidMode_2() { BSFixedString_dtor(&InvalidMode_f); }
}   // namespace f4m_142bc9850

// @f4 0x142bc9850
// `HUDMode::QIronSights'::`2'::`dynamic atexit destructor for 'IronSightsMode''
namespace f4m_142bc9860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsMode_f;
void BSFixedString_dtor(void *object);

void QIronSights_2_destroy_IronSightsMode() { BSFixedString_dtor(&IronSightsMode_f); }
}   // namespace f4m_142bc9860

// @f4 0x142bc9860
// `HUDMode::QLoading'::`2'::`dynamic atexit destructor for 'LoadingMode''
namespace f4m_142bc9870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMode_f;
void BSFixedString_dtor(void *object);

void QLoading_2_destroy_LoadingMode() { BSFixedString_dtor(&LoadingMode_f); }
}   // namespace f4m_142bc9870

// @f4 0x142bc9870
// `HUDMode::QLockpickingMode'::`2'::`dynamic atexit destructor for 'LockpickingModeMode''
namespace f4m_142bc9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingModeMode_f;
void BSFixedString_dtor(void *object);

void QLockpickingMode_2_destroy_LockpickingModeMode() { BSFixedString_dtor(&LockpickingModeMode_f); }
}   // namespace f4m_142bc9880

// @f4 0x142bc9880
// `HUDMode::QLooksMenu'::`2'::`dynamic atexit destructor for 'LooksMenuMode''
namespace f4m_142bc9890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LooksMenuMode_f;
void BSFixedString_dtor(void *object);

void QLooksMenu_2_destroy_LooksMenuMode() { BSFixedString_dtor(&LooksMenuMode_f); }
}   // namespace f4m_142bc9890

// @f4 0x142bc9890
// `HUDMode::QMessageMode'::`2'::`dynamic atexit destructor for 'MessageModeMode''
namespace f4m_142bc98a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MessageModeMode_f;
void BSFixedString_dtor(void *object);

void QMessageMode_2_destroy_MessageModeMode_2() { BSFixedString_dtor(&MessageModeMode_f); }
}   // namespace f4m_142bc98a0

// @f4 0x142bc98a0
// `HUDMode::QMovementDisabled'::`2'::`dynamic atexit destructor for 'MovementDisabledMode''
namespace f4m_142bc98b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementDisabledMode_f;
void BSFixedString_dtor(void *object);

void QMovementDisabled_2_destroy_MovementDisabledMode() { BSFixedString_dtor(&MovementDisabledMode_f); }
}   // namespace f4m_142bc98b0

// @f4 0x142bc98b0
// `HUDMode::QNone'::`2'::`dynamic atexit destructor for 'NoneMode''
namespace f4m_142bc98c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoneMode_f;
void BSFixedString_dtor(void *object);

void QNone_2_destroy_NoneMode() { BSFixedString_dtor(&NoneMode_f); }
}   // namespace f4m_142bc98c0

// @f4 0x142bc98c0
// `HUDMode::QPauseMode'::`2'::`dynamic atexit destructor for 'PauseModeMode''
namespace f4m_142bc98d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseModeMode_f;
void BSFixedString_dtor(void *object);

void QPauseMode_2_destroy_PauseModeMode() { BSFixedString_dtor(&PauseModeMode_f); }
}   // namespace f4m_142bc98d0

// @f4 0x142bc98d0
// `HUDMode::QPipboy'::`2'::`dynamic atexit destructor for 'PipboyMode''
namespace f4m_142bc98e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMode_f;
void BSFixedString_dtor(void *object);

void QPipboy_2_destroy_PipboyMode() { BSFixedString_dtor(&PipboyMode_f); }
}   // namespace f4m_142bc98e0

// @f4 0x142bc98e0
// `HUDMode::QPowerArmor'::`2'::`dynamic atexit destructor for 'PowerArmorMode''
namespace f4m_142bc98f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorMode_f;
void BSFixedString_dtor(void *object);

void QPowerArmor_2_destroy_PowerArmorMode() { BSFixedString_dtor(&PowerArmorMode_f); }
}   // namespace f4m_142bc98f0

// @f4 0x142bc98f0
// `HUDModes::PowerArmorCanBeVisible'::`2'::`dynamic atexit destructor for 'PowerArmorModesS''
namespace f4m_142bc9900 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* PowerArmorModesS_f;
extern "C" uint32_t DAT_145a62ee8;

extern "C" void PowerArmorCanBeVisible_2_destroy_PowerArmorModesS()
{
    void* data = PowerArmorModesS_f;
    if (data != nullptr) {
        uint32_t size = DAT_145a62ee8;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&PowerArmorModesS_f)->Deallocate();
        DAT_145a62ee8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a62ee8);
    BSTArrayHeapAllocator_dtor(&PowerArmorModesS_f);
}
}   // namespace f4m_142bc9900

// @f4 0x142bc9960
// `HUDMode::QScopeMenu'::`2'::`dynamic atexit destructor for 'ScopeMenuMode''
namespace f4m_142bc9970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScopeMenuMode_f;
void BSFixedString_dtor(void *object);

void QScopeMenu_2_destroy_ScopeMenuMode() { BSFixedString_dtor(&ScopeMenuMode_f); }
}   // namespace f4m_142bc9970

// @f4 0x142bc9970
// `HUDMode::QSitWaitMode'::`2'::`dynamic atexit destructor for 'SitWaitModeMode''
namespace f4m_142bc9980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SitWaitModeMode_f;
void BSFixedString_dtor(void *object);

void QSitWaitMode_2_destroy_SitWaitModeMode() { BSFixedString_dtor(&SitWaitModeMode_f); }
}   // namespace f4m_142bc9980

// @f4 0x142bc9980
// `HUDMode::QSleepWaitMode'::`2'::`dynamic atexit destructor for 'SleepWaitModeMode''
namespace f4m_142bc9990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SleepWaitModeMode_f;
void BSFixedString_dtor(void *object);

void QSleepWaitMode_2_destroy_SleepWaitModeMode() { BSFixedString_dtor(&SleepWaitModeMode_f); }
}   // namespace f4m_142bc9990

// @f4 0x142bc9990
// `HUDMode::QSpecialMode'::`2'::`dynamic atexit destructor for 'SpecialModeMode''
namespace f4m_142bc99a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpecialModeMode_f;
void BSFixedString_dtor(void *object);

void QSpecialMode_2_destroy_SpecialModeMode() { BSFixedString_dtor(&SpecialModeMode_f); }
}   // namespace f4m_142bc99a0

// @f4 0x142bc99a0
// `HUDMode::QTerminalMode'::`2'::`dynamic atexit destructor for 'TerminalModeMode''
namespace f4m_142bc99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalModeMode_f;
void BSFixedString_dtor(void *object);

void QTerminalMode_2_destroy_TerminalModeMode() { BSFixedString_dtor(&TerminalModeMode_f); }
}   // namespace f4m_142bc99b0

// @f4 0x142bc99b0
// `HUDMode::QVATS'::`2'::`dynamic atexit destructor for 'VATSMode''
namespace f4m_142bc99c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMode_f;
void BSFixedString_dtor(void *object);

void QVATS_2_destroy_VATSMode() { BSFixedString_dtor(&VATSMode_f); }
}   // namespace f4m_142bc99c0

// @f4 0x142bc99c0
// `HUDMode::QVATSPlayback'::`2'::`dynamic atexit destructor for 'VATSPlaybackMode''
namespace f4m_142bc99d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSPlaybackMode_f;
void BSFixedString_dtor(void *object);

void QVATSPlayback_2_destroy_VATSPlaybackMode() { BSFixedString_dtor(&VATSPlaybackMode_f); }
}   // namespace f4m_142bc99d0

// @f4 0x142bc99d0
// `HUDMode::QVertibirdMode'::`2'::`dynamic atexit destructor for 'VertibirdModeMode''
namespace f4m_142bc99e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdModeMode_f;
void BSFixedString_dtor(void *object);

void QVertibirdMode_2_destroy_VertibirdModeMode() { BSFixedString_dtor(&VertibirdModeMode_f); }
}   // namespace f4m_142bc99e0

// @f4 0x142bc99e0
// `HUDMode::QWorkshopCaravanMode'::`2'::`dynamic atexit destructor for 'WorkshopCaravanModeMode''
namespace f4m_142bc99f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopCaravanModeMode_f;
void BSFixedString_dtor(void *object);

void QWorkshopCaravanMode_2_destroy_WorkshopCaravanModeMode() { BSFixedString_dtor(&WorkshopCaravanModeMode_f); }
}   // namespace f4m_142bc99f0

// @f4 0x142bc99f0
// `HUDMode::QWorkshopMode'::`2'::`dynamic atexit destructor for 'WorkshopModeMode''
namespace f4m_142bc9a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopModeMode_f;
void BSFixedString_dtor(void *object);

void QWorkshopMode_2_destroy_WorkshopModeMode() { BSFixedString_dtor(&WorkshopModeMode_f); }
}   // namespace f4m_142bc9a00

// @f4 0x142bc9a00
// `anonymous namespace'::`dynamic atexit destructor for 'pActionPointsMeterModesA''
namespace f4m_142bc9a10 {
// src: reasoned name. An engine string handle (8 bytes).
struct StringHandle_142bc9a10 {
    void* data;
};
extern StringHandle_142bc9a10 pActionPointsMeterModesA_f[7];
void BSFixedString_dtor(StringHandle_142bc9a10* string);  // releases a string

// Destroys the 7 strings of the global array at 0x145a62638 at exit, last first.
void destroy_pActionPointsMeterModesA()
{
    StringHandle_142bc9a10* string = pActionPointsMeterModesA_f + 7;
    int count = 6;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
}   // namespace f4m_142bc9a10

// @f4 0x142bc9a40
// `anonymous namespace'::`dynamic atexit destructor for 'pActivatePromptModesA''
namespace f4m_142bc9a50 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t pItemInfoListModesA_f;

extern "C" void destroy_pActivatePromptModesA()
{
    uint8_t* p = &pItemInfoListModesA_f;
    int count = 9;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bc9a50

// @f4 0x142bc9a80
// `anonymous namespace'::`dynamic atexit destructor for 'pActiveEffectsWidgetModesA''
namespace f4m_142bc9a90 {
struct FixedStringHandle_142bc9a90;
void BSFixedString_dtor(FixedStringHandle_142bc9a90* str);

extern char pExplosiveIndicatorsModesA_f;

void destroy_pActiveEffectsWidgetModesA()
{
    char* cursor = &pExplosiveIndicatorsModesA_f;
    int i = 8;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9a90

// @f4 0x142bc9ac0
// `anonymous namespace'::`dynamic atexit destructor for 'pAmmoTextModesA''
namespace f4m_142bc9ad0 {
struct FixedStringHandle_142bc9ad0;
void BSFixedString_dtor(FixedStringHandle_142bc9ad0* str);

extern uint8_t pExplosiveAmmoTextModesA_f;

void destroy_pAmmoTextModesA()
{
    char* cursor = (char*)&pExplosiveAmmoTextModesA_f;
    int i = 7;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9ad0*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9ad0

// @f4 0x142bc9b00
// `anonymous namespace'::`dynamic atexit destructor for 'pCompassModesA''
namespace f4m_142bc9b10 {
struct FixedStringHandle_142bc9b10 {
    uint64_t unk00;   
};

void BSFixedString_dtor(FixedStringHandle_142bc9b10* str);

extern FixedStringHandle_142bc9b10 pFQMModesA_f;

void destroy_pCompassModesA()
{
    FixedStringHandle_142bc9b10* cursor = &pFQMModesA_f;
    int i = 3;
    do {
        --cursor;
        BSFixedString_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9b10

// @f4 0x142bc9b40
// `anonymous namespace'::`dynamic atexit destructor for 'pCritMeterModesA''
namespace f4m_142bc9b50 {
struct FixedStringHandle_142bc9b50;

void BSFixedString_dtor(FixedStringHandle_142bc9b50* str);

extern uint8_t pActivatePromptModesA_f;

void destroy_pCritMeterModesA()
{
    char* cursor = (char*)&pActivatePromptModesA_f;
    int i = 2;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9b50*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9b50

// @f4 0x142bc9b80
// `anonymous namespace'::`dynamic atexit destructor for 'pCrosshairModesA''
namespace f4m_142bc9b90 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t pMessagesModesA_f;

extern "C" void destroy_pCrosshairModesA()
{
    uint8_t* p = &pMessagesModesA_f;
    int count = 9;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bc9b90

// @f4 0x142bc9bc0
// `anonymous namespace'::`dynamic atexit destructor for 'pDefaultModesA''
namespace f4m_142bc9bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pDefaultModesA_f;
void BSFixedString_dtor(void *object);

void destroy_pDefaultModesA() { BSFixedString_dtor(&pDefaultModesA_f); }
}   // namespace f4m_142bc9bd0

// @f4 0x142bc9bd0
// `anonymous namespace'::`dynamic atexit destructor for 'pDirectionalHitIndicatorsModesA''
namespace f4m_142bc9be0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9be0;

extern uint8_t pFlashLightWidgetModesA_f;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

void destroy_pDirectionalHitIndicatorsModesA()
{
    char* cursor = (char*)&pFlashLightWidgetModesA_f;
    int i = 4;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9be0*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9be0

// @f4 0x142bc9c10
// `anonymous namespace'::`dynamic atexit destructor for 'pEnemyHealthMeterModesA''
namespace f4m_142bc9c20 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9c20;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t pCrosshairModesA_f;

void destroy_pEnemyHealthMeterModesA()
{
    char* cursor = (char*)&pCrosshairModesA_f;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9c20*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9c20

// @f4 0x142bc9c50
// `anonymous namespace'::`dynamic atexit destructor for 'pExperienceMeterModesA''
namespace f4m_142bc9c60 {
void BSFixedString_dtor(BSFixedString* string);

// Table of fourteen engine strings built at startup.
extern BSFixedString pExperienceMeterModesA_f[14];

// At-exit teardown of the string table, last entry first.
void destroy_pExperienceMeterModesA()
{
    BSFixedString* string = pExperienceMeterModesA_f + 14;
    for (int count = 13; count >= 0; --count)
    {
        --string;
        BSFixedString_dtor(string);
    }
}
}   // namespace f4m_142bc9c60

// @f4 0x142bc9c90
// `anonymous namespace'::`dynamic atexit destructor for 'pExplosiveAmmoTextModesA''
namespace f4m_142bc9ca0 {
void BSFixedString_dtor(BSFixedString* str);

// Element array of the HUD mode list, released from the back.
extern BSFixedString pDirectionalHitIndicatorsModesA_f;  // src: PDB 1.10.155

// Dynamic atexit destructor for the explosive ammo text mode strings.
void ExplosiveAmmoTextModesDestructor()  // src: PDB 1.10.155
{
	BSFixedString* item = &pDirectionalHitIndicatorsModesA_f;

	for (int i = 8; i >= 0; --i)
		BSFixedString_dtor(--item);
}
}   // namespace f4m_142bc9ca0

// @f4 0x142bc9cd0
// `anonymous namespace'::`dynamic atexit destructor for 'pExplosiveIndicatorsModesA''
namespace f4m_142bc9ce0 {
// src: reasoned name. An engine string handle (8 bytes).
struct StringHandle_142bc9ce0 {
    void* data;
};
extern StringHandle_142bc9ce0 pExplosiveIndicatorsModesA_f[5];
void BSFixedString_dtor(StringHandle_142bc9ce0* string);  // releases a string

// Destroys the 5 strings of the global array at 0x145a62998 at exit, last first.
void destroy_pExplosiveIndicatorsModesA()
{
    StringHandle_142bc9ce0* string = pExplosiveIndicatorsModesA_f + 5;
    int count = 4;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
}   // namespace f4m_142bc9ce0

// @f4 0x142bc9d10
// `anonymous namespace'::`dynamic atexit destructor for 'pFQMModesA''
namespace f4m_142bc9d20 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9d20;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t pPerkVaultBoyModesA_f;

void destroy_pFQMModesA()
{
    char* cursor = (char*)&pPerkVaultBoyModesA_f;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9d20*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9d20

// @f4 0x142bc9d50
// `anonymous namespace'::`dynamic atexit destructor for 'pFlashLightWidgetModesA''
namespace f4m_142bc9d60 {
extern unsigned char pTutorialTextModesA_f[];

extern "C" void BSFixedString_dtor(unsigned char* p);

// Destroys the eight fixed strings of the widget-mode table in reverse order.
// Real name: `anonymous namespace'::`dynamic atexit destructor for 'pFlashLightWidgetModesA''  // src: PDB 1.10.155
void FlashLightWidgetModesAtexitDestructor()
{
    unsigned char* p = pTutorialTextModesA_f;
    for (int i = 7; i >= 0; --i) {
        p -= 8;
        BSFixedString_dtor(p);
    }
}
}   // namespace f4m_142bc9d60

// @f4 0x142bc9d90
// `anonymous namespace'::`dynamic atexit destructor for 'pHealthMeterModesA''
namespace f4m_142bc9da0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9da0 {
    void* unk00; 
};

extern FixedStringHandle_142bc9da0 pEnemyHealthMeterModesA_f;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

void destroy_pHealthMeterModesA()
{
    FixedStringHandle_142bc9da0* cursor = &pEnemyHealthMeterModesA_f;
    int count = 7;
    do {
        --cursor;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)cursor);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bc9da0

// @f4 0x142bc9dd0
// `anonymous namespace'::`dynamic atexit destructor for 'pHitIndicatorModesA''
namespace f4m_142bc9de0 {
struct FixedStringHandle_142bc9de0;

void BSFixedString_dtor(FixedStringHandle_142bc9de0* str);

extern uint8_t pCompassModesA_f;

void destroy_pHitIndicatorModesA()
{
    char* cursor = (char*)&pCompassModesA_f;
    int index = 3;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9de0*)cursor);
        --index;
    } while (index >= 0);
}
}   // namespace f4m_142bc9de0

// @f4 0x142bc9e10
// `anonymous namespace'::`dynamic atexit destructor for 'pItemInfoListModesA''
namespace f4m_142bc9e20 {
struct FixedStringHandle_142bc9e20;
void BSFixedString_dtor(FixedStringHandle_142bc9e20* str);

extern uint8_t pHitIndicatorModesA_f;

void destroy_pItemInfoListModesA()
{
    char* cursor = (char*)&pHitIndicatorModesA_f;
    int i = 5;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9e20*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9e20

// @f4 0x142bc9e50
// `anonymous namespace'::`dynamic atexit destructor for 'pLocationTextModesA''
namespace f4m_142bc9e60 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9e60;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t pHealthMeterModesA_f;

void destroy_pLocationTextModesA()
{
    char* cursor = (char*)&pHealthMeterModesA_f;
    int i = 6;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9e60*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9e60

// @f4 0x142bc9e90
// `anonymous namespace'::`dynamic atexit destructor for 'pMessagesModesA''
namespace f4m_142bc9ea0 {
struct FixedStringHandle_142bc9ea0;
void BSFixedString_dtor(FixedStringHandle_142bc9ea0* str);

extern uint8_t pActionPointsMeterModesA_f;

void destroy_pMessagesModesA()
{
    char* cursor = (char*)&pActionPointsMeterModesA_f;
    int i = 20;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9ea0*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9ea0

// @f4 0x142bc9ed0
// `anonymous namespace'::`dynamic atexit destructor for 'pPerkVaultBoyModesA''
namespace f4m_142bc9ee0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9ee0;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t pQuestUpdateModesA_f;

void destroy_pPerkVaultBoyModesA()
{
    char* cursor = (char*)&pQuestUpdateModesA_f;
    int count = 0x13;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9ee0*)cursor));
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bc9ee0

// @f4 0x142bc9f10
// `anonymous namespace'::`dynamic atexit destructor for 'pPowerArmorGeometryModesA''
namespace f4m_142bc9f20 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9f20;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern char pLocationTextModesA_f;

void destroy_pPowerArmorGeometryModesA()
{
    char* cursor = &pLocationTextModesA_f;
    int i = 8;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9f20*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9f20

// @f4 0x142bc9f50
// `anonymous namespace'::`dynamic atexit destructor for 'pQuestUpdateModesA''
namespace f4m_142bc9f60 {
struct FixedStringHandle_142bc9f60;
void BSFixedString_dtor(FixedStringHandle_142bc9f60* str);

extern uint8_t pActiveEffectsWidgetModesA_f;

void destroy_pQuestUpdateModesA()
{
    char* cursor = (char*)&pActiveEffectsWidgetModesA_f;
    int i = 19;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9f60*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9f60

// @f4 0x142bc9f90
// `anonymous namespace'::`dynamic atexit destructor for 'pRadiationMeterModesA''
namespace f4m_142bc9fa0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9fa0;

extern uint8_t pExperienceMeterModesA_f;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

void destroy_pRadiationMeterModesA()
{
    char* cursor = (char*)&pExperienceMeterModesA_f;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9fa0*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9fa0

// @f4 0x142bc9fd0
// `anonymous namespace'::`dynamic atexit destructor for 'pStealthMeterModesA''
namespace f4m_142bc9fe0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bc9fe0;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t pPowerArmorGeometryModesA_f;

void destroy_pStealthMeterModesA()
{
    char* cursor = (char*)&pPowerArmorGeometryModesA_f;
    int i = 4;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bc9fe0*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bc9fe0

// @f4 0x142bca010
// `anonymous namespace'::`dynamic atexit destructor for 'pSubtitlesModesA''
namespace f4m_142bca020 {
struct FixedStringHandle_142bca020;
void BSFixedString_dtor(FixedStringHandle_142bca020* str);

extern uint8_t pCritMeterModesA_f;

void destroy_pSubtitlesModesA()
{
    char* cursor = (char*)&pCritMeterModesA_f;
    int i = 0xe;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bca020*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bca020

// @f4 0x142bca050
// `anonymous namespace'::`dynamic atexit destructor for 'pTutorialTextModesA''
namespace f4m_142bca060 {
class BSFixedString
{
public:
    void* m_data;
    ~BSFixedString();
};

extern BSFixedString pVaultBoyConditionImageModesA_f[];

// src: PC_PDB_2019 0x142bca060
void destroy_pTutorialTextModesA()
{
    BSFixedString* item = pVaultBoyConditionImageModesA_f;
    int remaining = 20;
    do
    {
        --item;
        item->~BSFixedString();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bca060

// @f4 0x142bca090
// `anonymous namespace'::`dynamic atexit destructor for 'pVaultBoyConditionImageModesA''
namespace f4m_142bca0a0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bca0a0;
void BSFixedString_dtor(FixedStringHandle_142bc9a90*);

extern uint8_t DAT_145a62b88;

void destroy_pVaultBoyConditionImageModesA()
{
    char* cursor = (char*)&DAT_145a62b88;
    int i = 5;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bca0a0*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bca0a0
