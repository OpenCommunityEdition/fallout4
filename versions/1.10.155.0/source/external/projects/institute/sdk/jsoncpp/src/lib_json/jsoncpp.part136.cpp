// @f4 0x141494e00
// std::deque<Json::Value *,std::allocator<Json::Value *> >::end   deque:1269
#include "f4_common.h"
#include <deque>

namespace Json {
// A JSON value.  src: modding community (Buffout 4 PDB)
class Value;
}

// std::deque<Json::Value*>::end  // src: modding community (Buffout 4 PDB)
template std::deque<Json::Value*>::iterator std::deque<Json::Value*>::end();
