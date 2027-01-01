#pragma once
#include "game/interface/uimessagedata.h"

class LooksMenu;

namespace LooksMenuUtils {

enum AS_MENU_MODE {
    START_MODE,
    FACE_MODE,
    BODY_MODE,
    POSITION_MODE,
    HAIR_MODE,
    DETAILS_MODE,
    FEATURE_MODE,
};

enum AS_STEPPER_TYPE {
    AST_HAIR,
    AST_HAIR_COLOR,
    AST_BEARD,
    AST_EYES,
    AST_EXTRAS,
    AST_COLOR,
    AST_MORPHS,
};

enum SWF_LOOKS_CODE_FUNCS {
    SLCF_CONFIRM_AND_CLOSE,
    SLCF_CHANGE_SEX,
    SLCF_CHANGE_CHARACTER_PRESET,
    SLCF_HIGHLIGHT_BONE_REGION,
    SLCF_CLEAR_BONE_REGION_TINT,
    SLCF_CHANGE_BONE_REGION_AXIS,
    SLCF_CHANGE_BONE_REGION_MORPH_SLIDER,
    SLCF_CHANGE_PRESET,
    SLCF_CHANGE_PRESET_INTENSITY,
    SLCF_GET_LAST_CHARACTER_PRESET,
    SLCF_START_BODY_EDIT,
    SLCF_END_BODY_EDIT,
    SLCF_SET_SCULPT_MODE,
    SLCF_SET_FEATURE_MODE,
    SLCF_SET_BUMPERS_REPEAT,
    SLCF_CHANGE_BEARD,
    SLCF_CHANGE_HAIR_STYLE,
    SLCF_CHANGE_HAIR_COLOR,
    SLCF_CHANGE_COLOR,
    SLCF_GET_STEPPER_MAX,
    SLCF_GET_STEPPER_CURRENT,
    SLCF_NOTIFY_FOR_WITTY_BANTER,
    SLCF_SET_HAIR_HIGHLIGHT,
    SLCF_CREATE_UNDO_POINT,
    SLCF_UNDO_LAST_ACTION,
    SLCF_CREATE_SAVE_POINT,
    SLCF_LOAD_LAST_SAVE,
    SLCF_GET_DETAIL_INTENSITY,
    SLCF_SET_DETAIL_INTENSITY,
    SLCF_GET_DETAIL_COLOR_COUNT,
    SLCF_GET_DETAIL_COLOR,
    SLCF_SET_DETAIL_COLOR,
    SLCF_CLEAR_DETAILS,
    SLCF_CLEAR_TEMPORARY_DETAIL,
    SLCF_GET_HAS_DETAILS_APPLIED,
    SLCF_GET_FEATURE_DATA,
    SLCF_GET_EXTRA_GROUP_NAME,
    SLCF_CLEAR_PICK_DATA,
    SLCF_WEIGHT_POINT_CHANGE,
};

class ExitConfirmCallback : public IMessageBoxCallback {
public:
    ExitConfirmCallback(bool * apChangesCanceled);
    virtual void operator()(char acButtonPressed);
private:
    bool * pChangesCanceled;  // 0x10
};

class ChangePresetConfirmCallback : public IMessageBoxCallback {
public:
    ChangePresetConfirmCallback(LooksMenu & arThisMenu, unsigned int aNewPresetIndex);
    virtual void operator()(char acButtonPressed);
private:
    LooksMenu & rThisMenu;  // 0x10
    unsigned int NewPresetIndex;  // 0x18
};

}  // namespace LooksMenuUtils
