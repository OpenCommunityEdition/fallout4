#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include "Setting.h"

// @f4 0x140a4e540
// HUDMeterBase::SetLabel   hudmeterbase.cpp:79
namespace f4m_140a4e550 {
// src: PC_PDB_2019 0x140a4e550
class BSFixedStringCS {
public:
    const char* data;
    BSFixedStringCS(const char*);
    BSFixedStringCS(const BSFixedStringCS&);
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
};
namespace Scaleform { namespace GFx { class Value { char state[32]; }; } }
namespace UIUtils { void SetText(Scaleform::GFx::Value&,const char*,bool,bool); }
struct CachedLabel {
    BSFixedStringCS label;
    bool present;
    bool Set(const BSFixedStringCS& incoming) {
        unsigned unchanged = present && label.data == incoming.data ? 1u : 0u;
        bool changed = !static_cast<unsigned char>(unchanged);
        if (changed) {
            if (present) label = incoming;
            else { new (&label) BSFixedStringCS(incoming); present = true; }
        }
        return changed;
    }
};
class HUDMeterBase {
    char meterState[0x100];
    Scaleform::GFx::Value text;
    char otherValues[0x210-sizeof(Scaleform::GFx::Value)];
    CachedLabel cached;
protected:
    void SetLabel(const char*,bool);
};
void HUDMeterBase::SetLabel(const char* label,bool upperCase) {
    BSFixedStringCS nextLabel(label);
    if (cached.Set(nextLabel)) UIUtils::SetText(text,cached.label.QString(),false,upperCase);
}
}   // namespace f4m_140a4e550
