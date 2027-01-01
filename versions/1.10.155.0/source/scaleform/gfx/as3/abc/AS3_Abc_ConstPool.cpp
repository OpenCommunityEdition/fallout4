#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x1421afe80
// Scaleform::GFx::AS3::Abc::ConstPool::ConstPool   as3_abc_constpool.cpp:158
namespace f4m_1421afe90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
};

extern unsigned char DAT_142c4bb83[];

Object* Abc_ConstPool_ctor(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = 0;
    apArg1->ma8 = DAT_142c4bb83;
    apArg1->mb0 = 0;
    return apArg1;
}
}   // namespace f4m_1421afe90

// @f4 0x1421aff00
// Scaleform::GFx::AS3::Abc::NamespaceInfo::NamespaceInfo   as3_abc_constpool.h:92
namespace f4m_1421aff10 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Abc_NamespaceInfo_ctor(Object* apArg1, int apArg2, Object2* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421aff10

// @f4 0x1421aff20
// Scaleform::GFx::AS3::Abc::ConstPool::GetDouble   as3_abc_constpool.cpp:179
namespace f4m_1421aff30 {
struct Element_1421aff30 {
    uint64_t unk00;                    
};

struct Holder_1421aff30 {
    void* unk00;                       
    Element_1421aff30* elements;       
};

float AS3_Abc_ReadDouble(Element_1421aff30** element, uint64_t index);

float Abc_ConstPool_GetDouble(Holder_1421aff30* holder, uint64_t index)
{
    if (index != 0)
    {
        Element_1421aff30* element = &holder->elements[index - 1];
        return AS3_Abc_ReadDouble(&element, index);
    }
    return 0.0f;
}
}   // namespace f4m_1421aff30

// @f4 0x1421aff60
// Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize   as3_abc_constpool.cpp:197
namespace f4m_1421aff70 {
// src: PC_PDB_2019 0x1421aff70
// Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize

extern "C" int AS3_Abc_ReadU30(const unsigned char*& p);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class NamespaceSetInfo
{
public:
    unsigned __int64 GetSize() const;

private:
    const unsigned char* m_pData;   // 0x00
};

} } } } // namespace Scaleform::GFx::AS3::Abc

unsigned __int64 Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize() const
{
    const unsigned char* p = m_pData;
    return static_cast<unsigned int>(AS3_Abc_ReadU30(p));
}
}   // namespace f4m_1421aff70

// @f4 0x1421aff80
// Scaleform::GFx::AS3::Abc::Multiname::IsBoolean   as3_abc_constpool.cpp:27
namespace f4m_1421aff90 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_f(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_f(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool Abc_Multiname_IsBoolean(const ConstPool& cp) const;
};

bool Multiname::Abc_Multiname_IsBoolean(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("Boolean", 7)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421aff90

// @f4 0x1421b0060
// Scaleform::GFx::AS3::Abc::Multiname::IsFixedNumType   as3_abc_constpool.cpp:108
#pragma push_macro("strncmp")
namespace f4m_1421b0070 {
extern "C" int strncmp_f(const char*, const char*, unsigned __int64);
#define strncmp strncmp_f

// src: PC_PDB_2019 0x1421b0070
// Scaleform::GFx::AS3::Abc::Multiname::IsFixedNumType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p) : pStr(p), Size(0) {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum NamespaceKind : unsigned int {
    NS_Undefined = 0xffffffffu,
    NS_Explicit = 0,
    NS_Public = 4,
};

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

class StringView {
public:
    const unsigned char* Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return IsUserDefined(); }
    bool IsUserDefined() const { return GetKind() == NS_Public || GetKind() == NS_Explicit; }
    NamespaceKind GetKind() const { return Kind; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsQName() const
    {
        const MultinameKindBits bits = (MultinameKindBits)(Kind & MN_NS_Mask);
        return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
    }
    StringDataPtr GetName(const ConstPool& cp) const;
    const NamespaceInfo& GetNamespace(const ConstPool& cp) const;
    bool IsFixedNumType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

inline StringDataPtr Multiname::GetName(const ConstPool& cp) const
{
    const unsigned char* d = cp.ConstStr.Data[NameIndex].Data;
    if (d == 0)
        return "";
    const int size = ReadU30(d);
    return ReadStringPtr(d, size);
}

inline const NamespaceInfo& Multiname::GetNamespace(const ConstPool& cp) const
{
    return cp.GetNamespace(Ind);
}

bool Multiname::IsFixedNumType(const ConstPool& cp) const
{
    bool result = false;

    if (IsQName())
    {
        const StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = GetNamespace(cp);

        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
        {
            const char* p = name.pStr;
            unsigned __int64 sz = name.Size;
            result = (name == StringDataPtr("int", 3) || StringDataPtr(p, sz) == StringDataPtr("uint", 4));
        }
    }

    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0070
#pragma pop_macro("strncmp")

// @f4 0x1421b0180
// Scaleform::GFx::AS3::Abc::Multiname::IsInt   as3_abc_constpool.cpp:43
namespace f4m_1421b0190 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_f(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_f(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool Abc_Multiname_IsInt(const ConstPool& cp) const;
};

bool Multiname::Abc_Multiname_IsInt(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("int", 3)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b0190

// @f4 0x1421b0260
// Scaleform::GFx::AS3::Abc::Multiname::IsNumber   as3_abc_constpool.cpp:75
namespace f4m_1421b0270 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_f(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_f(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsNumber(const ConstPool& cp) const;
};

bool Multiname::IsNumber(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("Number", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b0270

// @f4 0x1421b0340
// Scaleform::GFx::AS3::Abc::Multiname::IsNumericType   as3_abc_constpool.cpp:124
#pragma push_macro("strncmp")
namespace f4m_1421b0350 {
extern "C" int strncmp_f(const char*, const char*, unsigned __int64);
#define strncmp strncmp_f

// src: PC_PDB_2019 0x1421b0350
// Scaleform::GFx::AS3::Abc::Multiname::IsNumericType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Explicit = 0,
    NS_Public = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Public || Kind == NS_Explicit; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsFixedNumType(const ConstPool& cp) const;
    bool IsNumericType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsNumericType(const ConstPool& cp) const
{
    bool result = IsFixedNumType(cp);
    if (result)
        goto done;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("Number", 6));
    }
done:
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0350
#pragma pop_macro("strncmp")

// @f4 0x1421b05a0
// Scaleform::GFx::AS3::Abc::Multiname::IsString   as3_abc_constpool.cpp:91
namespace f4m_1421b05b0 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int strncmp_f(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && strncmp_f(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsString(const ConstPool& cp) const;
};

bool Multiname::IsString(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("String", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b05b0

// @f4 0x1421b0680
// Scaleform::GFx::AS3::Abc::Multiname::IsUInt   as3_abc_constpool.cpp:59
#pragma push_macro("strncmp")
namespace f4m_1421b0690 {
extern "C" int strncmp_f(const char*, const char*, unsigned __int64);
#define strncmp strncmp_f

// src: PC_PDB_2019 0x1421b0690
// Scaleform::GFx::AS3::Abc::Multiname::IsUInt(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Explicit = 0,
    NS_Public = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Public || Kind == NS_Explicit; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsUInt(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsUInt(const ConstPool& cp) const
{
    bool result = false;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("uint", 4));
    }
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0690
#pragma pop_macro("strncmp")

// @f4 0x1421b0760
// Scaleform::GFx::AS3::Abc::StringView::ToStringDataPtr   as3_abc_constpool.cpp:168
namespace f4m_1421b0770 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* __restrict m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4bb83[];
void AS3_Abc_ReadStringPtr(void*, void*, __int64);
int AS3_Abc_ReadU30(void*, Object2*);

void* Abc_StringView_ToStringDataPtr(Object* apArg1, Object2* __restrict apArg2)
{
    void* tmp;
    tmp = apArg1->m0;
    if (apArg1->m0 == 0)
    {
        apArg2->m0 = DAT_142c4bb83;
        apArg2->m8 = 0;
        return apArg2;
    }
    AS3_Abc_ReadStringPtr(apArg2, &tmp, (__int64)(AS3_Abc_ReadU30(&tmp, apArg2)));
    return apArg2;
}
}   // namespace f4m_1421b0770
