#pragma once
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"

namespace hkbInternal {

int hksi_luaL_error(lua_State *, const char *, ...);

namespace hks {

extern HksObject NilValue;
extern const char * const s_compilerTypeName[];

inline int StructSlot::checkAssignmentType(const HksObject * object) const {
    const int type = object->t & 0xf;
    if (type == TNIL || !m_type)
        return 1;
    if (type != m_type)
        return 0;
    if (m_type == TSTRUCT && object->v.tstruct->getProto()->getIndex() != m_protoIndex)
        return 0;
    return 1;
}

inline HksObject StructInst::getValue(const HksObject * key) const {
    if (static_cast<HksObjectType>(key->t & 0xf) == TSTRING) {
        const StructSlot * slot = getProto()->findSlot(key->v.str);
        if (slot)
            return getAsRegister(slot);
    }
    const HashTable * table = getBackTable();
    if (table)
        return table->getValue(key);
    return NilValue;
}

inline HksObject StructInst::getByString(const HksObject key) const {
    const StructSlot * slot = getProto()->findSlot(static_cast<InternString *>(RegPointer(key)));
    if (slot)
        return getAsRegister(slot);
    const HashTable * table = getBackTable();
    if (table)
        return table->getByString(key);
    return NilValue;
}

inline void StructInst::arrayInsert(lua_State * state, int index, const HksObject * value) {
    ensureBackTableForArrayInsert(state, 0, 0, index)->insertInteger(state, index, value);
}

inline unsigned int StructInst::getArraySize() const {
    const HashTable * table = getBackTable();
    return table ? table->contiguousArraySize() : 0;
}

inline HksObject StructInst::getArrayValue(int index) const {
    const HashTable * table = getBackTable();
    if (table)
        return table->getArrayValue(index);
    return NilValue;
}

inline HksObject StructInst::getByNumber(float key) const {
    const HashTable * table = getBackTable();
    if (table)
        return table->getByNumber(key);
    return NilValue;
}

inline void StructInst::insertNumber(lua_State * state, const float key, const HksObject * value) {
    ensureBackTableForNumberInsert(state, 0, 0, key)->insertNumber(state, key, value);
}

__forceinline void StructInst::insertString(lua_State * state, InternString * key, const HksObject * value) {
    const StructSlot * slot = getProto()->findSlot(key);
    if (slot) {
        if (!slot->checkAssignmentType(value))
            StructUtil::throwTypeError(state, slot, value, "Type check failed:");
        setHksObject(state, slot, value);
    } else {
        ensureBackTableForStringInsert(state, 0, 1, key)->insertString(state, key, value);
    }
}

inline void StructInst::insert(lua_State * state, const HksObject * key, const HksObject * value) {
    if (static_cast<HksObjectType>(key->t & 0xf) == TSTRING)
        insertString(state, key->v.str, value);
    else
        ensureBackTableForInsert(state, 0, 1, key)->tableInsert(state, key, value);
}

inline const StructProto * StructSlot::getProto(lua_State * state) const { return StructUtil::findProto(state, m_protoIndex); }

inline HashTable * StructInst::ensureBackTableForArrayInsert(lua_State * state, unsigned int arraySize, unsigned int hashSize, int key) {
    HashTable * table = getBackTable();
    if (!table) {
        if (!getProto()->hasBacking())
            hksi_luaL_error(state, "Cannot set value for a numeric key %d on instances of '%s' as it doesn't allow a backing table.", key, getProto()->getName()->getData());
        table = HashTable::Create(state, arraySize, hashSize);
        setBackTable(table);
        HksObject object;
        object.t = TTABLE;
        object.v.table = table;
        GC_WRITE_BARRIER(state->m_global->m_collector, this, &object);
    }
    return table;
}

inline HashTable * StructInst::ensureBackTableForStringInsert(lua_State * state, unsigned int arraySize, unsigned int hashSize, InternString * key) {
    HashTable * table = getBackTable();
    if (!table) {
        if (!getProto()->hasBacking())
            hksi_luaL_error(state, "Key '%s' is not defined on instances of structure '%s'.", key->getData(), getProto()->getName()->getData());
        table = HashTable::Create(state, arraySize, hashSize);
        setBackTable(table);
        HksObject object;
        object.t = TTABLE;
        object.v.table = table;
        GC_WRITE_BARRIER(state->m_global->m_collector, this, &object);
    }
    return table;
}

inline HashTable * StructInst::ensureBackTableForInsert(lua_State * state, unsigned int arraySize, unsigned int hashSize, const HksObject * key) {
    HashTable * table = getBackTable();
    if (!table) {
        if (!getProto()->hasBacking())
            hksi_luaL_error(state, "Cannot set key of type %s on instances of structure '%s' as it does not allow a backing table.", s_compilerTypeName[key->t & 0xf], getProto()->getName()->getData());
        table = HashTable::Create(state, arraySize, hashSize);
        setBackTable(table);
        HksObject object;
        object.t = TTABLE;
        object.v.table = table;
        GC_WRITE_BARRIER(state->m_global->m_collector, this, &object);
    }
    return table;
}

inline HashTable * StructInst::ensureBackTableForNumberInsert(lua_State * state, unsigned int arraySize, unsigned int hashSize, const float key) {
    HashTable * table = getBackTable();
    if (!table) {
        if (!getProto()->hasBacking())
            hksi_luaL_error(state, "Cannot set value for a numeric key %0.8g on instances of '%s' as it doesn't allow a backing table.", key, getProto()->getName()->getData());
        table = HashTable::Create(state, arraySize, hashSize);
        setBackTable(table);
        HksObject object;
        object.t = TTABLE;
        object.v.table = table;
        GC_WRITE_BARRIER(state->m_global->m_collector, this, &object);
    }
    return table;
}

}  // namespace hks

}  // namespace hkbInternal
