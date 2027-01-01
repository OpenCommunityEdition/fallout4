#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256ca50
// std::unique_ptr<char [0],std::default_delete<char [0]> >::operator=   memory:1517
namespace f4m_14256ca60 {
void op_delete_array(void* object);

// Moves the object the source holder owns into the target holder: the source is cleared, and the target's old object
// is released with op_delete_array unless it is the same one. Returns the target.
void** std_unique_ptr_op_assign(void** target, void** source)
{
    if (target != source) {
        void* moved = *source;
        *source = 0;
        if (moved != *target) {
            op_delete_array(*target);
            *target = moved;
        }
    }
    return target;
}
}   // namespace f4m_14256ca60

// @f4 0x14256cbe0
// std::unique_ptr<char [0],std::default_delete<char [0]> >::reset   memory:1540
namespace f4m_14256cbf0 {
void op_delete_array(void* object);

// Releases the object the holder points to with op_delete_array and clears the holder.
void std_unique_ptr_reset(void** holder)
{
    if (*holder) {
        op_delete_array(*holder);
        *holder = 0;
    }
}
}   // namespace f4m_14256cbf0
