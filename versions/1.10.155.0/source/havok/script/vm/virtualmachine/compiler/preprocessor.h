#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"

namespace hkbInternal { struct HksCompilerSettings; struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerLexer; class CompilerStateInterface; class InternString; class Preprocessor; struct Method; }}

// What the parser reports, in the order of ActionType: the kind of its arguments, and its method.
#define HKS_PARSE_ACTIONS(VOID, BOOL, UINT, NUMBER, STRING, BOOL_UINT, UINT64_TID, UNARY, BINARY) \
    VOID(onParseStart) \
    VOID(onParseEnd) \
    BOOL(onEnterBlock) \
    VOID(onLeaveBlock) \
    VOID(onIfBranch) \
    VOID(onIfThenStart) \
    VOID(onIfThenEnd) \
    VOID(onIfStart) \
    VOID(onElseifStart) \
    VOID(onElseStart) \
    VOID(onElseEnd) \
    VOID(onIfEnd) \
    VOID(onWhileStart) \
    VOID(onWhileEnd) \
    VOID(onWhileConditionStart) \
    VOID(onWhileConditionEnd) \
    VOID(onWhileBodyStart) \
    VOID(onWhileBodyEnd) \
    VOID(onForStart) \
    VOID(onForEnd) \
    VOID(onForBody) \
    VOID(onForBodyStart) \
    VOID(onForBodyEnd) \
    UINT(onForNumericStart) \
    VOID(onForNumericEnd) \
    STRING(onForNumericIterator) \
    VOID(onForNumericInitValueStart) \
    VOID(onForNumericInitValueEnd) \
    VOID(onForNumericLimitValueStart) \
    VOID(onForNumericLimitValueEnd) \
    VOID(onForNumericStepValueStart) \
    VOID(onForNumericStepValueEnd) \
    VOID(onForNumericDefaultStep) \
    VOID(onForListStart) \
    VOID(onForListEnd) \
    VOID(onForListIteratorsStart) \
    VOID(onForListIteratorsEnd) \
    STRING(onForListIterator) \
    VOID(onForListIterSourceStart) \
    UINT(onForListIterSourceEnd) \
    VOID(onRepeatStart) \
    VOID(onRepeatEnd) \
    VOID(onRepeatBodyStart) \
    VOID(onRepeatBodyEnd) \
    VOID(onRepeatConditionalStart) \
    VOID(onRepeatConditionalEnd) \
    VOID(onFunctionStart) \
    UINT(onFunctionEnd) \
    STRING(onFunctionFirstName) \
    STRING(onFunctionNameField) \
    STRING(onFunctionNeedsSelf) \
    VOID(onFunctionArglistStart) \
    VOID(onFunctionArglistEnd) \
    STRING(onFunctionParam) \
    VOID(onFunctionParamVararg) \
    VOID(onFunctionArglistEmpty) \
    VOID(onFunctionBodyStart) \
    VOID(onFunctionBodyEnd) \
    VOID(onFunctionCall) \
    VOID(onLocalFunctionStart) \
    STRING(onLocalFunctionName) \
    VOID(onLocalFunctionEnd) \
    VOID(onLocalDefStart) \
    VOID(onLocalDefEnd) \
    STRING(onLocalDefined) \
    VOID(onLocalDefAssignmentStart) \
    UINT(onLocalDefAssignmentEnd) \
    VOID(onLocalDefNoAssignment) \
    VOID(onReturnEmpty) \
    VOID(onReturnListStart) \
    UINT(onReturnListEnd) \
    VOID(onBreak) \
    VOID(onPrefixSubExpressionStart) \
    VOID(onPrefixSubExpressionEnd) \
    STRING(onPrefixIdent) \
    VOID(onFieldSeparator) \
    STRING(onField) \
    VOID(onIndexStart) \
    VOID(onIndexEnd) \
    VOID(onFunctionArgumentsStart) \
    UINT(onFunctionArgumentsEnd) \
    VOID(onFunctionArgumentsEmpty) \
    VOID(onFunctionArgumentsTable) \
    STRING(onFunctionArgumentsLiteral) \
    VOID(onFunctionArgumentsListStart) \
    VOID(onFunctionArgumentsListEnd) \
    BOOL_UINT(onFunctionBodystatStart) \
    VOID(onFunctionBodystatEnd) \
    VOID(onFunctionNameParsed) \
    VOID(onConstructorStart) \
    VOID(onConstructorEnd) \
    VOID(onConstructorNextField) \
    VOID(onConstructorListFieldStart) \
    VOID(onConstructorListFieldEnd) \
    VOID(onRecordFieldStart) \
    VOID(onRecordFieldEnd) \
    STRING(onRecordFieldIdent) \
    VOID(onRecordFieldAssignment) \
    VOID(onExpressionStart) \
    VOID(onExpressionEnd) \
    NUMBER(onExpressionNumber) \
    STRING(onExpressionString) \
    UINT64_TID(onExpressionIntLiteral) \
    VOID(onExpressionNil) \
    VOID(onExpressionTrue) \
    VOID(onExpressionFalse) \
    VOID(onExpressionDots) \
    VOID(onExpressionListNext) \
    VOID(onSingleExpressionStart) \
    VOID(onSingleExpressionEnd) \
    VOID(onSubexpressionStart) \
    UNARY(onUnaryOperatorStart) \
    UNARY(onUnaryOperatorEnd) \
    BINARY(onInfixOperatorStart) \
    BINARY(onInfixOperatorEnd) \
    VOID(onSubexpressionEnd) \
    VOID(onExpressionIndexStart) \
    VOID(onExpressionIndexEnd) \
    VOID(onPrimaryExpressionStart) \
    VOID(onPrimaryExpressionEnd) \
    STRING(onSelfCall) \
    UINT(onAssignmentStart) \
    UINT(onAssignmentEnd) \
    VOID(onAssignmentNextStart) \
    VOID(onAssignmentNextEnd) \
    VOID(onAssignmentBodyStart) \
    UINT(onAssignmentBodyEnd) \
    VOID(onStatementStart) \
    VOID(onStatementEnd) \
    VOID(onSimpleStatementStart) \
    VOID(onSimpleStatementEnd) \
    VOID(onSimpleStatementFuncall) \
    VOID(onConditionalStart) \
    VOID(onConditionalEnd)

// The same for the structures, and for variables with a type.
#define HKS_PARSE_STRUCT_ACTIONS(VOID, STRING, STRING_STRING) \
    STRING(onDefstruct) \
    VOID(onDefstructBacktable) \
    STRING(onDefstructMetaslot) \
    STRING_STRING(onDefstructDefSlot) \
    VOID(onDefstructEnd) \
    STRING(onMkStructStart) \
    VOID(onMkStructEnd) \
    STRING_STRING(onForNumericIteratorTyped) \
    STRING_STRING(onForListIteratorTyped) \
    STRING_STRING(onFunctionParamTyped) \
    STRING_STRING(onLocalDefinedTyped)

namespace hkbInternal {

namespace hks {

class Preprocessor : public hkbInternal::hks::CompilerParseAcceptor {
public:
#define ACTION_TYPE(method) E_##method,
    enum ActionType {
        HKS_PARSE_ACTIONS(ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE, ACTION_TYPE)
        HKS_PARSE_STRUCT_ACTIONS(ACTION_TYPE, ACTION_TYPE, ACTION_TYPE)
    };
#undef ACTION_TYPE
    enum MatchStatus {
        NO_MATCH,
        MAYBE_MATCH,
        MATCH,
    };
    class PreprocessorStateProxy : public hkbInternal::hks::SimpleCompilerState {
    public:

        PreprocessorStateProxy(hkbInternal::lua_State * state, hkbInternal::hks::CompilerStateInterface * stateInterface) : SimpleCompilerState(state) {
            m_lexer = stateInterface->getLexer();
        }

        virtual void signalError(const char * message) { SimpleCompilerState::signalError(message, getCurrentToken()); }

        virtual void signalError(const char * message, const hkbInternal::hks::CompilerToken & token) {
            SimpleCompilerState::signalError(message, token);
        }

        virtual hkbInternal::hks::InternString * getSourceName() { return SimpleCompilerState::getSourceName(); }
        virtual void setLexer(hkbInternal::hks::CompilerLexer * lexer) { m_lexer = lexer; }
        void setOwner(hkbInternal::hks::Preprocessor * owner) { m_owner = owner; }
        virtual unsigned int getCurrentLine() { return m_owner->m_currentlyDispatchingAction->m_currentLine; }
        virtual unsigned int getLastLine() { return m_owner->m_currentlyDispatchingAction->m_lastLine; }
        virtual void pushTokenText(const hkbInternal::hks::CompilerToken &);
        virtual hkbInternal::hks::CompilerToken & getCurrentToken() { return m_owner->m_currentlyDispatchingAction->m_token; }
    protected:
        hkbInternal::hks::Preprocessor * m_owner;  // 0x20
    };
    struct Action {
        void init(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *);
        void initBool(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, int);
        void initUint(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, unsigned int);
        void initString(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, hkbInternal::hks::InternString *);
        void initStringString(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
        void initUint64Tid(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, unsigned __int64, int);
        void initBoolUint(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, int, unsigned int);
        void initNumber(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, float);
        void initUnOpr(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, unsigned int);
        void initBinOpr(hkbInternal::hks::Preprocessor::ActionType, hkbInternal::hks::CompilerStateInterface *, unsigned int);
        void dispatchAction(hkbInternal::hks::CompilerParseAcceptor *);
        hkbInternal::hks::Preprocessor::ActionType m_type;  // 0x0
        unsigned int m_currentLine;  // 0x4
        unsigned int m_lastLine;  // 0x8
        hkbInternal::hks::CompilerToken m_token;  // 0x10
        union {
            struct {
                int arg1;
            } ArgBool;
            struct {
                unsigned int arg1;
            } ArgUint;
            struct {
                hkbInternal::hks::InternString * arg1;
            } ArgString;
            struct {
                hkbInternal::hks::InternString * arg1;
                hkbInternal::hks::InternString * arg2;
            } ArgStringString;
            struct {
                int arg1;
                unsigned int arg2;
            } ArgBoolUint;
            struct {
                float arg1;
            } ArgNumber;
            struct {
                unsigned int arg1;
            } ArgUnOpr;
            struct {
                unsigned int arg1;
            } ArgBinOpr;
            struct {
                unsigned __int64 arg1;
                int arg2;
            } ArgUint64Tid;
        } m_args;
    };
    struct Statement;
    class StrippableAssertMatcher {
    public:
        enum State {
            STATE_START,
            STATE_FOUND_IDENT,
            STATE_MATCHED_PREFIX,
            STATE_NO_MATCH,
            STATE_MATCH,
        };
        StrippableAssertMatcher() : m_state(STATE_START) {}
        hkbInternal::hks::Preprocessor::MatchStatus match(hkbInternal::hks::Preprocessor::Statement *, hkbInternal::hks::InternString **, unsigned __int64);
        static const hkbInternal::hks::Preprocessor::ActionType s_matchAssertPrefix[];
        static const unsigned __int64 s_matchAssertPrefixLen = 6;
        static const unsigned __int64 s_matchAssertIdentPosition = 3;
        static const hkbInternal::hks::Preprocessor::ActionType s_matchAssertPostfix[];
        static const unsigned __int64 s_matchAssertPostfixLen = 4;
    private:
        hkbInternal::hks::Preprocessor::StrippableAssertMatcher::State m_state;  // 0x0
    };
    struct Statement {
        Statement(hkbInternal::lua_State * state) : m_buffer(state), m_skippedStatements(0) {}
        hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2> m_buffer;  // 0x0
        unsigned __int64 m_skippedStatements;  // 0x648
        hkbInternal::hks::Preprocessor::StrippableAssertMatcher m_assertMatcher;  // 0x650
    };
    typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2> ActionBuffer;
    typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Preprocessor::Statement, 4, 1> StatementStack;
    Preprocessor(hkbInternal::lua_State *, hkbInternal::hks::CompilerParseAcceptor *, const hkbInternal::HksCompilerSettings *, hkbInternal::hks::CompilerStateInterface *);
    virtual ~Preprocessor();

// Each action goes to onIncomingAction, which keeps it when it may belong to a statement to strip, and then to the next acceptor.
#define ON_ACTION(method, initialize, parameters, arguments) \
    virtual void method parameters { \
        Action action; \
        action.initialize; \
        if (onIncomingAction(action)) \
            m_nextAcceptor->method arguments; \
    }
#define ON_VOID(method) ON_ACTION(method, init(E_##method, m_stateInterface), (), ())
#define ON_BOOL(method) ON_ACTION(method, initBool(E_##method, m_stateInterface, arg), (const int arg), (arg))
#define ON_UINT(method) ON_ACTION(method, initUint(E_##method, m_stateInterface, arg), (const unsigned int arg), (arg))
#define ON_NUMBER(method) ON_ACTION(method, initNumber(E_##method, m_stateInterface, arg), (const float arg), (arg))
#define ON_STRING(method) ON_ACTION(method, initString(E_##method, m_stateInterface, arg), (hkbInternal::hks::InternString * arg), (arg))
#define ON_STRING_STRING(method) ON_ACTION(method, initStringString(E_##method, m_stateInterface, arg1, arg2), (hkbInternal::hks::InternString * arg1, hkbInternal::hks::InternString * arg2), (arg1, arg2))
#define ON_BOOL_UINT(method) ON_ACTION(method, initBoolUint(E_##method, m_stateInterface, arg1, arg2), (const int arg1, const unsigned int arg2), (arg1, arg2))
#define ON_UINT64_TID(method) ON_ACTION(method, initUint64Tid(E_##method, m_stateInterface, arg1, arg2), (const unsigned __int64 arg1, const int arg2), (arg1, arg2))
#define ON_UNARY(method) ON_ACTION(method, initUnOpr(E_##method, m_stateInterface, arg), (const unsigned int arg), (arg))
#define ON_BINARY(method) ON_ACTION(method, initBinOpr(E_##method, m_stateInterface, arg), (const unsigned int arg), (arg))
    HKS_PARSE_ACTIONS(ON_VOID, ON_BOOL, ON_UINT, ON_NUMBER, ON_STRING, ON_BOOL_UINT, ON_UINT64_TID, ON_UNARY, ON_BINARY)
    HKS_PARSE_STRUCT_ACTIONS(ON_VOID, ON_STRING, ON_STRING_STRING)
#undef ON_ACTION
#undef ON_VOID
#undef ON_BOOL
#undef ON_UINT
#undef ON_NUMBER
#undef ON_STRING
#undef ON_STRING_STRING
#undef ON_BOOL_UINT
#undef ON_UINT64_TID
#undef ON_UNARY
#undef ON_BINARY

    virtual hkbInternal::hks::Method * getCompiledFunction();
    virtual hkbInternal::hks::CompilerStateInterface * setStateInterface(hkbInternal::hks::CompilerStateInterface *);
protected:
    void popUnmatchedStatement();
    int onIncomingAction(hkbInternal::hks::Preprocessor::Action);
    hkbInternal::lua_State * m_state;  // 0x8
    hkbInternal::hks::CompilerStateInterface * m_stateInterface;  // 0x10
    hkbInternal::hks::CompilerParseAcceptor * m_nextAcceptor;  // 0x18
    hkbInternal::hks::Preprocessor::PreprocessorStateProxy m_stateProxy;  // 0x20
    hkbInternal::hks::InternString ** m_stripNames;  // 0x48
    unsigned __int64 m_stripNamesSize;  // 0x50
    hkbInternal::hks::Preprocessor::Action * m_currentlyDispatchingAction;  // 0x58
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Preprocessor::Statement, 4, 1> m_statements;  // 0x60
};

}  // namespace hks

}  // namespace hkbInternal
