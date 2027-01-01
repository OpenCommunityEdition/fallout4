#pragma once

namespace MagicSystem {

enum Delivery {
    SELF,
    TOUCH,
    AIMED,
    TARGET_ACTOR,
    TARGET_LOCATION,
    DELIVERY_COUNT,
};

enum CastingType {
    CONSTANT_EFFECT,
    FIRE_AND_FORGET,
    CONCENTRATION,
    CASTING_COUNT,
};

enum CastingSource {
    LEFT_HAND,
    RIGHT_HAND,
    OTHER,
    INSTANT,
    CASTING_SOURCE_COUNT,
};

enum SpellType {
    SPELL,
    DISEASE,
    POWER,
    LESSER_POWER,
    ABILITY,
    POISON,
    ENCHANTMENT,
    POTION,
    WORTCRAFT,
    LEVELED_SPELL,
    ADDICTION,
    VOICE_POWER,
    STAFF_ENCHANTMENT,
    SCROLL,
    SPELL_TYPE_COUNT,
};

enum ProjectileType {
    BALL,
    BOLT,
    SPRAY,
    FOG,
    PROJECTILE_TYPE_COUNT,
};

enum SoundID {
    ESSID_DRAWSHEATHE_LPM,
    ESSID_CHARGE,
    ESSID_READY_LOOP,
    ESSID_RELEASE,
    ESSID_CAST_LOOP,
    ESSID_HIT,
    ESSID_COUNT,
};

}  // namespace MagicSystem
