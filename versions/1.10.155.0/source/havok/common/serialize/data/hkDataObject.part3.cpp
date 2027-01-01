#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141938520
// hkDataObject::destroyMember   hkdataobject.cpp:124
namespace f4m_141938530 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
};


void hkDataObject_destroyMember(Object* apArg1)
{
    apArg1->m0->vf29();
}
}   // namespace f4m_141938530

// @f4 0x1419385c0
// hkDataClass::getCinfo   hkdataobject.cpp:29
namespace f4m_1419385d0 {
namespace hkTypeManager { struct Type; }
class hkDataWorld;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const class hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl() {}
    virtual hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            const char* name;
            const hkTypeManager::Type* type;
            const void* valuePtr;
        };

        const char* name;
        int version;
        const char* parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };

    void getCinfo(Cinfo& cinfo) const;

private:
    hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1419385d0
void hkDataClass::getCinfo(Cinfo& cinfo) const
{
    cinfo.name = m_impl->getName();
    cinfo.version = m_impl->getVersion();
    cinfo.parent = m_impl->getParent() ? m_impl->getParent()->getName() : 0;

    int numMembers = m_impl->getNumDeclaredMembers();
    cinfo.members.setSize(numMembers);
    for (int i = 0; i < numMembers; ++i)
    {
        hkDataClass_MemberInfo msrc;
        m_impl->getDeclaredMemberInfo(i, msrc);
        Cinfo::Member& mdst = cinfo.members[i];
        const char* n = msrc.m_name;
        const hkTypeManager::Type* t = msrc.m_type;
        mdst.name = n;
        mdst.type = t;
    }
}
}   // namespace f4m_1419385d0
