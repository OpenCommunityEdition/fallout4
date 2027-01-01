#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1417d54b0
// hkDataClassDict::isSuperClass   hkdataobjectdict.cpp:462
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d54c0 {
// src: PDB facts layouts (hkDataObjectDict.cpp:462-474, PDB lines); shape follows the 2014 SDK-era design (InternedString value type, tracker intern)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkStringMapOperations { };
template<class T0, class T1> class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    void insert(unsigned __int64 key, unsigned __int64 val);
    void* m_elem; int m_numElems; int m_hashMod; T0 m_ops;
};
extern "C" char* hkString_strDup(char const* src);   // hkString::strDup

struct InternedString
{
    InternedString() : m_cachedString(0) {}
    explicit InternedString(const char* s) : m_cachedString(s) {}
    const char* getString() const { return m_cachedString; }
    const char* m_cachedString;
};

class hkDataRefCounted { public: virtual ~hkDataRefCounted(); unsigned int m_memSizeAndExternalCount; int m_count; };
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    virtual void v3();
    virtual hkDataClassImpl* getSuperClass() const;
};
struct ObjectTracker
{
    char pad[0x78]; hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interns;
    InternedString intern(const char* sin)
    {
        if (sin != 0)
        {
            char* s = (char*)m_interns.getWithDefault((unsigned __int64)sin, 0);
            if (s == 0)
            {
                s = hkString_strDup(sin);
                m_interns.insert((unsigned __int64)s, (unsigned __int64)s);
            }
            return InternedString(s);
        }
        else
        {
            return InternedString();
        }
    }
};
class hkDataWorldDict { public: virtual ~hkDataWorldDict(); virtual void a(); char pad[8]; ObjectTracker* m_tracker; };
struct InternedStringRefCountedX { char pad[0x10]; const char* m_str; const char* getString() const { return m_str; } };
class hkDataClassDict : public hkDataClassImpl
{
public:
    hkDataWorldDict* m_world;               // 0x10
    InternedStringRefCountedX* m_name;      // 0x18
    InternedString intern(const char* in) const { return m_world->m_tracker->intern(in); }
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const;
};

hkBool hkDataClassDict::isSuperClass(const hkDataClassImpl* k) const
{
    const hkDataClassImpl* c = k;
    while (c)
    {
        InternedString internedClassName = intern(c->getName());
        if (internedClassName.getString() == m_name->getString())
        {
            return true;
        }
        c = c->getSuperClass();
    }
    return false;
}
}   // namespace f4m_1417d54c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d6190
// hkDataObjectDict::removeMember   hkdataobjectdict.cpp:820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d61a0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d61a0, hkDataObjectDict::removeMember(name, destroyStructs), hkDataObjectDict.cpp:820-830); hkArrayBase::removeAt is the kit prelude port of SDK Common/Base/Container/Array/hkArray.inl:195-205 (HK_FORCE_INLINE)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkTypeManager
{
public:
    struct Type
    {
        int m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

namespace
{
    struct InternedString
    {
        const void* m_handle;
        bool operator==(const InternedString& o) const { return m_handle == o.m_handle; }
    };
    // The callee's mangled name (?clearArray@Union@...@SAXPEAUType@hkTypeManager@@PEAT12@HI@Z) records Union as a union (T), not a struct.
    union Union
    {
        void* m_object;
        static void clearArray(hkTypeManager::Type* type, Union* u, int n, unsigned int destroyStructs);
    };
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // vptr at 0x0
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataClassDict : public hkDataRefCounted
{
public:
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };

    const MemberInfo* findMember(InternedString name) const
    {
        for (const hkDataClassDict* c = this; c; c = c->m_parent)
        {
            for (int i = 0; i < c->m_memberInfo.getSize(); i++)
            {
                if (c->m_memberInfo[i].m_name == name)
                {
                    return &c->m_memberInfo[i];
                }
            }
        }
        return 0;
    }

    void* m_world;   // 0x10
    InternedString m_name;   // 0x18
    int m_version;   // 0x20
    const hkDataClassDict* m_parent;   // 0x28
    hkArrayBase<void*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
};

class hkDataObjectDict : public hkDataRefCounted
{
public:
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        Union m_value;   // 0x8
    };
    void removeMember(InternedString name, bool destroyStructs);
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
};

void hkDataObjectDict::removeMember(InternedString name, bool destroyStructs)
{
    for (int i = 0; i < m_memberData.getSize(); i++)
    {
        if (m_memberData[i].m_memberName == name)
        {
            const hkDataClassDict::MemberInfo* info = m_class->findMember(m_memberData[i].m_memberName);
            if (info)
            {
                Union::clearArray(info->m_type, &m_memberData[i].m_value, 1, destroyStructs);
            }
            m_memberData.removeAt(i);
            return;
        }
    }
}
}   // namespace f4m_1417d61a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
