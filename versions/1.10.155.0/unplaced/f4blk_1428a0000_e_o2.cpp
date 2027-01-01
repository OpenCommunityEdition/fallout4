#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>


// 1.10.163: 0x1428aeb00
namespace f4m_1428aeb00 {
namespace Umbra {

// GateStateVector: one bit per gate, open or closed.
class GateStateVector {
public:
    void* getPtr() const;  // src: modding community (Buffout 4 PDB)

private:
    void* bits;
};

// The gate state bits.
void* GateStateVector::getPtr() const
{
    return bits;
}

}  // namespace Umbra
}   // namespace f4m_1428aeb00

// 1.10.163: 0x1428aeb10
namespace f4m_1428aeb10 {
// Reads the 8-byte value at the pointer rounded up to 8 bytes.
void* FUN_1428aeb10(char* pointer)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    return *slot;
}
}   // namespace f4m_1428aeb10

// 1.10.163: 0x1428aeb30
namespace f4m_1428aeb30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1428aeb30(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1428aeb30

// 1.10.163: 0x1428aeb40
namespace f4m_1428aeb40 {
void FUN_1428af2b0(char* a, char* b, char* c);

// Runs FUN_1428af2b0 on the 2-aligned second buffer and the 16-aligned first buffer (+0xf0).
int FUN_1428aeb40(char* first, char* second)
{
    char* a;
    if (!second) {
        a = 0;
    } else {
        a = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 1) & ~static_cast<uintptr_t>(1));
    }
    char* b = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428af2b0(a, b + 0xf0, b);
    return 0;
}
}   // namespace f4m_1428aeb40

// 1.10.163: 0x1428aec60
namespace f4m_1428aec60 {
struct Record_1428aec60 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aec60(Record_1428aec60* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aec60

// 1.10.163: 0x1428aec80
namespace f4m_1428aec80 {
struct Record_1428aec80 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aec80(Record_1428aec80* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aec80

// 1.10.163: 0x1428aeca0
namespace f4m_1428aeca0 {
struct Record_1428aeca0 { unsigned __int64 field00; int first; int second; };
unsigned __int64 FUN_1428aeca0(Record_1428aeca0* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace f4m_1428aeca0

// 1.10.163: 0x1428aecc0
namespace f4m_1428aecc0 {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t FUN_1428aecc0(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)(((uint8_t*)q) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace f4m_1428aecc0

// 1.10.163: 0x1428aed00
namespace f4m_1428aed00 {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t FUN_1428aed00(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)((((uint8_t*)q)) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace f4m_1428aed00

// 1.10.163: 0x1428aed40
namespace f4m_1428aed40 {
extern "C" uintptr_t FUN_1428aed40(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace f4m_1428aed40

// 1.10.163: 0x1428aed60
namespace f4m_1428aed60 {
struct Bits_1428aed60 {
    const uint32_t* words;
};

// True when bit index is set.
bool FUN_1428aed60(const Bits_1428aed60* bits, int32_t index)
{
    return (bits->words[index >> 5] & (1 << (index & 0x1F))) != 0;
}
}   // namespace f4m_1428aed60

// 1.10.163: 0x1428aed80
namespace f4m_1428aed80 {
struct UnkObject {
    void* unk00;
};

void* FUN_1428aed80(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428aed80

// 1.10.163: 0x1428aed90
namespace f4m_1428aed90 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_1428aed90(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1428aed90

// 1.10.163: 0x1428aeda0
namespace f4m_1428aeda0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}
}   // namespace f4m_1428aeda0

// 1.10.163: 0x1428aedb0
namespace f4m_1428aedb0 {
// Reads the count held at +8 of the 8-byte-aligned header found at or after a_memory (null stays null).
struct AlignedHeader
{
	void* unk00;
	uint32_t count;
};

uint32_t FUN_1428aedb0(void* a_memory)
{
	AlignedHeader* header = !a_memory ? 0 : reinterpret_cast<AlignedHeader*>((reinterpret_cast<uintptr_t>(a_memory) + 7) & ~static_cast<uintptr_t>(7));
	return header->count;
}
}   // namespace f4m_1428aedb0

// 1.10.163: 0x1428aedd0
namespace f4m_1428aedd0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF_1428aedd0(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}
}   // namespace f4m_1428aedd0

// 1.10.163: 0x1428aede0
namespace f4m_1428aede0 {
struct Obj {
    char m_pad_0x0[0x580];
    int m_value;
};

int FUN_1428aede0(Obj* self) { return self->m_value; }
}   // namespace f4m_1428aede0

// 1.10.163: 0x1428aedf0
namespace f4m_1428aedf0 {
// Returns the pointer stored at offset 0x10 of the object.
uint64_t FUN_1428aedf0(uint64_t* self)
{
    return self[2];
}
}   // namespace f4m_1428aedf0

// 1.10.163: 0x1428aee00
namespace f4m_1428aee00 {
// Object whose first pointer-sized field is handed back.
struct Unk1428aee00Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk1428aee00Holder {
    Unk1428aee00Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* FUN_1428aee00(Unk1428aee00Holder* holder) {
    return holder->unk00->unk00;
}
}   // namespace f4m_1428aee00

// 1.10.163: 0x1428aee10
namespace f4m_1428aee10 {
void* FUN_1428aee10(void* self) {
    return self;
}
}   // namespace f4m_1428aee10

// 1.10.163: 0x1428aee20
namespace f4m_1428aee20 {
void* FUN_1428aee20(void* self) {
    return self;
}
}   // namespace f4m_1428aee20

// 1.10.163: 0x1428aee30
namespace f4m_1428aee30 {
struct Row {
    int32_t x;
    int32_t y;
    int32_t z;
};

struct Block {
    char pad00[0x70];
    uint32_t rowsOffset;
};

struct IndexBox {
    volatile int32_t value;
};

struct Node {
    Block* volatile block;
    char pad08[0x48];
    IndexBox box;
};

void FUN_1428aee30(Node* node, int extra, Row* first, Row* second, Row* third)
{
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    Block* block = q->block;
    IndexBox& boxRef = q->box;
    int firstIndex = boxRef.value;
    Row* rows = (Row*)((char*)block + block->rowsOffset);
    *first = rows[firstIndex];
    int secondIndex = q->box.value + 1 + extra;
    extra += 2;
    *second = rows[secondIndex];
    int thirdIndex = q->box.value + extra;
    *third = rows[thirdIndex];
}
}   // namespace f4m_1428aee30

// 1.10.163: 0x1428aeed0
namespace f4m_1428aeed0 {
// A 16-byte record copied into the caller's array.  src: reasoned name
struct CopyRecord {
    uint32_t first;   // +0x00
    uint32_t second;  // +0x04
    uint32_t third;   // +0x08
    uint32_t fourth;  // +0x0C
};

// The inline record block the copy reads from.  src: reasoned name
struct RecordBlock {
    char pad00[0x40];
    CopyRecord records[1];  // +0x40
    char pad14C[0xFC];
    int count;              // +0x14C
};

// Copies the inline record array out of the source block and reports the count.
// src: reasoned name
void FUN_1428aeed0(void* block, CopyRecord* out, int* countOut)
{
    uint8_t* base;
    if (block == NULL)
        base = NULL;
    else
        base = reinterpret_cast<uint8_t*>(
            (reinterpret_cast<uintptr_t>(block) + 3) & ~static_cast<uintptr_t>(3));

    RecordBlock* parsed = reinterpret_cast<RecordBlock*>(base);
    *countOut = parsed->count;

    for (int index = 0; index < *countOut; ++index)
        out[index] = parsed->records[index];
}
}   // namespace f4m_1428aeed0

// 1.10.163: 0x1428aef30
namespace f4m_1428aef30 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt8ByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) & 0xfff;
}
}   // namespace f4m_1428aef30

// 1.10.163: 0x1428aef40
namespace f4m_1428aef40 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightDwordAt8ByC(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) >> 0xc;
}
}   // namespace f4m_1428aef40

// 1.10.163: 0x1428aef50
namespace f4m_1428aef50 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAtCByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[3]) & 0xfff;
}
}   // namespace f4m_1428aef50

// 1.10.163: 0x1428aef60
namespace f4m_1428aef60 {
struct Object_1428aef60 {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* FUN_1428aef60(Object_1428aef60* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace f4m_1428aef60

// 1.10.163: 0x1428aef80
namespace f4m_1428aef80 {
struct Object_1428aef80 {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* FUN_1428aef80(Object_1428aef80* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace f4m_1428aef80

// 1.10.163: 0x1428aefa0
namespace f4m_1428aefa0 {
int FUN_1428aefa0(void* self) { return 128; }
}   // namespace f4m_1428aefa0

// 1.10.163: 0x1428aefb0
namespace f4m_1428aefb0 {
int FUN_1428aefb0(void* self) { return 64; }
}   // namespace f4m_1428aefb0

// 1.10.163: 0x1428aefc0
namespace f4m_1428aefc0 {
int FUN_1428aefc0(void* self) { return 128; }
}   // namespace f4m_1428aefc0

// 1.10.163: 0x1428aefd0
namespace f4m_1428aefd0 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    const Matrix4x4& getWorldToCamera() const
    {
        return m_worldToCamera;
    }

 private:
    unsigned char m_header[0x154];
    Matrix4x4 m_worldToCamera;
};

class CameraTransform
{
 public:
    void getWorldToCamera(Matrix4x4& out) const;

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428aefd0 (Umbra::CameraTransform::getWorldToCamera)
void CameraTransform::getWorldToCamera(Matrix4x4& out) const
{
    const ImpCameraTransform* imp = !this ? 0 : (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    out = imp->getWorldToCamera();
}
}
}   // namespace f4m_1428aefd0
