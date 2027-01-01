#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkBool;
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
class hkStreamWriter;
class hkTypedUnion;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hkVariant;
template <class T, class U, class V> class hkPointerMap;

class hkClass {
public:
    enum SignatureFlags {
        SIGNATURE_LOCAL = 1,
    };
    enum FlagValues {
        FLAGS_NONE,
        FLAGS_NOT_SERIALIZABLE,
    };
    typedef hkFlags<hkClass::FlagValues, unsigned int> Flags;
    typedef hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> UpdateFlagFromClassMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkClass(const char *, const hkClass *, int, const hkClass **, int, const hkClassEnum *, int, const hkClassMember *, int, const void *, const hkCustomAttributes *, unsigned int, unsigned int);
    const char * getName() const;
    bool equals(const hkClass *) const;
    hkClass * getParent();
    const hkClass * getParent() const;
    int getInheritanceDepth() const;
    hkBool isSuperClass(const hkClass &) const;
    const hkClass * getInterface(int) const;
    int getNumInterfaces() const;
    const hkClass * getDeclaredInterface(int) const;
    int getNumDeclaredInterfaces() const;
    const hkClassEnum & getEnum(int) const;
    const hkClassEnum * getEnumByName(const char *) const;
    int getNumEnums() const;
    const hkClassEnum & getDeclaredEnum(int) const;
    const hkClassEnum * getDeclaredEnumByName(const char *) const;
    int getNumDeclaredEnums() const;
    hkClassMember & getMember(int);
    const hkClassMember & getMember(int) const;
    const hkClassMember * getMemberByName(const char *) const;
    int getMemberIndexByName(const char *) const;
    int getMemberIndexByNameCaseInsensitive(const char *) const;
    int getNumMembers() const;
    const hkClassMember & getDeclaredMember(int) const;
    const hkClassMember * getDeclaredMemberByName(const char *) const;
    int getDeclaredMemberIndexByName(const char *) const;
    int getNumDeclaredMembers() const;
    int getObjectSize() const;
    void setObjectSize(int);
    hkBool hasVtable() const;
    unsigned int hasDefault(int) const;
    unsigned int hasDeclaredDefault(int) const;
    hkResult getDefault(int, hkTypedUnion &) const;
    const void * getDefault(int) const;
    hkResult getDefault(int, hkStreamWriter *) const;
    hkResult getDeclaredDefault(int, hkTypedUnion &) const;
    const void * getDeclaredDefault(int) const;
    hkResult getDeclaredDefault(int, hkStreamWriter *) const;
    unsigned int getSignature(int) const;
    int getDescribedVersion() const;
    void writeSignature(hkStreamWriter *) const;
    const hkVariant * getAttribute(const char *) const;
    hkFlags<hkClass::FlagValues, unsigned int> & getFlags();
    const hkFlags<hkClass::FlagValues, unsigned int> & getFlags() const;
    static void updateMetadataInplace(hkClass *, hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> &, int);
    static void updateMetadataInplace(hkClass **, int);
private:
    hkResult retrieveMember(int, const void *&, const hkClassMember *&) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    const char * m_name;  // 0x0
    const hkClass * m_parent;  // 0x8
    int m_objectSize;  // 0x10
    int m_numImplementedInterfaces;  // 0x14
    const hkClassEnum * m_declaredEnums;  // 0x18
    int m_numDeclaredEnums;  // 0x20
    const hkClassMember * m_declaredMembers;  // 0x28
    int m_numDeclaredMembers;  // 0x30
    const void * m_defaults;  // 0x38
    const hkCustomAttributes * m_attributes;  // 0x40
    hkFlags<hkClass::FlagValues, unsigned int> m_flags;  // 0x48
    int m_describedVersion;  // 0x4c
};
