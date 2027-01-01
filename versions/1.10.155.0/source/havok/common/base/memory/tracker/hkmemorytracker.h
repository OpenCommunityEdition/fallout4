#pragma once

class hkBool;
class hkClass;
class hkMemoryAllocator;
class hkMemoryTracker;
struct hkSubString;

class hkMemoryTracker {
public:
    struct Member {
        unsigned short m_offset;  // 0x0
        unsigned short m_memberSize;  // 0x2
        const char * m_typeName;  // 0x8
        const char * m_name;  // 0x10
        unsigned int m_flags;  // 0x18
    };
    struct TypeDefinition {
        enum Type {
            TYPE_BASIC,
            TYPE_CLASS,
            TYPE_SCAN,
        };
        const char * m_typeName;  // 0x0
        const char * m_library;  // 0x8
        unsigned short m_size;  // 0x10
        unsigned char m_alignment;  // 0x12
        unsigned char m_type;  // 0x13
    };
    struct ClassDefinition : public hkMemoryTracker::TypeDefinition {
        const hkMemoryTracker::Member * m_members;  // 0x18
        const char * m_parentTypeName;  // 0x20
        unsigned short m_numMembers;  // 0x28
        unsigned char m_isVirtual;  // 0x2a
        signed char m_parentOffset;  // 0x2b
    };
    struct InitClassDefinition {
        const char * m_typeName;  // 0x0
        const char * m_library;  // 0x8
        unsigned short m_size;  // 0x10
        unsigned char m_alignment;  // 0x12
        unsigned char m_type;  // 0x13
        const hkMemoryTracker::Member * m_members;  // 0x18
        const char * m_parentTypeName;  // 0x20
        unsigned short m_numMembers;  // 0x28
        unsigned char m_isVirtual;  // 0x2a
        signed char m_parentOffset;  // 0x2b
    };
    typedef hkMemoryAllocator Allocator;
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteReferencedObject(void *) = 0;
    virtual void onNewObject(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteObject(void *) = 0;
    virtual void onNewRaw(const char *, unsigned __int64, void *) = 0;
    virtual void onDeleteRaw(void *) = 0;
    virtual void addTypeDefinition(const hkMemoryTracker::TypeDefinition &) = 0;
    virtual void clearTypeDefinitions() = 0;
    virtual const hkMemoryTracker::TypeDefinition * findTypeDefinition(const char *) = 0;
    virtual const hkClass * getClassType() const;
    virtual unsigned __int64 getTypeDefinitions(const hkMemoryTracker::TypeDefinition **) = 0;
    virtual ~hkMemoryTracker();
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    const hkMemoryTracker::TypeDefinition * findTypeDefinition(const hkSubString &);
    hkBool isBasicType(const hkSubString &);
    const hkMemoryTracker::ClassDefinition * findClassDefinition(const char *);
    const hkMemoryTracker::ClassDefinition * findClassDefinition(const hkSubString &);
    static hkMemoryTracker * getInstancePtr();
    static hkMemoryTracker & getInstance();
    static void setInstance(hkMemoryTracker *);
protected:
    static hkMemoryTracker * s_singleton;
};
