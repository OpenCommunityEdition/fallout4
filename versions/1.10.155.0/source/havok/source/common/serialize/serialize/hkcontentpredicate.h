#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkContentPredicate;
struct hkVariant;

class hkContentPredicate {
public:
    enum PredicateIdEnum {
        NO_PREDICATE,
        USER_PREDICATE_1,
        USER_PREDICATE_2,
        USER_PREDICATE_3,
        USER_PREDICATE_4,
        USER_PREDICATE_5,
        USER_PREDICATE_6,
        USER_PREDICATE_7,
        USER_PREDICATE_8,
        USER_PREDICATE_9,
        USER_PREDICATE_10,
        USER_PREDICATE_11,
        USER_PREDICATE_12,
        USER_PREDICATE_13,
        USER_PREDICATE_14,
        USER_PREDICATE_15,
        USER_PREDICATE_16,
        USER_PREDICATE_17,
        USER_PREDICATE_18,
        USER_PREDICATE_19,
        HAS_ROOT_LEVEL_CONTAINER,
        MAX_PREDICATE_ID,
    };
    typedef hkCompileError::StaticAssertTest<1> hkStaticAssertTypedef62;
    typedef hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> PredicateId;
    typedef bool (*PredicateFunctionType)(hkVariant);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkContentPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>, const char *, bool (*)(hkVariant));
    static hkContentPredicate * getListHead();
    static hkContentPredicate * findPredicate(unsigned short);
    static hkContentPredicate * findPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>);
    static void mergePredicateList(hkContentPredicate *);
    bool applyPredicate(hkVariant) const;
    hkContentPredicate * getNext() const;
    hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> getId() const;
    const char * getName() const;
private:
    static hkContentPredicate * m_head;
    hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> m_id;  // 0x0
    const char * m_predicateName;  // 0x8
    bool (*m_predicate)(hkVariant);  // 0x10
    hkContentPredicate * m_next;  // 0x18
};
