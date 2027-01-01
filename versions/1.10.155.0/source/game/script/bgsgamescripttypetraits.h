#pragma once
#include "bsdevices/bsinputenablemanager.h"

namespace GameScript { namespace Internal { struct BSInputEnableLayerWrapper; }}

namespace GameScript {

namespace Internal {

struct BSInputEnableLayerWrapper : public BSInputEnableLayer {
private:
    BSInputEnableLayerWrapper(const GameScript::Internal::BSInputEnableLayerWrapper &);
    BSInputEnableLayerWrapper(unsigned int);
    GameScript::Internal::BSInputEnableLayerWrapper & operator=(const GameScript::Internal::BSInputEnableLayerWrapper &);
public:
    static const unsigned int uiTypeID;
};

}  // namespace Internal

}  // namespace GameScript
