#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141bb5450
// NiIntegerExtraData::CreateClone   niintegerextradata.cpp:24
namespace f4m_141bb5460 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb5460
{
    explicit ScopedMemoryContext_141bb5460(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bb5460() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiExtraData (ctor at 0x141b965e0)
class NiExtraData_FUN_141b965e0
{
public:
    NiExtraData_FUN_141b965e0() throw();
    virtual ~NiExtraData_FUN_141b965e0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    void NiExtraData_CopyMembers(NiExtraData_FUN_141b965e0* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x18 - 0x8];
};

// src: RTTI
class NiIntegerExtraData : public NiExtraData_FUN_141b965e0
{
public:
    NiIntegerExtraData() throw() : value(0) {}
    virtual ~NiIntegerExtraData() throw();

    NiIntegerExtraData* NiIntegerExtraData_CreateClone(NiCloningProcess& cloning);   // CreateClone

    int value;      // 0x18
};

NiIntegerExtraData* NiIntegerExtraData::NiIntegerExtraData_CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141bb5460 context(0x3c);
    NiIntegerExtraData* clone = new NiIntegerExtraData;
    NiExtraData_CopyMembers(clone, cloning);
    clone->value = value;
    return clone;
}
}   // namespace f4m_141bb5460

// @f4 0x141bb5530
// NiIntegerExtraData::CopyMembers   niintegerextradata.cpp:28
namespace f4m_141bb5540 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

void NiExtraData_CopyMembers();

void NiIntegerExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	unsigned int v0 = apThis->u18;
	apArg1->u18 = v0;
}
}   // namespace f4m_141bb5540

// @f4 0x141bb5560
// NiIntegerExtraData::LoadBinary   niintegerextradata.cpp:41
namespace f4m_141bb5570 {
// The reader a stream pulls its bytes from; the sixth virtual function reads into a buffer.
class NiBinaryStream {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual size_t Read(void* buffer, size_t size) throw();

    uint64_t bytesRead;
};

class NiStream {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    NiBinaryStream* binary;
};

class NiExtraData {
public:
    void LoadBinary(NiStream& stream) throw();

    uint64_t storage[3];
};

class NiIntegerExtraData : public NiExtraData {
public:
    void NiIntegerExtraData_LoadBinary(NiStream& stream) throw();

    int32_t value;
};

// Loads the base data and then the integer from the stream.
void NiIntegerExtraData::NiIntegerExtraData_LoadBinary(NiStream& stream) throw()
{
    NiExtraData::LoadBinary(stream);
    NiBinaryStream* reader = stream.binary;
    reader->bytesRead += reader->Read(&value, 4);
}
}   // namespace f4m_141bb5570

// @f4 0x141bb55b0
// NiIntegerExtraData::LinkObject   niintegerextradata.cpp:47
namespace f4m_141bb55c0 {
void NiExtraData_LinkObject();

void NiIntegerExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bb55c0

// @f4 0x141bb55c0
// NiIntegerExtraData::RegisterStreamables   niintegerextradata.cpp:52
namespace f4m_141bb55d0 {
void NiExtraData_RegisterStreamables();

void NiIntegerExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bb55d0

// @f4 0x141bb55d0
// NiIntegerExtraData::SaveBinary   niintegerextradata.cpp:57
namespace f4m_141bb55e0 {
uint64_t NiExtraData_SaveBinary();
class DispatchInterface141bb55e0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiIntegerExtraData_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiExtraData_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb55e0_2c*>(value2)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb55e0

// @f4 0x141bb5620
// NiIntegerExtraData::IsEqual   niintegerextradata.cpp:63
namespace f4m_141bb5630 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiIntegerExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Integer Data).
class NiIntegerExtraData : public NiExtraData
{
public:
    bool NiIntegerExtraData_IsEqual(NiObject* object);

    uint32_t integerData;   // 018
};

bool NiIntegerExtraData::NiIntegerExtraData_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    if (integerData != static_cast<NiIntegerExtraData*>(object)->integerData)
        return false;
    return true;
}
}   // namespace f4m_141bb5630

// @f4 0x141bb5640
// NiIntegerExtraData::CreateObject   niintegerextradata.cpp:38
namespace f4m_141bb5650 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ObjectBase* base) throw();

// src: RTTI NiIntegerExtraData
extern void* DAT_142e16748[];

// src: RTTI NiIntegerExtraData
struct NiIntegerExtraData : ObjectBase {
    NiIntegerExtraData()
    {
        NiExtraData_ctor(this);
        vtable = DAT_142e16748;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiIntegerExtraData with the thread context set to 0x3c.
NiIntegerExtraData* NiIntegerExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiIntegerExtraData), 0, false);
    if (memory)
        return new (memory) NiIntegerExtraData();
    return nullptr;
}
}   // namespace f4m_141bb5650

// @f4 0x141bb5710
// NiIntegerExtraData::NiIntegerExtraData   niintegerextradata.inl:18
namespace f4m_141bb5720 {
// The constructor of NiIntegerExtraData: builds the base part, sets its own vtable and clears the 32-bit value at +0x18.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b965e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141bb5720 {
public:
    Base_141bb5720() { NiExtraData_ctor(); }
    virtual ~Base_141bb5720();

    void NiExtraData_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// src: RTTI
class NiIntegerExtraData : public Base_141bb5720 {
public:
    NiIntegerExtraData();
    virtual ~NiIntegerExtraData();

    uint32_t value;  // 18
};

NiIntegerExtraData::NiIntegerExtraData() : value(0)
{
}
}   // namespace f4m_141bb5720

// @f4 0x141bb5750
// NiIntegerExtraData::`scalar deleting destructor'
namespace f4m_141bb5760 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiIntegerExtraData, vtable slot 0 is its scalar deleting destructor)
class NiIntegerExtraData
{
public:
	virtual ~NiIntegerExtraData() { NiExtraData_dtor(this); }

	void* NiIntegerExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* NiIntegerExtraData::NiIntegerExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiIntegerExtraData::~NiIntegerExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bb5760

// @f4 0x141bb57b0
// NiIntegerExtraData::GetRTTI   niintegerextradata.h:24
namespace f4m_141bb57c0 {
struct NiRTTI;
extern const NiRTTI NiIntegerExtraData_ms_RTTI;

class NiIntegerExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiIntegerExtraData::GetRTTI() const
{
    return &NiIntegerExtraData_ms_RTTI;
}
}   // namespace f4m_141bb57c0

// @f4 0x142aef210
// `dynamic initializer for 'NiIntegerExtraData::ms_RTTI''   niintegerextradata.cpp:19
namespace f4m_142aef220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegerExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegerExtraData type by name.  src: STRING "NiIntegerExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegerExtraData_ms_RTTI, "NiIntegerExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aef220
