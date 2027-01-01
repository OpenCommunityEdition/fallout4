#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { struct HksCompilerSettings; struct lua_State; }
namespace hkbInternal { namespace hks { class Debugger; }}

namespace hkbInternal {

struct HksCompilerSettings {
    enum BytecodeSharingFormat {
        BYTECODE_DEFAULT,
        BYTECODE_INPLACE,
        BYTECODE_REFERENCED,
    };
    enum IntLiteralOptions {
        INT_LITERALS_NONE,
        INT_LITERALS_LUD,
        INT_LITERALS_32BIT = 1,
        INT_LITERALS_UI64,
        INT_LITERALS_64BIT = 2,
        INT_LITERALS_ALL,
    };
    HksCompilerSettings();
    int isEmitStruct() const { return m_emitStructCode; }
    void setEmitStruct(int emit) { m_emitStructCode = emit; }
    void setStrip(const char **);
    const char ** getStrip() const { return m_stripNames; }
    unsigned __int64 getStripSize() const;
    int isGlobalMemoization() const { return m_emitGlobalMemoization; }
    void setGlobalMemoization(int emit) { m_emitGlobalMemoization = emit; }
    int _isHksGlobalMemoTestingMode() const { return _m_isHksGlobalMemoTestingMode; }
    void _setHksGlobalMemoTestingMode(int mode) { _m_isHksGlobalMemoTestingMode = mode; }
    hkbInternal::HksCompilerSettings::BytecodeSharingFormat getBytecodeSharingFormat() const { return m_bytecodeSharingFormat; }
    void setBytecodeSharingFormat(hkbInternal::HksCompilerSettings::BytecodeSharingFormat format) { m_bytecodeSharingFormat = format; }
    void setIntLiteralsEnabled(hkbInternal::HksCompilerSettings::IntLiteralOptions options) { m_enableIntLiterals = options; }
    hkbInternal::HksCompilerSettings::IntLiteralOptions getIntLiteralsEnabled() const { return m_enableIntLiterals; }
protected:
    int m_emitStructCode;  // 0x0
    const char ** m_stripNames;  // 0x8
    int m_emitGlobalMemoization;  // 0x10
    int _m_isHksGlobalMemoTestingMode;  // 0x14
    hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;  // 0x18
    hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;  // 0x1c
public:
    int (*m_debugMap)(const char *, int);  // 0x20
};

class HksStateSettings {
public:
    HksStateSettings();
    static void setDefaultCompilerSettings(hkbInternal::HksCompilerSettings);
    static hkbInternal::HksCompilerSettings & getDefaultCompilerSettings();
    int m_gcPause;  // 0x0
    int m_gcStepMul;  // 0x4
    void * (*m_allocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x8
    void * m_allocatorData;  // 0x10
    int (*m_panicFunction)(hkbInternal::lua_State *);  // 0x18
    void (*m_logFunction)(hkbInternal::lua_State *, const char *, ...);  // 0x20
    const char * m_name;  // 0x28
    unsigned int m_initialRegistrySize;  // 0x30
    unsigned int m_initialGlobalSize;  // 0x34
    unsigned int m_initialStringTableSize;  // 0x38
    hkbInternal::HksCompilerSettings m_compilerSettings;  // 0x40
    hkbInternal::hks::Debugger * m_debugObject;  // 0x68
    int m_heapAssertionFrequency;  // 0x70
    int (*m_gcPolicy)(hkbInternal::lua_State *);  // 0x78
    hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;  // 0x80
    hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;  // 0x84
    unsigned int m_gcWeakStackSize;  // 0x88
};

}  // namespace hkbInternal
