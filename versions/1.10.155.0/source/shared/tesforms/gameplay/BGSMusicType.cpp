
namespace {

void UnPackPriorityAndDucking(unsigned int auiValue, unsigned char &aucPriority, unsigned short &ausDucking) {
    aucPriority = auiValue;
    ausDucking = auiValue >> 16;
}

}  // namespace
