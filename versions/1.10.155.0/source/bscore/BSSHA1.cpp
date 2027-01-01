#include "bscore/bssha1.h"

namespace BSSHA1 { void Generate(unsigned char *apDest, const void *apData, unsigned __int64 aLen); }

BSSHA1::Value::Value(const void *apData, unsigned __int64 aLen) {
    BSSHA1::Generate(MD, apData, aLen);
}
