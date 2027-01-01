#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparser.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace hks { class CodeGenerator; class CompilerStateInterface; class InternString; struct HashTable; }}

namespace hkbInternal {

namespace hks {

class CodeGenerator : public hkbInternal::hks::CompilerParseAcceptor, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum {
    friend class GarbageCollector;
public:
    enum ExpressionKind {
        VVOID,
        VNIL,
        VTRUE,
        VFALSE,
        VK,
        VKNUM,
        VLOCAL,
        VUPVAL,
        VGLOBAL,
        VSLOT,
        VINDEXED,
        VJMP,
        VRELOCABLE,
        VNONRELOC,
        VCALL,
        VVARARG,
        VINTRINSIC,
    };
    enum StructChainResult {
        SLOT_FOUND,
        SLOT_RUNTIME,
        SLOT_UNREACHABLE,
    };
    enum StructAssignmentType {
        STRUCT_ASSIGN_NIL,
        STRUCT_ASSIGN_NOTP,
        STRUCT_ASSIGN_GEN,
        STRUCT_ASSIGN_RUNTIME,
        STRUCT_ASSIGN_BACKING,
    };
    enum IntrinsicType {
        HKS_NO_INTRINSIC,
        HKS_INTRINSIC_INDEX,
        HKS_INTRINSIC_INDEX_LITERAL,
        HKS_INTRINSIC_NEWINDEX,
        HKS_INTRINSIC_NEWINDEX_LITERAL,
        HKS_INTRINSIC_SELF,
        HKS_INTRINSIC_SELF_LITERAL,
        HKS_INTRINSIC_SELF_PLACEHOLDER,
    };
    class StructResolutionChain {
    public:
        struct Entry {

            Entry(const hkbInternal::hks::StructProto *proto, const hkbInternal::hks::StructSlot *slot, int isAbortOnNil)
                : m_proto(proto), m_slot(slot), m_isAbortOnNil(isAbortOnNil) {}

            int operator==(const hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry &) const;
            const hkbInternal::hks::StructProto * m_proto;  // 0x0
            const hkbInternal::hks::StructSlot * m_slot;  // 0x8
            int m_isAbortOnNil;  // 0x10
        };
        typedef hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15> Chain;
        StructResolutionChain() : m_isConsistentTypes(1), m_resultType(hkbInternal::TNONE), m_resultProto(0) {}
        int m_isConsistentTypes;  // 0x0
        hkbInternal::HksObjectType m_resultType;  // 0x4
        const hkbInternal::hks::StructProto * m_resultProto;  // 0x8
        hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15> m_chain;  // 0x10
    };
    class ExpDescription {
    public:
        ExpDescription() {}

        ExpDescription(ExpressionKind kind) : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(hkbInternal::TNONE), m_inferredProto(0) {
            switch (kind) {
            case VTRUE:
            case VFALSE:
                m_inferredType = hkbInternal::TBOOLEAN;
                break;
            case VNIL:
                m_inferredType = hkbInternal::TNIL;
                break;
            default:
                break;
            }
            setInfo(0);
        }

        ExpDescription(ExpressionKind kind, int info)
            : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(hkbInternal::TNONE), m_inferredProto(0) {
            switch (kind) {
            case VVOID:
            case VGLOBAL:
            case VNONRELOC:
            case VCALL:
            case VVARARG:
            case VINTRINSIC:
                m_inferredType = hkbInternal::TNONE;
                break;
            default:
                break;
            }
            setInfo(info);
        }

        ExpDescription(ExpressionKind, unsigned int, unsigned int, unsigned int);

        ExpDescription(ExpressionKind kind, int info, hkbInternal::HksObjectType type, const hkbInternal::hks::StructProto * proto)
            : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(hkbInternal::TNONE), m_inferredProto(0) {
            switch (kind) {
            case VK:
                m_inferredType = type;
                break;
            case VLOCAL:
            case VGLOBAL:
                m_inferredType = type;
                m_inferredProto = proto;
                break;
            case VRELOCABLE:
                m_inferredType = type;
                m_inferredProto = proto;
                break;
            default:
                break;
            }
            setInfo(info);
        }

        ExpDescription(float value) : m_kind(VKNUM), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(hkbInternal::TNUMBER), m_inferredProto(0) {
            setNumericValue(value);
        }

        int getInfo() const { return m_data.d.m_info; }
        int getAux() const { return m_data.d.m_aux; }
        float getNumericValue() const { return m_data.m_numericValue; }
        void setInfo(int info) { m_data.d.m_info = info; }
        void setInfoABC(unsigned int, unsigned int, unsigned int);
        void setAux(int aiValue) { m_data.d.m_aux = aiValue; }
        void setNumericValue(float afValue) { m_data.m_numericValue = afValue; }
        void setProto(const hkbInternal::hks::StructProto *apStructProto) { m_data.d.m_proto = apStructProto; }
        const hkbInternal::hks::StructProto * getProto() const { return m_data.d.m_proto; }
        void setStructIndex(hkbInternal::HksObject &arHksObject) { m_data.d.m_structIndex = arHksObject; }
        hkbInternal::HksObject getStructIndex() const { return m_data.d.m_structIndex; }
        hkbInternal::hks::CodeGenerator::ExpressionKind m_kind;  // 0x0
        union {
            struct {
                int m_info;
                int m_aux;
                const hkbInternal::hks::StructProto * m_proto;
                hkbInternal::HksObject m_structIndex;
                hkbInternal::hks::CodeGenerator::IntrinsicType m_intrinsicType;
                unsigned int m_a;
                unsigned int m_b;
                unsigned int m_c;
            } d;
            float m_numericValue;
        } m_data;
        int m_trueExitsJumpList;  // 0x38
        int m_falseExitsJumpList;  // 0x3c
        hkbInternal::hks::HksStaticVector<unsigned char, 16> m_structLookupChain;  // 0x40
        hkbInternal::HksObjectType m_inferredType;  // 0x60
        const hkbInternal::hks::StructProto * m_inferredProto;  // 0x68
    };
    class ConstructorState {
    public:

        ConstructorState(hkbInternal::hks::CodeGenerator::ExpDescription *tableExp, unsigned int newtableInstruction)
            : m_lastListItem(VVOID, 0), m_tableExp(tableExp), m_recordSize(0), m_arraySize(0), m_pendingArrayStores(0), m_newtableInstruction(newtableInstruction),
              m_structProto(0) {}

        hkbInternal::hks::CodeGenerator::ExpDescription m_lastListItem;  // 0x0
        hkbInternal::hks::CodeGenerator::ExpDescription * m_tableExp;  // 0x70
        unsigned int m_recordSize;  // 0x78
        unsigned int m_arraySize;  // 0x7c
        unsigned int m_pendingArrayStores;  // 0x80
        unsigned int m_recordStartRegisters;  // 0x84
        unsigned int m_recordKeyRegister;  // 0x88
        hkbInternal::hks::CodeGenerator::ExpDescription m_recordKey;  // 0x90
        unsigned int m_newtableInstruction;  // 0x100
        const hkbInternal::hks::StructProto * m_structProto;  // 0x108
    };
    class BlockState {
    public:

        BlockState(int isBreakable, unsigned short numActVars)
            : m_breakList(-1), m_hasUpvals(0), m_isBreakable(isBreakable), m_numActVars(numActVars) {}

        int m_breakList;  // 0x0
        int m_hasUpvals;  // 0x4
        int m_isBreakable;  // 0x8
        unsigned short m_numActVars;  // 0xc
    };
    class UpvalueDescription {
    public:

        UpvalueDescription(hkbInternal::hks::InternString *name, int isLocal, unsigned int index)
            : m_name(name), m_index(index), m_isLocal(isLocal) {}

        hkbInternal::hks::InternString * m_name;  // 0x0
        unsigned int m_index;  // 0x8
        int m_isLocal;  // 0xc
    };
    class LoopState {
    public:
        enum LoopKind {
            FOR,
            WHILE,
            REPEAT,
            IF,
        };
        LoopState(hkbInternal::hks::CodeGenerator::LoopState::LoopKind kind) : m_kind(kind), m_conditionalFalseJump(-1) {}
        hkbInternal::hks::CodeGenerator::LoopState::LoopKind m_kind;  // 0x0
        union {
            struct {
                unsigned int m_firstLine;
                unsigned int m_prepInstructionPC;
                unsigned short m_firstRegister;
                unsigned short m_numVars;
                int m_isNumeric;
            } m_fordata;
            struct {
                unsigned int m_firstLine;
                unsigned int m_whileInitLabel;
            } m_whiledata;
            struct {
                int m_repeatInitLabel;
            } m_repeatdata;
            struct {
                int m_ifEscapeList;
                int m_ifFlist;
            } m_ifdata;
        };
        int m_conditionalFalseJump;  // 0x14
    };
    struct NamePart {
        enum Type {
            NAME,
            FIELD,
            SELF,
        };

        NamePart(hkbInternal::hks::InternString *name, const hkbInternal::hks::CodeGenerator::NamePart::Type type)
            : m_name(name), m_type(type) {}

    private:
        void operator=(hkbInternal::hks::CodeGenerator::NamePart &);
    public:
        hkbInternal::hks::InternString * m_name;  // 0x0
        const hkbInternal::hks::CodeGenerator::NamePart::Type m_type;  // 0x8
    };
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            TypeInfo(hkbInternal::HksObjectType type) : m_type(type), m_proto(0), m_isStaticType(1) {}
            TypeInfo(const hkbInternal::hks::StructProto *proto) : m_type(hkbInternal::TSTRUCT), m_proto(proto), m_isStaticType(1) {}
            TypeInfo() : m_type(hkbInternal::TNONE), m_proto(0), m_isStaticType(0) {}
            hkbInternal::HksObjectType m_type;  // 0x0
            const hkbInternal::hks::StructProto * m_proto;  // 0x8
            int m_isStaticType;  // 0x10
        };
        class ExpListEntry {
        public:
            typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> TypeMap;
            ExpListEntry(hkbInternal::lua_State * state) : m_listTyping(state), m_hasTypeConstraints(0), m_typeConstraints(state) {}
            void reset();
            hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> m_listTyping;  // 0x0
            int m_hasTypeConstraints;  // 0xa8
            hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> m_typeConstraints;  // 0xb0
        };
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2> LocalBlocks;
        typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2> ChildMethods;
        typedef hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2> LocalVars;
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2> Upvalues;
        typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2> LocalVarsTyping;
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2> ExpresionLHSs;
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2> ExpressionStack;
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2> LoopStack;
        typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2> ExpListStack;
        typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> AssignmentLHSTypes;
        unsigned int resolveUpvalue(hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::ExpDescription &);
        hkbInternal::hks::CodeGenerator::ExpressionKind resolveVariable(hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::ExpDescription &, int);
        int findLocalVar(hkbInternal::hks::InternString *);
        FunctionGenerationState(hkbInternal::lua_State *, hkbInternal::hks::CodeGenerator *, hkbInternal::hks::InternString *);
        ~FunctionGenerationState();
        void pushConstantsHash();
        void popConstantsHash();
        hkbInternal::lua_State * m_state;  // 0x0
        hkbInternal::hks::Method * m_method;  // 0x8
        hkbInternal::hks::HashTable * m_constantsHash;  // 0x10
        hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2> m_constants;  // 0x18
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2> m_localBlocks;  // 0x260
        hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2> m_instructions;  // 0x3a8
        hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2> m_debugLineNumbers;  // 0x7f0
        hkbInternal::hks::InternString * m_name;  // 0xc38
        int m_listJpc;  // 0xc40
        unsigned int m_firstFreeReg;  // 0xc44
        unsigned int m_maxStackSize;  // 0xc48
        hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2> m_childMethods;  // 0xc50
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Method::LocalInfo, 16, 2> m_localVarsDebugInfo;  // 0xcd8
        hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2> m_localVars;  // 0xe20
        unsigned int m_numActiveLocals;  // 0xe88
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2> m_upvalues;  // 0xe90
        unsigned char m_flags;  // 0xf58
        unsigned int m_lineDefined;  // 0xf5c
        unsigned int m_numParams;  // 0xf60
        unsigned int m_lastLineDefined;  // 0xf64
        unsigned int m_forIteratorsCount;  // 0xf68
        int m_lastJumpTarget;  // 0xf6c
        hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2> m_localVarsTyping;  // 0xf70
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2> m_assignLHS;  // 0x1138
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2> m_expressionStack;  // 0x1340
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2> m_loopStack;  // 0x1708
        unsigned int m_localsLHSCount;  // 0x17b0
        hkbInternal::hks::CodeGenerator * m_owner;  // 0x17b8
        hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2> m_expListStack;  // 0x17c0
        hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> m_assignmentLHSTypes;  // 0x1d68
    };
    typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2> TableConstructors;
    typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2> FunctionNameStack;
    typedef hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4> FunctionStack;
    typedef hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator FunctionStackIterator;
private:
    void operator=(const hkbInternal::hks::CodeGenerator &);
public:
    CodeGenerator(hkbInternal::lua_State *, hkbInternal::hks::CompilerStateInterface *, const hkbInternal::HksCompilerSettings &);
    virtual ~CodeGenerator();
    void markMethods(void (*)(hkbInternal::lua_State *, hkbInternal::hks::Method *));
    virtual hkbInternal::hks::CompilerStateInterface *setStateInterface(hkbInternal::hks::CompilerStateInterface *apCompilerStateInterface) {
        hkbInternal::hks::CompilerStateInterface *pStateInterface = m_stateInterface;
        m_stateInterface = apCompilerStateInterface;
        return pStateInterface;
    }
    virtual hkbInternal::hks::Method * getCompiledFunction() { return m_parseResult; }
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
    virtual void onFunctionNameParsed();
    virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString *);
    virtual void onFunctionArglistStart();
    virtual void onFunctionArglistEnd();
    virtual void onFunctionParam(hkbInternal::hks::InternString *);
    virtual void onFunctionParamVararg();
    virtual void onFunctionArglistEmpty();
    virtual void onFunctionBodyStart();
    virtual void onFunctionBodyEnd();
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
    virtual void onFunctionCall();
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
    virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onForListIteratorTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onFunctionParamTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onLocalDefinedTyped(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onDefstruct(hkbInternal::hks::InternString *);
    virtual void onDefstructBacktable();
    virtual void onDefstructMetaslot(hkbInternal::hks::InternString *);
    virtual void onDefstructDefSlot(hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    virtual void onDefstructEnd();
    virtual void onMkStructStart(hkbInternal::hks::InternString *);
    virtual void onMkStructEnd();
protected:
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2> & getLHS() const {
        return getTopFun().m_assignLHS;
    }
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2> & getLoopStack() const {
        return getTopFun().m_loopStack;
    }
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2> & getExpStack() const;
    hkbInternal::hks::CodeGenerator::FunctionGenerationState & getTopFun() const;
    hkbInternal::hks::CodeGenerator::BlockState & getTopBlock() const;
    unsigned int & getTopFunInst(const unsigned int) const;
    hkbInternal::hks::CodeGenerator::ExpDescription & getTopExp() const;
    void enterBlock(const int);
    void removeBlockVars(unsigned int);
    void leaveBlock();
    unsigned int appendCodeABC(hkbInternal::hks::Opcode, int, int, int);
    unsigned int appendCodeABx(hkbInternal::hks::Opcode, int, unsigned int);
    unsigned int appendCodeLiteral(unsigned int);
    unsigned int appendCodeAsBx(hkbInternal::hks::Opcode, int, int);
    void appendCodeNIL(unsigned int, unsigned int);
    void appendReturn(unsigned int, unsigned int);
    unsigned int appendCode(unsigned int, unsigned int);
    void checkCondition(const int, const char *);
    hkbInternal::hks::CodeGenerator::StructChainResult resolveStructRead(const hkbInternal::hks::StructProto *, hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::StructResolutionChain &, int);
    hkbInternal::hks::CodeGenerator::StructAssignmentType checkSlotAssign(hkbInternal::hks::InternString *, const hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::StructResolutionChain &);
    void checkConstructorListAssign(const hkbInternal::hks::StructProto *);
    hkbInternal::hks::CodeGenerator::StructAssignmentType checkStructSlotConstruct(const hkbInternal::hks::StructProto *, const hkbInternal::hks::CodeGenerator::ExpDescription &, const hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::StructResolutionChain &);
    void checkConstructorSlotAssign(const hkbInternal::hks::StructProto *, hkbInternal::hks::InternString *);
    int checkTypedAssign(hkbInternal::HksObjectType, const hkbInternal::hks::StructProto *, const hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitExpressionListEntryTyping(const hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitTypeCheck(const hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo &, unsigned int);
    void resolveTypeDecoration(hkbInternal::hks::InternString *, hkbInternal::HksObjectType &, const hkbInternal::hks::StructProto *&);
    void signalSlotUnreadable(const hkbInternal::hks::StructProto *, hkbInternal::hks::InternString *);
    void checkStructTableIndex(const hkbInternal::hks::StructProto *);
    hkbInternal::hks::CodeGenerator::StructChainResult resolveStructWrite(const hkbInternal::hks::StructProto *, hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::StructResolutionChain &);
    unsigned int resolveConstantNil();
    unsigned int resolveConstantBool(int);
    unsigned int resolveConstant(const hkbInternal::HksObject *);
    unsigned int resolveConstant(hkbInternal::hks::InternString *);
    unsigned int resolveConstant(const float);
    unsigned int resolveMemoSlot(unsigned int);
    void resolveVariable(hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::ExpDescription &);
    hkbInternal::hks::CodeGenerator::ExpressionKind resolveVariable(hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::ExpDescription &, int);
    void fixExpressionToNextRegister(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void flushList(unsigned int, unsigned int, int);
    int hasMultipleReturn(const hkbInternal::hks::CodeGenerator::ExpDescription &) const;
    void updateReturnCount(const hkbInternal::hks::CodeGenerator::ExpDescription &, int);
    void checkLimit(unsigned int, unsigned int, const char *);
    void signalLimitExceeded(unsigned int, const char *);
    void initConstantString(hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::InternString *);
    void resolveExpressionToValue(hkbInternal::hks::CodeGenerator::ExpDescription &);
    unsigned int transformExpressionToRK(hkbInternal::hks::CodeGenerator::ExpDescription &);
    unsigned int internLocalVariable(hkbInternal::hks::InternString *);
    void updateBlockVars(unsigned int);
    void createLocalVariable(hkbInternal::hks::InternString *, const unsigned int, hkbInternal::HksObjectType, const hkbInternal::hks::StructProto *);
    void createLocalVariable(const char *, const unsigned int, hkbInternal::HksObjectType, const hkbInternal::hks::StructProto *);
    unsigned int growStack(unsigned int);
    void transformJumpyToRegister(hkbInternal::hks::CodeGenerator::ExpDescription &, unsigned int);
    void closeFunction();
    unsigned int fixExpressionToAnyRegister(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void transformToRegister(hkbInternal::hks::CodeGenerator::ExpDescription &, unsigned int);
    void transformToRegister(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void transformToAnyRegister(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void freeTempRegister(unsigned int);
    void freeExpressionTemporary(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void setOneReturn(hkbInternal::hks::CodeGenerator::ExpDescription &);
    unsigned int checkStackGrownBy(unsigned int);
    void emitPrefixCode(unsigned int);
    void emitInfixCode(unsigned int, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitPostfixCode(unsigned int, hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    int isNumeralExpression(const hkbInternal::hks::CodeGenerator::ExpDescription &) const;
    void emitLogicalNot(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitBooleanCode(hkbInternal::hks::Opcode, int, hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    unsigned int emitBooleanJmp(hkbInternal::hks::Opcode, int, unsigned int, int);
    unsigned int appendCodeJump();
    void emithArithmethics(hkbInternal::hks::Opcode, hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    int constantFold(hkbInternal::hks::Opcode, hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void setLastInstructionLine(unsigned int);
    void initConstantStringExpression(hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::InternString *);
    void applySelf(hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void indexExpression(hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void fixAssignmentConflicts();
    void fixReturnCount(hkbInternal::hks::CodeGenerator::ExpDescription &, unsigned int);
    int fixExpressionForAssignment(unsigned int, unsigned int);
    void storeVariable(hkbInternal::hks::CodeGenerator::ExpDescription &, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void generateField(hkbInternal::hks::InternString *, hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitGoIfTrue(hkbInternal::hks::CodeGenerator::ExpDescription &);
    void emitGoIfFalse(hkbInternal::hks::CodeGenerator::ExpDescription &);
    int emitJumpOnCondition(hkbInternal::hks::CodeGenerator::ExpDescription &, int);
    void concatJumpLists(int &, int);
    void setJumpTarget(unsigned int, int);
    int emitCurrentLabel();
    int isTestOpcode(const hkbInternal::hks::Opcode) const;
    unsigned int * getJumpControlInstruction(unsigned int);
    void invertJump(hkbInternal::hks::CodeGenerator::ExpDescription &);
    int getJumpTarget(unsigned int);
    int patchTestsetToRegister(unsigned int, unsigned int);
    void removeTestValues(int);
    int hasJumps(const hkbInternal::hks::CodeGenerator::ExpDescription &) const;
    void patchJumpList(int, int);
    void patchJumpsToHere(int);
    int checkNeedsValue(int);
    unsigned int emitLabelledLoadbool(unsigned int, int, int);
    void patchJumpListAux(int, int, unsigned int, int);
    void dischargeCurrentJumps();
    int int2fb(unsigned int) const;
    void signalError(const char *, hkbInternal::hks::InternString *, hkbInternal::HksObjectType);
    void signalError(const char *, hkbInternal::hks::InternString *, hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    void signalError(const char *, hkbInternal::hks::InternString *, hkbInternal::hks::InternString *);
    void signalError(const char *, const char *);
    void signalError(const char *, hkbInternal::hks::InternString *);
    void signalError(const char *);
    hkbInternal::hks::InternString * buildFunctionName();
    hkbInternal::lua_State * const m_state;  // 0x10
    hkbInternal::hks::CodeGenerator * m_next;  // 0x18
    hkbInternal::hks::CompilerStateInterface * m_stateInterface;  // 0x20
    hkbInternal::HksCompilerSettings m_settings;  // 0x28
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2> m_tableConstructors;  // 0x50
    hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2> m_functionNameStack;  // 0x4d8
    hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4> m_fungenStack;  // 0x560
    int m_assignmentSkipStore;  // 0x7de8
    unsigned int m_assignmentNumExpressions;  // 0x7dec
    hkbInternal::hks::Method * m_parseResult;  // 0x7df0
    hkbInternal::hks::StructProto m_structProto;  // 0x7df8
    hkbInternal::hks::StructSlot m_dummySlots[223];  // 0x7e30
    const hkbInternal::hks::StructProto * m_mkStructProto;  // 0x9318
};

}  // namespace hks

}  // namespace hkbInternal
