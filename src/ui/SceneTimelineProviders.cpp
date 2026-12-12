// Native timeline list, sprite deque, texture-handle deque and event-tree providers.
#include "ui/RenderTimeline.hpp"
#include "ui/SceneTimelineEntries.hpp"
#include <map>
typedef std::list<th123::RenderTimelineEntry> TimelineList;
typedef std::deque<CSpriteEx> SpriteDeque;
typedef std::deque<th123::DesignTextureHandle> HandleDeque;
typedef th123::SceneTimelineEntries::_Mybase EventTree;
template void TimelineList::push_back(const th123::RenderTimelineEntry &);
template void SpriteDeque::push_back(const CSpriteEx &);
template CSpriteEx &SpriteDeque::back();
template th123::DesignTextureHandle &HandleDeque::back();
template void HandleDeque::push_back(const th123::DesignTextureHandle &);
template std::pair<EventTree::iterator,bool> EventTree::insert(const th123::SceneInterpolationEntry24 &);
