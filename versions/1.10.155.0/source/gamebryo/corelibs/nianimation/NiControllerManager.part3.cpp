#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c0f020
// NiControllerManager::SetSumWeight   nicontrollermanager.cpp:744
namespace f4m_141c0f030 {
void BSCRC32_GenerateCRC(uint32_t* crc, const void* value, uint32_t seed);

// A node the map holds; the class is not identified yet.
struct Unknown141c0f030Node {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float weight;
};

// A map key: the address of a pooled string.
struct Unknown141c0f030Key {
    const char* data;
};

// One slot of the map.
struct Unknown141c0f030Entry {
    const char* key;
    Unknown141c0f030Node* value;
    Unknown141c0f030Entry* next;
};

// A hash map from pooled strings to nodes.  src: modding community (BSTScatterTable layout)
struct Unknown141c0f030Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown141c0f030Entry* sentinel;
    void* unk20;
    Unknown141c0f030Entry* entries;

    bool Find(const Unknown141c0f030Key& key, Unknown141c0f030Node*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.data, 0);
        Unknown141c0f030Entry* found = nullptr;
        if (entries) {
            Unknown141c0f030Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != nullptr;
        if (result) {
            value = found->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
class Unknown141c0f030 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    Unknown141c0f030Map nodes;

    bool NiControllerManager_SetSumWeight(const Unknown141c0f030Key& first, const Unknown141c0f030Key& second, float weight);
};

// Splits a weight between two named nodes: the first gets weight, the second the rest of 1, neither below zero.
bool Unknown141c0f030::NiControllerManager_SetSumWeight(const Unknown141c0f030Key& first, const Unknown141c0f030Key& second, float weight)
{
    Unknown141c0f030Node* firstNode;
    Unknown141c0f030Node* secondNode;
    if (nodes.Find(first, firstNode) && nodes.Find(second, secondNode)) {
        firstNode->weight = weight;
        if (firstNode->weight < 0.0f) {
            firstNode->weight = 0.0f;
        }
        secondNode->weight = 1.0f - weight;
        if (secondNode->weight < 0.0f) {
            secondNode->weight = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141c0f030

// @f4 0x141c11710
// NiBlendAccumTransformInterpolator::SetAccumulatedTransform   niblendaccumtransforminterpolator.inl:84
namespace f4m_141c11720 {
extern "C" float DAT_142c4b1f4;

// The source values.  src: reasoned name
struct SourceValues
{
    float m_fField00;
    float m_fField04;
    float m_fField08;
    float m_fField0c;
    float m_fField10;
    float m_fField14;
    float m_fField18;
    float m_fField1c;
};

// The destination values.  src: reasoned name
struct DestValues
{
    uint8_t m_auGap00[0x48];
    float m_fField48;  // 0x48
    float m_fField4c;  // 0x4c
    float m_fField50;  // 0x50
    float m_fField54;  // 0x54
    float m_fField58;  // 0x58
    float m_fField5c;  // 0x5c
    float m_fField60;  // 0x60
    float m_fField64;  // 0x64
    uint8_t m_auGap68[8];
    volatile uint8_t m_uField70; // 0x70
};

// src: reasoned name — copies the set values, skipping the unset sentinel.
void NiBlendAccumTransformInterpolator_SetAccumulatedTransform(DestValues* self, SourceValues* source)
{
    float value0 = source->m_fField00;
    float sentinel = DAT_142c4b1f4;
    if (value0 != sentinel)
    {
        self->m_fField48 = value0;
        self->m_fField4c = source->m_fField04;
        self->m_fField50 = source->m_fField08;
    }

    if (source->m_fField10 != sentinel)
    {
        self->m_fField54 = source->m_fField0c;
        self->m_fField58 = source->m_fField10;
        self->m_fField5c = source->m_fField14;
        self->m_fField60 = source->m_fField18;
    }

    if (source->m_fField1c != sentinel)
        self->m_fField64 = source->m_fField1c;

    self->m_uField70 = 1;
}
}   // namespace f4m_141c11720

// @f4 0x142af0780
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af0790 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af0790

// @f4 0x142af07a0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af07b0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af07b0
