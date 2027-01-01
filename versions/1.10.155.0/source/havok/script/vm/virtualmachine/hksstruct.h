#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct HksObject; struct lua_State; }
namespace hkbInternal { namespace hks { class BytecodeReader; class BytecodeWriter; class InternString; class StructProto; class StructSlot; struct HashTable; struct Metatable; }}

namespace hkbInternal {

namespace hks {

enum StructSlotType {
    HKS_SLOT_NORMAL,
    HKS_SLOT_META,
    HKS_SLOT_BACKING,
    HKS_SLOT_PADDING,
};

class StructSlot {
public:
    unsigned __int64 getSlotOffset() const;
    unsigned __int64 getSlotTypeOffset() const;
    unsigned short getProtoIndex() const;
    void setProtoIndex(unsigned short);
    const hkbInternal::hks::StructProto * getProto(hkbInternal::lua_State *) const;
    unsigned int getSlotIndex() const;
    unsigned int getSlotPosIndex() const;
    int isSpecial() const;
    hkbInternal::hks::StructSlotType getSlotType() const;
    hkbInternal::HksObjectType getType() const;
    hkbInternal::hks::InternString * getName() const;
    const char * getUserFriendlyName() const;
    int checkAssignmentType(const hkbInternal::HksObject *) const;
protected:
    StructSlot(hkbInternal::hks::InternString *, unsigned short, hkbInternal::HksObjectType, unsigned int);
public:
    StructSlot();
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
    StructProto();
    int canAddSlot() const;
    int checkNewSlotName(hkbInternal::hks::InternString *) const;
    unsigned __int64 getInstanceAllocSize() const;
    unsigned __int64 getProtoAllocSize() const;
    const hkbInternal::hks::StructSlot * findSlot(hkbInternal::lua_State *, hkbInternal::hks::Metamethod) const;
    const hkbInternal::hks::StructSlot * findSlot(hkbInternal::hks::InternString *) const;
    void addSlot(hkbInternal::hks::InternString *, const hkbInternal::hks::StructProto *);
    void addSlot(hkbInternal::hks::InternString *, hkbInternal::HksObjectType);
    void addSlot(hkbInternal::hks::InternString *);
    hkbInternal::hks::InternString * getName() const;
    unsigned short getIndex() const;
    void setIndex(unsigned short);
    int hasBacking() const;
    int hasMeta() const;
    const hkbInternal::hks::StructSlot * getMetaSlot() const;
    unsigned __int64 getSlotsSize() const;
    unsigned __int64 getUserSlotsCount() const;
    const hkbInternal::hks::StructSlot * getSlot(unsigned int) const;
    hkbInternal::hks::StructSlot * getSlotMaleable(unsigned int);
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
    StructInst(const hkbInternal::hks::StructProto *);
    const hkbInternal::hks::StructProto * getProto() const;
private:
    unsigned char * getStart() const;
public:
    hkbInternal::hks::HashTable * ensureBackTableForArrayInsert(hkbInternal::lua_State *, unsigned int, unsigned int, int);
    hkbInternal::hks::HashTable * ensureBackTableForStringInsert(hkbInternal::lua_State *, unsigned int, unsigned int, hkbInternal::hks::InternString *);
    hkbInternal::hks::HashTable * ensureBackTableForInsert(hkbInternal::lua_State *, unsigned int, unsigned int, const hkbInternal::HksObject *);
    hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State *, unsigned int, unsigned int, const float);
    hkbInternal::HksObjectType getValueType(const hkbInternal::hks::StructSlot *) const;
    void setValueTypePosOffset(const unsigned int, hkbInternal::HksObjectType);
    hkbInternal::HksObjectType getValueTypePosOffset(const unsigned int) const;
    hkbInternal::HksObject getValue(const hkbInternal::HksObject *) const;
    hkbInternal::HksValue getValue(const hkbInternal::hks::StructSlot *) const;
private:
    void setValueType(const hkbInternal::hks::StructSlot *, hkbInternal::HksObjectType);
    void setValue(const hkbInternal::hks::StructSlot *, hkbInternal::HksValue);
    void setValuePosOffset(const unsigned int, hkbInternal::HksValue);
public:
    void setHksObject(hkbInternal::lua_State *, const hkbInternal::hks::StructSlot *, const hkbInternal::HksObject *);
    hkbInternal::HksValue getValuePosOffset(const unsigned int) const;
    hkbInternal::HksObject getPosOffset(const unsigned int) const;
    hkbInternal::HksObject getAsRegister(const hkbInternal::hks::StructSlot *) const;
    hkbInternal::hks::HashTable * getBackTable() const;
    void setBackTable(hkbInternal::hks::HashTable *);
    hkbInternal::hks::Metatable * getMetatable() const;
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
