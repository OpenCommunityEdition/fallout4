#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsttuple.h"
#include "bscore/bsstring.h"
#include "bscore/bststaticprimitivearray.h"
#include "shared/formcomponents/baseformcomponent.h"

#undef BS_FILE
#ifdef BS_ALT_BGSMOD_FILTER   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/FormComponents/BGSMod_Filter.h"
#elif defined(BS_ALT2_BGSMOD_FILTER)
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formcomponents\\BGSMod_Filter.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\objects\\../../FormComponents/BGSMod_Filter.h"
#endif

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
        const char *c;
        float f;
        int i;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *ppairs;
    };
};

class Value {
public:
    Value(unsigned int) : eOP(BGSMod::Filter::OP_NONE) { uValue.c = 0; }
    void CheckType(BGSMod::Filter::OP aeType) const { BSASSERT(118, eOP == aeType, "Type error"); }
    void Set(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *aiValue) {
        eOP = BGSMod::Filter::OP_PAIRS;
        uValue.ppairs = aiValue;
    }
    void Set(const char *aiValue) {
        eOP = BGSMod::Filter::OP_STRING;
        uValue.c = aiValue;
    }
    void Set(const int aiValue) {
        eOP = BGSMod::Filter::OP_INT;
        uValue.i = aiValue;
    }
    void Set(const float aiValue) {
        eOP = BGSMod::Filter::OP_FLOAT;
        uValue.f = aiValue;
    }
    operator float() const {
        CheckType(BGSMod::Filter::OP_FLOAT);
        return uValue.f;
    }
    operator int() const {
        CheckType(BGSMod::Filter::OP_INT);
        return uValue.i;
    }
    operator bool() const {
        CheckType(BGSMod::Filter::OP_INT);
        return uValue.i != 0;
    }
    operator const char *() const {
        CheckType(BGSMod::Filter::OP_STRING);
        return uValue.c;
    }
    operator BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *() const {
        CheckType(BGSMod::Filter::OP_PAIRS);
        return uValue.ppairs;
    }
    BGSMod::Filter::OP eOP;
    BGSMod::Filter::TypeUnion uValue;
};

class Data : public BSTStaticPrimitiveArray<char> {
public:
    static BGSMod::Filter::Data *CreateAndLoad(TESFile *apFile);
    static BGSMod::Filter::Data *Create(unsigned int auiSize, const char *apSource);
protected:
    Data(unsigned int);
};

class Source : public BaseFormComponent {
public:
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCompareFC);
    const char *QBuffer() const { return cBuffer.QString(); }
    void Set(const char *);
    static const unsigned int uiComponentType = 'IFMC';
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;
};

struct TestInput {
    TestInput(const BGSMod::Filter::Data *, const BGSMod::Property::BridgeI *, const TBO_InstanceData *, void *);
    const BGSMod::Filter::Data *pFilter;
    const BGSMod::Property::BridgeI *pBridge;
    const TBO_InstanceData *pInstanceMin;
    void *pItem;
};

}  // namespace Filter

}  // namespace BGSMod
