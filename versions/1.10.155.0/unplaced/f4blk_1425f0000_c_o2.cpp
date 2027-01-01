#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"


// 1.10.163: 0x1425fc510
namespace f4m_1425fc510 {
// src: PC_PDB_2019 0x1425fc510 -- bnet::FixedString append
// (name inferred from the "Appending FixedString with nullptr" literal)

extern "C" {
    extern void* const DAT_1465a22c8;
    extern int DAT_1438b09d4;
    extern int DAT_1438b09d8;
    extern char const DAT_1430383c0[];
}

namespace bnet {

class BdkMemoryLogT;

enum LoggerSeverity {
    LoggerSeverity_Info = 0,
    LoggerSeverity_Warning = 4,
};

class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity severity, char const* format, ...);
};

} // namespace bnet

struct FixedString_1425fc510 {
    uint64_t m_pad00;
    size_t   m_length;
    char     m_data[0x200];
};

void FUN_1425fc510(FixedString_1425fc510* self, char const* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        size_t room = 0x1ff - self->m_length;
        size_t n = std::min(room, count);
        memcpy(self->m_data + self->m_length, source, n);
        self->m_length += n;
        self->m_data[self->m_length] = 0;
    } else {
        if (!count)
            return;
        if (DAT_1465a22c8 && (int)DAT_1438b09d4 <= 4 && (int)DAT_1438b09d8 >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>(
                bnet::LoggerSeverity_Warning, DAT_1430383c0,
                "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425fc510

// 1.10.163: 0x1425fc610
namespace f4m_1425fc610 {
// A polymorphic object whose fifth virtual function takes one 64-bit argument.
struct VirtualTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint64_t arg);
};

// FUN_1425fc610: forwards to the object that contains this sub-object, 0x120 bytes before it.  src: reasoned name (placeholder kept)
void FUN_1425fc610(char* self)
{
    VirtualTarget* owner = (VirtualTarget*)(self - 0x120);
    owner->unk20(0x3000000000008ULL);
}
}   // namespace f4m_1425fc610

// 1.10.163: 0x1425fc900
namespace f4m_1425fc900 {
struct Slot_1425fc900 {
    char bytes[0x18];
};

struct Queue_1425fc900 {
    void* vtable;
    int current;
    int unusedC;
    Slot_1425fc900 slots[1];
};

void FUN_1425fc920(Slot_1425fc900* slot, void* argument);

// Hands the queue's current slot (0x18-byte slots from +0x10, index at +0x8) and the argument to FUN_1425fc920.
void FUN_1425fc900(Queue_1425fc900* queue, void* argument)
{
    FUN_1425fc920(&queue->slots[queue->current], argument);
}
}   // namespace f4m_1425fc900

// 1.10.163: 0x1425fc920
namespace f4m_1425fc920 {
extern "C" void FUN_1425ecf50(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1425fc920(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425fc920

// 1.10.163: 0x1425fc9b0
namespace f4m_1425fc9b0 {
struct EmptyTag {};

extern void FUN_1425fc920(uint64_t, uint64_t);

void FUN_1425fc9b0(int64_t argument1, uint64_t job, EmptyTag tag)
{
  int64_t index = (int64_t)*(int *)(argument1 + 8);
  char *element = (char *)argument1 + index * 0x18;
  FUN_1425fc920((uint64_t)(element + 0x10), job);
}
}   // namespace f4m_1425fc9b0

// 1.10.163: 0x1425fc9e0
namespace f4m_1425fc9e0 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fc9e0(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fc9e0

// 1.10.163: 0x1425fca00
namespace f4m_1425fca00 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca00(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca00

// 1.10.163: 0x1425fca20
namespace f4m_1425fca20 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca20(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca20

// 1.10.163: 0x1425fca40
namespace f4m_1425fca40 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca40(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca40

// 1.10.163: 0x1425fca60
namespace f4m_1425fca60 {
struct Object {
    uint8_t pad0[0x8];
    int64_t value;
};

int64_t FUN_1425fca60(Object* obj)
{
    return _InterlockedOr64(&obj->value, 0);
}
}   // namespace f4m_1425fca60

// 1.10.163: 0x1425fca80
namespace f4m_1425fca80 {
struct FUN_1425fca80_Entry
{
    uint8_t data[0x18];
};

// Reasoned: the current entry (index at 0x08, 24-byte entries from 0x10).
struct FUN_1425fca80_List
{
    FUN_1425fca80_Entry* FUN_1425fca80();

    uint64_t            unk00;
    int32_t             current; // 0x08
    uint32_t            unk0C;
    FUN_1425fca80_Entry entries[1]; // 0x10
};

FUN_1425fca80_Entry* FUN_1425fca80_List::FUN_1425fca80()
{
    return &entries[current];
}
}   // namespace f4m_1425fca80

// 1.10.163: 0x1425fcaa0
namespace f4m_1425fcaa0 {
extern "C" float DAT_142c5bf74;
extern "C" float DAT_142c48d60;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float FUN_1425fcaa0(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_1425fcaa0

// 1.10.163: 0x1425fcac0
namespace f4m_1425fcac0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fcac0(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1425fcac0

// 1.10.163: 0x1425fcad0
namespace f4m_1425fcad0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fcad0(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1425fcad0

// 1.10.163: 0x1425fcae0
namespace f4m_1425fcae0 {
// The lock at +0x188 of the owner; locked and unlocked out of line.
struct OwnerLock {
    uint32_t uiState;
};

void FUN_142649b00(OwnerLock* apLock);   // lock
void FUN_142649b60(OwnerLock* apLock);   // unlock

template <class T>
struct OwnerLockPolicy {
    static void Lock(T& arLock) { FUN_142649b00(&arLock); }
    static void Unlock(T& arLock) { FUN_142649b60(&arLock); }
};

// bnet::UserLock, named after its destructor.
class FUN_1425fc110 {
public:
    ~FUN_1425fc110();

    void* pData;
};

typedef FUN_1425fc110 UserLock;

class Source {
public:
    UserLock FUN_14264c040();   // builds the value into the caller's slot

    char pad00[0x10];
};

namespace bnet {
class UserProcessor {
public:
    UserLock GetUser();

    char pad000[0x178];
    Source kSource;      // 0x178
    OwnerLock kLock;     // 0x188
};
}

// src: PDB 1.10.155 0x1425fcae0
UserLock bnet::UserProcessor::GetUser()
{
    BSAutoLock<OwnerLock, OwnerLockPolicy> lock(&kLock);
    return kSource.FUN_14264c040();
}
}   // namespace f4m_1425fcae0

// 1.10.163: 0x1425fcb90
namespace f4m_1425fcb90 {
// Answers whether both of the queue's lists are empty (+0x10 equals +0x18 and +0x28 equals +0x30).
bool FUN_1425fcb90(const char* queue)
{
    const void* const* fields = reinterpret_cast<const void* const*>(queue);
    if (fields[2] == fields[3] && fields[5] == fields[6]) {
        return true;
    }
    return false;
}
}   // namespace f4m_1425fcb90

// 1.10.163: 0x1425fcbb0
namespace f4m_1425fcbb0 {
struct Object_1425fcbb0
{
    bool FUN_1425fcbb0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_1425fcbb0::FUN_1425fcbb0() const
{
    return first == last;
}
}   // namespace f4m_1425fcbb0

// 1.10.163: 0x1425fcbc0
namespace f4m_1425fcbc0 {
// Reasoned: atomically reads the flag (0x1a5cc) and returns whether it is set.
struct FUN_1425fcbc0_Object
{
    bool FUN_1425fcbc0();

    uint8_t       unk00[0x1a5cc];
    volatile long flag; // 0x1a5cc
};

bool FUN_1425fcbc0_Object::FUN_1425fcbc0()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace f4m_1425fcbc0

// 1.10.163: 0x1425fcbf0
namespace f4m_1425fcbf0 {
// Always false (a trivial override).
bool FUN_1425fcbf0()
{
    return false;
}
}   // namespace f4m_1425fcbf0

// 1.10.163: 0x1425fcc00
namespace f4m_1425fcc00 {
class NiObject {
public:
    bool IsValid();

    void* vtable;
};

bool NiObject::IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1425fcc00

// 1.10.163: 0x1425fcef0
namespace f4m_1425fcef0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
	unsigned __int64 u30;
};



unsigned __int64 FUN_1425fcef0(Object* apThis)
{

	return ((__int64)(apThis->u30 - apThis->u28) >> 4) + ((__int64)(apThis->u18 - apThis->u10) >> 4);
}
}   // namespace f4m_1425fcef0

// 1.10.163: 0x1425fcf10
namespace f4m_1425fcf10 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



unsigned __int64 FUN_1425fcf10(Object* apThis)
{

	return (__int64)(apThis->u8 - apThis->u0) >> 4;
}
}   // namespace f4m_1425fcf10

// 1.10.163: 0x1425fcf20
namespace f4m_1425fcf20 {
void FUN_1425fc630();

void FUN_1425fcf20(void)
{
    FUN_1425fc630();
    return;
}
}   // namespace f4m_1425fcf20

// 1.10.163: 0x1425fcf30
namespace f4m_1425fcf30 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1425fcf30(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1425fcf30
