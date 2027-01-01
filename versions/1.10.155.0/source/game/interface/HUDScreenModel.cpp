#include "game/interface/hudscreenmodel.h"
#include "game/interface/interface3drenderer.h"

Interface3D::Renderer *HUDScreenModel::GetRenderer() {
    return Interface3D::Renderer::GetByName(CustomRendererName);
}
