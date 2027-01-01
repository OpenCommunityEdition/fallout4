#pragma once
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bssystem/bsfixedstring.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; class IVirtualMachine; }

namespace {

struct VMConditionalVariableExistsFunc : public BSScript::IFindBoundObjectFunctor {
private:
    VMConditionalVariableExistsFunc(const VMConditionalVariableExistsFunc &);
public:
    VMConditionalVariableExistsFunc(BSFixedString &, BSScript::IVirtualMachine &);
    virtual bool operator()(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    VMConditionalVariableExistsFunc & operator=(const VMConditionalVariableExistsFunc &);
    BSScript::IVirtualMachine & rVM;  // 0x8
    BSFixedString sVarName;  // 0x10
};

}  // namespace
