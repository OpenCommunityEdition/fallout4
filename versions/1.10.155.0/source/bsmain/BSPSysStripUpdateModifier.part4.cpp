#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfd580
// BSPSysStripUpdateModifier::CreateClone   bspsysstripupdatemodifier.cpp:94
namespace f4m_141cfd590 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e34508[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiPSysModifier_ctor(void* mem);
void NiPSysModifier_CopyMembers(void* self, void* prop, void* arg);
}

struct _141cfd590_Tls {
    uint32_t prev;
    _141cfd590_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141cfd590_Tls() {
        etMemContextS = prev;
    }
};

struct _141cfd590_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141cfd590(void* self, void* arg) {
    _141cfd590_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141cfd590_Obj* obj = (_141cfd590_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = DAT_142e34508;
    } else {
        obj = 0;
    }
    NiPSysModifier_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141cfd590

// @f4 0x141cfd770
// BSPSysStripUpdateModifier::CreateObject   bspsysstripupdatemodifier.cpp:104
namespace f4m_141cfd780 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e34508[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141cfd780 {
    uint32_t prev;
    AutoTag_141cfd780(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141cfd780() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141cfd780 {
    void* vtbl;
};

static inline void* GetMemMgr_141cfd780() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSPSysStripUpdateModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysStripUpdateModifier_141cfd780()
{
    AutoTag_141cfd780 guard(0x3b);
    CreatedObj_141cfd780* obj = (CreatedObj_141cfd780*)MemoryManager_Allocate(GetMemMgr_141cfd780(), 0x38, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = DAT_142e34508;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141cfd780

// @f4 0x141cfd8a0
// BSPSysStripUpdateModifier::Update   bspsysstripupdatemodifier.cpp:74
namespace f4m_141cfd8b0 {
// src: reasoned layout. The strip particle data the modifier updates (its active particle count at +0x14).
struct StripParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;  // 14
};

float BSStripPSysData_GetPointLastUpdateTime(StripParticleData* data, uint16_t index);  // the time of the particle's last strip point
void BSStripPSysData_UpdatePoints(StripParticleData* data, uint16_t index, float time, void* system, void* transform);  // adds a strip point

// src: RTTI (.?AVBSPSysStripUpdateModifier@@); fields from this function
class BSPSysStripUpdateModifier {
public:
    virtual ~BSPSysStripUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float updateDelta;  // 30
};

// src: RTTI (slot 40 of BSPSysStripUpdateModifier's vtable) and a reasoned name. Adds a new strip point to every
// active particle whose last point is older than the update interval.
bool Update(BSPSysStripUpdateModifier* modifier, float time, StripParticleData* data, void* system, void* unused,
            void* transform)
{
    int count = data->activeCount;
    for (uint16_t i = 0; i < count; ++i) {
        if (time - BSStripPSysData_GetPointLastUpdateTime(data, i) > modifier->updateDelta) {
            BSStripPSysData_UpdatePoints(data, i, time, system, transform);
        }
    }
    return true;
}
}   // namespace f4m_141cfd8b0

// @f4 0x142af5970
// `dynamic initializer for 'BSPSysStripUpdateModifier::ms_RTTI''   bspsysstripupdatemodifier.cpp:14
namespace f4m_142af5980 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysStripUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysStripUpdateModifier type by name.  src: STRING "BSPSysStripUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysStripUpdateModifier_ms_RTTI, "BSPSysStripUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af5980
