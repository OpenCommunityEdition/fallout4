#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocationreftype.h"

BGSLocationRefType::~BGSLocationRefType() {
    BGSKeyword::ClearData();
}
