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

// @f4 0x141cfd660
// BSPSysStripUpdateModifier::LoadBinary   bspsysstripupdatemodifier.cpp:107
namespace f4m_141cfd670 {
uint64_t NiPSysModifier_LoadBinary();
class DispatchInterface141cfd670_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSPSysStripUpdateModifier_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_LoadBinary();
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0x1f40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cfd670_33*>(value3)->Invoke(arg1 + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141cfd670

// @f4 0x141cfd6b0
// BSPSysStripUpdateModifier::LinkObject   bspsysstripupdatemodifier.cpp:116
namespace f4m_141cfd6c0 {
void NiPSysModifier_LinkObject();

void BSPSysStripUpdateModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141cfd6c0

// @f4 0x141cfd6c0
// BSPSysStripUpdateModifier::RegisterStreamables   bspsysstripupdatemodifier.cpp:121
namespace f4m_141cfd6d0 {
void NiPSysModifier_RegisterStreamables();

void BSPSysStripUpdateModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141cfd6d0

// @f4 0x141cfd6d0
// BSPSysStripUpdateModifier::SaveBinary   bspsysstripupdatemodifier.cpp:126
namespace f4m_141cfd6e0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void BSPSysStripUpdateModifier_SaveBinary(File* file);
};

void NiPSysModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSPSysStripUpdateModifier_SaveBinary(File* file)
{
    NiPSysModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfd6e0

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

// @f4 0x141cfd940
// BSPSysStripUpdateModifier::Initialize   bspsysstripupdatemodifier.cpp:58
namespace f4m_141cfd950 {
// Initializes a particle of strip particle data: the data's own initialization of that point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiPoint3;

// src: RTTI (NiPSysData)
class NiPSysData : public NiObject
{
};

// src: RTTI (BSStripPSysData)
class BSStripPSysData : public NiPSysData
{
public:
    void BSStripPSysData_InitializePoint(uint16_t particle);   // initializes a point of the strip
};

// src: RTTI (BSPSysStripUpdateModifier)
class BSPSysStripUpdateModifier : public NiObject
{
public:
    void BSPSysStripUpdateModifier_Initialize(NiPSysData* data, uint16_t particle, NiPoint3*);
};

void BSPSysStripUpdateModifier::BSPSysStripUpdateModifier_Initialize(NiPSysData* data, uint16_t particle, NiPoint3*)
{
    static_cast<BSStripPSysData*>(data)->BSStripPSysData_InitializePoint(particle);
}
}   // namespace f4m_141cfd950

// @f4 0x141cfd960
// BSPSysStripUpdateModifier::BSPSysStripUpdateModifier   bspsysstripupdatemodifier.cpp:36
namespace f4m_141cfd970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e34508[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPSysStripUpdateModifier_ctor();
};
// Base class constructor.
void NiPSysModifier_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPSysStripUpdateModifier_ctor()
{
    NiPSysModifier_ctor(this);
    vftable = DAT_142e34508;
    return this;
}
}   // namespace f4m_141cfd970

// @f4 0x141cfd990
// CreateNS_BSPSysStripUpdateModifier::Create   bspsysstripupdatemodifier.cpp:104
namespace f4m_141cfd9a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysStripUpdateModifier_CreateObject();

void CreateNS_BSPSysStripUpdateModifier_Create(void)
{
    BSPSysStripUpdateModifier_CreateObject();
    return;
}
}   // namespace f4m_141cfd9a0

// @f4 0x141cfd9a0
// BSPSysStripUpdateModifier::`scalar deleting destructor'
namespace f4m_141cfd9b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiPSysModifier_dtor(void* object);

// src: RTTI (BSPSysStripUpdateModifier, vtable slot 0 is its scalar deleting destructor)
class BSPSysStripUpdateModifier
{
public:
	virtual ~BSPSysStripUpdateModifier() { NiPSysModifier_dtor(this); }

	void* BSPSysStripUpdateModifier_scalar_deleting_destructor(unsigned int flags);
};

void* BSPSysStripUpdateModifier::BSPSysStripUpdateModifier_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cfd9b0

// @f4 0x141cfda00
// BSPSysStripUpdateModifier::GetRTTI   bspsysstripupdatemodifier.h:29
namespace f4m_141cfda10 {
struct NiRTTI;
extern const NiRTTI BSPSysStripUpdateModifier_ms_RTTI;

class BSPSysStripUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysStripUpdateModifier::GetRTTI() const
{
    return &BSPSysStripUpdateModifier_ms_RTTI;
}
}   // namespace f4m_141cfda10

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
