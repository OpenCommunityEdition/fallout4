#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "shared/tesforms/gameplay/tesscript.h"

class InputEvent;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace `anonymous-namespace' {

class ConsoleLogPrinter : public IStringForwarder {
public:
    virtual ~ConsoleLogPrinter();
    virtual void Forward(const char *) const;
};

class ConsoleMacro {
public:
    ConsoleMacro(const char *, const char *, bool);
    ConsoleMacro();
    const char * QMacro() const;
    const char * QText() const;
    int QArgumentCount() const;
    int QLineCount() const;
    bool QCommand() const;
    bool QDefault() const;
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Macro;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> Text;  // 0x10
    int iArgumentCount;  // 0x20
    int iLineCount;  // 0x24
    bool bCommand;  // 0x28
    bool bDefault;  // 0x29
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
    const char * QHotkey() const;
    const char * QCommand() const;
    INPUT_DEVICE QDevice() const;
    unsigned int QKey() const;
    unsigned int QFlags() const;
    bool QValid() const;
    bool QDefault() const;
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> Hotkey;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> Command;  // 0x10
    INPUT_DEVICE eDevice;  // 0x20
    unsigned int uiKey;  // 0x24
    unsigned int uiFlags;  // 0x28
    bool bDefault;  // 0x2c
};

class ConsoleHotkeyManager : public BSTSingletonSDM<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver {
public:
    ConsoleHotkeyManager();
    ~ConsoleHotkeyManager();
protected:
    virtual void PerformInputProcessing(const InputEvent *);
};

}  // namespace `anonymous-namespace'

namespace ConsoleUtils {

enum SWF_CODE_FUNCS {
    SCF_EXECUTE_COMMAND,
    SCF_ON_HIDE_COMPLETE,
};

}  // namespace ConsoleUtils

struct ConsoleCommand {
    ConsoleCommand();
    Script Command;  // 0x0
    Script ForEachCommand;  // 0x80
};
