#include "f4_common.h"
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426cd960
// ??0?$FixedString@$0BHHA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426cd970 {
// src: PC_PDB_2019 0x1426cd970
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426cd970 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426cd970();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1426cd970::FixedVectorImpl2_1426cd970()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426cd970

// @f4 0x1426cd9a0
// ??0?$FixedString@D$0BHHA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426cd9b0 {
// src: PC_PDB_2019 0x1426cd9b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426cd9b0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426cd9b0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1426cd9b0::FixedVectorImpl2_1426cd9b0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426cd9b0

// @f4 0x1426cd9e0
// ??0DataMap@bnet@@QEAA@PEBE_KAEBV?$CustomArrayAllocator@VElementNode@bnet@@@1@@Z
namespace f4m_1426cd9f0 {
// src: reasoned name. Builds a request record: its text (a fixed 6000-byte string that moves to the heap when it
// grows past it), a count set to 1 and a zeroed parameter block whose last pointer is taken from the caller.

// src: shared symbol map (DynFixedString_1426cdaa0: a fixed 6000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426cdaa0
{
public:
    DynFixedString_1426cdaa0(const char* str, size_t len) : uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(str, len);
    }
    ~DynFixedString_1426cdaa0() {}

    void Append(const char* str, size_t len);

    std::vector<char> kHeap;   // +000
    size_t uiLength;           // +018
    char cBuffer[6000];        // +020
};

// The zeroed parameter block of the record.
struct RequestParams_1426cd9f0
{
    RequestParams_1426cd9f0() : pUnk00(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0), pUnk28(0), pUnk30(0), pContext(0), bDone(false) {}

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* pUnk18;
    void* pUnk20;
    void* pUnk28;
    void* pUnk30;
    void* pContext;   // +38
    bool bDone;       // +40
};

class Request_1426cd9f0
{
public:
    Request_1426cd9f0(const char* str, size_t len, void* const& arContext);

    DynFixedString_1426cdaa0 kText;     // +0000
    int32_t iCount;                     // +1790
    RequestParams_1426cd9f0 kParams;    // +1798
};

Request_1426cd9f0::Request_1426cd9f0(const char* str, size_t len, void* const& arContext) :
    kText(str, len),
    iCount(1)
{
    kParams.pContext = arContext;
}
}   // namespace f4m_1426cd9f0

// @f4 0x1426cdc10
// ?Initialize@DataMap@bnet@@AEBAXXZ
namespace f4m_1426cdc20 {
// src: PC_PDB_2019 0x1426cdc20 (declaration types; jRead callee name from the PDB)

struct jReadElement
{
    int dataType;
    int elements;
    int bytelen;
    void* pValue;
};

namespace bnet
{
    struct ElementNode;
}

__int64 jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* pNode);

struct DynFixedString1426cdc20
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    size_t m_size;
    char m_buffer[6000];

    size_t capacity() const { return m_capacityEnd - m_begin; }
    bool dynamic() const { return capacity() != 0; }
    char* c_str() { return dynamic() ? m_begin : m_buffer; }
};

struct ElementNode1426cdc20
{
    int type;
    uint64_t data[8];
};

struct bnet_DataMap_Initialize
{
    DynFixedString1426cdc20 m_body;
    ElementNode1426cdc20 m_root;
    bool m_parsed;

    void Parse();
};

void bnet_DataMap_Initialize::Parse()
{
    if (!m_parsed) {
        m_parsed = true;
        char query = 0;
        jReadElement element;
        jRead(m_body.c_str(), &query, &element, (bnet::ElementNode*)&m_root);
    }
}
}   // namespace f4m_1426cdc20
