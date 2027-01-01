#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac6de0
// hkTrackerTypeTreeParser::_parseType   hktrackertypetreeparser.cpp:397
namespace f4m_141ac6df0 {
// Havok memory tracker: parses a type name with trailing pointer, reference and array suffixes.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (class name)
class hkSubString {
public:
    // src: PC_PDB_2019 0x1419416f0
    int getInt() const;

    const char* m_start;  // src: Havok
    const char* m_end;    // src: Havok
};

// src: Havok (class name)
class hkTrackerTypeTreeNode {
public:
    // src: Havok (enum name)
    enum Type {
        TYPE_REFERENCE = 1,   // src: reasoned name
        TYPE_POINTER = 2,     // src: reasoned name
        TYPE_ARRAY = 0x13     // src: reasoned name
    };

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    int m_dimension;                          // src: reasoned name
    uint32_t unk1c;
    const hkTrackerTypeTreeNode* m_contains;  // src: reasoned name
};

// src: Havok (class name)
class hkTrackerTypeTreeCache {
public:
    // src: PC_PDB_2019 0x141abc640
    hkTrackerTypeTreeNode* newNode(hkTrackerTypeTreeNode::Type type);
};

// src: Havok (class name)
class hkTrackerTypeTreeParser {
public:
    // src: Havok (enum name)
    enum TokenType {
        TOKEN_POINTER = 0,        // src: reasoned name
        TOKEN_REFERENCE = 1,      // src: reasoned name
        TOKEN_OPEN_SQUARE = 0xc,  // src: reasoned name
        TOKEN_CLOSE_SQUARE = 0xd, // src: reasoned name
        TOKEN_INT = 0xe           // src: reasoned name
    };

    // src: Havok (class name)
    struct Token {
        int m_token;            // src: reasoned name
        hkSubString m_string;   // src: reasoned name
    };

    // src: Havok (class name)
    struct TokenRange {
        Token* m_start;  // src: reasoned name
        Token* m_end;    // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x141ac6f30
    static const hkTrackerTypeTreeNode* _parseTerminalType(TokenRange& range, hkTrackerTypeTreeCache& cache, const hkStringBuf& buf);

    // src: PC_PDB_2019 0x141ac6df0
    static const hkTrackerTypeTreeNode* _parseType(TokenRange& range, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6df0
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::_parseType(TokenRange& range, hkTrackerTypeTreeCache& cache)
{
    hkStringBuf buf;
    const hkTrackerTypeTreeNode* node = _parseTerminalType(range, cache, buf);
    if (!node) {
        return 0;
    }

    while (range.m_start < range.m_end) {
        switch (range.m_start->m_token) {
            case TOKEN_POINTER: {
                hkTrackerTypeTreeNode* ptrNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_POINTER);
                ptrNode->m_contains = node;
                range.m_start++;
                node = ptrNode;
                break;
            }
            case TOKEN_REFERENCE: {
                hkTrackerTypeTreeNode* refNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_REFERENCE);
                refNode->m_contains = node;
                range.m_start++;
                node = refNode;
                break;
            }
            case TOKEN_OPEN_SQUARE: {
                if (range.m_start + 3 > range.m_end || range.m_start[1].m_token != TOKEN_INT || range.m_start[2].m_token != TOKEN_CLOSE_SQUARE) {
                    return 0;
                }
                hkTrackerTypeTreeNode* arrayNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_ARRAY);
                arrayNode->m_contains = node;
                arrayNode->m_dimension = range.m_start[1].m_string.getInt();
                range.m_start += 3;
                node = arrayNode;
                break;
            }
            default:
                return node;
        }
    }
    return node;
}
}   // namespace f4m_141ac6df0

