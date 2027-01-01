#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7a90
// hkVertexFormat::set   hkmeshvertexbuffer.cpp:110
namespace f4m_141ac7aa0 {
extern "C" void hkVertexFormat_set(void* dst, void* src)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(dst);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint32_t*>(d + 0x100) = *reinterpret_cast<uint32_t*>(s + 0x100);
    int64_t count = *reinterpret_cast<int32_t*>(s + 0x100);
    if (count > 0) {
        uint64_t* dp = reinterpret_cast<uint64_t*>(d);
        uint64_t* sp = reinterpret_cast<uint64_t*>(s);
        do {
            *dp++ = *sp++;
        } while (--count);
    }
}
}   // namespace f4m_141ac7aa0

// @f4 0x141ac7b30
// hkVertexFormat::isCanonicalOrder   hkmeshvertexbuffer.cpp:154
namespace f4m_141ac7b40 {
// src: PC_PDB_2019 0x141ac7b40
class hkVertexFormat {
public:
    struct Element {
        uint8_t m_dataType;     // src: reasoned
        uint8_t m_numValues;    // src: reasoned
        uint8_t m_usage;        // src: reasoned
        uint8_t m_subUsage;     // src: reasoned
        uint8_t m_flags;        // src: reasoned
        uint8_t pad05[3];       // src: reasoned
    };

    Element m_elements[32];     // src: PC_PDB_2019 0x141ac7b40
    int32_t m_numElements;      // src: PC_PDB_2019 0x141ac7b40

    bool isCanonicalOrder() const;
};

// src: PC_PDB_2019 0x141ac7b40
bool hkVertexFormat::isCanonicalOrder() const {
    for (int32_t i = 1; i < m_numElements; i++) {
        const Element& prev = m_elements[i - 1];
        const Element& cur = m_elements[i];
        if (prev.m_usage > cur.m_usage) {
            return false;
        }
        if (prev.m_usage >= cur.m_usage) {
            if (prev.m_subUsage > cur.m_subUsage) {
                return false;
            }
            if (prev.m_subUsage == cur.m_subUsage) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141ac7b40

// @f4 0x141ac7b90
// hkVertexFormat::findElementIndex   hkmeshvertexbuffer.cpp:140
namespace f4m_141ac7ba0 {
struct FUN_141ac7ba0_Struct {
    uint8_t unk00[0x100];
    int32_t count;
};

extern "C" int32_t hkVertexFormat_findElementIndex(FUN_141ac7ba0_Struct* self, uint8_t key, uint32_t value)
{
    int64_t count = self->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 3;
        do {
            if (p[-1] == key && *p == value) {
                return index;
            }
            ++i;
            ++index;
            p += 8;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_141ac7ba0

// @f4 0x141ac7bd0
// hkVertexFormat::findNextSubUsage   hkmeshvertexbuffer.cpp:122
namespace f4m_141ac7be0 {
// One 8-byte table entry.  src: reasoned name
struct Entry
{
    uint16_t m_uId;       // 0x00
    uint8_t m_uKey;       // 0x02
    uint8_t m_uValue;     // 0x03
    uint32_t m_uField04;  // 0x04
};

// src: reasoned name — a fixed table of entries.
struct Table
{
    Entry m_kEntries[32];  // 0x000
    int32_t m_iCount;      // 0x100
};

// src: reasoned name — returns the largest value stored for the key, plus one.
int hkVertexFormat_findNextSubUsage(Table* self, int key)
{
    int result = 0;
    int64_t count = self->m_iCount;
    if (count > 0)
    {
        Entry* entry = self->m_kEntries;
        do
        {
            if (entry->m_uKey == (uint8_t)key)
            {
                int value = entry->m_uValue + 1;
                if (value > result)
                    result = value;
            }
            ++entry;
        } while (--count);
    }
    return result;
}
}   // namespace f4m_141ac7be0

// @f4 0x141ac7c10
// hkVertexFormat::addElement   hkmeshvertexbuffer.cpp:202
namespace f4m_141ac7c20 {
// src: PC_PDB_2019 0x141ac7c20
class hkVertexFormat {
public:
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags;
        unsigned char m_padding[3];
    };
    Element m_elements[32];
    int m_numElements;
    int findNextSubUsage(ComponentUsage usage) const;
    void addElement(ComponentUsage usage, ComponentType type, int numValues, int flags);
};
void hkVertexFormat::addElement(ComponentUsage usage, ComponentType type, int numValues, int flags)
{
    int index = m_numElements;
    if (index >= 32)
        return;
    int subUsage = findNextSubUsage(usage);
    Element& element = m_elements[index];
    m_numElements = index + 1;
    element.m_subUsage = static_cast<unsigned char>(subUsage);
    element.m_dataType = static_cast<unsigned char>(type);
    element.m_numValues = static_cast<unsigned char>(numValues);
    element.m_usage = static_cast<unsigned char>(usage);
    element.m_flags = static_cast<unsigned char>(flags);
}
}   // namespace f4m_141ac7c20

// @f4 0x141ac7d20
// hkMeshVertexBuffer::LockedVertices::findBufferIndex   hkmeshvertexbuffer.cpp:269
namespace f4m_141ac7d30 {
struct Cls_141ac7d30 {
    uint8_t unk00[0x300];
    int32_t count;
};

extern "C" int32_t hkMeshVertexBuffer_LockedVertices_findBufferIndex(Cls_141ac7d30* self, uint8_t key, uint32_t value)
{
    int64_t n = self->count;
    uint32_t idx = 0;
    int64_t i = 0;
    if (n > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xF;
        do {
            if (p[-1] == key && *p == value) {
                return static_cast<int32_t>(idx);
            }
            ++i;
            ++idx;
            p += 0x18;
        } while (i < n);
    }
    return -1;
}
}   // namespace f4m_141ac7d30

// @f4 0x141ac7d60
// hkVertexFormat_orderComponents   hkmeshvertexbuffer.cpp:185
namespace f4m_141ac7d70 {
// src: reasoned; a key compared by its bytes at +2, then +3
struct Key_141ac7d70 {
    unsigned char unk00[2];
    unsigned char major;  // 02
    unsigned char minor;  // 03
};

// src: reasoned; true when a orders before b (major byte, then minor byte). Name unknown.
bool hkVertexFormat_orderComponents_f(const Key_141ac7d70* a, const Key_141ac7d70* b)
{
    return a->major < b->major || (a->major == b->major && a->minor < b->minor);
}
}   // namespace f4m_141ac7d70
