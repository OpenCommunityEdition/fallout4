#pragma once
#include "bscore/bsstring.h"
#include "bscore/bststaticprimitivearray.h"
#include "shared/formcomponents/baseformcomponent.h"

class BSTArrayHeapAllocator;
class TBO_InstanceData;
class TESFile;
class TESForm;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BGSMod { namespace Filter { class Data; }}
namespace BGSMod { namespace Property { class BridgeI; }}
namespace BGSTypedFormValuePair { union SharedVal; }

namespace BGSMod {

namespace Filter {

enum OP {
    OP_FLOAT,
    OP_INT,
    OP_STRING,
    OP_PAIRS,
    OP_PROPERTY,
    OP_PROPERTYI,
    OP_NAME = 32,
    OP_LEVEL,
    OP_MOD,
    OP_AND = 64,
    OP_OR,
    OP_NOT,
    OP_SPAREN,
    OP_EPAREN,
    OP_EQ = 128,
    OP_NE,
    OP_LT,
    OP_LE,
    OP_GT,
    OP_GE,
    OP_WITHIN,
    OP_NONE = 255,
};

union TypeUnion {
    union {
        const char * c;  // 0x0
        float f;  // 0x0
        int i;  // 0x0
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * ppairs;  // 0x0
    };
};

class Value {
public:
    Value(unsigned int);
    void CheckType(BGSMod::Filter::OP aeType) const;
    void Set(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * aiValue);
    void Set(const char * aiValue);
    void Set(const int aiValue);
    void Set(const float aiValue);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    BGSMod::Filter::OP eOP;  // 0x0
    BGSMod::Filter::TypeUnion uValue;  // 0x8
};

class Data : public BSTStaticPrimitiveArray<char> {
public:
    static BGSMod::Filter::Data * CreateAndLoad(TESFile * apFile);
    static BGSMod::Filter::Data * Create(unsigned int auiSize, const char * apSource);
protected:
    Data(unsigned int);
};

class Source : public BaseFormComponent {
public:
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCompareFC);
    const char * QBuffer() const;
    void Set(const char *);
    static const unsigned int uiComponentType;
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;  // 0x8
};

struct TestInput {
    TestInput(const BGSMod::Filter::Data *, const BGSMod::Property::BridgeI *, const TBO_InstanceData *, void *);
    const BGSMod::Filter::Data * pFilter;  // 0x0
    const BGSMod::Property::BridgeI * pBridge;  // 0x8
    const TBO_InstanceData * pInstanceMin;  // 0x10
    void * pItem;  // 0x18
};

}  // namespace Filter

}  // namespace BGSMod
