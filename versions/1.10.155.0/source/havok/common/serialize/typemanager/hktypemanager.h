#pragma once
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/source/common/serialize/typemanager/hktypemanager.h"

class hkBool;
class hkOstream;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkSubString;
template <class T, class U> class hkArray;

class hkTypeManager : public hkReferencedObject {
public:
    enum SubType {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF,
    };
    struct Type {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool isClass(char *) const;
        hkBool isClass() const;
        hkBool isTuple() const;
        hkBool isVec() const;
        hkBool isArray() const;
        hkBool isVoid() const;
        hkBool isPointer() const;
        hkBool isInt() const;
        hkBool isByte() const;
        hkBool isReal() const;
        hkBool isCstring() const;
        hkBool isClassPointer() const;
        hkBool isValid() const;
        hkBool isTerminal() const;
        hkTypeManager::Type * findTerminal();
        hkTypeManager::Type * getParent() const;
        int getTupleSize() const;
        const char * getTypeName() const;
        hkTypeManager::SubType getSubType() const;
        unsigned int calcHash() const;
        static void asText(const hkTypeManager::Type *, hkOstream &);
        void asText(hkOstream &) const;
        hkStringPtr asString() const;
        hkBool isEqual(const hkTypeManager::Type *) const;
        static void getTypePath(hkTypeManager::Type *, hkArray<hkTypeManager::Type *, hkContainerHeapAllocator> &);
    protected:
        static unsigned int _calcHash(const hkTypeManager::Type *);
        hkBool _equals(const hkTypeManager::Type &) const;
        static hkBool _isEqual(const hkTypeManager::Type *, const hkTypeManager::Type *);
        hkTypeManager::SubType m_subType;  // 0x0
        hkTypeManager::Type * m_parent;  // 0x8
        union {
            const char * m_name;
            int m_size;
        } m_extra;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTypeManager::Type * addClass(const char *);
    void renameClass(const char *, const char *);
    void findTypesUsingClass(hkTypeManager::Type *, hkArray<hkTypeManager::Type *, hkContainerHeapAllocator> &);
    void removeClass(hkTypeManager::Type *);
    hkTypeManager::Type * getClass(const char *) const;
    hkBool isOwned(hkTypeManager::Type *) const;
    hkTypeManager::Type * copyType(hkTypeManager::Type *);
    hkTypeManager::Type * replaceClass(hkTypeManager::Type *, const char *);
    hkTypeManager::Type * getHomogenousClass() const;
    void garbageCollect();
    hkTypeManager::Type * getVoid() const;
    hkTypeManager::Type * getByte() const;
    hkTypeManager::Type * getReal() const;
    hkTypeManager::Type * getCstringType() const;
    hkTypeManager::Type * getIntType() const;
    hkTypeManager::Type * getSubType(hkTypeManager::SubType) const;
    hkTypeManager::Type * makePointer(hkTypeManager::Type *);
    hkTypeManager::Type * makeArray(hkTypeManager::SubType);
    hkTypeManager::Type * makeArray(hkTypeManager::Type *);
    hkTypeManager::Type * makeTuple(hkTypeManager::Type *, int);
    hkTypeManager::Type * getClassPointer(const char *);
    hkTypeManager::Type * replaceParent(hkTypeManager::Type *, hkTypeManager::Type *);
    hkTypeManager::Type * replaceTerminal(hkTypeManager::Type *, hkTypeManager::Type *);
    hkTypeManager::Type * parseTypeExpression(const char *);
    static void appendTypeExpression(const hkTypeManager::Type *, hkOstream &);
    hkTypeManager::Type * getType(hkLegacyType::Type, const char *, int);
    static hkLegacyType::Type getTerminalLegacyType(hkTypeManager::Type *, const char **);
    static hkLegacyType::Type getLegacyType(hkTypeManager::Type *, const char **, int &);
    hkTypeManager();
    virtual ~hkTypeManager();
    hkTypeManager::Type * _addBuiltIn(hkTypeManager::SubType);
    hkTypeManager::Type * _addType(const hkTypeManager::Type &);
    static hkBool _isValidClassName(const char *);
    static hkSubString _findClass(const char *);
    hkTypeManager::Type * m_homogenousClass;  // 0x10
    hkTypeManager::Type * m_builtInTypes[10];  // 0x18
    hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator> m_classMap;  // 0x68
    hkPointerMultiMap<unsigned int, hkTypeManager::Type *> m_typeMultiMap;  // 0x80
    hkFreeList m_typeFreeList;  // 0x90
};
