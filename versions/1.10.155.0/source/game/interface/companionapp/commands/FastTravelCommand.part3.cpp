#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f8620
// FastTravelCommand::Init   fasttravelcommand.cpp:46
namespace f4m_1409f8630 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* Json_Value_op_at(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FastTravelCommand_Init(ComputedAt28* record, void* source)
{
    record->value = Json_Value_asUInt(Json_Value_op_at(source, 0));
}
}   // namespace f4m_1409f8630

// @f4 0x1409f8650
// FastTravelCommand::DoValidate   fasttravelcommand.cpp:54
namespace f4m_1409f8660 {
class BSString_140044040;
class FastTravelCommand;
class MemoryManager;
class PipboyCommandResult;
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
namespace nsPipboyMenu { bool CheckHardcoreFastTravel(unsigned int); }
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};
class FastTravelCommand {
public:
    virtual PipboyCommandResult const * DoValidate() const;
};
class MemoryManager {
    friend class FastTravelCommand;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t * DAT_14372f038;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * pPlayer;

uint64_t FastTravelCommandResult_ctor(uint8_t *, uint32_t, bool, bool, uint8_t *);

bool PlayerCharacter_CanFastTravel(uint8_t *, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x1409f8660
PipboyCommandResult const * FastTravelCommand::DoValidate() const
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *this_00;
    uint8_t *v2;
    char *v3;
    struct { char *f0; uint32_t f1; } m_s18;

    v2 = (uint8_t *)0x0;
    m_s18.f0 = (char *)0x0;
    m_s18.f1 = 0;
    v1 = nsPipboyMenu::CheckHardcoreFastTravel(*(uint32_t *)(self + 0x28));
    if (!v1) {
        ((BSString_140044040 *)((uint8_t *)&m_s18.f0))->Set((char const *)((char *)(DAT_14372f038)), 0);
    }
    else {
        v1 = PlayerCharacter_CanFastTravel(pPlayer,*(uint32_t *)(self + 0x28), (uint8_t *)&m_s18.f0);
        if (v1) goto LAB_1409f86de;
    }
    v3 = "";
    if (m_s18.f0 != (char *)0x0) {
        v3 = m_s18.f0;
    }
    SendHUDMessage::ShowHUDMessage((char const *)(v3), (char const *)((char *)0x0), true, true);
LAB_1409f86de:
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        v2 = (uint8_t *) FastTravelCommandResult_ctor (this_00,*(uint32_t *)(self + 8),v1,v1, (uint8_t *)&m_s18.f0);
    }
    v3 = m_s18.f0;
    if (m_s18.f0 != (char *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v3)), false);
    }
    return (PipboyCommandResult const *)(v2);
}
}   // namespace f4m_1409f8660

// @f4 0x1409f88d0
// CheckHardcoreFastTravelCommand::Init   fasttravelcommand.cpp:100
namespace f4m_1409f88e0 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* Json_Value_op_at(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void CheckHardcoreFastTravelCommand_Init(ComputedAt28* record, void* source)
{
    record->value = Json_Value_asUInt(Json_Value_op_at(source, 0));
}
}   // namespace f4m_1409f88e0
