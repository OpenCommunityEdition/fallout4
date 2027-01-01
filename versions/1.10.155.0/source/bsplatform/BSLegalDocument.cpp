#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256c210
// BSPlatform::BSLegalDocument::BSLegalDocument   bslegaldocument.cpp:36
namespace f4m_14256c220 {
// src: PC_PDB_2019 0x14256c220 (BSPlatform::BSLegalDocument::BSLegalDocument, BSPlatform/BSLegalDocument.cpp)
// Default legal document: no id (-1), type 5 (unset), empty name/type/URL strings and no body.

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol: the characters live on the heap)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) { Set(DAT_142c4bb83); }
    ~BSStringT();

    bool Set(const T* apString, size_t auiLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0A
};

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSLegalDocument)
    class BSLegalDocument
    {
    public:
        // src: PC_PDB_2019 (BSPlatform::BSLegalDocument::DocumentType); 5 is the "no type yet" value
        enum DocumentType
        {
            DT_NONE = 5
        };

        BSLegalDocument();

        int iDocumentId;                                                    // 00
        DocumentType eType;                                                 // 04
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;     // 08
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;     // 18
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;      // 28
        std::unique_ptr<char[]> upBody;                                     // 38
    };

    BSLegalDocument::BSLegalDocument() : iDocumentId(-1), eType(DT_NONE)
    {
    }
}
}   // namespace f4m_14256c220

// @f4 0x14256c2a0
// BSPlatform::BSLegalDocument::BSLegalDocument   bslegaldocument.cpp:50
namespace f4m_14256c2b0 {
namespace bnet
{
    class LegalDocument;
}

class DynamicMemoryManagementPol;

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

// The owning pointer of the document's body.
struct BodyPtr
{
    BodyPtr() : m_data(nullptr) {}
    ~BodyPtr();

    char* m_data;
};

namespace BSPlatform
{
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
            kDocType_Unknown = 5
        };

        BSLegalDocument(const bnet::LegalDocument& arLegalDocument);
        void SetDocument(const bnet::LegalDocument& arLegalDocument);

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        BodyPtr upBody;
    };
}

extern const char DAT_142c4bb83;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&DAT_142c4bb83, 0);
}

// src: PC_PDB_2019 0x14256c2b0
BSPlatform::BSLegalDocument::BSLegalDocument(const bnet::LegalDocument& arLegalDocument)
    : iDocumentId(-1),
      eType(kDocType_Unknown),
      sInternalName(),
      sInternalType(),
      sInternalURL(),
      upBody()
{
    SetDocument(arLegalDocument);
}
}   // namespace f4m_14256c2b0

// @f4 0x14256c350
// BSPlatform::BSLegalDocument::BSLegalDocument   bslegaldocument.cpp:65
namespace f4m_14256c360 {
// src: PC_PDB_2019 0x14256c360
extern const char DAT_142c4bb83[];

struct BSStringT;
void BSStringT_Set(BSStringT* apThis, const char* apText, size_t auiLen);
void FUN_14004dead(BSStringT* apThis);

struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT(const BSStringT& arOther) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_Set(this, arOther.pString ? arOther.pString : DAT_142c4bb83, 0);
    }
    ~BSStringT() { FUN_14004dead(this); }
};

// The owning pointer of the document's body.
struct BodyPtr {
    char* pText;

    BodyPtr() : pText(0) {}
    ~BodyPtr();
    void Reset(char* apNew) {
        if (apNew != pText) {
            ::operator delete[](pText);
            pText = apNew;
        }
    }
};

namespace BSPlatform {
class BSLegalDocument {
public:
    BSLegalDocument(const BSLegalDocument& rhs);
    int iDocumentId;
    int eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    BodyPtr upBody;
};
}

BSPlatform::BSLegalDocument::BSLegalDocument(const BSLegalDocument& rhs)
    : iDocumentId(rhs.iDocumentId), eType(rhs.eType), sInternalName(rhs.sInternalName),
      sInternalType(rhs.sInternalType), sInternalURL(rhs.sInternalURL), upBody()
{
    if (rhs.upBody.pText && rhs.upBody.pText[0]) {
        size_t uiSize = strlen(rhs.upBody.pText) + 1;
        char* pNew = (char*)::operator new[](uiSize);
        upBody.Reset(pNew);
        strcpy_s(upBody.pText, uiSize, rhs.upBody.pText);
    }
}
}   // namespace f4m_14256c360

// @f4 0x14256c460
// BSPlatform::BSLegalDocument::operator=   bslegaldocument.cpp:81
namespace f4m_14256c470 {
// src: PC_PDB_2019 0x14256c470

extern char DAT_142c4bb83;

class DynamicMemoryManagementPol
{
};

template <typename T, int N, typename Pol>
class BSStringT
{
public:
    bool Set(const T* text, size_t length);
    const T* Get() const { return m_pData ? m_pData : &DAT_142c4bb83; }

private:
    T* m_pData;
    uint32_t m_uiLength;
    uint32_t m_uiCapacity;
};

namespace BSPlatform
{
class BSLegalDocument
{
public:
    enum DocumentType
    {
        kDocumentTypeNone = 0
    };

    BSLegalDocument& operator=(const BSLegalDocument& rhs);

private:
    int iDocumentId;
    DocumentType eType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
    std::unique_ptr<char[]> upBody;
};

BSLegalDocument& BSLegalDocument::operator=(const BSLegalDocument& rhs)
{
    if (this != &rhs)
    {
        iDocumentId = rhs.iDocumentId;
        eType = rhs.eType;
        BSStringT<char, -1, DynamicMemoryManagementPol>* pName = &sInternalName;
        pName->Set(rhs.sInternalName.Get(), 0);
        sInternalType.Set(rhs.sInternalType.Get(), 0);
        sInternalURL.Set(rhs.sInternalURL.Get(), 0);
        if (rhs.upBody && *rhs.upBody.get())
        {
            size_t length = strlen(rhs.upBody.get()) + 1;
            upBody.reset(new char[length]);
            strcpy_s(upBody.get(), length, rhs.upBody.get());
        }
        else
        {
            upBody.reset();
        }
    }
    return *this;
}
} // namespace BSPlatform
}   // namespace f4m_14256c470

// @f4 0x14256c590
// BSPlatform::BSLegalDocument::BSLegalDocument   bslegaldocument.cpp:118
namespace f4m_14256c5a0 {
uint32_t * BSPlatform_BSLegalDocument_ctor(uint32_t *argument1,uint32_t *argument2)



{

  uint64_t value1;

  

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  *(uint64_t *)(argument1 + 2) = 0;

  *(uint16_t *)(argument1 + 4) = *(uint16_t *)(argument2 + 4);

  *(uint16_t *)((int64_t)argument1 + 0x12) = *(uint16_t *)((int64_t)argument2 + 0x12);

  value1 = *(uint64_t *)(argument2 + 2);

  *(uint64_t *)(argument2 + 2) = 0;

  *(uint64_t *)(argument1 + 2) = value1;

  argument2[4] = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint16_t *)(argument1 + 8) = *(uint16_t *)(argument2 + 8);

  *(uint16_t *)((int64_t)argument1 + 0x22) = *(uint16_t *)((int64_t)argument2 + 0x22);

  value1 = *(uint64_t *)(argument2 + 6);

  *(uint64_t *)(argument2 + 6) = 0;

  *(uint64_t *)(argument1 + 6) = value1;

  argument2[8] = 0;

  *(uint64_t *)(argument1 + 10) = 0;

  *(uint16_t *)(argument1 + 0xc) = *(uint16_t *)(argument2 + 0xc);

  *(uint16_t *)((int64_t)argument1 + 0x32) = *(uint16_t *)((int64_t)argument2 + 0x32);

  value1 = *(uint64_t *)(argument2 + 10);

  *(uint64_t *)(argument2 + 10) = 0;

  *(uint64_t *)(argument1 + 10) = value1;

  argument2[0xc] = 0;

  value1 = *(uint64_t *)(argument2 + 0xe);

  *(uint64_t *)(argument2 + 0xe) = 0;

  *(uint64_t *)(argument1 + 0xe) = value1;

  return argument1;

}
}   // namespace f4m_14256c5a0

// @f4 0x14256c620
// BSPlatform::BSLegalDocument::operator=   bslegaldocument.cpp:126
namespace f4m_14256c630 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    uint8_t pad24[0x4];
    void* m28; // +0x28
    unsigned short m30; // +0x30
    unsigned short m32; // +0x32
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

void* op_delete_array(void*, Object3*, void*);

void* BSPlatform_BSLegalDocument_op_assign(Object2* rhs, Object* apArg1)
{
    if ((void*)rhs != (void*)apArg1)
    {
        rhs->m0 = apArg1->m0;
        rhs->m4 = apArg1->m4;
        void* value = apArg1->m8;
        apArg1->m8 = rhs->m8;
        rhs->m8 = value;
        int value3 = (&apArg1->m10)[0];
        (&apArg1->m10)[0] = (&rhs->m10)[0];
        (&rhs->m10)[0] = value3;
        int value5 = apArg1->m12;
        apArg1->m12 = rhs->m12;
        rhs->m12 = value5;
        void* value7 = (&apArg1->m18)[0];
        (&apArg1->m18)[0] = (&rhs->m18)[0];
        (&rhs->m18)[0] = value7;
        int value9 = apArg1->m20;
        apArg1->m20 = rhs->m20;
        rhs->m20 = value9;
        int value11 = (&apArg1->m22)[0];
        (&apArg1->m22)[0] = (&rhs->m22)[0];
        (&rhs->m22)[0] = value11;
        void* value13 = apArg1->m28;
        apArg1->m28 = rhs->m28;
        rhs->m28 = value13;
        int value15 = (&apArg1->m30)[0];
        (&apArg1->m30)[0] = (&rhs->m30)[0];
        (&rhs->m30)[0] = value15;
        int value17 = apArg1->m32;
        apArg1->m32 = rhs->m32;
        rhs->m32 = value17;
        if ((void*)&rhs->m38 != (void*)&apArg1->m38)
        {
            Object3* sub = (Object3*)&apArg1->m38;
            void* value20 = sub->m0;
            sub->m0 = 0;
            Object4* sub2 = (Object4*)&rhs->m38;
            if ((void*)value20 != (void*)sub2->m0)
            {
                op_delete_array(sub2->m0, sub, value);
                sub2->m0 = value20;
            }
        }
    }
    return rhs;
}
}   // namespace f4m_14256c630

// @f4 0x14256c730
// BSPlatform::BSLegalDocument::SetDocument   bslegaldocument.cpp:147
namespace f4m_14256c740 {
// src: PC_PDB_2019 0x14256c740
struct BSStringT {
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
void BSStringT_Set(BSStringT* apThis, const char* apText, size_t auiLen);

namespace bnet {
struct FixedString70 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[70];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString32 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[32];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct FixedString40 {
    const char* pData;
    unsigned __int64 unk08;
    const char* pLimit;
    unsigned __int64 unk18;
    char acBuffer[40];
    const char* c_str() const { return pLimit == pData ? acBuffer : pData; }
};
struct LegalDocumentContent {
    unsigned __int64 unk00;
    const char* pText;
};
class LegalDocument {
public:
    int m_id;
    FixedString70 m_url;
    FixedString32 m_type;
    FixedString40 m_name;
    LegalDocumentContent* m_docContent;
    unsigned __int64 unk100;
    bool m_contentDownloaded;
};
}

namespace BSPlatform {
class BSLegalDocument {
public:
    void SetDocument(const bnet::LegalDocument& arLegalDocument);
    enum DocumentType { DOCUMENT_TYPE_NONE };
    void Clear();
    int iDocumentId;
    DocumentType eType;
    BSStringT sInternalName;
    BSStringT sInternalType;
    BSStringT sInternalURL;
    char* upBody;
private:
    DocumentType GetDocumentType(const char* apType) const;
};
}

void BSPlatform::BSLegalDocument::SetDocument(const bnet::LegalDocument& arLegalDocument)
{
    Clear();
    iDocumentId = arLegalDocument.m_id;
    eType = GetDocumentType(arLegalDocument.m_type.c_str());
    BSStringT_Set(&sInternalName, arLegalDocument.m_name.c_str(), 0);
    BSStringT_Set(&sInternalType, arLegalDocument.m_type.c_str(), 0);
    BSStringT_Set(&sInternalURL, arLegalDocument.m_url.c_str(), 0);
    if (arLegalDocument.m_contentDownloaded) {
        const bnet::LegalDocumentContent* pContent = arLegalDocument.m_docContent;
        if (pContent && pContent->pText && pContent->pText[0]) {
            size_t uiSize = strlen(pContent->pText) + 1;
            char* pNew = (char*)::operator new[](uiSize);
            if (pNew != upBody) {
                ::operator delete[](upBody);
                upBody = pNew;
            }
            strcpy_s(upBody, uiSize, pContent->pText);
        }
    }
}
}   // namespace f4m_14256c740

// @f4 0x14256c860
// BSPlatform::BSLegalDocument::Clear   bslegaldocument.cpp:176
namespace f4m_14256c870 {
// Two reference-counted words, the pair that forms an engine string.  src: reasoned name
struct String16 {
    uint64_t first;    // 0x00
    uint64_t second;   // 0x08
};

// The object this reset runs on.  src: reasoned name
struct ResetTarget {
    int32_t field00;   // 0x00
    int32_t field04;   // 0x04
    String16 string08; // 0x08
    String16 string18; // 0x18
    String16 string28; // 0x28
    void* pointer38;   // 0x38
};

extern "C" void BSStringT_Set(void* string, const char* text, void* allocator);
extern "C" void op_delete_array(void* object);

// Clears the object back to its default state.  src: reasoned name
void ResetTarget_Reset(ResetTarget* target)
{
    target->field00 = -1;
    target->field04 = 5;
    BSStringT_Set(&target->string08, "", 0);
    BSStringT_Set(&target->string18, "", 0);
    BSStringT_Set(&target->string28, "", 0);
    if (target->pointer38 != 0) {
        op_delete_array(target->pointer38);
        target->pointer38 = 0;
    }
}
}   // namespace f4m_14256c870

// @f4 0x14256c8e0
// BSPlatform::BSLegalDocument::GetDocumentType   bslegaldocument.cpp:193
namespace f4m_14256c8f0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" const char DAT_143036c30[];
extern "C" const char DAT_143036c34[];
extern "C" const char DAT_143036c38[];
extern "C" const char DAT_143036c3c[];
extern "C" const char DAT_143036c44[];

extern "C" int BSPlatform_BSLegalDocument_GetDocumentType(const char* self, const char* name)
{
    int result = 5;
    if (name != nullptr && name[0] != '\0') {
        if (_stricmp(name, DAT_143036c30) == 0) {
            return 0;
        }
        if (_stricmp(name, DAT_143036c34) == 0) {
            return 1;
        }
        if (_stricmp(name, DAT_143036c38) == 0) {
            return 2;
        }
        if (_stricmp(name, DAT_143036c3c) == 0) {
            return 3;
        }
        if (_stricmp(name, DAT_143036c44) == 0) {
            result = 4;
        }
    }
    return result;
}
}   // namespace f4m_14256c8f0

// @f4 0x14256ca50
// std::unique_ptr<char [0],std::default_delete<char [0]> >::operator=   memory:1517
namespace f4m_14256ca60 {
void op_delete_array(void* object);

// Moves the object the source holder owns into the target holder: the source is cleared, and the target's old object
// is released with op_delete_array unless it is the same one. Returns the target.
void** std_unique_ptr_op_assign(void** target, void** source)
{
    if (target != source) {
        void* moved = *source;
        *source = 0;
        if (moved != *target) {
            op_delete_array(*target);
            *target = moved;
        }
    }
    return target;
}
}   // namespace f4m_14256ca60

// @f4 0x14256cbe0
// std::unique_ptr<char [0],std::default_delete<char [0]> >::reset   memory:1540
namespace f4m_14256cbf0 {
void op_delete_array(void* object);

// Releases the object the holder points to with op_delete_array and clears the holder.
void std_unique_ptr_reset(void** holder)
{
    if (*holder) {
        op_delete_array(*holder);
        *holder = 0;
    }
}
}   // namespace f4m_14256cbf0

// @f4 0x14256cc10
// std::unique_ptr<char [0],std::default_delete<char [0]> >::reset   memory:1584
namespace f4m_14256cc20 {
void op_delete_array(void* object);

// Replaces the object the holder points to: releases the old one with op_delete_array unless it is the same one.
void std_unique_ptr_reset_2(void** holder, void* object)
{
    if (object != *holder) {
        op_delete_array(*holder);
        *holder = object;
    }
}
}   // namespace f4m_14256cc20

// @f4 0x142b40db0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b40dc0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b40dc0

// @f4 0x142b40dd0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b40de0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b40de0

// @f4 0x142b40df0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b40e00 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b40e00

// @f4 0x142b40e10
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b40e20 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b40e20

// @f4 0x142b40e30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40e40 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40e40

// @f4 0x142b40e50
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b40e60 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b40e60

// @f4 0x142b40e70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40e80 {
extern "C" float DEG_TO_RAD;
extern "C" float DEG_1_f;

void init_DEG_1()
{
    float val = DEG_TO_RAD;
    DEG_1_f = val;
}
}   // namespace f4m_142b40e80

// @f4 0x142b40e90
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b40ea0 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b40ea0

// @f4 0x142b40eb0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b40ec0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142b40ec0

// @f4 0x142b40ed0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b40ee0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142b40ee0

// @f4 0x142b40ef0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b40f00 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b40f00

// @f4 0x142b40f10
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b40f20 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142b40f20

// @f4 0x142b40f30
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b40f40 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b40f40

// @f4 0x142b40f50
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b40f60 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b40f60

// @f4 0x142b40f70
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b40f80 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142b40f80
