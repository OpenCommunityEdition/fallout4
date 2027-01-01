#pragma once
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_bitset.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class CallFrame; class CheckResult; class Multiname; class PropRef; class SlotIndex; class SlotInfo; class Tracer; class Traits; class VM; class VMAbcFile; class Value; struct MethodInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class File; class MbiInd; class MethodInfo; class Multiname; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Catch; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace TR { class Block; class MnReader; class StackReader; class State; struct ReadArgs; struct ReadArgsMn; struct ReadArgsMnObject; struct ReadArgsObject; struct ReadArgsObjectValue; struct ReadMn; struct ReadMnCt; struct ReadMnCtValue; struct ReadMnObject; struct ReadObject; struct ReadValue; struct ReadValueMn; struct ReadValueMnObject; struct ReadValueObject; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace TR {

enum MergeSet {
    msOpStack,
    msScopeStack,
    msRegisterFile,
};

class Block : public Scaleform::NewOverrideBase<341>, public Scaleform::ListNode<Scaleform::GFx::AS3::TR::Block> {
public:
    enum ETypeOffset {
        tDeadOffset,
        tExcTryOffset,
        tExcCatchOffset,
        tExcFinallyOffset,
        tLoopBodyOffset,
        tLoopConditionOffset,
        tSwitchCaseOffset,
    };
    enum EType {
        tUnknown,
        tDead,
        tExcTry,
        tExcCatch = 4,
        tExcFinally = 8,
        tLoopBody = 16,
        tLoopCondition = 32,
        tSwitchCase = 64,
    };
    Block(Scaleform::GFx::AS3::TR::State &, unsigned __int64, Scaleform::GFx::AS3::TR::Block::EType);
    Block(unsigned __int64);
    ~Block();
    void SetType(Scaleform::GFx::AS3::TR::Block::EType type) { Type |= type; }
    bool IsInitializedBlock() const { return IsInitialized != 0; }
    bool IsCatchBlock() const { return (Type >> 2) & 1; }
    void SetCatchBlock() {
        Type |= 4;
        CurOpStackSize = 1;
    }
    bool IsTryBlock() const;
    void SetTryBlock() { Type |= 2; }
    bool IsExcTryBlock() const;
    bool IsExcCatchBlock() const;
    bool IsExcFinallyBlock() const;
    bool IsSwitchCaseBlock() const;
    bool IsLoopBodyBlock() const;
    bool IsLoopConditionBlock() const;
    bool IsDeadBlock() const { return Type & 1; }
    void SetDeadBlock(bool);
    unsigned __int64 GetFrom() const { return From; }
    Scaleform::GFx::AS3::TR::State & GetState() const { return *State; }
    Scaleform::GFx::AS3::TR::State * GetStatePtr() const { return State; }
private:
    void SetInitialized(bool value) { IsInitialized = value; }
    Scaleform::GFx::AS3::TR::Block * GetThis();
    unsigned long IsInitialized : 1;  // 0x10
    unsigned long Type;  // 0x14
    Scaleform::GFx::AS3::TR::State * State;  // 0x18
    unsigned __int64 From;  // 0x20
    unsigned __int64 CurOpStackSize;  // 0x28
};

class State : public Scaleform::NewOverrideBase<2> {
public:
    enum ScopeType {
        stScopeStack,
        stStoredScope,
        stGlobalObject,
    };
    State(Scaleform::GFx::AS3::Tracer &, unsigned __int64);
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetRegisters();
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetRegisters() const;
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetOpStack() { return OpStack; }
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetOpStack() const;
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetScopeStack() { return ScopeStack; }
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetScopeStack() const { return ScopeStack; }
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetValueArray(Scaleform::GFx::AS3::TR::MergeSet) const;
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetValueArray(Scaleform::GFx::AS3::TR::MergeSet);
    const Scaleform::GFx::AS3::Value & GetOpValue(unsigned __int64 ind) const { return OpStack[ind]; }
    Scaleform::GFx::AS3::Value & BackOpValue() { return OpStack.Back(); }
    const Scaleform::GFx::AS3::Value & BackOpValue() const;
    Scaleform::GFx::AS3::Value & BackOp2ndValue() { return OpStack.GetDataPtr()[OpStack.GetSize() - 2]; }
    const Scaleform::GFx::AS3::Value & BackOp2ndValue() const;
    void SetBackOpValue(const Scaleform::GFx::AS3::Value &);
    void SetBackOp2ndValue(const Scaleform::GFx::AS3::Value &);
    void SetBackOpValueUnsafe(const Scaleform::GFx::AS3::Value & v) { OpStack.Back().AssignUnsafe(v); }
    void SetBackOp2ndValueUnsafe(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value PopOpValue() { return OpStack.Pop(); }
    void PopOp(unsigned __int64 num) { OpStack.Resize(OpStack.GetSize() - num); }
    void PushOp(Scaleform::GFx::AS3::ClassTraits::Traits & tr, Scaleform::GFx::AS3::Value::TraceNullType type) {
        OpStack.PushBack(Value(tr, type));
    }

    void PushOp(Scaleform::GFx::AS3::InstanceTraits::Traits & tr, Scaleform::GFx::AS3::Value::TraceNullType type) {
        OpStack.PushBack(Value(tr, type));
    }

    void PushOp(const Scaleform::GFx::AS3::Value & v) { OpStack.PushBack(v); }
    void ConvertOpTo(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Value::TraceNullType);
    void SwapOp();
    const Scaleform::GFx::AS3::Value & GetScopeValue(unsigned __int64 ind) { return ScopeStack[ind]; }
    void PopScope(unsigned __int64 num) { ScopeStack.Resize(ScopeStack.GetSize() - num); }
    void PushScope(const Scaleform::GFx::AS3::Value & v) { ScopeStack.PushBack(v); }
    bool RegisterIsAlive(Scaleform::GFx::AS3::AbsoluteIndex) const;
    void SetRegister(Scaleform::GFx::AS3::AbsoluteIndex reg, const Scaleform::GFx::AS3::Value & v) {
        Registers[reg.Get()].Assign(v);
        RegistersAlive.Set(unsigned(reg.Get()));
    }

    const Scaleform::GFx::AS3::Value & GetRegister(Scaleform::GFx::AS3::AbsoluteIndex reg) const { return Registers[reg.Get()]; }
    Scaleform::GFx::AS3::Value & GetRegister(Scaleform::GFx::AS3::AbsoluteIndex reg) { return Registers[reg.Get()]; }
    void ConvertRegisterTo(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Value::TraceNullType);
    const Scaleform::GFx::AS3::Value & GetThis() const;
    Scaleform::GFx::AS3::Tracer & GetTracer() const { return *pTracer; }
    unsigned __int64 GetCP() const;
    bool NeedToDiscardResult() const;
    void exec_throw(unsigned __int64);
    void exec_dxns(unsigned long);
    void exec_dxnslate();
    void exec_pushwith();
    void exec_popscope();
    void exec_nextname();
    void exec_hasnext();
    void exec_pushundefined();
    void exec_nextvalue();
    void exec_pushbyte(long);
    void exec_pushshort(long);
    void exec_pop();
    void exec_dup();
    void exec_swap(bool);
    void exec_pushstring(long);
    void exec_pushint(long);
    void exec_pushuint(long);
    void exec_pushdouble(long);
    void exec_pushscope();
    void exec_pushnamespace(unsigned long);
    void exec_hasnext2(unsigned long, unsigned long);
    void exec_li8();
    void exec_li16();
    void exec_li32();
    void exec_lf32();
    void exec_lf64();
    void exec_si8();
    void exec_si16();
    void exec_si32();
    void exec_sf32();
    void exec_sf64();
    void exec_newfunction(unsigned long);
    void exec_call(unsigned long);
    void exec_construct(unsigned long);
    void exec_constructsuper(unsigned long);
    void exec_sxi1();
    void exec_sxi8();
    void exec_sxi16();
    void exec_applytype(unsigned long);
    void exec_newobject(unsigned long);
    void exec_newarray(unsigned long);
    void exec_newactivation();
    void exec_newclass(unsigned long);
    void exec_getdescendants(unsigned long);
    void exec_newcatch(unsigned long);
    void exec_findpropstrict(unsigned long);
    void exec_findproperty(unsigned long);
    void exec_getlex(unsigned long);
    void exec_getabsobject(Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    void exec_getlocal(unsigned long);
    void exec_setlocal(unsigned long);
    void exec_getglobalscope(bool initial);

    void exec_getscopeobject(unsigned long);
    void exec_deleteproperty(unsigned long);
    void exec_getslot(unsigned long, bool);
    void exec_setslot(unsigned long, bool);
    void exec_getglobalslot(unsigned long);
    void exec_setglobalslot(unsigned long);
    void exec_esc_xelem();
    void exec_esc_xattr();
    void exec_convert_i();
    void exec_convert_reg_i(unsigned long);
    void exec_convert_u();
    void exec_convert_reg_u(unsigned long);
    void exec_convert_d();
    void exec_convert_reg_d(unsigned long);
    void exec_convert_b();
    void exec_convert_o();
    void exec_checkfilter();
    void exec_coerce_s();
    void exec_astype(unsigned long);
    void exec_inclocal(unsigned long);
    void exec_declocal(unsigned long);
    void exec_not();
    void exec_negate();
    void exec_increment_i();
    void exec_decrement_i();
    void exec_negate_i();
    void exec_add_d();
    void exec_add_i();
    void exec_subtract();
    void exec_subtract_i();
    void exec_multiply();
    void exec_multiply_i();
    void exec_divide();
    void exec_1OpSInt();
    void exec_1OpNumber();
    void exec_1OpString();
    void exec_2OpNumber();
    void exec_2OpSInt();
    void exec_2OpUInt();
    void exec_2OpBoolean();
    void exec_istype(unsigned long);
    void exec_inclocal_i(unsigned long);
    void exec_declocal_i(unsigned long);
    void exec_getlocal0();
    void exec_getlocal1();
    void exec_getlocal2();
    void exec_getlocal3();
    void exec_setlocal0();
    void exec_setlocal1();
    void exec_setlocal2();
    void exec_setlocal3();
    void exec_if(unsigned __int64 &, const Scaleform::GFx::AS3::Abc::Code::OpCode);
    void exec_if_boolean(unsigned __int64 &, const Scaleform::GFx::AS3::Abc::Code::OpCode);
    void exec_jump(unsigned __int64 &);
    void exec_switch(unsigned __int64 &);
    void exec_opcode(const Scaleform::GFx::AS3::Abc::Code::OpCode, unsigned __int64 &);
private:
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetObjectType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetClassType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetFunctionType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetArrayType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetStringType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNumberType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetSIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetUIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetBooleanType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNamespaceType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorSIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorUIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorNumberType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorStringType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetXMLListType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNullType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVoidType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetFunctType(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::Value::TraceNullType CanBeNull(const Scaleform::GFx::AS3::InstanceTraits::Traits & tr) const;

    Scaleform::GFx::AS3::Value::TraceNullType CanBeNull(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::CheckResult GetPropertyType(const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::SlotInfo &, Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    Scaleform::GFx::AS3::VM & GetVM() const;
    void PushNewOpCodeArg0(unsigned long) const;
    void PushNewOpCodeArgNumber0(double) const;
    const Scaleform::GFx::AS3::Traits * GetValueTraits(const Scaleform::GFx::AS3::Value &) const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetSavedScope() const;

    void FindProp(Scaleform::GFx::AS3::PropRef &, const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::TR::State::ScopeType &, unsigned __int64 &);
    void RefineOpCodeStack1(Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Abc::Code::OpCode);
    void RefineOpCodeStack2(Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Abc::Code::OpCode);
    void RefineOpCodeReg1(Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Abc::Code::OpCode, int);
    Scaleform::GFx::AS3::TR::State & operator=(const Scaleform::GFx::AS3::TR::State &);
    Scaleform::GFx::AS3::Tracer * pTracer;  // 0x0
    unsigned __int64 BCP;  // 0x8
    unsigned __int64 OpcodeCP;  // 0x10
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> Registers;  // 0x18
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> OpStack;  // 0x38
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> ScopeStack;  // 0x58
    Scaleform::FixedBitSetDH<341> RegistersAlive;  // 0x78
};

class StackReader {
public:
    typedef Scaleform::GFx::AS3::TR::StackReader SelfType;
    StackReader(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st) : VMRef(vm), StateRef(st), Num(0) { }
protected:
    void HaveRead(int value) { Num += value; }
    int GetRead() const { return Num; }
public:
    Scaleform::GFx::AS3::VM & GetVM() const { return VMRef; }
    Scaleform::GFx::AS3::TR::State & GetState() const { return StateRef; }
protected:
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetOpStack() const { return StateRef.GetOpStack(); }
    Scaleform::GFx::AS3::Value PopOpValue() {
        Value v = GetOpStack().Pop();
        HaveRead(1);
        return v;
    }

    void CheckObject(const Scaleform::GFx::AS3::Value &) const;
    int Read(Scaleform::GFx::AS3::Multiname &) const;
private:
    Scaleform::GFx::AS3::TR::StackReader & operator=(const Scaleform::GFx::AS3::TR::StackReader &);
    Scaleform::GFx::AS3::VM & VMRef;  // 0x0
    Scaleform::GFx::AS3::TR::State & StateRef;  // 0x8
    int Num;  // 0x10
};

class MnReader {
public:
    MnReader(Scaleform::GFx::AS3::VMAbcFile & file) : File(file) { }
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const { return File; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetMultiname(unsigned __int64 ind) const { return File.GetConstPool().GetMultiname(ind); }
private:
    Scaleform::GFx::AS3::TR::MnReader & operator=(const Scaleform::GFx::AS3::TR::MnReader &);
    Scaleform::GFx::AS3::VMAbcFile & File;  // 0x0
};

struct ReadArgs : public Scaleform::GFx::AS3::TR::StackReader {
    typedef Scaleform::GFx::AS3::TR::ReadArgs SelfType;
    ReadArgs(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::TR::State &, unsigned long);
    const Scaleform::GFx::AS3::Value * GetCallArgs() const { return ArgNum > CallArgs.GetSize() ? FixedArr : CallArgs.GetDataPtr(); }
    unsigned int GetCallArgsNum() const { return ArgNum; }
private:
    Scaleform::GFx::AS3::TR::ReadArgs & operator=(const Scaleform::GFx::AS3::TR::ReadArgs &);
    const unsigned int ArgNum;  // 0x18
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> CallArgs;  // 0x20
    Scaleform::GFx::AS3::Value FixedArr[8];  // 0x40
};

struct ReadArgsObject : public Scaleform::GFx::AS3::TR::ReadArgs {
    typedef Scaleform::GFx::AS3::TR::ReadArgsObject SelfType;
    ReadArgsObject(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st, unsigned long argc) : ReadArgs(vm, st, argc), ArgObject(PopOpValue()) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadArgsObject & operator=(const Scaleform::GFx::AS3::TR::ReadArgsObject &);
public:
    Scaleform::GFx::AS3::Value ArgObject;  // 0x140
};

struct ReadArgsObjectValue : public Scaleform::GFx::AS3::TR::ReadArgsObject {
    typedef Scaleform::GFx::AS3::TR::ReadArgsObjectValue SelfType;
    ReadArgsObjectValue(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st, unsigned long argc) : ReadArgsObject(vm, st, argc), value(PopOpValue()) {
    }

    const Scaleform::GFx::AS3::Value value;  // 0x160
};

struct ReadArgsMn : public Scaleform::GFx::AS3::TR::ReadArgs, public Scaleform::GFx::AS3::TR::MnReader {
    typedef Scaleform::GFx::AS3::TR::ReadArgsMn SelfType;
    ReadArgsMn(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long argc, unsigned long ind) : ReadArgs(file.GetVM(), st, argc), MnReader(file), ArgMN(file, GetMultiname(ind)) {
        HaveRead(Read(ArgMN));
    }

private:
    Scaleform::GFx::AS3::TR::ReadArgsMn & operator=(const Scaleform::GFx::AS3::TR::ReadArgsMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x148
};

struct ReadArgsMnObject : public Scaleform::GFx::AS3::TR::ReadArgsMn {
    typedef Scaleform::GFx::AS3::TR::ReadArgsMnObject SelfType;
    ReadArgsMnObject(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long argc, unsigned long ind) : ReadArgsMn(file, st, argc, ind), ArgObject(PopOpValue()) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadArgsMnObject & operator=(const Scaleform::GFx::AS3::TR::ReadArgsMnObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x178
};

struct ReadMn : public Scaleform::GFx::AS3::TR::StackReader, public Scaleform::GFx::AS3::TR::MnReader {
    typedef Scaleform::GFx::AS3::TR::ReadMn SelfType;
    ReadMn(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : StackReader(file.GetVM(), st), MnReader(file), ArgMN(file, GetMultiname(ind)) {
        HaveRead(Read(ArgMN));
    }

private:
    Scaleform::GFx::AS3::TR::ReadMn & operator=(const Scaleform::GFx::AS3::TR::ReadMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x20
};

struct ReadMnCt : public Scaleform::GFx::AS3::TR::StackReader, public Scaleform::GFx::AS3::TR::MnReader {
    typedef Scaleform::GFx::AS3::TR::ReadMnCt SelfType;
    ReadMnCt(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : StackReader(file.GetVM(), st), MnReader(file), ArgMN(GetMultiname(ind)) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadMnCt & operator=(const Scaleform::GFx::AS3::TR::ReadMnCt &);
public:
    const Scaleform::GFx::AS3::Abc::Multiname & ArgMN;  // 0x20
};

struct ReadValue : public Scaleform::GFx::AS3::TR::StackReader {
    typedef Scaleform::GFx::AS3::TR::ReadValue SelfType;
    ReadValue(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st) : StackReader(vm, st), ArgValue(PopOpValue()) { }
private:
    Scaleform::GFx::AS3::TR::ReadValue & operator=(const Scaleform::GFx::AS3::TR::ReadValue &);
public:
    const Scaleform::GFx::AS3::Value ArgValue;  // 0x18
};

struct ReadObject : public Scaleform::GFx::AS3::TR::StackReader {
    typedef Scaleform::GFx::AS3::TR::ReadObject SelfType;
    ReadObject(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st) : StackReader(vm, st), ArgObject(PopOpValue()) { }
private:
    Scaleform::GFx::AS3::TR::ReadObject & operator=(const Scaleform::GFx::AS3::TR::ReadObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x18
};

struct ReadMnCtValue : public Scaleform::GFx::AS3::TR::ReadMnCt {
    typedef Scaleform::GFx::AS3::TR::ReadMnCtValue SelfType;
    ReadMnCtValue(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : ReadMnCt(file, st, ind), value(PopOpValue()) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadMnCtValue & operator=(const Scaleform::GFx::AS3::TR::ReadMnCtValue &);
public:
    const Scaleform::GFx::AS3::Value value;  // 0x28
};

struct ReadValueObject : public Scaleform::GFx::AS3::TR::ReadValue {
    typedef Scaleform::GFx::AS3::TR::ReadValueObject SelfType;
    ReadValueObject(Scaleform::GFx::AS3::VM & vm, Scaleform::GFx::AS3::TR::State & st) : ReadValue(vm, st), ArgObject(PopOpValue()) { }
private:
    Scaleform::GFx::AS3::TR::ReadValueObject & operator=(const Scaleform::GFx::AS3::TR::ReadValueObject &);
public:
    Scaleform::GFx::AS3::Value ArgObject;  // 0x38
};

struct ReadValueMn : public Scaleform::GFx::AS3::TR::ReadValue, public Scaleform::GFx::AS3::TR::MnReader {
    typedef Scaleform::GFx::AS3::TR::ReadValueMn SelfType;
    ReadValueMn(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : ReadValue(file.GetVM(), st), MnReader(file), ArgMN(file, GetMultiname(ind)) {
        HaveRead(Read(ArgMN));
    }

private:
    Scaleform::GFx::AS3::TR::ReadValueMn & operator=(const Scaleform::GFx::AS3::TR::ReadValueMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x40
};

struct ReadValueMnObject : public Scaleform::GFx::AS3::TR::ReadValueMn {
    typedef Scaleform::GFx::AS3::TR::ReadValueMnObject SelfType;
    ReadValueMnObject(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : ReadValueMn(file, st, ind), ArgObject(PopOpValue()) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadValueMnObject & operator=(const Scaleform::GFx::AS3::TR::ReadValueMnObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x70
};

struct ReadMnObject : public Scaleform::GFx::AS3::TR::ReadMn {
    typedef Scaleform::GFx::AS3::TR::ReadMnObject SelfType;
    ReadMnObject(Scaleform::GFx::AS3::VMAbcFile & file, Scaleform::GFx::AS3::TR::State & st, unsigned long ind) : ReadMn(file, st, ind), ArgObject(PopOpValue()) {
    }

private:
    Scaleform::GFx::AS3::TR::ReadMnObject & operator=(const Scaleform::GFx::AS3::TR::ReadMnObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x50
};

}  // namespace TR

class Tracer : private Scaleform::GFx::AS3::FlashUI {
    friend class TR::State;

public:
    struct Recalculate {
        Recalculate(unsigned __int64 p, int b) : pos(p), base(b) { }
        unsigned __int64 pos;  // 0x0
        int base;  // 0x8
    };
    Tracer(Scaleform::MemoryHeap *, const Scaleform::GFx::AS3::CallFrame &, Scaleform::GFx::AS3::MethodInfo &);
    virtual ~Tracer();
    void EmitCode();
    Scaleform::MemoryHeap * GetHeap() const { return Heap; }
    const Scaleform::GFx::AS3::TR::Block & GetFirstBlock() const { return *Blocks.GetFirst(); }
    const Scaleform::GFx::AS3::TR::Block & GetCurrBlock() const;
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const { return CF.GetFile(); }
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception & GetException() const;
    Scaleform::GFx::AS3::Abc::MbiInd GetMethodBodyInd() const { return CF.GetMethodBodyInd(); }
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & GetMethodBodyInfo() const { return CF.GetMethodBodyInfo(); }
    const Scaleform::GFx::AS3::Abc::MethodInfo & GetMethodInfo() const;
    bool NeedToDiscardResult() const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetSavedScope() const {
        return CF.GetSavedScope();
    }

    const Scaleform::GFx::AS3::Traits & GetOriginationTraits() const { return CF.GetOriginationTraits(); }
    const Scaleform::GFx::AS3::Abc::File & GetAbcFile() const { return GetFile().GetAbcFile(); }
    Scaleform::GFx::AS3::VM & GetVM() const { return GetFile().GetVM(); }
    const Scaleform::GFx::AS3::Traits * GetValueTraits(const Scaleform::GFx::AS3::Value &, const bool) const;
    const Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits(const Scaleform::GFx::AS3::Value &) const;
    unsigned __int64 GetPrintOffset() const;
private:
    Scaleform::GFx::AS3::TR::State & GetState(const Scaleform::GFx::AS3::TR::Block & block) { return block.GetState(); }
public:
    const Scaleform::GFx::AS3::TR::State & GetState(const Scaleform::GFx::AS3::TR::Block &) const;
    const Scaleform::GFx::AS3::Value & GetThis() const;
    void InitializeBlock(Scaleform::GFx::AS3::TR::Block &, const Scaleform::GFx::AS3::TR::Block &);
    Scaleform::GFx::AS3::CheckResult MergeBlock(Scaleform::GFx::AS3::TR::Block &, const Scaleform::GFx::AS3::TR::Block &);
private:
    int GetNextU30(unsigned __int64) const;
    void SkipOrigOpCode(unsigned __int64 &, unsigned __int64);
    void RegisterOrigOpCode(unsigned __int64);
    Scaleform::GFx::AS3::Abc::Code::OpCode GetCurrOrigOpCode(unsigned __int64 pos) const {
        return static_cast<Abc::Code::OpCode>(pCode[pos]);
    }

    Scaleform::GFx::AS3::Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 pos) const {
        return static_cast<Abc::Code::OpCode>(pCode[pos]);
    }

    Scaleform::GFx::AS3::Abc::Code::OpCode GetOrigPrevOpCode(unsigned __int64) const;
    Scaleform::GFx::AS3::Abc::Code::OpCode GetOrigPrevOpCode2(unsigned __int64) const;
    Scaleform::GFx::AS3::Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;
    unsigned __int64 GetNextSwitchStmt(unsigned __int64 &) const;
    static bool IsOrigPropGetter(Scaleform::GFx::AS3::Abc::Code::OpCode);
    static bool IsOrigPropSetter(Scaleform::GFx::AS3::Abc::Code::OpCode opcode) {
        return opcode == Abc::Code::op_setproperty || opcode == Abc::Code::op_initproperty;
    }

    static bool IsOrigCall(Scaleform::GFx::AS3::Abc::Code::OpCode);
    static bool IsOrigConstruct(Scaleform::GFx::AS3::Abc::Code::OpCode);
    void StoreOffset(unsigned __int64, const Scaleform::GFx::AS3::TR::State &, long, int);
    Scaleform::GFx::AS3::Abc::Code::OpCode GetNewTopOpCode(unsigned __int64) const;
    bool SubstituteOpCode(const Scaleform::GFx::AS3::Abc::Code::OpCode, unsigned __int64 &, Scaleform::GFx::AS3::TR::State &);
    bool SubstituteGetlocal(unsigned __int64 &, unsigned __int64, Scaleform::GFx::AS3::TR::State &, int);
    bool EmitFindProperty(Scaleform::GFx::AS3::TR::State &, const int, bool, const Scaleform::GFx::AS3::Abc::Code::OpCode);
    bool EmitGetClassTraits(Scaleform::GFx::AS3::TR::State &, Scaleform::GFx::AS3::Multiname, bool, bool);
    void EmitGetAbsSlot(Scaleform::GFx::AS3::TR::State &, const unsigned __int64);
    void EmitSetAbsSlot(Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::SlotInfo &, const Scaleform::GFx::AS3::Traits *, const unsigned __int64);
    void EmitInitAbsSlot(Scaleform::GFx::AS3::TR::State &, const unsigned __int64);
    bool EmitGetAbsObject(Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::Value &, bool);
    void EmitGetAbsObject2(Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::Value &);
    bool EmitGetSlot(Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::Value &, const unsigned __int64, bool);
    void EmitGetOuterScope(Scaleform::GFx::AS3::TR::State &, const unsigned __int64);
    bool EmitGetProperty(const Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::TR::ReadMnObject &, const int);
    bool EmitSetProperty(const Scaleform::GFx::AS3::Abc::Code::OpCode, const Scaleform::GFx::AS3::TR::ReadValueMnObject &, const int);
    bool EmitCall(const Scaleform::GFx::AS3::Abc::Code::OpCode, Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::TR::ReadArgsMnObject &, const unsigned long);
    unsigned __int64 EmitDefaultArgs(const Scaleform::GFx::AS3::Value &, const unsigned int, Scaleform::GFx::AS3::TR::State &);
    void EmitPopPrevResult(Scaleform::GFx::AS3::TR::State &);
    Scaleform::GFx::AS3::TR::Block * GetBlock(unsigned __int64);
    Scaleform::GFx::AS3::CheckResult UpdateBlock(const unsigned __int64);
    void MarkAllBlocks();
    void SkipDeadCode(unsigned __int64 &);
    void TraceBlock(unsigned __int64, const Scaleform::GFx::AS3::TR::Block &);
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetObjectType() const { return GetVM().GetITraitsObject(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetClassType() const { return GetVM().GetITraitsClass(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetFunctionType() const { return GetVM().GetITraitsFunction(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetArrayType() const { return GetVM().GetITraitsArray(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetStringType() const { return GetVM().GetITraitsString(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNumberType() const { return GetVM().GetITraitsNumber(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetSIntType() const { return GetVM().GetITraitsSInt(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetUIntType() const { return GetVM().GetITraitsUInt(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNamespaceType() const { return GetVM().GetITraitsNamespace(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorSIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorUIntType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorNumberType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVectorStringType() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetXMLListType() const { return *GetVM().GetXMLSupport().GetITraitsXMLList(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetNullType() const { return GetVM().GetITraitsNull(); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetVoidType() const { return GetVM().GetITraitsVoid(); }
public:
    bool IsAnyType(const Scaleform::GFx::AS3::Traits *) const;
    bool IsPrimitiveType(const Scaleform::GFx::AS3::Traits *) const;
    bool IsNumericType(const Scaleform::GFx::AS3::Traits *) const;
    bool IsNotRefCountedType(const Scaleform::GFx::AS3::Traits *) const;
    bool IsNotObjectType(const Scaleform::GFx::AS3::Traits *) const;
    bool IsNotNullableType(const Scaleform::GFx::AS3::InstanceTraits::Traits *) const;
    bool IsStringType(const Scaleform::GFx::AS3::Value & v) const { return IsStringType(GetValueTraits(v, false)); }
    bool IsStringType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetStringType(); }
    bool IsBooleanType(const Scaleform::GFx::AS3::Value & v) const { return IsBooleanType(GetValueTraits(v, false)); }
    bool IsBooleanType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetBooleanType(); }
    bool IsSIntType(const Scaleform::GFx::AS3::Value & v) const { return IsSIntType(GetValueTraits(v, false)); }
    bool IsSIntType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Scaleform::GFx::AS3::Value & v) const { return IsUIntType(GetValueTraits(v, false)); }
    bool IsUIntType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetUIntType(); }
    bool IsNumberType(const Scaleform::GFx::AS3::Value & v) const { return IsNumberType(GetValueTraits(v, false)); }
    bool IsNumberType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetNumberType(); }
    bool IsNamespaceType(const Scaleform::GFx::AS3::Value &) const;
    bool IsNamespaceType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetNamespaceType(); }
    bool IsNullType(const Scaleform::GFx::AS3::Traits * tr) const { return tr == &GetNullType(); }
    bool ValueIsOfType(const Scaleform::GFx::AS3::Value & v, const Scaleform::GFx::AS3::InstanceTraits::Traits & tr) const {
        return GetInstanceTraits(v).IsOfType(tr);
    }

    bool ValueIsOfType(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::Value::TraceNullType CanBeNull(const Scaleform::GFx::AS3::InstanceTraits::Traits & tr) const {
        return &tr == &GetSIntType() || &tr == &GetUIntType() || &tr == &GetNumberType() || &tr == &GetBooleanType() ? Value::NotNull : Value::NullOrNot;
    }

    Scaleform::GFx::AS3::Value::TraceNullType CanBeNull(const Scaleform::GFx::AS3::Value &) const;
private:
    Scaleform::GFx::AS3::CheckResult MergeValues(unsigned __int64, Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::TR::State &, Scaleform::GFx::AS3::TR::MergeSet);
    Scaleform::GFx::AS3::CheckResult MergeLists(Scaleform::GFx::AS3::TR::State &, const Scaleform::GFx::AS3::TR::State &, bool, Scaleform::GFx::AS3::TR::MergeSet);
    void ThrowMergeTypeError(const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Traits &) const;
    void JoinSNodesNoAssignment(unsigned __int64, Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::TR::MergeSet);
    void JoinSNodesAssign(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &) const;
    void JoinSNodesUpdateType(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    void JoinSNodesUpdateType(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    Scaleform::GFx::AS3::Tracer & operator=(const Scaleform::GFx::AS3::Tracer &);
    Scaleform::GFx::AS3::TR::State * GetStatePtr(const Scaleform::GFx::AS3::TR::Block &) const;
    void PushNewOpCode(Scaleform::GFx::AS3::Abc::Code::OpCode, unsigned __int64, unsigned __int64);
    void PushNewOpCode(Scaleform::GFx::AS3::Abc::Code::OpCode, unsigned __int64);
    void PushNewOpCode(Scaleform::GFx::AS3::Abc::Code::OpCode);
    void PushNewOpCodeNumber(Scaleform::GFx::AS3::Abc::Code::OpCode, double);
    void PushNewOpCodeArg0(unsigned __int64);
    void PushNewOpCodeArgNumber0(double);
    void PopNewOpCode();
    unsigned __int64 GetNewOpCode() const;
    void CalcOpStackSize(Scaleform::GFx::AS3::Abc::Code::OpCode, unsigned __int64, unsigned __int64);
    bool IsException() const;
    Scaleform::GFx::AS3::Value GetGlobalObject(const Scaleform::GFx::AS3::TR::State &) const;
    static const Scaleform::GFx::AS3::ClassTraits::Traits * GetSlotCTraits(const Scaleform::GFx::AS3::Traits &, Scaleform::GFx::AS3::SlotIndex);
    void AddBlock(unsigned __int64);
    Scaleform::GFx::AS3::TR::Block * AddBlock(const Scaleform::GFx::AS3::TR::State &, unsigned __int64, Scaleform::GFx::AS3::TR::Block::EType, bool);
public:
    Scaleform::GFx::AS3::FlashUI & GetUI();
    virtual void Output(Scaleform::GFx::AS3::FlashUI::OutputMessageType, const char *);
    virtual bool OnOpCode(unsigned __int64);
private:
    bool Done;  // 0x10
    Scaleform::MemoryHeap * Heap;  // 0x18
    const Scaleform::GFx::AS3::CallFrame & CF;  // 0x20
    Scaleform::GFx::AS3::MethodInfo & MI;  // 0x28
    unsigned __int64 CurrOffset;  // 0x30
    const Scaleform::StringDataPtr BCode;  // 0x38
    const unsigned char * pCode;  // 0x48
    const unsigned __int64 CodeEnd;  // 0x50
    unsigned __int64 PrintOffset;  // 0x58
    Scaleform::GFx::AS3::TR::Block * CurrBlock;  // 0x60
    Scaleform::ArrayDH_POD<unsigned __int64, 328, Scaleform::ArrayDefaultPolicy> OrigOpcodePos;  // 0x68
    Scaleform::ArrayDH_POD<unsigned __int64, 328, Scaleform::ArrayDefaultPolicy> NewOpcodePos;  // 0x88
    Scaleform::ArrayDH_POD<Scaleform::GFx::AS3::Tracer::Recalculate, 328, Scaleform::ArrayDefaultPolicy> PosToRecalculate;  // 0xa8
    Scaleform::ArrayDH_POD<unsigned __int64, 328, Scaleform::ArrayDefaultPolicy> Orig2newPosMap;  // 0xc8
    Scaleform::ArrayDH<Scaleform::GFx::AS3::TR::State *, 328, Scaleform::ArrayDefaultPolicy> States;  // 0xe8
    Scaleform::List<Scaleform::GFx::AS3::TR::Block, Scaleform::GFx::AS3::TR::Block> Blocks;  // 0x108
    Scaleform::ArrayDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::fl::Catch>, 2, Scaleform::ArrayDefaultPolicy> CatchTraits;  // 0x118
};

namespace TR {

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetObjectType() const {
    return GetVM().GetITraitsObject();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetFunctionType() const {
    return GetVM().GetITraitsFunction();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetArrayType() const {
    return GetVM().GetITraitsArray();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetStringType() const {
    return GetVM().GetITraitsString();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetNumberType() const {
    return GetVM().GetITraitsNumber();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetSIntType() const {
    return GetVM().GetITraitsSInt();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetUIntType() const {
    return GetVM().GetITraitsUInt();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetBooleanType() const {
    return GetVM().GetITraitsBoolean();
}

inline Scaleform::GFx::AS3::InstanceTraits::Traits & State::GetXMLListType() const {
    return *GetVM().GetXMLSupport().GetITraitsXMLList();
}

inline void State::exec_getglobalscope(bool initial) {
    if (!initial)
        pTracer->PushNewOpCode(Abc::Code::op_getglobalscope);
    const Value v = GetSavedScope().GetSize() > 0 ? GetSavedScope()[0] : Registers[0];
    PushOp(v);
}

inline const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & State::GetSavedScope() const {
    return pTracer->CF.GetSavedScope();
}

inline Scaleform::GFx::AS3::VMAbcFile & State::GetFile() const {
    return pTracer->CF.GetFile();
}

inline Scaleform::GFx::AS3::VM & State::GetVM() const {
    return pTracer->CF.GetFile().GetVM();
}

inline Scaleform::GFx::AS3::Value::TraceNullType State::CanBeNull(const Scaleform::GFx::AS3::InstanceTraits::Traits & tr) const {
    return GetVM().IsPrimitiveType(tr) ? Value::NotNull : Value::NullOrNot;
}

}  // namespace TR

inline const AS3::Traits *TR::State::GetValueTraits(const Value &v) const {
    const AS3::Traits *tr;
    switch (v.GetKind()) {
    case Value::kUndefined:
        tr = &GetVM().GetITraitsVoid();
        break;
    case Value::kInstanceTraits:
        tr = &v.GetInstanceTraits();
        break;
    case Value::kClassTraits:
        tr = &v.GetClassTraits();
        break;
    default:
        tr = &GetVM().GetValueTraits(v);
        break;
    }
    if (tr && tr == &GetVM().GetClassTraitsClassClass())
        return &GetVM().GetClassTraitsObject();
    return tr;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
