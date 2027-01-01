#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparser.h"
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/preprocessor.h"

namespace hkbInternal { struct HksCompilerSettings; struct lua_State; }
namespace hkbInternal { namespace hks { class BytecodeReader; class CompilerParseAcceptor; class LookaheadReader; class Parser; struct CompilerFuncArg; }}

namespace hkbInternal {

namespace hks {

struct CompilerFuncInnerArg {
    hkbInternal::hks::Parser * m_parser;  // 0x0
    hkbInternal::hks::CompilerParseAcceptor * m_generator;  // 0x8
};

struct BytecodeLoaderFuncInnerArg {
    hkbInternal::hks::BytecodeReader * m_reader;  // 0x0
    const char * m_chunkName;  // 0x8
};

struct CompilerFuncArg {
    const hkbInternal::HksCompilerSettings * m_options;  // 0x0
    const char * (*m_reader)(hkbInternal::lua_State *, void *, unsigned __int64 *);  // 0x8
    void * m_readerData;  // 0x10
    const char * m_chunkName;  // 0x18
};

class CompilerFuncObject {
public:
    CompilerFuncObject(hkbInternal::lua_State *, hkbInternal::hks::LookaheadReader &, hkbInternal::hks::CompilerFuncArg *);
    hkbInternal::HksError compile(hkbInternal::lua_State *);
    hkbInternal::hks::CompilerParseAcceptor * getAcceptor(hkbInternal::hks::CompilerFuncArg *);
private:
    hkbInternal::hks::CompilerReader m_reader;  // 0x0
    hkbInternal::hks::SimpleCompilerState m_compilerState;  // 0x30
    hkbInternal::hks::CompilerLexer m_lexer;  // 0x50
    hkbInternal::hks::CodeGenerator m_generator;  // 0xe8
    hkbInternal::hks::Preprocessor m_preprocessor;  // 0x9408
    hkbInternal::hks::CompilerParseAcceptor * m_acceptor;  // 0xae10
    hkbInternal::hks::Parser m_parser;  // 0xae18
};

}  // namespace hks

}  // namespace hkbInternal
