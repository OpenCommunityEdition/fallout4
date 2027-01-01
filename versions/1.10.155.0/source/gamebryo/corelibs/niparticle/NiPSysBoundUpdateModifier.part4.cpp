#include "f4_common.h"
#include <stddef.h>
#include <type_traits>
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c6b540
// NiPSysBoundUpdateModifier::CreateClone   nipsysboundupdatemodifier.cpp:364
namespace f4m_141c6b550 {
// NiPSysBoundUpdateModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base modifier members, then
// sets the update skip count through its setter.

extern __declspec(thread) uint32_t etMemContextS;

struct NiCloningProcess;

struct NiPSysBoundUpdateModifier
{
	void* vtbl;
	char pad08[0x28];
	uint16_t updateSkip;    // +0x30
	uint16_t updateCount;   // +0x32
	char pad34[4];
	void* system;           // +0x38
};

extern void* DAT_142e28b38;  // NiPSysBoundUpdateModifier vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);
void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t updateSkip);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c6b550
{
	explicit ContextSave_FUN_141c6b550(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysBoundUpdateModifier_CreateClone(NiPSysBoundUpdateModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c6b550 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysBoundUpdateModifier), 0, false);
	NiPSysBoundUpdateModifier* clone;
	if (memory) {
		NiPSysModifier_ctor(memory);
		clone = (NiPSysBoundUpdateModifier*)memory;
		clone->vtbl = &DAT_142e28b38;
		clone->updateSkip = 0;
		clone->updateCount = 0;
		clone->system = 0;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	NiPSysBoundUpdateModifier_SetUpdateSkip(clone, self->updateSkip);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c6b550

// @f4 0x141c6b860
// NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier   nipsysboundupdatemodifier.cpp:32
namespace f4m_141c6b870 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is NiPSysModifier_ctor_2.
class NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_FUN_141c651d0();

	char pad08[0x30 - 0x8];
};

// src: RTTI (class name)
class NiPSysBoundUpdateModifier : public NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysBoundUpdateModifier(const char* name, uint16_t order) throw();
	virtual ~NiPSysBoundUpdateModifier();

	uint16_t updateSkip;	// 0x30
	uint16_t counter;		// 0x32
	char pad34[4];
	void* bound;			// 0x38
};

void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t order) throw();

NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier(const char* name, uint16_t order) throw()
	: NiPSysModifier_FUN_141c651d0(BSFixedString(name), 0x1b58)
{
	counter = 0;
	bound = 0;
	updateSkip = order;
	NiPSysBoundUpdateModifier_SetUpdateSkip(this, order);
}
}   // namespace f4m_141c6b870

// @f4 0x141c6c6e0
// NiMin   nimath.inl:137
namespace f4m_141c6c6f0 {
// Returns the smaller of two signed values.
int NiMin(int a, int b)
{
    return a < b ? a : b;
}
}   // namespace f4m_141c6c6f0

// @f4 0x141c6c730
// NiPSysBoundUpdateModifier::SetUpdateSkip   nipsysboundupdatemodifier.inl:21
namespace f4m_141c6c740 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager*, unsigned*);
void* MemoryManager_Allocate(HeapManager*, size_t, unsigned, bool);
void MemoryManager_Deallocate(HeapManager*, void*, bool);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
    void clear() {
        center = NiPoint3_ZERO;
        radius = 0.0f;
    }
    static void* operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete[](void* data) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
};
struct NiPSysBoundUpdateModifier {
    char modifierData[0x30];
    short updateSkip;
    NiBound* bounds;
};

void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* modifier, short updateSkip) {
    modifier->updateSkip = updateSkip;
    delete[] modifier->bounds;
    short count = updateSkip > 1 ? updateSkip : short(1);
    modifier->bounds = new NiBound[count];
    for (int i = 0; i < count; ++i)
        modifier->bounds[i].clear();
}
}   // namespace f4m_141c6c740

// @f4 0x142af2fe0
// `dynamic initializer for 'NiPSysBoundUpdateModifier::ms_RTTI''   nipsysboundupdatemodifier.cpp:26
namespace f4m_142af2ff0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoundUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoundUpdateModifier type by name.  src: STRING "NiPSysBoundUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoundUpdateModifier_ms_RTTI, "NiPSysBoundUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2ff0
