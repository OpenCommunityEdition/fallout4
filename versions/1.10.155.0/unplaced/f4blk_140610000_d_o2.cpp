#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>


// 1.10.163: 0x14061d8f4
namespace f4m_14061d8f4 {
// src: reasoned from the two deleting destructor entries of TESTopic.
// Expose the deletion flags explicitly on both sides of the override.
class TopicForm : public TESForm
{
public:
    virtual void* FUN_14061da70(unsigned int flags) = 0;
};

class TopicFullName
{
public:
    virtual void* FUN_14061da70(unsigned int flags) = 0;
};

// src: PC_PDB_2019 0x14061d8f4
// src: RTTI TESTopic, secondary deleting destructor thunk
template <class Form, class FullName>
class TopicDeletion : public Form, public FullName
{
public:
    TopicDeletion() {}
    virtual void* FUN_14061da70(unsigned int flags);
};
template TopicDeletion<TopicForm, TopicFullName>::TopicDeletion();
}   // namespace f4m_14061d8f4
