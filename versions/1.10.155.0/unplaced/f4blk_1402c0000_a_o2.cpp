#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>


// 1.10.163: 0x1402ca968
namespace f4m_1402ca968 {
// src: reasoned from the secondary destructor slot following TESForm
class BSIAudioEffectChain
{
public:
    virtual ~BSIAudioEffectChain();
};

// src: RTTI BGSAudioEffectChain
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    virtual ~BGSAudioEffectChain();
};

// src: PC_PDB_2019 0x1402ca968 (secondary destructor thunk, owner from RTTI)
BGSAudioEffectChain::~BGSAudioEffectChain()
{
}
}   // namespace f4m_1402ca968
