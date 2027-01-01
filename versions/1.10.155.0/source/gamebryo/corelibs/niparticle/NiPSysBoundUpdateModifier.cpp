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

// @f4 0x141c6b620
// NiPSysBoundUpdateModifier::CopyMembers   nipsysboundupdatemodifier.cpp:368
namespace f4m_141c6b630 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
};

void NiPSysModifier_CopyMembers();
void NiPSysBoundUpdateModifier_SetUpdateSkip(unsigned __int64, unsigned int);

void NiPSysBoundUpdateModifier_CopyMembers(Object* apThis, unsigned __int64 auiArg1)
{
	NiPSysModifier_CopyMembers();
	NiPSysBoundUpdateModifier_SetUpdateSkip(auiArg1, apThis->u30);
}
}   // namespace f4m_141c6b630

// @f4 0x141c6b660
// NiPSysBoundUpdateModifier::LoadBinary   nipsysboundupdatemodifier.cpp:381
namespace f4m_141c6b670 {
// NiPSysBoundUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the update skip count and applies it.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

void NiPSysModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream* stream);
void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t skip);

void NiPSysBoundUpdateModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	if (stream->fileVersion <= 0x0A010064) {
		uint16_t skip;
		StreamRead(stream, &skip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, skip);
	} else {
		StreamRead(stream, &self->updateSkip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, self->updateSkip);
	}
}
}   // namespace f4m_141c6b670

// @f4 0x141c6b6f0
// NiPSysBoundUpdateModifier::LinkObject   nipsysboundupdatemodifier.cpp:400
namespace f4m_141c6b700 {
void NiPSysModifier_LinkObject();

void NiPSysBoundUpdateModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141c6b700

// @f4 0x141c6b700
// NiPSysBoundUpdateModifier::RegisterStreamables   nipsysboundupdatemodifier.cpp:405
namespace f4m_141c6b710 {
// src: PC_PDB_2019 0x141c6b710
class NiStream;

class NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c6b710
bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
}   // namespace f4m_141c6b710

// @f4 0x141c6b710
// NiPSysBoundUpdateModifier::SaveBinary   nipsysboundupdatemodifier.cpp:410
namespace f4m_141c6b720 {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface141c6b720_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysBoundUpdateModifier_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c6b720_2c*>(value2)->Invoke(arg1 + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c6b720

// @f4 0x141c6b760
// NiPSysBoundUpdateModifier::IsEqual   nipsysboundupdatemodifier.cpp:417
namespace f4m_141c6b770 {
// NiPSysBoundUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both use the same update skip count.

struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other);

bool NiPSysBoundUpdateModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (other->updateSkip != self->updateSkip)
		return false;
	return true;
}
}   // namespace f4m_141c6b770

// @f4 0x141c6b7a0
// NiPSysBoundUpdateModifier::CreateObject   nipsysboundupdatemodifier.cpp:378
namespace f4m_141c6b7b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c6b7b0
{
    explicit ScopedMemoryContext_141c6b7b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c6b7b0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiPSysModifier_FUN_141c65180 : public NiObject
{
protected:
    NiPSysModifier_FUN_141c65180() throw();
public:
    char pad10[0x20];
};

class NiBound;

class NiPSysBoundUpdateModifier : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysBoundUpdateModifier() throw() : m_sUpdateSkip(0), m_usUpdateCount(0), m_pkSkipBounds(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    short m_sUpdateSkip;            // 0x30
    uint16_t m_usUpdateCount;       // 0x32
    NiBound* m_pkSkipBounds;        // 0x38
};

// src: PC_PDB_2019 0x141c6b7b0
NiObject* NiPSysBoundUpdateModifier::CreateObject()
{
    ScopedMemoryContext_141c6b7b0 context(0x3e);
    return new NiPSysBoundUpdateModifier;
}
}   // namespace f4m_141c6b7b0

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

// @f4 0x141c6b8d0
// NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier   nipsysboundupdatemodifier.cpp:37
namespace f4m_141c6b8e0 {
// The vftable stamped onto this object.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
extern "C" char DAT_142e28b38;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
extern "C" char DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* member, uint32_t zero);
extern "C" void NiPSysModifier_dtor(void* self);

// NiPSysBoundUpdateModifier.  src: RTTI
struct NiPSysBoundUpdateModifier {
    void* vtable;                 // 0x00
    uint8_t pad08[0x30];          // 0x08 .. 0x37
    void* member38;               // 0x38
};

// Destroy: restore the vftable, ensure the scrap heap is up, deregister the
// bound object, then chain to the base destructor.  src: reasoned name
void DestroyNiPSysBoundUpdateModifier(NiPSysBoundUpdateModifier* self)
{
    void* member = self->member38;
    self->vtable = &DAT_142e28b38;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, member, 0);
    NiPSysModifier_dtor(self);
}
}   // namespace f4m_141c6b8e0

// @f4 0x141c6bde0
// NiPSysBoundUpdateModifier::SetSystemPointer   nipsysboundupdatemodifier.cpp:347
namespace f4m_141c6bdf0 {
// Sets the modifier's particle system: clears the byte at +0x19D of the old system, sets it on the new one, then
// sets the system as any particle-system modifier.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiParticleSystem)
class NiParticleSystem : public NiObject
{
public:
    unsigned char unknown010[0x18D];
    bool unknown19D;   // 19D
};

// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Target).
class NiPSysModifier : public NiObject
{
public:
    void NiPSysModifier_SetSystemPointer(NiParticleSystem* system);   // sets the modifier's particle system

    unsigned char unknown010[0x10];
    NiParticleSystem* target;   // 020
};

// src: RTTI (NiPSysBoundUpdateModifier)
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    void NiPSysBoundUpdateModifier_SetSystemPointer(NiParticleSystem* system);
};

void NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier_SetSystemPointer(NiParticleSystem* system)
{
    if (target)
        target->unknown19D = false;
    if (system)
        system->unknown19D = true;
    NiPSysModifier::NiPSysModifier_SetSystemPointer(system);
}
}   // namespace f4m_141c6bdf0

// @f4 0x141c6be10
// NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier   nipsysboundupdatemodifier.cpp:43
namespace f4m_141c6be20 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
};
extern void* DAT_142e28b38[];
void NiPSysModifier_ctor(Object* apThis);

Object* NiPSysBoundUpdateModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = DAT_142e28b38;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c6be20

// @f4 0x141c6c5b0
// CreateNS_NiPSysBoundUpdateModifier::Create   nipsysboundupdatemodifier.cpp:378
namespace f4m_141c6c5c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBoundUpdateModifier_CreateObject();

void CreateNS_NiPSysBoundUpdateModifier_Create(void)
{
    NiPSysBoundUpdateModifier_CreateObject();
    return;
}
}   // namespace f4m_141c6c5c0

// @f4 0x141c6c5c0
// NiPSysBoundUpdateModifier::`scalar deleting destructor'
namespace f4m_141c6c5d0 {
// The engine heap: the one-time setup state and the manager block.  src: modding community
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The base modifier's destructor.  src: shared symbol map (NiPSysModifier vtable)
void NiPSysModifier_dtor(void* modifier);

// Returns a block to the engine heap, setting it up the first time.  src: modding community
inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, false);
}

// One bound kept per particle-system target: a centre and a radius, 16 bytes.
// src: reasoned name (the array the modifier allocates and this destructor frees)
struct NiBound {
    float x;
    float y;
    float z;
    float radius;
};

// The bound-update modifier of a particle system.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
class NiPSysBoundUpdateModifier {
public:
    virtual void Update(float deltaTime);
    ~NiPSysBoundUpdateModifier();

    uint32_t refCount;      // 0x08
    uint32_t unk0C;         // 0x0c
    void* name;             // 0x10
    void* unk18;            // 0x18
    void* target;           // 0x20
    uint32_t unk28;         // 0x28
    uint32_t unk2C;         // 0x2c
    uint16_t boundCount;    // 0x30
    uint16_t unk32;         // 0x32
    uint32_t unk34;         // 0x34
    NiBound* bounds;        // 0x38
};

NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier()
{
    FreeBlock(bounds);
    NiPSysModifier_dtor(this);
}

// src: RTTI (slot 0 of ??_7NiPSysBoundUpdateModifier@@6B@: the deleting destructor)
void* NiPSysBoundUpdateModifier_scalar_deleting_destructor(NiPSysBoundUpdateModifier* self, uint32_t flags)
{
    self->~NiPSysBoundUpdateModifier();

    if (flags & 1)
        FreeBlock(self);

    return self;
}
}   // namespace f4m_141c6c5d0

// @f4 0x141c6c6b0
// NiPSysBoundUpdateModifier::GetRTTI   nipsysboundupdatemodifier.h:31
namespace f4m_141c6c6c0 {
struct NiRTTI;
extern const NiRTTI NiPSysBoundUpdateModifier_ms_RTTI;

class NiPSysBoundUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoundUpdateModifier::GetRTTI() const
{
    return &NiPSysBoundUpdateModifier_ms_RTTI;
}
}   // namespace f4m_141c6c6c0

// @f4 0x141c6c6c0
// BSStripPSysData::StripData::NextIndex   bsstrippsysdata.h:141
namespace f4m_141c6c6d0 {
struct WrappedRange_141c6c6d0
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (next index, wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Next_141c6c6d0(const WrappedRange_141c6c6d0* range, int index)
{
    int wrapped = (index + 1) % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace f4m_141c6c6d0

// @f4 0x141c6c6e0
// NiMin   nimath.inl:137
namespace f4m_141c6c6f0 {
// Returns the smaller of two signed values.
int NiMin(int a, int b)
{
    return a < b ? a : b;
}
}   // namespace f4m_141c6c6f0

// @f4 0x141c6c6f0
// BSStripPSysData::StripData::NormalizeIndex   bsstrippsysdata.h:132
namespace f4m_141c6c700 {
struct WrappedRange_141c6c700
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (index wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Wrap_141c6c700(const WrappedRange_141c6c700* range, int index)
{
    int wrapped = index % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace f4m_141c6c700

// @f4 0x141c6c710
// NiParticlesData::QBound   niparticlesdata.h:172
namespace f4m_141c6c720 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    char unk20;
};

void* NiParticlesData_QBound(C* self)
{
    return &self->unk20;
}
}   // namespace f4m_141c6c720

// @f4 0x141c6c720
// NiParticleSystem::SetDynamicBounds   niparticlesystem.inl:121
namespace f4m_141c6c730 {
struct Obj {
    char m_pad[0x19d];
    unsigned char m_value;
};

void NiParticleSystem_SetDynamicBounds(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141c6c730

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
