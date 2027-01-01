#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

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
template <class KEY, class VAL, class Allocator> class hkPointerMap;

class hkClass {
public:
    enum SignatureFlags {
        SIGNATURE_LOCAL = 1,
    };
    enum FlagValues {
        FLAGS_NONE,
        FLAGS_NOT_SERIALIZABLE,
    };
    typedef hkFlags<FlagValues, unsigned int> Flags;
    typedef hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> UpdateFlagFromClassMap;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClass);
    static const hkClass &staticClass();
    hkClass(const char *, const hkClass *, int, const hkClass **, int, const hkClassEnum *, int, const hkClassMember *, int, const void *, const hkCustomAttributes *, unsigned int, unsigned int);
    const char *getName() const;
    bool equals(const hkClass *) const;
    hkClass *getParent();
    const hkClass *getParent() const;
    int getInheritanceDepth() const;
    hkBool isSuperClass(const hkClass &) const;
    const hkClass *getInterface(int) const;
    int getNumInterfaces() const;
    const hkClass *getDeclaredInterface(int) const;
    int getNumDeclaredInterfaces() const;
    const hkClassEnum &getEnum(int) const;
    const hkClassEnum *getEnumByName(const char *) const;
    int getNumEnums() const;
    const hkClassEnum &getDeclaredEnum(int) const;
    const hkClassEnum *getDeclaredEnumByName(const char *) const;
    int getNumDeclaredEnums() const;
    hkClassMember &getMember(int);
    const hkClassMember &getMember(int) const;
    const hkClassMember *getMemberByName(const char *) const;
    int getMemberIndexByName(const char *) const;
    int getMemberIndexByNameCaseInsensitive(const char *) const;
    int getNumMembers() const;
    const hkClassMember &getDeclaredMember(int) const;
    const hkClassMember *getDeclaredMemberByName(const char *) const;
    int getDeclaredMemberIndexByName(const char *) const;
    int getNumDeclaredMembers() const;
    int getObjectSize() const;
    void setObjectSize(int);
    hkBool hasVtable() const;
    unsigned int hasDefault(int) const;
    unsigned int hasDeclaredDefault(int) const;
    hkResult getDefault(int, hkTypedUnion &) const;
    const void *getDefault(int) const;
    hkResult getDefault(int, hkStreamWriter *) const;
    hkResult getDeclaredDefault(int, hkTypedUnion &) const;
    const void *getDeclaredDefault(int) const;
    hkResult getDeclaredDefault(int, hkStreamWriter *) const;
    unsigned int getSignature(int) const;
    int getDescribedVersion() const;
    void writeSignature(hkStreamWriter *) const;
    const hkVariant *getAttribute(const char *) const;
    hkFlags<FlagValues, unsigned int> &getFlags();
    const hkFlags<FlagValues, unsigned int> &getFlags() const;
    static void updateMetadataInplace(hkClass *, hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> &, int);
    static void updateMetadataInplace(hkClass **, int);
private:
    hkResult retrieveMember(int, const void *&, const hkClassMember *&) const;
public:
    static const hkInternalClassMember Members[];
protected:
    const char *m_name;
    const hkClass *m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum *m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember *m_declaredMembers;
    int m_numDeclaredMembers;
    const void *m_defaults;
    const hkCustomAttributes *m_attributes;
    hkFlags<FlagValues, unsigned int> m_flags;
    int m_describedVersion;
};
