#pragma once

struct RESPONSE_DATA_OLD {
    RESPONSE_DATA_OLD();
    unsigned int uiUnused;
    unsigned int uiEmotionValue;
    unsigned int uiConversationTopic;
    unsigned char ucResponseID;
    unsigned int uiVoiceSound;
    bool bUseEmotion;
    unsigned short uiPercent;
};
