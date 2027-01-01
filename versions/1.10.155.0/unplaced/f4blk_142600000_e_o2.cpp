#include "f4_common.h"
#include <stdint.h>
#include <new>


// 1.10.163: 0x14260e7e0
namespace f4m_14260e7e0 {
struct LargeObject_14260e7e0
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480();

void* FUN_14260e7e0(LargeObject_14260e7e0* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return FUN_14267f480();
}
}   // namespace f4m_14260e7e0

// 1.10.163: 0x14260e800
namespace f4m_14260e800 {
struct Obj { char m_pad[1]; };
Obj* FUN_14260e800(Obj* self) { return (Obj*)((char*)self + 0x228); }
}   // namespace f4m_14260e800

// 1.10.163: 0x14260e810
namespace f4m_14260e810 {
struct Object
{
    uint8_t unknown000[0x215d8];
    uint64_t unknown215d8;
    uint8_t unknown215e0[8];
    uint64_t unknown215e8;
    uint8_t unknown215f0[8];
    uint8_t unknown215f8;
};

uint64_t FUN_14260e810(Object* object)
{
    uint64_t stored = object->unknown215d8;
    if (object->unknown215e8 == stored)
        return (uint64_t)&object->unknown215f8;
    return stored;
}
}   // namespace f4m_14260e810

// 1.10.163: 0x14260e830
namespace f4m_14260e830 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14260e830(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14260e830

// 1.10.163: 0x14260e880
namespace f4m_14260e880 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* FUN_14260e880(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_14260e880

// 1.10.163: 0x14260e8a0
namespace f4m_14260e8a0 {
// src: reasoned name

extern unsigned char DAT_14304af50[];

void* FUN_14260e8a0()
{
    return DAT_14304af50;
}
}   // namespace f4m_14260e8a0

// 1.10.163: 0x14260e960
namespace f4m_14260e960 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14260e960(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14260e960

// 1.10.163: 0x14260e970
namespace f4m_14260e970 {
namespace bnet {
class BaseHttpRequest;

int FUN_14260e970(const BaseHttpRequest*)
{
    return 0;
}
}
}   // namespace f4m_14260e970

// 1.10.163: 0x14260e980
namespace f4m_14260e980 {
// src: Reasoned name, decodes the character following an escape marker.
unsigned char FUN_14260e980(char escapedCharacter)
{
    unsigned char decodedCharacter = ' ';
    switch (escapedCharacter)
    {
    case '"':
        decodedCharacter = '"';
        break;
    case '\\':
        decodedCharacter = '\\';
        break;
    case '/':
        decodedCharacter = '/';
        break;
    case 'n':
        decodedCharacter = '\n';
        break;
    case 'r':
        decodedCharacter = '\r';
        break;
    case 't':
        decodedCharacter = '\t';
        break;
    }
    return decodedCharacter;
}
}   // namespace f4m_14260e980

// 1.10.163: 0x14260ea40
namespace f4m_14260ea40 {
// Returns the 32-bit field at offset 4. Name unknown.
struct FUN_14260ea40_Object
{
    unsigned int uiField00;  // 00
    unsigned int uiField04;  // 04
};

unsigned int FUN_14260ea40(const FUN_14260ea40_Object* apObject)
{
    return apObject->uiField04;
}
}   // namespace f4m_14260ea40

// 1.10.163: 0x14260ea50
namespace f4m_14260ea50 {
uint32_t FUN_14260ea50(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_14260ea50

// 1.10.163: 0x14260ea60
namespace f4m_14260ea60 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_14260ea60(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_14260ea60

// 1.10.163: 0x14260ea70
namespace f4m_14260ea70 {
// Always false (a trivial override).
bool FUN_14260ea70()
{
    return false;
}
}   // namespace f4m_14260ea70

// 1.10.163: 0x14260ea80
namespace f4m_14260ea80 {
// Always true (a trivial override).
bool FUN_14260ea80()
{
    return true;
}
}   // namespace f4m_14260ea80

// 1.10.163: 0x14260ea90
namespace f4m_14260ea90 {
// Always true (a trivial override).
bool FUN_14260ea90()
{
    return true;
}
}   // namespace f4m_14260ea90

// 1.10.163: 0x14260eaa0
namespace f4m_14260eaa0 {
// Always true (a trivial override).
bool FUN_14260eaa0()
{
    return true;
}
}   // namespace f4m_14260eaa0

// 1.10.163: 0x14260eab0
namespace f4m_14260eab0 {
// Always true (a trivial override).
bool FUN_14260eab0()
{
    return true;
}
}   // namespace f4m_14260eab0

// 1.10.163: 0x14260eac0
namespace f4m_14260eac0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14260eac0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14260eac0

// 1.10.163: 0x14260ead0
namespace f4m_14260ead0 {
// Always false (a trivial override).
bool FUN_14260ead0()
{
    return false;
}
}   // namespace f4m_14260ead0

// 1.10.163: 0x14260eae0
namespace f4m_14260eae0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eae0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eae0() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eae0

// 1.10.163: 0x14260eaf0
namespace f4m_14260eaf0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eaf0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eaf0() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eaf0

// 1.10.163: 0x14260eb00
namespace f4m_14260eb00 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_14260eb00() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_14260eb00() const
{
    return current - start != 0;
}
}   // namespace f4m_14260eb00

// 1.10.163: 0x14260eb10
namespace f4m_14260eb10 {
// FUN_14260eb10: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb10() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb10() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb10

// 1.10.163: 0x14260eb20
namespace f4m_14260eb20 {
// FUN_14260eb20: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb20() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb20() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb20

// 1.10.163: 0x14260eb30
namespace f4m_14260eb30 {
char FUN_14260eb30(__int64* pField0) {
    __int64* pField10 = pField0 + 2;
    __int64 half = (*pField10 - *pField0) >> 1;
    return half > 0 || half < 0;
}
}   // namespace f4m_14260eb30

// 1.10.163: 0x14260eb40
namespace f4m_14260eb40 {
// FUN_14260eb40: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool FUN_14260eb40() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::FUN_14260eb40() const
{
    return size() > 0;
}
}   // namespace f4m_14260eb40

// 1.10.163: 0x14260eb50
namespace f4m_14260eb50 {
class TESForm {
public:
    bool FUN_14260eb50();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14260eb50()
{
    return vtable != unk08;
}
}   // namespace f4m_14260eb50

// 1.10.163: 0x14260eb60
namespace f4m_14260eb60 {
class TESForm {
public:
    bool FUN_14260eb60();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14260eb60()
{
    return vtable != unk08;
}
}   // namespace f4m_14260eb60
