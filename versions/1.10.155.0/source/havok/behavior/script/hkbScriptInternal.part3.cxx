#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x141a23b70
// hkbInternal::hks::CodeGenerator::onLocalDefAssignmentStart   compilersdcodegenerator.cpp:1199
namespace f4m_141a23b80 {

namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct StructProto;

enum HksObjectType
{
    TNONE = -1
};

template <class T, int N, int GROWTH>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(HksDynamicVector* container, Node* node, T* pos, unsigned int index)
            : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
        {
        }

        bool isValid() const { return m_iterPos != 0; }
        T* operator->() const { return m_iterPos; }
        T& operator*() const { return *m_iterPos; }

        iterator& operator++()
        {
            if (m_iterPos == m_iterNode->m_buffer + (N - 1))
            {
                m_iterNode = m_iterNode->m_nextNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer;
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                }
            }
            else
            {
                ++m_iterPos;
            }

            ++m_index;
            if (m_iterPos == m_container->m_bufferNextPlace)
                m_iterPos = 0;
            return *this;
        }

        iterator& operator--()
        {
            if (m_iterPos == 0)
                return *this;

            if (m_iterPos == m_iterNode->m_buffer)
            {
                m_iterNode = m_iterNode->m_prevNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer + (N - 1);
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                    return *this;
                }
            }
            else
            {
                --m_iterPos;
            }
            --m_index;
            return *this;
        }

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };

    iterator beginForward()
    {
        return iterator(this, m_firstNode, m_firstNode->m_buffer, 0);
    }

    iterator beginReverse()
    {
        iterator it(this, m_currentNode, m_bufferNextPlace, m_size);
        --it;
        return iterator(it);
    }

    T& increment();

    void push_back(const T& item)
    {
        *m_bufferNextPlace = item;
        increment();
    }

    lua_State* const m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int GROWTH>
class HksDynamicDestructVector : public HksDynamicVector<T, N, GROWTH>
{
public:
    ~HksDynamicDestructVector();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isStaticType;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* state);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };

        bool hasTypeConstraints()
        {
            if (!m_assignmentLHSTypes.m_bufferCurrentPlace)
                return false;
            HksDynamicVector<TypeInfo, 4, 2>::iterator it = m_assignmentLHSTypes.beginForward();
            for (; it.isValid(); ++it)
                if (it->m_type != TNONE)
                    return true;
            return false;
        }

        lua_State* m_state;
        void* m_method;
        void* m_constantsHash;
        unsigned __int8 m_layout[0x17c0 - 0x18];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;
    };

    virtual void onLocalDefAssignmentStart();

    unsigned __int8 m_basePad[8];
    lua_State* m_state;

protected:
    FunctionGenerationState& getTopFun() const;
};

// src: PC_PDB_2019 0x141a23b80
void CodeGenerator::onLocalDefAssignmentStart()
{
    FunctionGenerationState* TopFun = &getTopFun();

    FunctionGenerationState::ExpListEntry* entry = &TopFun->m_expListStack.increment();
    if (entry != 0)
        new (entry) FunctionGenerationState::ExpListEntry(m_state);

    HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>& types = TopFun->m_assignmentLHSTypes;
    if (TopFun->hasTypeConstraints())
    {
        FunctionGenerationState::ExpListEntry& currentEntry = *TopFun->m_expListStack.m_bufferCurrentPlace;
        if (types.m_bufferCurrentPlace != 0)
        {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>::iterator typeIt = types.beginReverse();
            while (typeIt.isValid())
            {
                currentEntry.m_typeConstraints.push_back(*typeIt);
                --typeIt;
            }
        }
        currentEntry.m_hasTypeConstraints = 1;
    }
}

} // namespace hks
} // namespace hkbInternal

}   // namespace f4m_141a23b80

// @f4 0x141a43ca0
// hkbInternal::LuaPlus::LuaObject::GetByType<int const ,0>   luaobject.cpp:215
namespace f4m_141a43cb0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43cb0
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const int, 0>(int key) const;
}   // namespace f4m_141a43cb0

// @f4 0x141a43e30
// hkbInternal::LuaPlus::LuaObject::GetByType<hkbInternal::LuaPlus::LuaObject const &,0>   luaobject.cpp:215
namespace f4m_141a43e40 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43e40
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const hkbInternal::LuaPlus::LuaObject&, 0>(const hkbInternal::LuaPlus::LuaObject& key) const;
}   // namespace f4m_141a43e40

// @f4 0x141a43fd0
// hkbInternal::LuaPlus::LuaObject::GetByType<char const *,0>   luaobject.cpp:215
namespace f4m_141a43fe0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43fe0
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 0>(const char* const key) const;
}   // namespace f4m_141a43fe0
