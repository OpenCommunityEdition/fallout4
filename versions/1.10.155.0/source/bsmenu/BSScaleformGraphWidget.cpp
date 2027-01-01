#include "bsmenu/bsscaleformgraphwidget.h"

BSScaleformGraphWidget::~BSScaleformGraphWidget() {}

void BSScaleformGraphWidget::SetLineColor(unsigned int auiColor) {
    uiLineColor = auiColor;
}

void BSScaleformGraphWidget::SetLineWidth(unsigned char aucWidth) {
    ucLineWidth = aucWidth;
}
