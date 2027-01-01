#pragma once

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace hks { struct HksClosure; }}

namespace hkbInternal {

namespace hks {

class CallStack {
    friend class DebugInstance;
    friend class Serializer;
    friend class Visitor;
public:
    struct ActivationRecord {
        hkbInternal::HksObject * m_base;  // 0x0
        const hkbInternal::hksInstruction * m_returnAddress;  // 0x8
        short m_tailCallDepth;  // 0x10
        short m_numVarargs;  // 0x12
        int m_numExpectedReturns;  // 0x14
    };
private:
    void scrubRecord(hkbInternal::hks::CallStack::ActivationRecord &);
    hkbInternal::hks::CallStack::ActivationRecord & pushRecord(hkbInternal::lua_State *);
    void popRecord(hkbInternal::hks::CallStack::ActivationRecord *);
    hkbInternal::HksObject * adjustLuaParams(hkbInternal::lua_State *, hkbInternal::hks::HksClosure *, hkbInternal::HksObject *, hkbInternal::HksObject *);
    void grow(hkbInternal::lua_State *);
    void createArgTable(hkbInternal::lua_State *, hkbInternal::hks::HksClosure *, hkbInternal::HksObject *, hkbInternal::HksObject *);
public:
    void checkInvariants(hkbInternal::lua_State *) const;
    void init(hkbInternal::lua_State *, hkbInternal::lua_State *);
    void initApiStack(hkbInternal::lua_State *, hkbInternal::lua_State *);
    void growApiStack(hkbInternal::lua_State *, int);
    void recoverFromError(hkbInternal::lua_State *, const int, hkbInternal::HksObject *);
    hkbInternal::HksObject * functionReturn(hkbInternal::lua_State *, int, hkbInternal::HksObject *, bool, hkbInternal::hks::HksClosure *&, const hkbInternal::hksInstruction *&);
    hkbInternal::HksObject * functionReturn(hkbInternal::lua_State *, int, hkbInternal::HksObject *, bool);
    template <int IS_LUA>
    hkbInternal::HksObject * functionCall(hkbInternal::lua_State *, int, hkbInternal::HksObject *, hkbInternal::HksObject *, const hkbInternal::hksInstruction *);
    template <int IS_LUA>
    hkbInternal::HksObject * functionCall_forceinlined(hkbInternal::lua_State *, int, hkbInternal::HksObject *, hkbInternal::HksObject *, const hkbInternal::hksInstruction *);
    template <int IS_LUA>
    hkbInternal::HksObject * cFunctionReturn(hkbInternal::lua_State *, int);
    void functionTailCall(hkbInternal::lua_State *, hkbInternal::HksObject *, hkbInternal::HksObject *);
    void saveCurrentPC(const hkbInternal::hksInstruction *);
    int getLevel() const { return static_cast<int>(m_current - m_records); }
    hkbInternal::hks::CallStack::ActivationRecord * getFirstRecord() const { return m_records; }

    __forceinline unsigned __int64 getAllocatedSize() const {
        if (!m_records)
            return 0;
        return (m_lastrecord - m_records) * sizeof(ActivationRecord);
    }

    hkbInternal::HksObject * getBase(hkbInternal::lua_State *, int) const;
    hkbInternal::HksObject * getTop(hkbInternal::lua_State *, int) const;
    hkbInternal::HksObject * getFunction(hkbInternal::lua_State *, int) const;
    bool isLua(hkbInternal::lua_State *, int) const;
    hkbInternal::hks::HksClosure * getLuaFunction(hkbInternal::lua_State *, int) const;
    int getTailCallDepth(int) const;
    const hkbInternal::hksInstruction * getPC(hkbInternal::lua_State *, int) const;
    bool containsAnyLua(hkbInternal::lua_State *) const;
    hkbInternal::HksObject * getCurrentFunction(hkbInternal::lua_State *) const;
    bool isCurrentLua(hkbInternal::lua_State *) const;
    hkbInternal::hks::HksClosure * getCurrentLuaFunction(hkbInternal::lua_State *) const;
    int getCurrentTailCallDepth() const;
    int getCurrentNumVarArgs() const;
    void beginCHook(const hkbInternal::hksInstruction *);
    void endCHook();
private:
    hkbInternal::hks::CallStack::ActivationRecord * m_records;  // 0x0
    hkbInternal::hks::CallStack::ActivationRecord * m_lastrecord;  // 0x8
    hkbInternal::hks::CallStack::ActivationRecord * m_current;  // 0x10
    const hkbInternal::hksInstruction * m_current_lua_pc;  // 0x18
    const hkbInternal::hksInstruction * m_hook_return_addr;  // 0x20
    int m_hook_level;  // 0x28
};

}  // namespace hks

}  // namespace hkbInternal
