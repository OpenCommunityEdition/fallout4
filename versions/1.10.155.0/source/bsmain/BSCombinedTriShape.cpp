#include "bsmain/bscombinedtrishape.h"
#include "bssystem/bsfixedstring.h"

void BSCombinedTriShape::TextureFileNameArray::SetAt(unsigned int aIndex, const BSFixedString &arString) {
    pData[aIndex] = arString;
}
