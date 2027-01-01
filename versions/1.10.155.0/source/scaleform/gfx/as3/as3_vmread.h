#pragma once
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { namespace AS3 { class Multiname; class StackReader; class VM; class VMFile; class Value; class ValueStack; struct ReadArgs; struct ReadArgsMn; struct ReadArgsMnObject; struct ReadArgsMnObjectRef; struct ReadArgsObject; struct ReadArgsObjectRef; struct ReadArgsObjectValue; struct ReadMn; struct ReadMnObjectRef; struct ReadObject; struct ReadObjectRef; struct ReadValue; struct ReadValueMn; struct ReadValueMnObject; struct ReadValueObject; struct ReadValueRef; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class Multiname; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class StackReader {
public:
    typedef Scaleform::GFx::AS3::StackReader SelfType;
    StackReader(Scaleform::GFx::AS3::VM & vm) : VMRef(vm), OpStack(vm.OpStack) { }
    void CheckObject(const Scaleform::GFx::AS3::Value & value) const {
        if (value.IsNullOrUndefined())
            GetVM().ThrowTypeError(VM::Error(value.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
    }

protected:
    Scaleform::GFx::AS3::VM & GetVM() const { return VMRef; }
    const Scaleform::GFx::AS3::ValueStack & GetOpStack() const { return OpStack; }
    Scaleform::GFx::AS3::ValueStack & GetOpStack() { return OpStack; }
    void PopBack(unsigned __int64 num) { OpStack.PopBack(static_cast<unsigned>(num)); }
    void PopBack() { OpStack.PopBack(); }
    void PopBack2() { OpStack.PopBack2(); }
    void PopBack3() { OpStack.PopBack3(); }
    const Scaleform::GFx::AS3::Value & Back() const { return OpStack.Back(); }
    Scaleform::GFx::AS3::Value & Back() { return OpStack.Back(); }
    void Read(Scaleform::GFx::AS3::Multiname &);
private:
    Scaleform::GFx::AS3::StackReader & operator=(const Scaleform::GFx::AS3::StackReader &);
    Scaleform::GFx::AS3::VM & VMRef;  // 0x0
    Scaleform::GFx::AS3::ValueStack & OpStack;  // 0x8
};

class MnReader {
};

struct ReadArgs : public Scaleform::GFx::AS3::StackReader {
    typedef Scaleform::GFx::AS3::ReadArgs SelfType;
    ReadArgs(Scaleform::GFx::AS3::VM &, unsigned long);
    const Scaleform::GFx::AS3::Value * GetCallArgs() const { return ArgNum > 8 ? CallArgs.GetDataPtr() : FixedArr; }
    unsigned int GetCallArgsNum() const { return ArgNum; }
private:
    Scaleform::GFx::AS3::ReadArgs & operator=(const Scaleform::GFx::AS3::ReadArgs &);
    const unsigned int ArgNum;  // 0x10
    Scaleform::GFx::AS3::Value FixedArr[8];  // 0x18
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> CallArgs;  // 0x118
};

struct ReadArgsObject : public Scaleform::GFx::AS3::ReadArgs {
    typedef Scaleform::GFx::AS3::ReadArgsObject SelfType;
    ReadArgsObject(Scaleform::GFx::AS3::VM & vm, unsigned long argc) : ReadArgs(vm, argc), ArgObject(GetOpStack().Back(), Value::NotRefCounted) {
        
            GetOpStack().Release0();
            CheckObject(ArgObject);
        
    }

private:
    Scaleform::GFx::AS3::ReadArgsObject & operator=(const Scaleform::GFx::AS3::ReadArgsObject &);
public:
    Scaleform::GFx::AS3::Value ArgObject;  // 0x138
};

struct ReadArgsObjectRef : public Scaleform::GFx::AS3::ReadArgs {
    typedef Scaleform::GFx::AS3::ReadArgsObjectRef SelfType;
    ReadArgsObjectRef(Scaleform::GFx::AS3::VM & vm, unsigned long argc) : ReadArgs(vm, argc), ArgObject(Back()) { CheckObject(ArgObject); }
private:
    Scaleform::GFx::AS3::ReadArgsObjectRef & operator=(const Scaleform::GFx::AS3::ReadArgsObjectRef &);
public:
    Scaleform::GFx::AS3::Value & ArgObject;  // 0x138
};

struct ReadArgsObjectValue : public Scaleform::GFx::AS3::ReadArgsObject {
    typedef Scaleform::GFx::AS3::ReadArgsObjectValue SelfType;
    ReadArgsObjectValue(Scaleform::GFx::AS3::VM & vm, unsigned long argc) : ReadArgsObject(vm, argc), value(GetOpStack().Back(), Value::NotRefCounted) {
        GetOpStack().Release0();
    }

    const Scaleform::GFx::AS3::Value value;  // 0x158
};

struct ReadArgsMn : public Scaleform::GFx::AS3::ReadArgs {
    typedef Scaleform::GFx::AS3::ReadArgsMn SelfType;
    ReadArgsMn(Scaleform::GFx::AS3::VMFile & file, unsigned long argc, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadArgs(file.GetVM(), argc), ArgMN(file, mn) {
        Read(ArgMN);
    }

private:
    Scaleform::GFx::AS3::ReadArgsMn & operator=(const Scaleform::GFx::AS3::ReadArgsMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x138
};

struct ReadArgsMnObject : public Scaleform::GFx::AS3::ReadArgsMn {
    typedef Scaleform::GFx::AS3::ReadArgsMnObject SelfType;
    ReadArgsMnObject(Scaleform::GFx::AS3::VMFile & file, unsigned long argc, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadArgsMn(file, argc, mn), ArgObject(GetOpStack().Back(), Value::NotRefCounted) {
        
            GetOpStack().Release0();
            CheckObject(ArgObject);
        
    }

private:
    Scaleform::GFx::AS3::ReadArgsMnObject & operator=(const Scaleform::GFx::AS3::ReadArgsMnObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x168
};

struct ReadArgsMnObjectRef : public Scaleform::GFx::AS3::ReadArgsMn {
    typedef Scaleform::GFx::AS3::ReadArgsMnObjectRef SelfType;
    ReadArgsMnObjectRef(Scaleform::GFx::AS3::VMFile & file, unsigned long argc, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadArgsMn(file, argc, mn), ArgObject(Back()) {
        CheckObject(ArgObject);
    }

private:
    Scaleform::GFx::AS3::ReadArgsMnObjectRef & operator=(const Scaleform::GFx::AS3::ReadArgsMnObjectRef &);
public:
    Scaleform::GFx::AS3::Value & ArgObject;  // 0x168
};

struct ReadMn : public Scaleform::GFx::AS3::StackReader, public Scaleform::GFx::AS3::MnReader {
    typedef Scaleform::GFx::AS3::ReadMn SelfType;
    ReadMn(Scaleform::GFx::AS3::VMFile & file, const Scaleform::GFx::AS3::Abc::Multiname & mn) : StackReader(file.GetVM()), ArgMN(file, mn) {
        Read(ArgMN);
    }

private:
    Scaleform::GFx::AS3::ReadMn & operator=(const Scaleform::GFx::AS3::ReadMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x10
};

struct ReadValue : public Scaleform::GFx::AS3::StackReader {
    typedef Scaleform::GFx::AS3::ReadValue SelfType;
    ReadValue(Scaleform::GFx::AS3::VM & vm) : StackReader(vm), ArgValue(GetOpStack().Back(), Value::NotRefCounted) { GetOpStack().Release0(); }
private:
    Scaleform::GFx::AS3::ReadValue & operator=(const Scaleform::GFx::AS3::ReadValue &);
public:
    Scaleform::GFx::AS3::Value ArgValue;  // 0x10
};

struct ReadObject : public Scaleform::GFx::AS3::StackReader {
    typedef Scaleform::GFx::AS3::ReadObject SelfType;
    ReadObject(Scaleform::GFx::AS3::VM &);
private:
    Scaleform::GFx::AS3::ReadObject & operator=(const Scaleform::GFx::AS3::ReadObject &);
public:
    Scaleform::GFx::AS3::Value ArgObject;  // 0x10
};

struct ReadObjectRef : public Scaleform::GFx::AS3::StackReader {
    typedef Scaleform::GFx::AS3::ReadObjectRef SelfType;
    ReadObjectRef(Scaleform::GFx::AS3::VM & vm) : StackReader(vm), ArgObject(Back()) { CheckObject(ArgObject); }
private:
    Scaleform::GFx::AS3::ReadObjectRef & operator=(const Scaleform::GFx::AS3::ReadObjectRef &);
public:
    Scaleform::GFx::AS3::Value & ArgObject;  // 0x10
};

struct ReadValueRef : public Scaleform::GFx::AS3::StackReader {
    typedef Scaleform::GFx::AS3::ReadValueRef SelfType;
    ReadValueRef(Scaleform::GFx::AS3::VM & vm) : StackReader(vm), value(Back()) { }
private:
    Scaleform::GFx::AS3::ReadValueRef & operator=(const Scaleform::GFx::AS3::ReadValueRef &);
public:
    Scaleform::GFx::AS3::Value & value;  // 0x10
};

struct ReadValueObject : public Scaleform::GFx::AS3::ReadValue {
    typedef Scaleform::GFx::AS3::ReadValueObject SelfType;
    ReadValueObject(Scaleform::GFx::AS3::VM & vm) : ReadValue(vm), ArgObject(GetOpStack().Back(), Value::NotRefCounted) {
        
            GetOpStack().Release0();
            CheckObject(ArgObject);
        
    }

private:
    Scaleform::GFx::AS3::ReadValueObject & operator=(const Scaleform::GFx::AS3::ReadValueObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x30
};

struct ReadValueMn : public Scaleform::GFx::AS3::ReadValue, public Scaleform::GFx::AS3::MnReader {
    typedef Scaleform::GFx::AS3::ReadValueMn SelfType;
    ReadValueMn(Scaleform::GFx::AS3::VMFile & file, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadValue(file.GetVM()), ArgMN(file, mn) {
        Read(ArgMN);
    }

private:
    Scaleform::GFx::AS3::ReadValueMn & operator=(const Scaleform::GFx::AS3::ReadValueMn &);
public:
    Scaleform::GFx::AS3::Multiname ArgMN;  // 0x30
};

struct ReadValueMnObject : public Scaleform::GFx::AS3::ReadValueMn {
    typedef Scaleform::GFx::AS3::ReadValueMnObject SelfType;
    ReadValueMnObject(Scaleform::GFx::AS3::VMFile & file, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadValueMn(file, mn), ArgObject(GetOpStack().Back(), Value::NotRefCounted) {
        
            GetOpStack().Release0();
            CheckObject(ArgObject);
        
    }

private:
    Scaleform::GFx::AS3::ReadValueMnObject & operator=(const Scaleform::GFx::AS3::ReadValueMnObject &);
public:
    const Scaleform::GFx::AS3::Value ArgObject;  // 0x60
};

struct ReadMnObjectRef : public Scaleform::GFx::AS3::ReadMn {
    typedef Scaleform::GFx::AS3::ReadMnObjectRef SelfType;
    ReadMnObjectRef(Scaleform::GFx::AS3::VMFile & file, const Scaleform::GFx::AS3::Abc::Multiname & mn) : ReadMn(file, mn), ArgObject(Back()) {
        CheckObject(ArgObject);
    }

private:
    Scaleform::GFx::AS3::ReadMnObjectRef & operator=(const Scaleform::GFx::AS3::ReadMnObjectRef &);
public:
    Scaleform::GFx::AS3::Value & ArgObject;  // 0x40
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
