#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaStackObject; class LuaState; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaStackObject {
public:
    LuaStackObject(const hkbInternal::LuaPlus::LuaStackObject &);
    LuaStackObject(hkbInternal::LuaPlus::LuaState &, int);
    LuaStackObject(hkbInternal::LuaPlus::LuaState *state, int stackIndex) : m_state(state), m_stackIndex(stackIndex) {}
    LuaStackObject();
    hkbInternal::LuaPlus::LuaState * GetState() const { return m_state; }
    hkbInternal::lua_State * GetCState() const { return reinterpret_cast<hkbInternal::lua_State *>(m_state); }
    operator int() const { return m_stackIndex; }
    int GetType() const;
    bool IsNil() const;
    bool IsTable() const;
    bool IsUserData() const;
    bool IsCFunction() const;
    bool IsInteger() const;
    bool IsNumber() const;
    bool IsString() const;
    bool IsFunction() const;
    bool IsNone() const;
    bool IsLightUserData() const;
    bool IsBoolean() const;
    bool IsThread() const;
    float GetFloat() const;
    double GetDouble() const;
    int GetInteger() const;
    float GetNumber() const;
    const char * GetString() const;
    unsigned __int64 StrLen() const;
    int (*GetCFunction() const)(hkbInternal::lua_State *);
    void * GetUserData() const;
    void * GetLightUserData() const;
    bool GetBoolean() const;
    hkbInternal::lua_State * GetThread() const;
    void Push();
    void Pop();
    void SetMetaTable(hkbInternal::LuaPlus::LuaStackObject);
    void SetMetaTable();
    int GetCount() const;
    unsigned __int64 ObjLen() const;
    hkbInternal::LuaPlus::LuaStackObject CreateTable(const int, int, int);
    hkbInternal::LuaPlus::LuaStackObject CreateTable(const char *, int, int);
    void SetNil(const int);
    void SetNil(const char *);
    void SetBoolean(const int, bool);
    void SetBoolean(const char *, bool);
    void SetInteger(const int, int);
    void SetInteger(const char *, int);
    void SetNumber(const int, float);
    void SetNumber(const char *, float);
    void SetString(const int, const char *);
    void SetString(const char *, const char *);
    void SetLightUserData(const int, void *);
    void SetLightUserData(const char *, void *);
    void SetObject(const int, hkbInternal::LuaPlus::LuaStackObject &);
    void SetObject(const char *, hkbInternal::LuaPlus::LuaStackObject &);
    hkbInternal::LuaPlus::LuaStackObject GetByName(const char *);
    hkbInternal::LuaPlus::LuaStackObject GetByIndex(const int);
    hkbInternal::LuaPlus::LuaStackObject operator[](const int) const;
    hkbInternal::LuaPlus::LuaStackObject operator[](const char *) const;
protected:
    hkbInternal::LuaPlus::LuaState * m_state;  // 0x0
    int m_stackIndex;  // 0x8
};

class LuaStack {
public:
    LuaStack(hkbInternal::lua_State *);
    LuaStack(hkbInternal::LuaPlus::LuaState *);
    ~LuaStack();
    hkbInternal::LuaPlus::LuaStackObject operator[](int);
protected:
    hkbInternal::LuaPlus::LuaState * m_state;  // 0x0
};

}  // namespace LuaPlus

}  // namespace hkbInternal
