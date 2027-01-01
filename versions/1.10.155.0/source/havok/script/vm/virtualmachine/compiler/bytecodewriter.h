#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class BytecodeWriter; class InternString; struct HashTable; struct Method; }}

namespace hkbInternal {

namespace hks {

class BytecodeWriter {
    friend class StructProto;
public:
    BytecodeWriter(hkbInternal::lua_State *, int (*)(hkbInternal::lua_State *, const void *, unsigned __int64, void *), void *, hkbInternal::HksBytecodeStrippingLevel, hkbInternal::hks::BytecodeWriter *);
    int dumpFunction(const hkbInternal::hks::Method *);
    hkbInternal::hks::HashTable * getGcTable() const;
    hkbInternal::hks::BytecodeWriter * getGcPrev() const;
protected:
    void dumpChar(char);
    void dumpInt(int);
    void dumpUint64(unsigned __int64);
    void dumpNumber(float);
    void dumpSize(unsigned __int64);
    template <class T>
    void dumpVector(const T *, unsigned __int64, int);
    void dumpString(hkbInternal::hks::InternString *);
    void dumpInstructions(const hkbInternal::hks::Method *);
    void dumpConstants(const hkbInternal::hks::Method *);
    void dumpChildren(const hkbInternal::hks::Method *, const hkbInternal::hks::InternString *);
    void dumpDebug(const hkbInternal::hks::Method *, const hkbInternal::hks::InternString *);
    void dumpBlock(const void *, unsigned __int64);
    void dumpHeader();
    void dumpMethod(const hkbInternal::hks::Method *, const hkbInternal::hks::InternString *);
    void writeAlignmentBytes();
    void updateReferencedPrototypes(const hkbInternal::hks::Method *);
private:
    void operator=(const hkbInternal::hks::BytecodeWriter &);
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    int (*const m_writer)(hkbInternal::lua_State *, const void *, unsigned __int64, void *);  // 0x8
    void * const m_writerData;  // 0x10
    const int m_stripLevel;  // 0x18
    int m_swapEndian;  // 0x1c
    int m_status;  // 0x20
    hkbInternal::hks::HashTable * m_prototypesTable;  // 0x28
    int m_seenPrototypes;  // 0x30
    hkbInternal::hks::BytecodeWriter * m_gcPrev;  // 0x38
    unsigned __int64 m_offset;  // 0x40
};

}  // namespace hks

}  // namespace hkbInternal
