#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>


// 1.10.163: 0x140141f68
namespace f4m_140141f68 {
struct BGSKeywordFormPrimaryBase_140141f68 {
    virtual ~BGSKeywordFormPrimaryBase_140141f68();
};

struct BGSKeywordFormSecondaryBase_140141f68 {
    virtual ~BGSKeywordFormSecondaryBase_140141f68();
};

class BGSKeywordForm : public BGSKeywordFormPrimaryBase_140141f68, public BGSKeywordFormSecondaryBase_140141f68 {
public:
    // src: RTTI 0x140141f68
    virtual ~BGSKeywordForm();
};


template <class T>
void InstantiateVtable_140141f68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140141f68<BGSKeywordForm>();
}   // namespace f4m_140141f68
