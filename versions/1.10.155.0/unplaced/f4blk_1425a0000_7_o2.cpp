#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>
#define _VARIADIC_MAX 10

// 1.10.163: 0x1425a71c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425a71c0 {
#define _VARIADIC_MAX 10

// src: REASONED 0x1425a71c0
//
// FixedString::Append appends a bounded C string to a 40-byte fixed string: the copy is
// clamped to the space left before the terminating NUL, and a null source is reported
// through the fixed-string warning channel instead (the diagnostics string in the image
// names the message this function logs).

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];

void FUN_142577820(int aeSeverity, const char* apFormat, const char* apMessage);

class FixedString_1425a71c0
{
public:
	char pad_0000[8];
	size_t m_uiLength;       // 0x08
	char m_szBuffer[0x28];   // 0x10

	void Append(const char* apData, size_t aSize);
};

void FixedString_1425a71c0::Append(const char* apData, size_t aSize)
{
	if (apData)
	{
		if (aSize == 0)
			return;

		size_t uiAvailable = 0x27 - m_uiLength;
		size_t uiCount = std::min(uiAvailable, aSize);
		memcpy(m_szBuffer + m_uiLength, apData, uiCount);
		m_uiLength += uiCount;
		m_szBuffer[m_uiLength] = 0;
		return;
	}

	if (aSize != 0 && DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
		return FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
}
}   // namespace f4m_1425a71c0
#pragma pop_macro("_VARIADIC_MAX")

// 1.10.163: 0x1425a75a0
namespace f4m_1425a75a0 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_1425a75e0(void* object, void* source, uint64_t count);

uint64_t FUN_1425a75a0(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_1425a75e0(object, source, count + 1);
}
}   // namespace f4m_1425a75a0

// 1.10.163: 0x1425a7700
namespace f4m_1425a7700 {
extern const char DAT_142c4bb83[];

// Name of a log level (0 to 6); anything else gives the shared default string.
const char* FUN_1425a7700(int a_level)
{
	switch (a_level)
	{
	case 0: return "None";
	case 1: return "Trace";
	case 2: return "Debug";
	case 3: return "Info";
	case 4: return "Warning";
	case 5: return "Error";
	case 6: return "Critical";
	}
	return DAT_142c4bb83;
}
}   // namespace f4m_1425a7700

// 1.10.163: 0x1425a7780
namespace f4m_1425a7780 {
// A block whose second pointer slot sits at offset 0x10.
struct OwnedBlockB {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** FUN_1425a7780(OwnedBlockB* self)
{
    return &self->unk10;
}
}   // namespace f4m_1425a7780

// 1.10.163: 0x1425a7790
namespace f4m_1425a7790 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor_1425a7790 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** FUN_1425a7790(Accessor_1425a7790* self) {
    return &self->m_state;
}
}   // namespace f4m_1425a7790

// 1.10.163: 0x1425a77a0
namespace f4m_1425a77a0 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor_1425a77a0 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** FUN_1425a77a0(Accessor_1425a77a0* self) {
    return &self->m_state;
}
}   // namespace f4m_1425a77a0

// 1.10.163: 0x1425a77b0
namespace f4m_1425a77b0 {
// FUN_1425a77b0: returns address of the sub-object at offset 0x10.
// src: reasoned name from the field-address-return shape.
struct Self1425a77b0 {
    void* f00;
    void* f08;
    char  value10;
};

void* FUN_1425a77b0(Self1425a77b0* self) {
    return &self->value10;
}
}   // namespace f4m_1425a77b0

// 1.10.163: 0x1425a77c0
namespace f4m_1425a77c0 {
int FUN_1425a77c0(void* self) { return 39; }
}   // namespace f4m_1425a77c0

// 1.10.163: 0x1425a77f0
namespace f4m_1425a77f0 {
int FUN_1425a77f0()
{
    return 99;
}
}   // namespace f4m_1425a77f0
