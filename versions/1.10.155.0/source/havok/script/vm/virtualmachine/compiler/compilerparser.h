#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerLexer; class CompilerParseAcceptor; class CompilerStateInterface; class CompilerToken; class InternString; class Parser; }}

namespace hkbInternal {

namespace hks {

// In the order of the priorities in the parser's table.
class BinOperatorEnum {
public:
    enum {
        OPR_ADD,
        OPR_SUB,
        OPR_MUL,
        OPR_DIV,
        OPR_MOD,
        OPR_POW,
        OPR_CONCAT,
        OPR_NE,
        OPR_EQ,
        OPR_LT,
        OPR_LE,
        OPR_GT,
        OPR_GE,
        OPR_AND,
        OPR_OR,
        OPR_NOBINOPR,
    };
};

class UnOperatorEnum {
public:
    enum {
        OPR_MINUS,
        OPR_NOT,
        OPR_LEN,
        OPR_NOUNOPR,
    };
};

class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum {
public:
    struct OperatorPriorityDesc {
        unsigned char left;  // 0x0
        unsigned char right;  // 0x1
    };
private:
    void operator=(const hkbInternal::hks::Parser &);
public:
    Parser(hkbInternal::lua_State *, hkbInternal::hks::CompilerLexer *, hkbInternal::hks::CompilerParseAcceptor *, hkbInternal::hks::CompilerStateInterface *);
    ~Parser();
    void parse();
    void signalError(const char *);
protected:
    void parseChunk();
    void parseConditional();
    void parseBlock();
    void parseIfTestThen();
    void parseIf(const unsigned int);
    void parseWhile(const unsigned int);
    void parseForBody();
    void parseForNumeric(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *, const unsigned int);
    void parseForList(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    void parseFor(const unsigned int);
    void parseRepeat(const unsigned int);
    int parseFunctionName();
    void parseFunctionBody(const int, const unsigned int);
    unsigned int parseExpressionList();
    void parseFunction(const unsigned int);
    void parseLocalFunction();
    void parseLocalDefinition();
    void parseReturn();
    void parseBreak();
    void parseStructConstructor();
    void parseDefstruct();
    void parsePrefixExpression();
    void parseField();
    void parseIndex();
    void parseFunctionArguments();
    void parseAssignment(const unsigned int);
    void parseSimpleStatement();
    void parseSimpleExpression();
    void parseListField();
    void parseRecordField();
    void parsePrimaryExpression(int &);
    void parseConstructor();
    unsigned int resolveUnOperator(const hkbInternal::hks::CompilerToken &) const;
    unsigned int resolveBinOperator(const hkbInternal::hks::CompilerToken &) const;
    unsigned int parseSubexpression(int);
    void parseExpression();
    void parseSingleExpression();
    int parseStatement();
    int isFollowBlock() const;
    void signalTokenExpectedError(const int);
    void checkExpectedToken(const int);
    void checkCurrentToken(const int);
    void checkExectedClosing(const int, const int, const unsigned int);
    void skipOptionalToken(const int);
    void enterLevel();
    void leaveLevel();
    static const unsigned int c_unaryPriority = 8;
    static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];
    hkbInternal::lua_State * const m_state;  // 0x8
    hkbInternal::hks::CompilerStateInterface * const m_compilerState;  // 0x10
    hkbInternal::hks::CompilerLexer * const m_lexer;  // 0x18
    hkbInternal::hks::CompilerParseAcceptor * const m_acceptor;  // 0x20
    unsigned int m_numLevels;  // 0x28
    hkbInternal::hks::InternString * m_internedSource;  // 0x30
};

}  // namespace hks

}  // namespace hkbInternal
