#pragma once

namespace Scaleform {

class KeyModifiers {
public:
    KeyModifiers(unsigned char aucValue) : States(aucValue | 0x80) {}
    KeyModifiers() : States(0) {}
    void Reset();
    bool IsShiftPressed() const { return States & 1; }
    bool IsCtrlPressed() const { return (States >> 1) & 1; }
    bool IsAltPressed() const { return (States >> 2) & 1; }
    bool IsCapsToggled() const { return (States >> 3) & 1; }
    bool IsNumToggled() const { return (States >> 4) & 1; }
    bool IsScrollToggled() const { return (States >> 5) & 1; }
    bool IsExtendedKey() const { return (States >> 6) & 1; }
    bool IsSpecialKeyPressed() const { return (States & 0x7) != 0; }
    void SetShiftPressed(bool abValue) {
        if (abValue)
            States |= 1;
        else
            States &= ~0x1;
    }
    void SetCtrlPressed(bool abValue) {
        if (abValue)
            States |= 2;
        else
            States &= ~0x2;
    }
    void SetAltPressed(bool abValue) {
        if (abValue)
            States |= 4;
        else
            States &= ~0x4;
    }
    void SetCapsToggled(bool abValue) {
        if (abValue)
            States |= 8;
        else
            States &= ~0x8;
    }
    void SetNumToggled(bool abValue) {
        if (abValue)
            States |= 0x10;
        else
            States &= ~0x10;
    }
    void SetScrollToggled(bool abValue) {
        if (abValue)
            States |= 0x20;
        else
            States &= ~0x20;
    }
    void SetExtendedKey(bool);
    bool IsInitialized() const { return States != 0; }
    unsigned char States;  // 0x0
};

}  // namespace Scaleform
