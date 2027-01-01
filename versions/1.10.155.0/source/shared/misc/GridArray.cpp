#include <stdlib.h>
#include "shared/misc/gridarray.h"

GridArray::GridArray() {}

GridArray::~GridArray() {}

void GridArray::Init() {
    iCenterY = -10000;
    iCenterX = -10000;
}

void GridArray::KillAll() {
    DetachAll();
}

void GridArray::Shift(int aiCols, int aiRows) {
    unsigned int icol = 0;
    unsigned int irow = 0;
    iCenterX += aiCols;
    iCenterY += aiRows;
    if (abs(aiCols) >= iDimension || abs(aiRows) >= iDimension) {
        DetachAll();
        return;
    }
    while (aiCols) {
        if (aiCols < 0) {
            for (irow = 0; irow < iDimension; ++irow) {
                icol = iDimension - 1;
                Detach(icol, irow);
                for (; icol > 0; --icol)
                    MoveItem(icol - 1, irow, icol, irow);
                ClearItem(icol, irow);
            }
            ++aiCols;
        } else {
            for (irow = 0; irow < iDimension; ++irow) {
                icol = 0;
                Detach(icol, irow);
                for (; icol < iDimension - 1; ++icol)
                    MoveItem(icol + 1, irow, icol, irow);
                ClearItem(icol, irow);
            }
            --aiCols;
        }
    }
    while (aiRows) {
        if (aiRows < 0) {
            for (icol = 0; icol < iDimension; ++icol) {
                irow = iDimension - 1;
                Detach(icol, irow);
                for (; irow > 0; --irow)
                    MoveItem(icol, irow - 1, icol, irow);
                ClearItem(icol, irow);
            }
            ++aiRows;
        } else {
            for (icol = 0; icol < iDimension; ++icol) {
                irow = 0;
                Detach(icol, irow);
                for (; irow < iDimension - 1; ++irow)
                    MoveItem(icol, irow + 1, icol, irow);
                ClearItem(icol, irow);
            }
            --aiRows;
        }
    }
}
