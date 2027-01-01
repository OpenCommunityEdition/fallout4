#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"

namespace hkbInternal { struct HksCompilerSettings; struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerLexer; class CompilerStateInterface; class InternString; class Preprocessor; struct Method; }}

namespace hkbInternal {

namespace hks {

class Preprocessor : public hkbInternal::hks::CompilerParseAcceptor {
public:
    enum ActionType {
        E_onParseStart,
        E_onParseEnd,
        E_onEnterBlock,
        E_onLeaveBlock,
        E_onIfBranch,
        E_onIfThenStart,
        E_onIfThenEnd,
        E_onIfStart,
        E_onElseifStart,
        E_onElseStart,
        E_onElseEnd,
        E_onIfEnd,
        E_onWhileStart,
        E_onWhileEnd,
        E_onWhileConditionStart,
        E_onWhileConditionEnd,
        E_onWhileBodyStart,
        E_onWhileBodyEnd,
        E_onForStart,
        E_onForEnd,
        E_onForBody,
        E_onForBodyStart,
        E_onForBodyEnd,
        E_onForNumericStart,
        E_onForNumericEnd,
        E_onForNumericIterator,
        E_onForNumericInitValueStart,
        E_onForNumericInitValueEnd,
        E_onForNumericLimitValueStart,
        E_onForNumericLimitValueEnd,
        E_onForNumericStepValueStart,
        E_onForNumericStepValueEnd,
        E_onForNumericDefaultStep,
        E_onForListStart,
        E_onForListEnd,
        E_onForListIteratorsStart,
        E_onForListIteratorsEnd,
        E_onForListIterator,
        E_onForListIterSourceStart,
        E_onForListIterSourceEnd,
        E_onRepeatStart,
        E_onRepeatEnd,
        E_onRepeatBodyStart,
        E_onRepeatBodyEnd,
        E_onRepeatConditionalStart,
        E_onRepeatConditionalEnd,
        E_onFunctionStart,
        E_onFunctionEnd,
        E_onFunctionFirstName,
        E_onFunctionNameField,
        E_onFunctionNeedsSelf,
        E_onFunctionArglistStart,
        E_onFunctionArglistEnd,
        E_onFunctionParam,
        E_onFunctionParamVararg,
        E_onFunctionArglistEmpty,
        E_onFunctionBodyStart,
        E_onFunctionBodyEnd,
        E_onFunctionCall,
        E_onLocalFunctionStart,
        E_onLocalFunctionName,
        E_onLocalFunctionEnd,
        E_onLocalDefStart,
        E_onLocalDefEnd,
        E_onLocalDefined,
        E_onLocalDefAssignmentStart,
        E_onLocalDefAssignmentEnd,
        E_onLocalDefNoAssignment,
        E_onReturnEmpty,
        E_onReturnListStart,
        E_onReturnListEnd,
        E_onBreak,
        E_onPrefixSubExpressionStart,
        E_onPrefixSubExpressionEnd,
        E_onPrefixIdent,
        E_onFieldSeparator,
        E_onField,
        E_onIndexStart,
        E_onIndexEnd,
        E_onFunctionArgumentsStart,
        E_onFunctionArgumentsEnd,
        E_onFunctionArgumentsEmpty,
        E_onFunctionArgumentsTable,
        E_onFunctionArgumentsLiteral,
        E_onFunctionArgumentsListStart,
        E_onFunctionArgumentsListEnd,
        E_onFunctionBodystatStart,
        E_onFunctionBodystatEnd,
        E_onFunctionNameParsed,
        E_onConstructorStart,
        E_onConstructorEnd,
        E_onConstructorNextField,
        E_onConstructorListFieldStart,
        E_onConstructorListFieldEnd,
        E_onRecordFieldStart,
        E_onRecordFieldEnd,
        E_onRecordFieldIdent,
        E_onRecordFieldAssignment,
        E_onExpressionStart,
        E_onExpressionEnd,
        E_onExpressionNumber,
        E_onExpressionString,
        E_onExpressionIntLiteral,
        E_onExpressionNil,
        E_onExpressionTrue,
        E_onExpressionFalse,
        E_onExpressionDots,
        E_onExpressionListNext,
        E_onSingleExpressionStart,
        E_onSingleExpressionEnd,
        E_onSubexpressionStart,
        E_onUnaryOperatorStart,
        E_onUnaryOperatorEnd,
        E_onInfixOperatorStart,
        E_onInfixOperatorEnd,
        E_onSubexpressionEnd,
        E_onExpressionIndexStart,
        E_onExpressionIndexEnd,
        E_onPrimaryExpressionStart,
        E_onPrimaryExpressionEnd,
        E_onSelfCall,
        E_onAssignmentStart,
        E_onAssignmentEnd,
        E_onAssignmentNextStart,
        E_onAssignmentNextEnd,
        E_onAssignmentBodyStart,
        E_onAssignmentBodyEnd,
        E_onStatementStart,
        E_onStatementEnd,
        E_onSimpleStatementStart,
        E_onSimpleStatementEnd,
        E_onSimpleStatementFuncall,
        E_onConditionalStart,
        E_onConditionalEnd,
        E_onDefstruct,
        E_onDefstructBacktable,
        E_onDefstructMetaslot,
        E_onDefstructDefSlot,
        E_onDefstructEnd,
        E_onMkStructStart,
        E_onMkStructEnd,
        E_onForNumericIteratorTyped,
        E_onForListIteratorTyped,
        E_onFunctionParamTyped,
        E_onLocalDefinedTyped,
    };
    enum MatchStatus {
        NO_MATCH,
        MAYBE_MATCH,
        MATCH,
    };
    class PreprocessorStateProxy : public hkbInternal::hks::SimpleCompilerState {
    public:
        PreprocessorStateProxy(hkbInternal::lua_State *, hkbInternal::hks::CompilerStateInterface *);
        virtual void signalError(const char *);
        virtual void signalError(const char *, const hkbInternal::hks::CompilerToken &);
        virtual hkbInternal::hks::InternString * getSourceName();
        virtual void setLexer(hkbInternal::hks::CompilerLexer *);
        void setOwner(hkbInternal::hks::Preprocessor *);
        virtual unsigned int getCurrentLine();
        virtual unsigned int getLastLine();
        virtual void pushTokenText(const hkbInternal::hks::CompilerToken &);
        virtual hkbInternal::hks::CompilerToken & getCurrentToken();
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
    class StrippableAssertMatcher {
    public:
        enum State {
            STATE_START,
            STATE_FOUND_IDENT,
            STATE_MATCHED_PREFIX,
            STATE_NO_MATCH,
            STATE_MATCH,
        };
        StrippableAssertMatcher();
        hkbInternal::hks::Preprocessor::MatchStatus match(hkbInternal::hks::Preprocessor::Statement *, hkbInternal::hks::InternString **, unsigned __int64);
        static const hkbInternal::hks::Preprocessor::ActionType s_matchAssertPrefix[0];
        static const unsigned __int64 s_matchAssertPrefixLen;
        static const unsigned __int64 s_matchAssertIdentPosition;
        static const hkbInternal::hks::Preprocessor::ActionType s_matchAssertPostfix[0];
        static const unsigned __int64 s_matchAssertPostfixLen;
    private:
        hkbInternal::hks::Preprocessor::StrippableAssertMatcher::State m_state;  // 0x0
    };
    struct Statement {
        Statement(hkbInternal::lua_State *);
        hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2> m_buffer;  // 0x0
        unsigned __int64 m_skippedStatements;  // 0x648
        hkbInternal::hks::Preprocessor::StrippableAssertMatcher m_assertMatcher;  // 0x650
    };
    typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2> ActionBuffer;
    typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Preprocessor::Statement, 4, 1> StatementStack;
    Preprocessor(hkbInternal::lua_State *, hkbInternal::hks::CompilerParseAcceptor *, const hkbInternal::HksCompilerSettings *, hkbInternal::hks::CompilerStateInterface *);
    virtual ~Preprocessor();
    virtual void onParseStart();
    virtual void onParseEnd();
    virtual void onEnterBlock(const int);
    virtual void onLeaveBlock();
    virtual void onIfBranch();
    virtual void onIfThenStart();
    virtual void onIfThenEnd();
    virtual void onIfStart();
    virtual void onElseifStart();
    virtual void onElseStart();
    virtual void onElseEnd();
    virtual void onIfEnd();
    virtual void onWhileStart();
    virtual void onWhileEnd();
    virtual void onWhileConditionStart();
    virtual void onWhileConditionEnd();
    virtual void onWhileBodyStart();
    virtual void onWhileBodyEnd();
    virtual void onForStart();
    virtual void onForEnd();
    virtual void onForBody();
    virtual void onForBodyStart();
    virtual void onForBodyEnd();
    virtual void onForNumericStart(const unsigned int);
    virtual void onForNumericEnd();
    virtual void onForNumericIterator(hkbInternal::hks::InternString *);
    virtual void onForNumericInitValueStart();
    virtual void onForNumericInitValueEnd();
    virtual void onForNumericLimitValueStart();
    virtual void onForNumericLimitValueEnd();
    virtual void onForNumericStepValueStart();
    virtual void onForNumericStepValueEnd();
    virtual void onForNumericDefaultStep();
    virtual void onForListStart();
    virtual void onForListEnd();
    virtual void onForListIteratorsStart();
    virtual void onForListIteratorsEnd();
    virtual void onForListIterator(hkbInternal::hks::InternString *);
    virtual void onForListIterSourceStart();
    virtual void onForListIterSourceEnd(const unsigned int);
    virtual void onRepeatStart();
    virtual void onRepeatEnd();
    virtual void onRepeatBodyStart();
    virtual void onRepeatBodyEnd();
    virtual void onRepeatConditionalStart();
    virtual void onRepeatConditionalEnd();
    virtual void onFunctionStart();
    virtual void onFunctionEnd(const unsigned int);
    virtual void onFunctionFirstName(hkbInternal::hks::InternString *);
    virtual void onFunctionNameField(hkbInternal::hks::InternString *);
    virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString *);
    virtual void onFunctionArglistStart();
    virtual void onFunctionArglistEnd();
    virtual void onFunctionParam(hkbInternal::hks::InternString *);
    virtual void onFunctionParamVararg();
    virtual void onFunctionArglistEmpty();
    virtual void onFunctionBodyStart();
    virtual void onFunctionBodyEnd();
    virtual void onFunctionCall();
    virtual void onLocalFunctionStart();
    virtual void onLocalFunctionName(hkbInternal::hks::InternString *);
    virtual void onLocalFunctionEnd();
    virtual void onLocalDefStart();
    virtual void onLocalDefEnd();
    virtual void onLocalDefined(hkbInternal::hks::InternString *);
    virtual void onLocalDefAssignmentStart();
    virtual void onLocalDefAssignmentEnd(const unsigned int);
    virtual void onLocalDefNoAssignment();
    virtual void onReturnEmpty();
    virtual void onReturnListStart();
    virtual void onReturnListEnd(const unsigned int);
    virtual void onBreak();
    virtual void onPrefixSubExpressionStart();
    virtual void onPrefixSubExpressionEnd();
    virtual void onPrefixIdent(hkbInternal::hks::InternString *);
    virtual void onFieldSeparator();
    virtual void onField(hkbInternal::hks::InternString *);
    virtual void onIndexStart();
    virtual void onIndexEnd();
    virtual void onFunctionArgumentsStart();
    virtual void onFunctionArgumentsEnd(const unsigned int);
    virtual void onFunctionArgumentsEmpty();
    virtual void onFunctionArgumentsTable();
    virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString *);
    virtual void onFunctionArgumentsListStart();
    virtual void onFunctionArgumentsListEnd();
    virtual void onFunctionBodystatStart(const int, const unsigned int);
    virtual void onFunctionBodystatEnd();
    virtual void onFunctionNameParsed();
    virtual void onConstructorStart();
    virtual void onConstructorEnd();
    virtual void onConstructorNextField();
    virtual void onConstructorListFieldStart();
    virtual void onConstructorListFieldEnd();
    virtual void onRecordFieldStart();
    virtual void onRecordFieldEnd();
    virtual void onRecordFieldIdent(hkbInternal::hks::InternString *);
    virtual void onRecordFieldAssignment();
    virtual void onExpressionStart();
    virtual void onExpressionEnd();
    virtual void onExpressionNumber(const float);
    virtual void onExpressionString(hkbInternal::hks::InternString *);
    virtual void onExpressionIntLiteral(const unsigned __int64, const int);
    virtual void onExpressionNil();
    virtual void onExpressionTrue();
    virtual void onExpressionFalse();
    virtual void onExpressionDots();
    virtual void onExpressionListNext();
    virtual void onSingleExpressionStart();
    virtual void onSingleExpressionEnd();
    virtual void onSubexpressionStart();
    virtual void onUnaryOperatorStart(const unsigned int);
    virtual void onUnaryOperatorEnd(const unsigned int);
    virtual void onInfixOperatorStart(const unsigned int);
    virtual void onInfixOperatorEnd(const unsigned int);
    virtual void onSubexpressionEnd();
    virtual void onExpressionIndexStart();
    virtual void onExpressionIndexEnd();
    virtual void onPrimaryExpressionStart();
    virtual void onPrimaryExpressionEnd();
    virtual void onSelfCall(hkbInternal::hks::InternString *);
    virtual void onAssignmentStart(const unsigned int);
    virtual void onAssignmentEnd(const unsigned int);
    virtual void onAssignmentNextStart();
    virtual void onAssignmentNextEnd();
    virtual void onAssignmentBodyStart();
    virtual void onAssignmentBodyEnd(const unsigned int);
    virtual void onStatementStart();
    virtual void onStatementEnd();
    virtual void onSimpleStatementStart();
    virtual void onSimpleStatementEnd();
    virtual void onSimpleStatementFuncall();
    virtual void onConditionalStart();
    virtual void onConditionalEnd();
    virtual void onDefstruct(hkbInternal::hks::InternString *);
    virtual void onDefstructBacktable();
    virtual void onDefstructMetaslot(hkbInternal::hks::InternString *);
    virtual void onDefstructDefSlot(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onDefstructEnd();
    virtual void onMkStructStart(hkbInternal::hks::InternString *);
    virtual void onMkStructEnd();
    virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onForListIteratorTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onFunctionParamTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onLocalDefinedTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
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
