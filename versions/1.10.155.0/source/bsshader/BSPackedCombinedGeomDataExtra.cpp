
namespace {

unsigned int CalcNumberOfAlignedPrimitivePerShape(unsigned int aNbPrimitives, unsigned int aPrimitiveAlignment) {
    return aPrimitiveAlignment * ((aNbPrimitives - 1) / aPrimitiveAlignment + 1);
}

}  // namespace
