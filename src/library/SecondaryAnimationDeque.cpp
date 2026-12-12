#include "battle/SecondaryAnimationRender.hpp"
typedef th123::SecondaryAnimationPoint Point;
typedef std::deque<Point> PointDeque;
template Point &PointDeque::front();
template Point &PointDeque::operator[](PointDeque::size_type);
template PointDeque::iterator PointDeque::iterator::operator-(PointDeque::difference_type) const;
