#pragma once
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"

namespace hkbInternal { struct HksObject; struct hksInstruction; }
namespace hkbInternal { namespace hks { class GarbageCollector; class InternString; struct Method; }}

namespace hkbInternal {

namespace hks {

// Method::m_flags
#define VARARG_HASARG 1
#define VARARG_ISVARARG 2
#define VARARG_NEEDSARG 4

struct Method : public hkbInternal::hks::ChunkHeader {
    template <class T>
    struct Array {
        typedef T contentType;
        unsigned int size;
        T * data;
    };
    struct LocalInfo {
        hkbInternal::hks::InternString * name;  // 0x0
        int start_pc;  // 0x8
        int end_pc;  // 0xc
    };
    struct DebugInfo {
        unsigned int line_defined;  // 0x0
        unsigned int last_line_defined;  // 0x4
        hkbInternal::hks::Method::Array<unsigned int> lineInfo;  // 0x8
        hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> upvalInfo;  // 0x18
        hkbInternal::hks::InternString * source;  // 0x28
        hkbInternal::hks::InternString * name;  // 0x30
        hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> localInfo;  // 0x38
    };
    typedef hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> UpValueInfo;
    typedef hkbInternal::hks::Method::Array<unsigned int> LineInfo;
    typedef hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> Children;
    typedef hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> Instructions;
    typedef hkbInternal::hks::Method::Array<hkbInternal::HksObject> Constants;
    typedef hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> Locals;
    void setName(hkbInternal::hks::GarbageCollector &, const hkbInternal::HksObject &);

    // The line numbers, the local variables and the names of the upvalues follow the debug information, in this order.
    static unsigned __int64 relSizeofDebugInfo(unsigned int numLines, unsigned int numLocals, unsigned int numUpvalues) {
        return sizeof(DebugInfo) + numLines * sizeof(unsigned int) + numLocals * sizeof(LocalInfo) + numUpvalues * sizeof(hkbInternal::hks::InternString *);
    }

    static unsigned __int64 sizeofDebugInfo(DebugInfo * info) { return relSizeofDebugInfo(info->lineInfo.size, info->localInfo.size, info->upvalInfo.size); }
    static void fixLineInfoPointer(DebugInfo * info) { info->lineInfo.data = reinterpret_cast<unsigned int *>(info + 1); }

    static void fixLocalInfoPointer(DebugInfo * info) {
        info->localInfo.data = reinterpret_cast<LocalInfo *>(reinterpret_cast<unsigned int *>(info + 1) + info->lineInfo.size);
    }

    static void fixUpvalInfoPointer(DebugInfo * info) {
        LocalInfo * locals = reinterpret_cast<LocalInfo *>(reinterpret_cast<unsigned int *>(info + 1) + info->lineInfo.size);
        info->upvalInfo.data = reinterpret_cast<hkbInternal::hks::InternString **>(locals + info->localInfo.size);
    }

    unsigned short num_upvals;  // 0x10
    unsigned short m_numRegisters;  // 0x12
    unsigned char num_params;  // 0x14
    unsigned char m_flags;  // 0x15
    hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> instructions;  // 0x18
    hkbInternal::hks::Method::Array<hkbInternal::HksObject> constants;  // 0x28
    hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> children;  // 0x38
    hkbInternal::hks::Method::DebugInfo * m_debug;  // 0x48
};

}  // namespace hks

}  // namespace hkbInternal
