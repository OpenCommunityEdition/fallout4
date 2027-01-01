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
