#include "DesignObjects.hpp"

// The base sprite is initialized before the gauge's value adapter. The
// design object's loader builds the gauge in place at +0x18.
CGage::CGage() : value_a0(0)
{
}

CDesignGage::CDesignGage()
{
}
