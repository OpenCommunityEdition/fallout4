#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace std {

unsigned char *_Fill_n(unsigned char *_Dest, unsigned __int64 _Count, unsigned char _Val) {
    memset(_Dest, _Val, _Count);
    return &_Dest[_Count];
}

}  // namespace std
