#pragma once
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkOstream;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkSubString;
template <class T, class Allocator> class hkArray;

struct hkLegacyType {
    enum Type {
        TYPE_VOID,
        TYPE_BYTE,
        TYPE_INT,
        TYPE_REAL,
        TYPE_VEC_4,
        TYPE_VEC_8,
        TYPE_VEC_12,
        TYPE_VEC_16,
        TYPE_OBJECT,
        TYPE_STRUCT,
        TYPE_CSTRING,
        TYPE_NUM_BASIC_TYPES,
        TYPE_MASK_BASIC_TYPES = 15,
        TYPE_ARRAY,
        TYPE_ARRAY_BYTE,
        TYPE_ARRAY_INT,
        TYPE_ARRAY_REAL,
        TYPE_ARRAY_VEC_4,
        TYPE_ARRAY_VEC_8,
        TYPE_ARRAY_VEC_12,
        TYPE_ARRAY_VEC_16,
        TYPE_ARRAY_OBJECT,
        TYPE_ARRAY_STRUCT,
        TYPE_ARRAY_CSTRING,
        TYPE_TUPLE = 32,
        TYPE_TUPLE_BYTE,
        TYPE_TUPLE_INT,
        TYPE_TUPLE_REAL,
        TYPE_TUPLE_VEC_4,
        TYPE_TUPLE_VEC_8,
        TYPE_TUPLE_VEC_12,
        TYPE_TUPLE_VEC_16,
        TYPE_TUPLE_OBJECT,
        TYPE_TUPLE_STRUCT,
        TYPE_TUPLE_CSTRING,
    };
};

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Type);
        hkBool isClass(char *) const;
        hkBool isClass() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_CLASS); }
        hkBool isTuple() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_TUPLE); }
        hkBool isVec() const {
            return hkBool(m_subType == SUB_TYPE_TUPLE && m_parent->m_subType == SUB_TYPE_REAL &&
                          (m_extra.m_size == 4 || m_extra.m_size == 8 || m_extra.m_size == 12 || m_extra.m_size == 16));
        }

        hkBool isArray() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_ARRAY); }
        hkBool isVoid() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_VOID); }
        hkBool isPointer() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_POINTER); }
        hkBool isInt() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_INT); }
        hkBool isByte() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_BYTE); }
        hkBool isReal() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_REAL); }
        hkBool isCstring() const { return hkBool(m_subType == hkTypeManager::SUB_TYPE_CSTRING); }
        hkBool isClassPointer() const { return hkBool(m_subType == SUB_TYPE_POINTER && m_parent->m_subType == SUB_TYPE_CLASS); }
        hkBool isValid() const { return hkBool(m_subType != hkTypeManager::SUB_TYPE_INVALID); }
        hkBool isTerminal() const;
        Type *findTerminal();
        Type *getParent() const { return m_parent; }
        int getTupleSize() const;
        const char *getTypeName() const;
        SubType getSubType() const { return m_subType; }
        unsigned int calcHash() const;
        static void asText(const Type *, hkOstream &);
        void asText(hkOstream &) const;
        hkStringPtr asString() const;
        hkBool isEqual(const Type *) const;
        static void getTypePath(Type *, hkArray<Type *, hkContainerHeapAllocator> &);
    protected:
        static unsigned int _calcHash(const Type *);
        hkBool _equals(const Type &) const;
        static hkBool _isEqual(const Type *, const Type *);
        SubType m_subType;
        Type *m_parent;
        union {
            const char *m_name;
            int m_size;
        } m_extra;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkTypeManager);
    Type *addClass(const char *);
    void renameClass(const char *, const char *);
    void findTypesUsingClass(Type *, hkArray<Type *, hkContainerHeapAllocator> &);
    void removeClass(Type *);
    Type *getClass(const char *) const;
    hkBool isOwned(Type *) const;
    Type *copyType(Type *);
    Type *replaceClass(Type *, const char *);
    Type *getHomogenousClass() const { return m_homogenousClass; }
    void garbageCollect();
    Type *getVoid() const;
    Type *getByte() const;
    Type *getReal() const;
    Type *getCstringType() const;
    Type *getIntType() const;
    Type *getSubType(SubType type) const { return m_builtInTypes[type]; }
    Type *makePointer(Type *);
    Type *makeArray(SubType);
    Type *makeArray(Type *);
    Type *makeTuple(Type *, int);
    Type *getClassPointer(const char *);
    Type *replaceParent(Type *, Type *);
    Type *replaceTerminal(Type *, Type *);
    Type *parseTypeExpression(const char *);
    static void appendTypeExpression(const Type *, hkOstream &);
    Type *getType(hkLegacyType::Type, const char *, int);
    static hkLegacyType::Type getTerminalLegacyType(Type *, const char **);
    static hkLegacyType::Type getLegacyType(Type *, const char **, int &);
    hkTypeManager();
    virtual ~hkTypeManager();
    Type *_addBuiltIn(SubType);
    Type *_addType(const Type &);
    static hkBool _isValidClassName(const char *);
    static hkSubString _findClass(const char *);
    Type *m_homogenousClass;
    Type *m_builtInTypes[10];
    hkStorageStringMap<Type *, hkContainerHeapAllocator> m_classMap;
    hkPointerMultiMap<unsigned int, Type *> m_typeMultiMap;
    hkFreeList m_typeFreeList;
};
