// The inline functions and templates of headers that the original's compiler wrote out for hclOperatorSequenceJobCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclClothRunTimeSequence;

#include <new>
#include "havok/cloth/cloth/job/operatorsequence/hcloperatorsequencejob.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkEnum<hkJobSpuType, unsigned char>::operator=(hkJobSpuType);
template hkBool hkEnum<hkJobSpuType, unsigned char>::operator==(hkJobSpuType) const;
template struct Emit<const hclOperator * (hclClothRunTimeSequence::Entry::*)() const, &hclClothRunTimeSequence::Entry::getOperator>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hclClothRunTimeSequence::Entry(); }
#pragma inline_depth()
