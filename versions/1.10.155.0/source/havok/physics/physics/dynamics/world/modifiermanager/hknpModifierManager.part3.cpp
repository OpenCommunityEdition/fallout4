#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a4bb0
// hknpModifierManager::hknpModifierManager   hknpmodifiermanager.cpp:27
namespace f4m_1416a4bc0 {
struct Elem_1416a4bc0 { char pad[0x88]; };
void hknpModifierManager_ModifierEntries_ctor(Elem_1416a4bc0* self) throw();
void* hkString_memSet(void* dst, int value, uint32_t size) throw();

struct Block_1416a4bc0
{
    Elem_1416a4bc0 elems[10];
    uint64_t slots[19];
    uint64_t last;
    uint32_t count;
    char buf[0x20];
};

Block_1416a4bc0* hknpModifierManager_ctor(Block_1416a4bc0* self)
{
    Elem_1416a4bc0* e = self->elems;
    for (int i = 9; i >= 0; --i)
        hknpModifierManager_ModifierEntries_ctor(e++);
    self->last = 0;
    self->slots[0] = 0;
    self->slots[1] = 0;
    self->slots[2] = 0;
    self->slots[3] = 0;
    self->slots[4] = 0;
    self->slots[5] = 0;
    self->slots[6] = 0;
    self->slots[7] = 0;
    self->slots[8] = 0;
    self->slots[9] = 0;
    self->slots[10] = 0;
    self->slots[11] = 0;
    self->slots[12] = 0;
    self->slots[13] = 0;
    self->slots[14] = 0;
    self->slots[15] = 0;
    self->slots[16] = 0;
    self->slots[17] = 0;
    self->slots[18] = 0;
    self->count = 0;
    hkString_memSet(self->buf, 0, 0x20);
    return self;
}
}   // namespace f4m_1416a4bc0

// @f4 0x1416a4de0
// hknpModifierManager::removeModifier   hknpmodifiermanager.cpp:101
namespace f4m_1416a4df0 {
class hknpModifier
{
public:
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() const;
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    void removeModifier(hknpModifier* modifier);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a4df0
void hknpModifierManager::removeModifier(hknpModifier* modifier)
{
    int enabledFunctions = modifier->getEnabledFunctions();
    for (int f = 0; enabledFunctions; f++, enabledFunctions >>= 1)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            hknpCollisionFlags allFlags;
            allFlags.clear();
            int d = 0;
            for (int i = 0; i < entries.m_numModifiers; i++)
            {
                if (entries.m_entries[i].m_modifier != modifier)
                {
                    allFlags.orWith(entries.m_entries[i].m_enablingFlags.get());
                    entries.m_entries[d++] = entries.m_entries[i];
                }
            }
            entries.m_numModifiers = d;
            entries.m_allEnablingFlags = allFlags;
        }
    }
}
}   // namespace f4m_1416a4df0

// @f4 0x1416a4e90
// hknpModifierManager::setSolver   hknpmodifiermanager.cpp:133
namespace f4m_1416a4ea0 {
// src: reasoned layout: eight pointer slots at +0x568
struct Owner_1416a4ea0 {
    char unk000[0x568];
    void* slots[8];  // 568
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void hknpModifierManager_setSolver(Owner_1416a4ea0* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace f4m_1416a4ea0

// @f4 0x1416a4eb0
// hknpModifierManager::setCollisionDetector   hknpmodifiermanager.cpp:144
namespace f4m_1416a4ec0 {
// src: reasoned layout: eight pointer slots at +0x5a8
struct Owner_1416a4ec0 {
    char unk000[0x5a8];
    void* slots[8];  // 5a8
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void hknpModifierManager_setCollisionDetector(Owner_1416a4ec0* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace f4m_1416a4ec0

// @f4 0x1416a5000
// hknpModifierManager::addModifier   hknpmodifiermanager.cpp:66
namespace f4m_1416a5010 {
class hknpModifier
{
public:
    virtual ~hknpModifier();
};

struct hknpCollisionFlags : public hkFlags<int, int>
{
};

class hknpModifierManager
{
public:
    enum Priority
    {
        PRIORITY_HIGHER = 0,
        PRIORITY_NORMAL = 1
    };

    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

protected:
    void addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a5010
void hknpModifierManager::addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority)
{
    for (int f = 0; enabledFunctions; enabledFunctions >>= 1, f++)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            int i = entries.m_numModifiers;
            if (i == 8)
                __debugbreak();
            entries.m_numModifiers = i + 1;
            if (priority == PRIORITY_HIGHER)
            {
                for (; i > 0; i--)
                    entries.m_entries[i] = entries.m_entries[i - 1];
            }
            entries.m_allEnablingFlags.orWith(enablingFlags.get());
            entries.m_entries[i].m_enablingFlags = enablingFlags;
            entries.m_entries[i].m_modifier = modifier;
        }
    }
}
}   // namespace f4m_1416a5010
