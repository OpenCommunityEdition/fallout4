#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkBool;
class hkClass;
class hkMemoryAllocator;
class hkMemoryTracker;
struct hkSubString;

class hkMemoryTracker {
public:
    struct Member {
        unsigned short m_offset;
        unsigned short m_memberSize;
        const char *m_typeName;
        const char *m_name;
        unsigned int m_flags;
    };
    struct TypeDefinition {
        enum Type {
            TYPE_BASIC,
            TYPE_CLASS,
            TYPE_SCAN,
        };
        const char *m_typeName;
        const char *m_library;
        unsigned short m_size;
        unsigned char m_alignment;
        unsigned char m_type;
    };
    struct ClassDefinition : public TypeDefinition {
        const Member *m_members;
        const char *m_parentTypeName;
        unsigned short m_numMembers;
        unsigned char m_isVirtual;
        signed char m_parentOffset;
    };
    struct InitClassDefinition {
        const char *m_typeName;
        const char *m_library;
        unsigned short m_size;
        unsigned char m_alignment;
        unsigned char m_type;
        const Member *m_members;
        const char *m_parentTypeName;
        unsigned short m_numMembers;
        unsigned char m_isVirtual;
        signed char m_parentOffset;
    };
    typedef hkMemoryAllocator Allocator;
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteReferencedObject(void *) = 0;
    virtual void onNewObject(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteObject(void *) = 0;
    virtual void onNewRaw(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteRaw(void *) = 0;
    virtual void addTypeDefinition(const TypeDefinition &) = 0;
    virtual void clearTypeDefinitions() = 0;
    virtual const TypeDefinition *findTypeDefinition(const char *) = 0;
    virtual const hkClass *getClassType() const { return 0; }
    virtual unsigned __int64 getTypeDefinitions(const TypeDefinition **) = 0;
    virtual ~hkMemoryTracker() {}
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    const TypeDefinition *findTypeDefinition(const hkSubString &);
    hkBool isBasicType(const hkSubString &);
    const ClassDefinition *findClassDefinition(const char *);
    const ClassDefinition *findClassDefinition(const hkSubString &);
    static hkMemoryTracker *getInstancePtr() { return s_singleton; }
    static hkMemoryTracker &getInstance();
    static void setInstance(hkMemoryTracker *);
protected:
    static hkMemoryTracker *s_singleton;
};
