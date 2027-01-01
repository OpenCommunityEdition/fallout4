#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/staticstring.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct HksObject; struct lua_State; }
namespace hkbInternal { namespace hks { class BytecodeReader; class BytecodeWriter; class InternString; class StructProto; class StructSlot; struct HashTable; struct Metatable; }}

namespace hkbInternal {

namespace hks {

namespace StructUtil {

void throwTypeError(hkbInternal::lua_State *, const hkbInternal::hks::StructSlot *, const hkbInternal::HksObject *, const char *, ...);
const hkbInternal::hks::StructProto * findProto(hkbInternal::lua_State *, unsigned int);

// A slot position counts in blocks of eight: a word with the types, and seven values.
inline unsigned __int64 posIndexToDataOffset(unsigned int posIndex) { return static_cast<unsigned __int64>(posIndex) * sizeof(hkbInternal::HksValue); }

inline unsigned int posIndexToSlotIndex(unsigned int posIndex) {
    unsigned __int64 pos = posIndex;
    return static_cast<unsigned int>(pos / 8 * 7 + (pos % 8 - 1));
}

inline unsigned __int64 posIndexToTypeOffset(unsigned int posIndex) {
    unsigned __int64 column = posIndex & 7;
    unsigned __int64 row = posIndex & ~7ull;
    return row * sizeof(hkbInternal::HksValue) + column;
}

inline unsigned int slotIndexToPosIndex(unsigned int slotIndex) {
    unsigned __int64 slot = slotIndex;
    const unsigned __int64 block = slot / 7;
    const unsigned __int64 place = slot % 7;
    return static_cast<unsigned int>(block * 8 + 1 + place);
}

}  // namespace StructUtil

enum StructSlotType {
    HKS_SLOT_NORMAL,
    HKS_SLOT_META,
    HKS_SLOT_BACKING,
    HKS_SLOT_PADDING,
};

class StructSlot {
    friend class StructProto;
public:
    unsigned __int64 getSlotOffset() const { return StructUtil::posIndexToDataOffset(m_slotPosIndex); }
    unsigned __int64 getSlotTypeOffset() const { return StructUtil::posIndexToTypeOffset(m_slotPosIndex); }
    unsigned short getProtoIndex() const { return m_protoIndex; }
    void setProtoIndex(unsigned short index) { m_protoIndex = index; }
    const hkbInternal::hks::StructProto * getProto(hkbInternal::lua_State *) const;
    unsigned int getSlotIndex() const { return m_slotIndex; }
    unsigned int getSlotPosIndex() const { return m_slotPosIndex; }
    int isSpecial() const { return m_specialSlot; }
    hkbInternal::hks::StructSlotType getSlotType() const { return m_specialSlot; }
    hkbInternal::HksObjectType getType() const { return static_cast<hkbInternal::HksObjectType>(m_type); }
    hkbInternal::hks::InternString * getName() const { return m_name; }
    const char * getUserFriendlyName() const;
    int checkAssignmentType(const hkbInternal::HksObject *) const;
protected:
    StructSlot(hkbInternal::hks::InternString *, unsigned short, hkbInternal::HksObjectType, unsigned int);
public:
    StructSlot() : m_name(0), m_protoIndex(0), m_type(0), m_specialSlot(HKS_SLOT_NORMAL) {}
protected:
    hkbInternal::hks::InternString * m_name;  // 0x0
    unsigned short m_protoIndex;  // 0x8
    unsigned char m_type;  // 0xa
    hkbInternal::hks::StructSlotType m_specialSlot;  // 0xc
    unsigned char m_slotIndex;  // 0x10
    unsigned char m_slotPosIndex;  // 0x11
};

class StructProto {
public:
    StructProto(hkbInternal::lua_State *, hkbInternal::hks::InternString *);
    StructProto() {}
    int canAddSlot() const;
    int checkNewSlotName(hkbInternal::hks::InternString *) const;

    unsigned __int64 getInstanceAllocSize() const {
        return sizeof(ChunkHeader) + StructUtil::posIndexToDataOffset(m_slots[m_slotsSize - 1].getSlotPosIndex()) + sizeof(hkbInternal::HksValue);
    }

    unsigned __int64 getProtoAllocSize() const { return sizeof(StructProto) + (m_slotsSize - 1) * sizeof(StructSlot); }

    const hkbInternal::hks::StructSlot * findSlot(hkbInternal::lua_State *, hkbInternal::hks::Metamethod method) const {
        hkbInternal::hks::InternString * name = const_cast<hkbInternal::hks::InternString *>(&StaticStringCache::s_strings[method]);
        return findSlot(name);
    }

    const hkbInternal::hks::StructSlot * findSlot(hkbInternal::hks::InternString * name) const {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i) {
            if (m_slots[i].getName() == name)
                return &m_slots[i];
        }
        return 0;
    }

    void addSlot(hkbInternal::hks::InternString *, const hkbInternal::hks::StructProto *);
    void addSlot(hkbInternal::hks::InternString *, hkbInternal::HksObjectType);
    void addSlot(hkbInternal::hks::InternString *);
    hkbInternal::hks::InternString * getName() const { return m_name; }
    unsigned short getIndex() const { return m_protoIndex; }
    void setIndex(unsigned short index) { m_protoIndex = index; }
    int hasBacking() const { return m_hasBacking; }
    int hasMeta() const { return m_hasMeta; }
    const hkbInternal::hks::StructSlot * getMetaSlot() const { return &m_slots[1]; }
    unsigned __int64 getSlotsSize() const { return m_slotsSize; }
    unsigned __int64 getUserSlotsCount() const { return m_slotsSize - 3; }
    const hkbInternal::hks::StructSlot * getSlot(unsigned int index) const { return &m_slots[index]; }
    hkbInternal::hks::StructSlot * getSlotMaleable(unsigned int index) { return &m_slots[index]; }
    void enableBacking();
    void enableMeta(hkbInternal::HksObjectType);
    void enableMeta(const hkbInternal::hks::StructProto *);
    int isEqual(const hkbInternal::hks::StructProto *) const;
    static int isEqualForLoading(hkbInternal::lua_State *, int, const hkbInternal::hks::StructProto *, const hkbInternal::hks::StructProto *);
    static hkbInternal::hks::InternString * getLoadedSlotName(hkbInternal::lua_State *, int, const hkbInternal::hks::StructSlot *);
    static void dumpPrototypes(hkbInternal::lua_State *, hkbInternal::hks::HashTable *, hkbInternal::hks::BytecodeWriter *, int);
    static int undumpPrototypes(hkbInternal::lua_State *, int, hkbInternal::hks::BytecodeReader *);
protected:
    static void dumpPrototype(hkbInternal::lua_State *, hkbInternal::hks::HashTable *, hkbInternal::hks::BytecodeWriter *, const hkbInternal::hks::StructProto *);
    unsigned char addSlotImpl(hkbInternal::hks::InternString *, hkbInternal::HksObjectType, unsigned short);
    void addMeta(hkbInternal::lua_State *, hkbInternal::HksObjectType, const hkbInternal::hks::StructProto *);
    void addBacking(hkbInternal::lua_State *);
    unsigned __int64 m_slotsSize;  // 0x0
    int m_hasMeta;  // 0x8
    int m_hasBacking;  // 0xc
    int m_isForward;  // 0x10
    unsigned short m_protoIndex;  // 0x14
    hkbInternal::hks::InternString * m_name;  // 0x18
    hkbInternal::hks::StructSlot m_slots[1];  // 0x20
};

class StructInst : public hkbInternal::hks::ChunkHeader {
public:
    StructInst(const hkbInternal::hks::StructProto * proto) {
        m_slotStorage[0].ptr = 0;
        m_slotStorage[1].ptr = const_cast<hkbInternal::hks::StructProto *>(proto);
    }


    const hkbInternal::hks::StructProto * getProto() const {
        return static_cast<const hkbInternal::hks::StructProto *>(m_slotStorage[1].ptr);
    }

private:
    unsigned char * getStart() const { return reinterpret_cast<unsigned char *>(const_cast<hkbInternal::HksValue *>(m_slotStorage)); }
public:
    hkbInternal::hks::HashTable * ensureBackTableForArrayInsert(hkbInternal::lua_State *, unsigned int, unsigned int, int);
    hkbInternal::hks::HashTable * ensureBackTableForStringInsert(hkbInternal::lua_State *, unsigned int, unsigned int, hkbInternal::hks::InternString *);
    hkbInternal::hks::HashTable * ensureBackTableForInsert(hkbInternal::lua_State *, unsigned int, unsigned int, const hkbInternal::HksObject *);
    hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State *, unsigned int, unsigned int, const float);

    hkbInternal::HksObjectType getValueType(const hkbInternal::hks::StructSlot * slot) const {
        return static_cast<hkbInternal::HksObjectType>(getStart()[slot->getSlotTypeOffset()]);
    }

    void setValueTypePosOffset(const unsigned int posIndex, hkbInternal::HksObjectType type) {
        getStart()[StructUtil::posIndexToTypeOffset(posIndex)] = static_cast<unsigned char>(type);
    }

    hkbInternal::HksObjectType getValueTypePosOffset(const unsigned int posIndex) const {
        return static_cast<hkbInternal::HksObjectType>(getStart()[StructUtil::posIndexToTypeOffset(posIndex)]);
    }

    hkbInternal::HksObject getValue(const hkbInternal::HksObject *) const;

    hkbInternal::HksValue getValue(const hkbInternal::hks::StructSlot * slot) const {
        return *reinterpret_cast<const hkbInternal::HksValue *>(getStart() + slot->getSlotOffset());
    }

private:
    void setValueType(const hkbInternal::hks::StructSlot * slot, hkbInternal::HksObjectType type) {
        getStart()[slot->getSlotTypeOffset()] = static_cast<unsigned char>(type);
    }

    void setValue(const hkbInternal::hks::StructSlot * slot, hkbInternal::HksValue value) {
        *reinterpret_cast<hkbInternal::HksValue *>(getStart() + slot->getSlotOffset()) = value;
    }

    void setValuePosOffset(const unsigned int posIndex, hkbInternal::HksValue value) {
        *reinterpret_cast<hkbInternal::HksValue *>(getStart() + StructUtil::posIndexToDataOffset(posIndex)) = value;
    }

public:
    template <int BARRIER>
    void setHksObjectPosOffset(hkbInternal::lua_State * state, const unsigned int posIndex, const hkbInternal::HksObject * object) {
        setValueTypePosOffset(posIndex, static_cast<hkbInternal::HksObjectType>(object->t & 0xf));
        setValuePosOffset(posIndex, object->v);
        if (BARRIER)
            GC_WRITE_BARRIER(state->m_global->m_collector, this, object);
    }

    void setHksObject(hkbInternal::lua_State * state, const hkbInternal::hks::StructSlot * slot, const hkbInternal::HksObject * object) {
        setValueType(slot, static_cast<hkbInternal::HksObjectType>(object->t & 0xf));
        setValue(slot, object->v);
        GC_WRITE_BARRIER(state->m_global->m_collector, this, object);
    }

    hkbInternal::HksValue getValuePosOffset(const unsigned int posIndex) const {
        return *reinterpret_cast<const hkbInternal::HksValue *>(getStart() + StructUtil::posIndexToDataOffset(posIndex));
    }

    hkbInternal::HksObject getPosOffset(const unsigned int posIndex) const {
        return MakeObject(MakeRegister(getValueTypePosOffset(posIndex), getValuePosOffset(posIndex)));
    }

    hkbInternal::HksObject getAsRegister(const hkbInternal::hks::StructSlot * slot) const {
        return MakeObject(MakeRegister(getValueType(slot), getValue(slot)));
    }

    hkbInternal::hks::HashTable * getBackTable() const { return getValuePosOffset(3).table; }

    void setBackTable(hkbInternal::hks::HashTable * table) {
        hkbInternal::HksValue value;
        value.table = table;
        setValuePosOffset(3, value);
    }

    hkbInternal::hks::Metatable * getMetatable() const { return static_cast<hkbInternal::hks::Metatable *>(getValuePosOffset(2).ptr); }
    void setMetaSlot(hkbInternal::lua_State *, const hkbInternal::HksObject *);
    hkbInternal::HksObject getByString(const hkbInternal::HksObject) const;
    void insert(hkbInternal::lua_State *, const hkbInternal::HksObject *, const hkbInternal::HksObject *);
    void arrayInsert(hkbInternal::lua_State *, int, const hkbInternal::HksObject *);
    unsigned int getArraySize() const;
    hkbInternal::HksObject getArrayValue(int) const;
    hkbInternal::HksObject getNext(hkbInternal::HksObject *) const;
    void struct_next_implementation(hkbInternal::HksObject &, hkbInternal::HksObject &, hkbInternal::HksObject &) const;
    hkbInternal::HksObject getByNumber(float) const;
    void insertNumber(hkbInternal::lua_State *, const float, const hkbInternal::HksObject *);
    void insertString(hkbInternal::lua_State *, hkbInternal::hks::InternString *, const hkbInternal::HksObject *);
protected:
    hkbInternal::HksValue m_slotStorage[2];  // 0x10
};

}  // namespace hks

}  // namespace hkbInternal

#include "havok/script/vm/virtualmachine/hksstruct.inl"
