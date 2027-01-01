#include "bscore/bsassert.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "game/debug/debugtextpages/debugtextmods.local.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\ListBox.cpp"
unsigned int ListBox::Column::uiIndexS = 0;

ListBox::~ListBox() {
    ClearArray(pColumnA, true);
}

void ListBox::SetText(const char **appText, unsigned int auiStartIndex, unsigned int auiCount) {
    unsigned int uiend = auiCount ? auiStartIndex + auiCount : pColumnA.QSize();
    for (unsigned int I = auiStartIndex; I < uiend; ++I)
        SetText(I, appText[I]);
}

void ListBox::ShowHide(bool abTF) {
    ColumnShowHide csh(abTF);
    pColumnA.ForEach(csh);
}

void ListBox::Column::SetText(const char *apText) {
    if (pList)
        pList->SetText(apText, false);
}
