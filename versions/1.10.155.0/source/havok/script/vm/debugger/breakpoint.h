#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class Breakpoint; class Debugger; struct Method; }}

namespace hkbInternal {

namespace hks {

class Breakpoint {
public:
    enum bpStates {
        NEW,
        DISABLED,
        ENABLED,
    };
    enum expressionTypes {
        LOWER_EXPRESSION_TYPES_BOUND = -2,
        HITCOUNT_EXP_LT,
        HITCOUNT_EXP_EQ,
        HITCOUNT_EXP_GT,
        HITCOUNT_DISABLED,
        UPPER_EXPRESSION_TYES_BOUND,
    };
    bool Matches(const char *, int) const;
    void Init(const char *, int);
    int isNew();
    int isEnabled() { return m_bpState == ENABLED; }
    void setEnabled() { m_bpState = ENABLED; }
    void setDisabled() { m_bpState = DISABLED; }
    static hkbInternal::hks::Breakpoint * Create(hkbInternal::hks::Debugger *, const char *, int);
    void Destroy(hkbInternal::hks::Debugger *);
    void setExpression(const char *);
    void setHitCountExpression(int, int);
    void getHitCountExpAndTarget(int &, int &);
    void incrementHitCount() { ++m_hitCount; }
    int hitCountMatch() {
        if (m_hitCountExpression != HITCOUNT_EXP_LT) {
            if (m_hitCountExpression != HITCOUNT_EXP_EQ) {
                if (m_hitCountExpression != HITCOUNT_EXP_GT)
                    return m_hitCountExpression == HITCOUNT_DISABLED;
                return m_hitCount > m_targetHitCount;
            }
            return m_hitCount == m_targetHitCount;
        }
        return m_hitCount < m_targetHitCount;
    }
    int isHitCountExpActive();
    void setCoroutine(hkbInternal::lua_State *);
    const char * getExpression() const;
    const char * getFile() const;
    int getLineNumber() const { return m_line; }
    int getHitCount() const;
    void setNext(hkbInternal::hks::Breakpoint *value) { m_next = value; }
    hkbInternal::hks::Breakpoint * getNext() const { return m_next; }
    hkbInternal::lua_State * getCoroutine() const { return m_coroutine; }
    void setNextInChain(hkbInternal::hks::Breakpoint *value) { m_nextInChain = value; }
    hkbInternal::hks::Breakpoint * getNextInChain() { return m_nextInChain; }
    int getRefCount() const { return m_refCount; }
    void addReference() { ++m_refCount; }
    void removeReference() {
        if (m_refCount > 0)
            m_refCount = m_refCount - 1;
    }
    bool SameFileAs(const char *) const;
    int containedInMethod(hkbInternal::hks::Method *);
private:
    char m_file[512];  // 0x0
    char m_expression[512];  // 0x200
    hkbInternal::hks::Breakpoint * m_next;  // 0x400
    hkbInternal::hks::Breakpoint * m_nextInChain;  // 0x408
    hkbInternal::lua_State * m_coroutine;  // 0x410
    int m_targetHitCount;  // 0x418
    int m_hitCount;  // 0x41c
    int m_line;  // 0x420
    int m_refCount;  // 0x424
    hkbInternal::hks::Breakpoint::bpStates m_bpState;  // 0x428
    hkbInternal::hks::Breakpoint::expressionTypes m_hitCountExpression;  // 0x42c
};

class BreakpointList {
public:
    void Init(hkbInternal::hks::Debugger *);
    void Add(hkbInternal::hks::Breakpoint *);
    void Remove(hkbInternal::hks::Breakpoint *);
    void DeleteAll();
    hkbInternal::hks::Breakpoint * Find(const char *, int);
    int OnMethodAdded(hkbInternal::hks::Method *);
    int OnMethodRemoved(hkbInternal::hks::Method *);
    hkbInternal::hks::Breakpoint * getFirst() const;
private:
    int ValidateContainedBreakpoints(bool, hkbInternal::hks::Method *);
    int RemoveFromList(hkbInternal::hks::Breakpoint *);
    hkbInternal::hks::Breakpoint * m_list[128];  // 0x0
    hkbInternal::hks::Debugger * m_parent;  // 0x400
    hkbInternal::hks::Breakpoint * m_first;  // 0x408
};

}  // namespace hks

}  // namespace hkbInternal
