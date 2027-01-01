#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "shared/tesforms/gameplay/tesscript.h"

class InputEvent;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace {

class ConsoleLogPrinter : public IStringForwarder {
public:
    virtual ~ConsoleLogPrinter();
    virtual void Forward(const char *) const;
};

class ConsoleMacro {
public:
    ConsoleMacro(const char *, const char *, bool);
    ConsoleMacro();
    const char *QMacro() const;
    const char *QText() const;
    int QArgumentCount() const;
    int QLineCount() const;
    bool QCommand() const;
    bool QDefault() const;
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Macro;
    BSStringT<char, -1, DynamicMemoryManagementPol> Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;
};

class ConsoleHotkey {
public:
    enum FLAGS {
        SHIFT = 1,
        CONTROL,
        ALT = 4,
    };
    ConsoleHotkey(const char *, const char *, bool);
    ConsoleHotkey();
    const char *QHotkey() const;
    const char *QCommand() const;
    INPUT_DEVICE QDevice() const;
    unsigned int QKey() const;
    unsigned int QFlags() const;
    bool QValid() const;
    bool QDefault() const;
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Hotkey;
    BSStringT<char, -1, DynamicMemoryManagementPol> Command;
    INPUT_DEVICE eDevice;
    unsigned int uiKey;
    unsigned int uiFlags;
    bool bDefault;
};

class ConsoleHotkeyManager : public BSTSingletonSDM<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver {
public:
    ConsoleHotkeyManager();
    ~ConsoleHotkeyManager();
protected:
    virtual void PerformInputProcessing(const InputEvent *);
};

}  // namespace

namespace ConsoleUtils {

enum SWF_CODE_FUNCS {
    SCF_EXECUTE_COMMAND,
    SCF_ON_HIDE_COMPLETE,
};

}  // namespace ConsoleUtils

struct ConsoleCommand {
    ConsoleCommand();
    Script Command;
    Script ForEachCommand;
};
