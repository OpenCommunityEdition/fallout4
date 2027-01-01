#pragma once

struct RESPONSE_DATA_OLD {
    RESPONSE_DATA_OLD();
    unsigned int uiUnused;  // 0x0
    unsigned int uiEmotionValue;  // 0x4
    unsigned int uiConversationTopic;  // 0x8
    unsigned char ucResponseID;  // 0xc
    unsigned int uiVoiceSound;  // 0x10
    bool bUseEmotion;  // 0x14
    unsigned short uiPercent;  // 0x16
};
