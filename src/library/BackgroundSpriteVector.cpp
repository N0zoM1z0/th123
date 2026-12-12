#include "battle/BackgroundBase.hpp"
typedef std::vector<CEffectSprite> SpriteVector;
template void SpriteVector::_Assign_n(SpriteVector::size_type, const CEffectSprite &);
template SpriteVector::iterator SpriteVector::erase(SpriteVector::iterator, SpriteVector::iterator);
template void SpriteVector::_Insert_n(SpriteVector::iterator, SpriteVector::size_type, const CEffectSprite &);
