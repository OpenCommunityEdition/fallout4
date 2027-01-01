#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <ctype.h>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1412b4cd0
// TitleSequenceMenu::ProcessMessage   titlesequencemenu.cpp:39
namespace f4m_1412b4ce0 {
class BSFixedString {
public:
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Movie {
public:
    bool IsAvailable(const char* path) const;
};

class Value {
    enum ValueType { Undefined = 0, Managed = 0x40 };
public:
    explicit Value(ValueType valueType = Undefined) : objectInterface(nullptr), type(valueType) {}
    ~Value() {
        if (IsManaged())
            ReleaseManagedValue();
    }

    bool GotoAndPlay(unsigned int frame) { return objectInterface->GotoAndPlay(object, frame, false); }

private:
    bool IsManaged() const { return (type & Managed) == Managed; }
    void ReleaseManagedValue() {
        objectInterface->ObjectRelease(this, object);
        objectInterface = nullptr;
    }
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool GotoAndPlay(void* object, unsigned int frame, bool stop);
    };
    ObjectInterface* objectInterface;
    ValueType type;
    void* object;
    void* auxiliaryData;
};
static_assert(sizeof(Value) == 0x20, "GFx value layout");
}
}

extern "C" bool GFx_Movie_GetVariable(const Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value,
                              const char* path);
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

inline void Lowercase(char* text, unsigned int capacity) {
    for (unsigned int index = 0; text[index]; ++index) {
        if (index >= capacity)
            break;
        text[index] = static_cast<char>(tolower(text[index]));
    }
}

enum UI_MESSAGE_TYPE { kUpdate = 0 };
enum UI_MESSAGE_RESULTS { kHandled = 0, kPassOn = 2 };

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;

    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class BSUIMessageData : public UIMessage {
public:
    void* argument;
    BSFixedString string;
};

class IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);

protected:
    unsigned char menuState[0x38];
    Scaleform::GFx::Movie* movie;
};

class TitleSequenceMenu : public IMenu {
public:
    UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message) override;
};

// src: PC_PDB_2019 0x1412b4ce0
UI_MESSAGE_RESULTS TitleSequenceMenu::ProcessMessage(UIMessage& message) {
    UI_MESSAGE_RESULTS result = kPassOn;
    if (message.type == kUpdate && message.GetData()) {
        result = kHandled;
        Scaleform::GFx::Value clip;
        const BSUIMessageData& data = *static_cast<const BSUIMessageData*>(message.GetData());
        char path[260];
        FormatTextBuffer(path, sizeof(path), "_root.%s", data.string.QString());
        Lowercase(path, sizeof(path));

        if (movie->IsAvailable(path)) {
            GFx_Movie_GetVariable(*movie, &clip, path);
            clip.GotoAndPlay(1);
        }
    }
    return result;
}
}   // namespace f4m_1412b4ce0
