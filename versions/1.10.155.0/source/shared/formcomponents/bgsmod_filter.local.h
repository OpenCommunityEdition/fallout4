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

enum TOK_RESULTS {
    TR_NEXT,
    TR_DONE,
    TR_ERROR,
};

template <int iBufferSize>
class Compiler {
public:
    Compiler();
    const BGSMod::Filter::Data *Run(const char *apString);
private:
    void Reset();
    bool Push(int aiValue);
    bool Push(float afValue);
    bool Push(const char *apValue);
    void Push(BGSMod::Filter::OP aeValue);
    bool Push(BGSMod::Filter::OP aeType, const char *apValue);
    bool _Push(short asValue);
    char *_Alloc(unsigned int auiSize);
    const char *ScanAndType(const char *apString, char *apDest, BGSMod::Filter::OP &arType);
    const char *GetToken(const char *apString, char *apToken, BGSMod::Filter::TOK_RESULTS &arResult);
    BGSMod::Filter::OP GetLogic(const char *apString);
    BGSMod::Filter::OP GetOp(const char *apString);

    char pBuffer[iBufferSize];
    unsigned int uiLength;
};

class Reader {
public:
    Reader();
    bool HasData() const;
protected:
    void Init(const BGSMod::Filter::Data *apData);
    void Pop(BGSMod::Filter::OP &arDest);
    void Pop(int &arDest);
    void Pop(float &arDest);
    const char *PopString();
    unsigned int PopPropertyI();
private:
    const char *_Get(unsigned int auiSize);
    short _Pop();
    const BGSMod::Filter::Data *pData;
    unsigned int uiDataPos;
};

class Tester : public BGSMod::Filter::Reader {
    Tester(const BGSMod::Filter::Tester &arInput);
public:
    Tester(const BGSMod::Filter::TestInput &arInput);
    bool Run();
private:
    bool Get(BGSMod::Filter::Value &);
    unsigned int PopProperty();
    BGSMod::Filter::Tester &operator=(const BGSMod::Filter::Tester &);
    const BGSMod::Filter::TestInput &rInput;
};

}  // namespace Filter

}  // namespace BGSMod
