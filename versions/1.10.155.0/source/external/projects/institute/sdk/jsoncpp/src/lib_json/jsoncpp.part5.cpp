#include "f4_common.h"
#include <sstream>
#include <stdlib.h>
#include <assert.h>
#include <string>
#include <map>
#include <algorithm>
#include <string.h>
#include <stdint.h>

// @f4 0x14148bb70
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument const *> > >::operator*   vector:65
namespace f4m_14148bb80 {
__int64 std_Vector_const_iterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bb80

// @f4 0x14148bb90
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument> > >::operator*   vector:65
namespace f4m_14148bba0 {
__int64 std_Vector_const_iterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bba0

// @f4 0x14148beb0
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument> > >::operator++   vector:95
namespace f4m_14148bec0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_const_iterator_op_increment_2(Obj* self) { self->m_value += 0x28; return self; }
}   // namespace f4m_14148bec0
