#include "f4_common.h"


// @f4 0x142ab5c10
// `dynamic initializer for 'Projectile::fMostCommonRadius1S''   projectile.cpp:167
namespace f4m_142ab5c20 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Registry_142ab5c20
{
    virtual void unk00();
    virtual void Register(void* entry) throw(); // slot 1
};

extern Registry_142ab5c20* SettingT_pCollection;
extern uint8_t             Projectile_fMostCommonRadius1S;

void SettingT_InitCollection() throw();
void destroy_fMostCommonRadius1S();
int  atexit_f(void (*function)()); // atexit

// Static initialiser: registers the entry in memory context 0x63.
int init_fMostCommonRadius1S()
{
    uint32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&Projectile_fMostCommonRadius1S);
    etMemContextS = previous;
    return atexit_f(destroy_fMostCommonRadius1S);
}
}   // namespace f4m_142ab5c20
