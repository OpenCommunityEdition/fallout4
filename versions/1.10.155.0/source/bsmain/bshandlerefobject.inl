#include <intrin.h>
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsmain\\BSHandleRefObject.inl"

inline BSHandleRefObject::BSHandleRefObject() {
    ClearHandleEntryIndex();
}

inline BSHandleRefObject::~BSHandleRefObject() {
    ClearHandleEntryIndex();
}

inline void BSHandleRefObject::IncRefCount() {
    BSASSERT(59, QRefCount() < REFCOUNT_MASK, "BSHandleRefObject - IncRefCount is about to cause refcount wraparound to 0.");
    _InterlockedIncrement(reinterpret_cast<volatile long *>(&m_uiRefCount));
    BSASSERT(71, QRefCount() != 0, "BSHandleRefObject - IncRefCount caused refcount wraparound to 0!");
}

inline void BSHandleRefObject::DecRefCount() {
    BSASSERT(85, QRefCount() > 0, "BSHandleRefObject - DecRefCount called with refcount already 0.");
    if ((_InterlockedDecrement(reinterpret_cast<volatile long *>(&m_uiRefCount)) & REFCOUNT_MASK) == 0)
        DeleteThis();
}

inline unsigned int BSHandleRefObject::QRefCount() const {
    return m_uiRefCount & REFCOUNT_MASK;
}

inline bool BSHandleRefObject::IsHandleValid() const {
    return (m_uiRefCount >> REFCOUNT_BITS) & VALIDITY_BIT;
}

inline unsigned int BSHandleRefObject::QHandleEntryIndex() const {
    return m_uiRefCount >> (REFCOUNT_BITS + 1);
}

inline void BSHandleRefObject::ClearHandleEntryIndex() {
    m_uiRefCount &= REFCOUNT_MASK;
}

inline void BSHandleRefObject::SetHandleEntryIndex(unsigned int aiIndex) {
    ClearHandleEntryIndex();
    m_uiRefCount |= ((aiIndex << 1) | VALIDITY_BIT) << REFCOUNT_BITS;
}
