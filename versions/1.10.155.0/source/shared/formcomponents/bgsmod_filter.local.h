#pragma once
#include "shared/formcomponents/bgsmod_filter.h"

namespace BGSMod { namespace Filter { class Data; class Tester; class Value; struct TestInput; }}

namespace BGSMod {

namespace Filter {

template <class T, int U>
class Stack {
public:
    Stack();
    unsigned int QCount() const;
    void Push(T aValue);
    T Pop();
private:
    unsigned int uiCount;
    T StackA[U];
};

template <int T>
class Compiler {
    // TODO Compiler: DEPENDENT Compiler()
    // TODO Run: const BGSMod::Filter::Data * Run(const DEPENDENT *)
    // TODO Reset: DEPENDENT Reset()
    // TODO Push: DEPENDENT Push(DEPENDENT)
    // TODO Push: DEPENDENT Push(DEPENDENT)
    // TODO Push: DEPENDENT Push(const DEPENDENT *)
    // TODO Push: DEPENDENT Push(BGSMod::Filter::OP)
    // TODO Push: DEPENDENT Push(BGSMod::Filter::OP, const DEPENDENT *)
    // TODO _Push: DEPENDENT _Push(DEPENDENT)
    // TODO _Alloc: DEPENDENT * _Alloc(DEPENDENT)
    // TODO ScanAndType: const DEPENDENT * ScanAndType(const DEPENDENT *, DEPENDENT *, BGSMod::Filter::OP &)
    // TODO GetToken: const DEPENDENT * GetToken(const DEPENDENT *, DEPENDENT *, BGSMod::Filter::TOK_RESULTS &)
    // TODO GetLogic: BGSMod::Filter::OP GetLogic(const DEPENDENT *)
    // TODO GetOp: BGSMod::Filter::OP GetOp(const DEPENDENT *)
    // TODO pBuffer: its type differs between instantiations, such as ?
    // TODO uiLength: its type differs between instantiations, such as unsigned int
};

class Reader {
public:
    Reader();
    bool HasData() const;
protected:
    void Init(const BGSMod::Filter::Data * apData);
    void Pop(BGSMod::Filter::OP & arDest);
    void Pop(int & arDest);
    void Pop(float & arDest);
    const char * PopString();
    unsigned int PopPropertyI();
private:
    const char * _Get(unsigned int auiSize);
    short _Pop();
    const BGSMod::Filter::Data * pData;  // 0x0
    unsigned int uiDataPos;  // 0x8
};

class Tester : public BGSMod::Filter::Reader {
    Tester(const BGSMod::Filter::Tester & arInput);
public:
    Tester(const BGSMod::Filter::TestInput & arInput);
    bool Run();
private:
    bool Get(BGSMod::Filter::Value &);
    unsigned int PopProperty();
    BGSMod::Filter::Tester & operator=(const BGSMod::Filter::Tester &);
    const BGSMod::Filter::TestInput & rInput;  // 0x10
};

}  // namespace Filter

}  // namespace BGSMod
