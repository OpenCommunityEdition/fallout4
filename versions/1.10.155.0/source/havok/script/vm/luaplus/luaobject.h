#pragma once
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; class LuaStackObject; class LuaState; struct LuaPlusBoolType; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaObject {
public:
    LuaObject(const hkbInternal::LuaPlus::LuaObject &);
    LuaObject(hkbInternal::LuaPlus::LuaState *, int);
    LuaObject(const hkbInternal::LuaPlus::LuaStackObject &);
    LuaObject(hkbInternal::LuaPlus::LuaState *);
    LuaObject() : m_state(0), m_next(0) {}
    ~LuaObject();
    hkbInternal::lua_State * GetCState() const { return reinterpret_cast<hkbInternal::lua_State *>(m_state); }
    hkbInternal::LuaPlus::LuaState * GetState() const { return m_state; }
    hkbInternal::LuaPlus::LuaObject & operator=(const hkbInternal::LuaPlus::LuaObject &);
    bool operator==(const hkbInternal::LuaPlus::LuaObject &);
    bool operator<(const hkbInternal::LuaPlus::LuaObject &) const;
    operator const volatile hkbInternal::LuaPlus::LuaPlusBoolType *() const;
    hkbInternal::LuaPlus::LuaObject GetByName(const char *);
    hkbInternal::LuaPlus::LuaObject GetByIndex(const int);
    hkbInternal::LuaPlus::LuaObject GetByObject(const hkbInternal::LuaPlus::LuaObject &);
    hkbInternal::LuaPlus::LuaObject RawGetByName(const char *);
    hkbInternal::LuaPlus::LuaObject RawGetByIndex(const int);
    hkbInternal::LuaPlus::LuaObject RawGetByObject(const hkbInternal::LuaPlus::LuaObject &);
    hkbInternal::LuaPlus::LuaObject operator[](const hkbInternal::LuaPlus::LuaObject &) const;
    hkbInternal::LuaPlus::LuaObject operator[](const int) const;
    hkbInternal::LuaPlus::LuaObject operator[](const char *) const;
    hkbInternal::LuaPlus::LuaObject Lookup(const char *) const;
    hkbInternal::LuaPlus::LuaStackObject Push() const;
    hkbInternal::LuaPlus::LuaStackObject PushStack(hkbInternal::lua_State *) const;
    hkbInternal::LuaPlus::LuaStackObject PushStack(hkbInternal::LuaPlus::LuaState *) const;
    void Insert(const int, const hkbInternal::LuaPlus::LuaObject &);
    void Insert(const hkbInternal::LuaPlus::LuaObject &);
    void Remove(const int);
    void Sort();
    void Reset();
    void AssignObject(hkbInternal::LuaPlus::LuaObject &);
    void AssignBoolean(hkbInternal::LuaPlus::LuaState *, const bool);
    void AssignInteger(hkbInternal::LuaPlus::LuaState *, const int);
    void AssignLightUserData(hkbInternal::LuaPlus::LuaState *, void *);
    void AssignNewTable(hkbInternal::LuaPlus::LuaState *, const int, const int);
    void AssignNil(hkbInternal::LuaPlus::LuaState *);
    void AssignNumber(hkbInternal::LuaPlus::LuaState *, const float);
    void AssignString(hkbInternal::LuaPlus::LuaState *, const char *);
    void AssignThread(hkbInternal::LuaPlus::LuaState *);
    hkbInternal::LuaPlus::LuaObject GetMetaTable() const;
    int Type() const { return (m_object.t & 0xF) - 9 > 1 ? m_object.t & 0xF : 6; }
    const char * TypeName() const;
    bool GetBoolean() const;
    int GetInteger() const;
    float GetNumber() const;
    float GetFloat() const;
    const char * GetString();
    void * GetLightUserData() const;
    const void * GetLuaPointer() const;
    void * GetUserData() const;
    unsigned __int64 ObjLen() const;
    unsigned __int64 StrLen() const { return ObjLen(); }
    int GetCount() const;
    int GetTableCount() const;
    int GetN() const;
    bool IsNil() const;
    bool IsTable() const;
    bool IsUserData() const;
    bool IsCFunction() const;
    bool IsInteger() const;
    bool IsNumber() const { return ((m_object.t & 0xF) - 9 > 1 ? m_object.t & 0xF : 6) == 3; }
    bool IsString() const { return ((m_object.t & 0xF) - 9 > 1 ? m_object.t & 0xF : 6) == 4; }
    bool IsConvertibleToInteger() const;
    bool IsConvertibleToNumber() const;
    bool IsConvertibleToString() const;
    bool IsFunction() const;
    bool IsNone() const;
    bool IsLightUserData() const;
    bool IsBoolean() const;
    bool IsThread() const;
    void SetMetaTable(const hkbInternal::LuaPlus::LuaObject &);
    hkbInternal::LuaPlus::LuaObject CreateTable(const hkbInternal::LuaPlus::LuaObject &);
    hkbInternal::LuaPlus::LuaObject CreateTable(const int);
    hkbInternal::LuaPlus::LuaObject CreateTable(const char *);
    void SetBoolean(const hkbInternal::LuaPlus::LuaObject &, const bool);
    void SetBoolean(const int, const bool);
    void SetBoolean(const char *, const bool);
    void SetInteger(const hkbInternal::LuaPlus::LuaObject &, const int);
    void SetInteger(const int, const int);
    void SetInteger(const char *, const int);
    void SetLightUserData(const hkbInternal::LuaPlus::LuaObject &, void *);
    void SetLightUserData(const int, void *);
    void SetLightUserData(const char *, void *);
    void SetNil(const hkbInternal::LuaPlus::LuaObject &);
    void SetNil(const int);
    void SetNil(const char *);
    void SetNumber(const hkbInternal::LuaPlus::LuaObject &, const float);
    void SetNumber(const int, const float);
    void SetNumber(const char *, const float);
    void SetObject(const hkbInternal::LuaPlus::LuaObject &, const hkbInternal::LuaPlus::LuaObject &);
    void SetObject(const int, const hkbInternal::LuaPlus::LuaObject &);
    void SetObject(const char *, const hkbInternal::LuaPlus::LuaObject &);
    void SetString(const hkbInternal::LuaPlus::LuaObject &, const char * const);
    void SetString(const int, const char * const);
    void SetString(const char *, const char * const);
    float ToNumber() const;
    const char * ToString();
    void Register(const char *, int (*)(hkbInternal::LuaPlus::LuaState *), int);
    void Register(const char *, int (*)(hkbInternal::lua_State *), int);
    void Unregister(const char *);
    void RegisterHelper(const char *, int (*)(hkbInternal::lua_State *), int, const void *, unsigned int, void *, unsigned int);
    void AddToLinkedList(hkbInternal::LuaPlus::LuaState *);
    void SetInvalidObject() {
        m_object.t = 0;
        m_object.v.number = 0;
    }
    void RemoveFromLinkedList();
    void ChangeState(hkbInternal::LuaPlus::LuaState *);
    void SimplePush() const;
    hkbInternal::LuaPlus::LuaState * m_state;  // 0x0
    hkbInternal::HksObject m_object;  // 0x8
    hkbInternal::LuaPlus::LuaObject * m_next;  // 0x18
    hkbInternal::LuaPlus::LuaObject * m_prev;  // 0x20
};

}  // namespace LuaPlus

}  // namespace hkbInternal
