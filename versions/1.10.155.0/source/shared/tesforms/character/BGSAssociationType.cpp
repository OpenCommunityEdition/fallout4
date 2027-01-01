#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/bgsassociationtype.h"

void BGSAssociationType::InitializeData() {
    uiFlags = 0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j)
            pAssociationLabel[i][j] = BSFixedStringCS(0);
    }
}
