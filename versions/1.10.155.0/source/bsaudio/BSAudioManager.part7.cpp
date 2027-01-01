#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141acb880
// BSAudioManager::CategoryFade   bsaudiomanager.cpp:1758
namespace f4m_141acb890 {
class BSISoundCategory;

namespace BSISoundCategoryUtils {
enum FadeType : unsigned int;
}

extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int etMemContextS;

namespace {
const unsigned int kAudioMessageMemoryCategory = 0x2e;
const unsigned int kCategoryFadeMessage = 0x2f;
const unsigned int kAudioReady = 1;

class AudioMessageMemoryContext {
public:
    explicit AudioMessageMemoryContext(unsigned int category) : previousCategory(etMemContextS)
    {
        etMemContextS = category;
    }

    ~AudioMessageMemoryContext() { etMemContextS = previousCategory; }

private:
    unsigned int previousCategory;
};
}

class BSSoundMessage {
public:
    void SetCategoryFade(const BSISoundCategory* fadeCategory, unsigned short fadeDuration,
                         unsigned short fadeDelay, float fadeType)
    {
        payload.Set(fadeDuration, fadeCategory);
        target = 0;
        callback = 0;
        callbackData = 0;
        type = kCategoryFadeMessage;
        delay = fadeDelay;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[0] = fadeType;
    }

private:
    struct CategoryPayload {
        uint64_t duration;
        const BSISoundCategory* category;

        void Set(uint64_t fadeDuration, const BSISoundCategory* fadeCategory)
        {
            category = fadeCategory;
            duration = fadeDuration;
        }
    };

    float position[3];
    CategoryPayload payload;
    NiAVObject* target;
    void* callback;
    void* callbackData;
    unsigned int delay;
    unsigned int type;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class BSAudioManager {
public:
    void CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                      unsigned short delay, unsigned short duration);

private:
    int commandListIndex;
    SoundMessageList* commandLists[2];
    SoundMessageStack* freeMessages;
    char unused[0x1ec];
    unsigned int flags;
};

// src: PC_PDB_2019 0x141acb890
void BSAudioManager::CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                                 unsigned short delay, unsigned short duration)
{
    if (!category) {
        return;
    }

    const float messageFadeType = static_cast<float>(fadeType);
    if (flags & kAudioReady) {
        DAT_145b0d300.Lock();
        BSSoundMessage* message;
        {
            AudioMessageMemoryContext memoryContext(kAudioMessageMemoryCategory);
            BSAutoLock<BSSpinLock> freeMessagesLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }

        if (message) {
            message->SetCategoryFade(category, duration, delay, messageFadeType);
        }
        commandLists[commandListIndex]->AddTail(message);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb890

// @f4 0x141acbf40
// BSAudioManager::VolumeChanged   bsaudiomanager.cpp:1581
namespace f4m_141acbf50 {
struct RenderCommand {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t type;
};

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct Target_141acbf50 {
    int32_t index;
    uint32_t pad04;
    RenderCommandList* lists[2];
    void* unk18;
    uint8_t unk20[0x1ec];
    uint32_t flags;

    void Fn();
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSSpinLock DAT_145b0d300;
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" RenderCommand* SoundMessageStack_Pop(void* a);

struct AutoMemContext_141acbf50 {
    explicit AutoMemContext_141acbf50(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext_141acbf50() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

void Target_141acbf50::Fn() {
    if (flags & 1) {
        DAT_145b0d300.Lock();
        RenderCommand* cmd;
        {
            AutoMemContext_141acbf50 ctx(0x2e);
            DAT_145b0d300.Lock();
            cmd = SoundMessageStack_Pop(unk18);
            DAT_145b0d300.Unlock();
        }
        if (cmd) {
            cmd->unk10 = 0;
            cmd->unk18 = 0;
            cmd->unk20 = 0;
            cmd->unk28 = 0;
            cmd->unk30 = 0;
            cmd->unk38 = 0;
            cmd->type = 0x11;
            cmd->x = NiPoint3_ZERO;
            cmd->y = DAT_145c08da4;
            cmd->z = DAT_145c08da8;
        }
        lists[index]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acbf50
