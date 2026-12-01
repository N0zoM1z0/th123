#pragma once

namespace th123 {

class CLoadingWatch {
public:
    virtual ~CLoadingWatch();

    virtual void on_scene_enter(int previous_scene);
};

} // namespace th123
