#include "assets/TextureManagerLifetime.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "ui/DesignObjects.hpp"

namespace th123 {
void CDesignBase::virtual_cleanup()
{
    while (!objects_14.empty()) {
        delete reinterpret_cast<CDesignObjectBase *>(objects_14.back());
        objects_14.pop_back();
    }
    for (unsigned index = 0; index < texture_handles_04.size(); ++index)
        g_texture_manager.release(texture_handles_04.at(index));
    texture_handles_04.clear();
}
}
