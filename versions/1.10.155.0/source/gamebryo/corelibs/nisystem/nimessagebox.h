#pragma once

class NiMessageBox {
public:
    static void SetMessageBoxFunction(unsigned int (*)(const char *, const char *, void *));
    static unsigned int (*GetMessageBoxFunction())(const char *, const char *, void *);
    static unsigned int DisplayMessage(const char *pcText, const char *pcCaption, void *pvExtraData);
    static unsigned int DefaultMessageBox(const char *, const char *, void *);
protected:
    static unsigned int (*ms_pfnMessageBox)(const char *, const char *, void *);
};

#include "gamebryo/corelibs/nisystem/nimessagebox.inl"
