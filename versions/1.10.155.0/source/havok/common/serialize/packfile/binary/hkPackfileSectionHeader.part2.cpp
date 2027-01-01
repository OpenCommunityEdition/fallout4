#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1fe0
// hkPackfileSectionHeader::getExports   hkpackfilesectionheader.cpp:36
namespace f4m_1418e1ff0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB 1.10.155 0x1418e1ff0; Havok 2014 SDK hkPackfileSectionHeader.cpp getExports (rebuilt from the listing; no .cpp in the SDK tree)

struct hkResourceExport
{
    const char* name;
    void* data;
};

class hkPackfileSectionHeader
{
public:
    int getExportsSize() const { return m_importsOffset - m_exportsOffset; }
    char pad[0x24];
    hkInt32 m_exportsOffset;  // +0x24
    hkInt32 m_importsOffset;  // +0x28
};

namespace
{
    template <typename T> T extractAndAdvance(const void* p, int& offset);
    const char* extractAndAdvanceString(const void* p, int& offset);
}

void hkPackfileSectionHeader_getExports(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin, hkArray<hkResourceExport, hkContainerHeapAllocator>& exportsOut)
{
    const void* data = hkAddByteOffsetConst(sectionBegin, self->m_exportsOffset);
    for (int i = 0; i < self->getExportsSize(); )
    {
        int off = extractAndAdvance<int>(data, i);
        if (off == -1) break;
        const char* name = extractAndAdvanceString(data, i);
        hkResourceExport& e = exportsOut.expandOne();
        e.name = name;
        e.data = hkAddByteOffset(const_cast<void*>(sectionBegin), off);
    }
}
}   // namespace f4m_1418e1ff0

// @f4 0x1418e20c0
// hkPackfileSectionHeader::getImports   hkpackfilesectionheader.cpp:54
namespace f4m_1418e20d0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x1418e20d0
int extractAndAdvance_f(const void*, int&);
namespace hkResource
{
    struct Import
    {
        const char* name;
        void** location;
    };
}

class hkPackfileSectionHeader
{
public:
    int getImportsSize() const { return m_endOffset - m_importsOffset; }  // src: Havok 2014.1 hkPackfileSectionHeader.h:70
    char pad0[0x28];
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

extern const char* extractAndAdvanceString_f(const void* p, int& offset);

void hkPackfileSectionHeader_getImports(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin,
    hkArray<hkResource::Import, hkContainerHeapAllocator>& importsOut)
{
    const void* cursor = static_cast<const void*>(
    reinterpret_cast<const char*>(sectionBegin) + self->m_importsOffset);
    for (int offset = 0; offset < self->getImportsSize(); )
    {
        int locationOffset = extractAndAdvance_f(cursor, offset);
        if (locationOffset == -1)
            break;
        const char* __restrict name = extractAndAdvanceString_f(cursor, offset);
        hkResource::Import& entry = importsOut.expandOne();
        entry.name = name;
        entry.location = static_cast<void**>(hkAddByteOffset(const_cast<void*>(sectionBegin), locationOffset));
    }
}
}   // namespace f4m_1418e20d0

// @f4 0x1418e21a0
// `anonymous namespace'::extractAndAdvanceString   hkpackfilesectionheader.cpp:22
namespace f4m_1418e21b0 {
struct StringTableEntry_1418e21b0
{
    int32_t offset;
};

char* extractAndAdvanceString_f(char* base, StringTableEntry_1418e21b0* entry)
{
    int32_t offset = entry->offset;
    char* start = base + offset;
    uint32_t length = 0;

    if (*start != 0)
    {
        char* current = start;
        do
        {
            ++current;
            ++length;
        } while (*current != 0);
    }
    ++length;

    while ((length & 3) != 0)
        ++length;

    entry->offset = offset + length;
    return start;
}
}   // namespace f4m_1418e21b0

// @f4 0x1418e2200
// `anonymous namespace'::extractAndAdvance<int>   hkpackfilesectionheader.cpp:15
namespace f4m_1418e2210 {
// src: PC_PDB_2019 0x1418e2210
//
// Anonymous-namespace helper: point at the next value of the given type in a
// packed buffer, step the running offset past it, and read the value.

namespace
{
	template <class T>
	T extractAndAdvance(const void* a_pData, int& a_off)
	{
		const T* at = (const T*)((const char*)a_pData + a_off);
		a_off += sizeof(T);
		return *at;
	}

	template int extractAndAdvance<int>(const void* a_pData, int& a_off);
}
}   // namespace f4m_1418e2210
