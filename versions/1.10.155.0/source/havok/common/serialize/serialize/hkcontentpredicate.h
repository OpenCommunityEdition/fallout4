#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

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
    typedef hkEnum<PredicateIdEnum, unsigned short> PredicateId;
    typedef bool (*PredicateFunctionType)(hkVariant);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContentPredicate);
    hkContentPredicate(hkEnum<PredicateIdEnum, unsigned short>, const char *, bool (*)(hkVariant));
    static hkContentPredicate *getListHead() { return m_head; }
    static hkContentPredicate *findPredicate(unsigned short id) {
        return findPredicate(hkEnum<PredicateIdEnum, unsigned short>(static_cast<PredicateIdEnum>(id)));
    }

    static hkContentPredicate *findPredicate(hkEnum<PredicateIdEnum, unsigned short>);
    static void mergePredicateList(hkContentPredicate *);
    bool applyPredicate(hkVariant) const;
    hkContentPredicate *getNext() const { return m_next; }
    hkEnum<PredicateIdEnum, unsigned short> getId() const { return m_id; }
    const char *getName() const { return m_predicateName; }
private:
    static hkContentPredicate *m_head;
    hkEnum<PredicateIdEnum, unsigned short> m_id;
    const char *m_predicateName;
    bool (*m_predicate)(hkVariant);
    hkContentPredicate *m_next;
};
