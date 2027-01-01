#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141ba86e0
// NiPointLight::CreateObject   nipointlight.cpp:54
namespace f4m_141ba86f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiLight_FUN_141bb5ae0 {
public:
    NiLight_FUN_141bb5ae0() throw();
    virtual void Unk00();
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
};

class NiPointLight : public NiLight_FUN_141bb5ae0 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size, 0x10); }
    static void operator delete(void*) {}
    NiPointLight() : unk170(0), unk174(1.0f), unk178(2.0f) {}
    virtual ~NiPointLight() {}
    float unk170;
    float unk174;
    float unk178;
    uint32_t unk17c;
    void* unk180;
    void* unk188;
};

NiPointLight* NiPointLight_CreateObject()
{
    ContextSave context(0x3b);
    NiPointLight* result = new NiPointLight();
    context.Restore();
    return result;
}
}   // namespace f4m_141ba86f0

// @f4 0x142aeee10
// `dynamic initializer for 'NiPointLight::ms_RTTI''   nipointlight.cpp:19
namespace f4m_142aeee20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPointLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPointLight type by name.  src: STRING "NiPointLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPointLight_ms_RTTI, "NiPointLight", &NiLight_ms_RTTI);
}
}   // namespace f4m_142aeee20
