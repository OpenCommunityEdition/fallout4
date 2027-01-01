#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b50130
// `anonymous namespace'::`dynamic initializer for 'fHUDQuadsOffset''   imagespaceeffecthudglass.cpp:78
namespace f4m_142b50140 {
// src: f4decomp symbol map: DestroyINISetting_fHUDQuadsOffset_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_InitCollection();
int atexit_f(void (*destructor)());
void DestroyINISetting_fHUDQuadsOffset_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_pCollection;
extern Setting DAT_1438cbb30;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    unsigned int saved;
};

void init_fHUDQuadsOffset()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_InitCollection();
        SettingT_pCollection->Add(&DAT_1438cbb30);
    }
    atexit_f(DestroyINISetting_fHUDQuadsOffset_Display);
}
}   // namespace f4m_142b50140
