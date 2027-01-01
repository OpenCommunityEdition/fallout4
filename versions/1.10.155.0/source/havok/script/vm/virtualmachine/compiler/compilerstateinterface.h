#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerLexer; class CompilerToken; class InternString; }}

namespace hkbInternal {

namespace hks {

class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface() {}
    virtual void signalError(const char *, const hkbInternal::hks::CompilerToken &) = 0;
    virtual void signalError(const char *) = 0;
    virtual unsigned int getCurrentLine() = 0;
    virtual hkbInternal::hks::InternString * getSourceName() = 0;
    virtual unsigned int getLastLine() = 0;
    virtual void setLexer(hkbInternal::hks::CompilerLexer *) = 0;
    virtual const hkbInternal::hks::CompilerToken & getCurrentToken() = 0;
    virtual hkbInternal::hks::CompilerLexer * getLexer() const = 0;
};

class SimpleCompilerState : public hkbInternal::hks::CompilerStateInterface {
public:
    virtual void pushTokenText(const hkbInternal::hks::CompilerToken &);
    SimpleCompilerState(hkbInternal::lua_State * state) : m_state(state), m_lexer(0), m_internedSourceName(0) {}
    virtual void signalError(const char *);
    virtual void signalError(const char *, const hkbInternal::hks::CompilerToken &);
    virtual unsigned int getCurrentLine();
    virtual hkbInternal::hks::InternString * getSourceName();
    virtual unsigned int getLastLine();
    virtual void setLexer(hkbInternal::hks::CompilerLexer * lexer) { m_lexer = lexer; }
    virtual const hkbInternal::hks::CompilerToken & getCurrentToken() { return m_lexer->getCurrentToken(); }
    virtual hkbInternal::hks::CompilerLexer * getLexer() const { return m_lexer; }
protected:
    hkbInternal::lua_State * m_state;  // 0x8
    hkbInternal::hks::CompilerLexer * m_lexer;  // 0x10
    hkbInternal::hks::InternString * m_internedSourceName;  // 0x18
};

}  // namespace hks

}  // namespace hkbInternal
