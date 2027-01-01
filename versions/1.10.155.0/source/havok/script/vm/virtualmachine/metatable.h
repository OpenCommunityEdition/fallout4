#pragma once
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/metamethod.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"

namespace hkbInternal {

namespace hks {

// Objects without a metatable of their own share one for all of their type, which the registry has under the name of the type.
__forceinline Metatable * getmetatable_register(lua_State * state, HksObject object) {
    int type = RegType(object);
    switch (type) {
    case TTABLE:
        return RegTable(object)->m_meta;
    case TUSERDATA:
        return RegUserdata(object)->m_meta;
    case TSTRUCT:
        return RegStruct(object)->getMetatable();
    default: {
        HksObject metatable;
        metatable = state->m_global->m_registry.v.table->getByString(state->m_global->m_staticStringCache.getRegister(STATIC_STRING_START_TYPE + type));
        return Metatable::make(&metatable);
    }
    }
}

__forceinline Metatable * getmetatable(lua_State * state, const HksObject * object) { return getmetatable_register(state, *object); }

__forceinline HksObject gettable_event(lua_State * state, HksObject object, const HksObject * key, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        {
            HksObject value = RegTable(object)->getValue(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_outofline_table(state, object, key, pc, level);
    }
    if (RegType(object) == TSTRUCT) {
        {
            HksObject value = RegStruct(object)->getValue(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_outofline_struct(state, object, key, pc, level);
    }
    return gettable_event_outofline_other(state, object, key, pc, level);
}

__forceinline HksObject gettable_event_string(lua_State * state, HksObject object, HksObject key, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        {
            HksObject value = RegTable(object)->getByString(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_string_outofline_table(state, object, key, pc, level);
    }
    if (RegType(object) == TSTRUCT) {
        {
            HksObject value = RegStruct(object)->getByString(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_string_outofline_struct(state, object, key, pc, level);
    }
    return gettable_event_string_outofline_other(state, object, key, pc, level);
}

__forceinline HksObject gettable_event_number(lua_State * state, HksObject object, float key, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        {
            HksObject value = RegTable(object)->getByNumber(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_number_outofline_table(state, object, key, pc, level);
    }
    if (RegType(object) == TSTRUCT) {
        {
            HksObject value = RegStruct(object)->getByNumber(key);
            if (RegType(value) != TNIL)
                return value;
        }
        return gettable_event_number_outofline_struct(state, object, key, pc, level);
    }
    return gettable_event_number_outofline_other(state, object, key, pc, level);
}

__forceinline void settable_event(lua_State * state, HksObject object, const HksObject * key, const HksObject * value, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        HashTable * table = RegTable(object);
        if (!table->m_meta) {
            table->tableInsert(state, key, value);
            return;
        }
    } else if (RegType(object) == TSTRUCT) {
        StructInst * instance = RegStruct(object);
        if (!instance->getMetatable()) {
            instance->insert(state, key, value);
            return;
        }
    }
    settable_event_outofline(state, object, key, value, pc, level);
}

__forceinline void settable_event_string(lua_State * state, HksObject object, InternString * key, const HksObject * value, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        HashTable * table = RegTable(object);
        if (!table->m_meta) {
            table->insertString(state, key, value);
            return;
        }
    } else if (RegType(object) == TSTRUCT) {
        StructInst * instance = RegStruct(object);
        if (!instance->getMetatable()) {
            instance->insertString(state, key, value);
            return;
        }
    }
    settable_event_outofline_string(state, object, key, value, pc, level);
}

__forceinline void settable_event_number(lua_State * state, HksObject object, float key, const HksObject * value, const hksInstruction * pc, unsigned int level) {
    if (RegType(object) == TTABLE) {
        HashTable * table = RegTable(object);
        if (!table->m_meta) {
            table->insertNumber(state, key, value);
            return;
        }
    } else if (RegType(object) == TSTRUCT) {
        StructInst * instance = RegStruct(object);
        if (!instance->getMetatable()) {
            instance->insertNumber(state, key, value);
            return;
        }
    }
    settable_event_outofline_number(state, object, key, value, pc, level);
}

// Bit 0: the values are weak. Bit 1: the keys are.
__forceinline int getTableWeakness(lua_State * state, const HashTable * table) {
    int weakness = 0;
    Metatable * metatable = table->m_meta;
    if (metatable) {
        HksObject mode = HKS_METATABLE_GET(state, metatable, M_MODE);
        if (RegType(mode) == TSTRING) {
            const InternString * string = RegString(mode);
            unsigned __int64 length = string->getLength();
            const char * c = string->getData();
            for (unsigned __int64 i = 0; i < length; ++i, ++c) {
                if (*c == 'k')
                    weakness |= 2;
                else if (*c == 'v')
                    weakness |= 1;
            }
        }
    }
    return weakness;
}

}  // namespace hks

}  // namespace hkbInternal
