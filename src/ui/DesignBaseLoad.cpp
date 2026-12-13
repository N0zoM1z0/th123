// TH123 JP 1.10a design-file loader. The gauge initializer and rectangle
// vector construction are exact; the loader itself remains context.
#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"
#include "DesignTextureRectangle.hpp"
#include "assets/FileReader.hpp"
#include "assets/TextureManagerLifetime.hpp"

#include <stdlib.h>
#include <string.h>

// The checked SDK providers are shared, out-of-line instantiations.
typedef std::vector<th123::DesignTextureHandle> DesignTextureVector;
extern template void DesignTextureVector::_Assign_n(DesignTextureVector::size_type,
    const th123::DesignTextureHandle &);
extern template th123::DesignTextureRectangle *std::_Allocate<th123::DesignTextureRectangle>(
    std::size_t, th123::DesignTextureRectangle *);
extern template void std::_Uninit_fill_n(th123::DesignTextureRectangle *, unsigned,
    const th123::DesignTextureRectangle &, std::allocator<th123::DesignTextureRectangle> &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
extern template void th123::DesignTextureRectangles::_Tidy();

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

#pragma float_control(except, off, push)

namespace th123 {

static void __stdcall initialize_design_gage(CGage *gage,
    int mode, DesignTextureHandle handle, int width, int height)
{
    gage->texture_width_78 = static_cast<float>(width);
    gage->fill_mode_9c = mode;
    gage->texture_height_7c = static_cast<float>(height);
    gage->pivot_x_80 = 0;
    gage->pivot_y_84 = 0;
    gage->value_04 = handle;
    unsigned int texture_width, texture_height;
    g_texture_manager.get_texture_size(handle, &texture_width, &texture_height);
    gage->u_span_94 = static_cast<float>(width) / texture_width;
    gage->v_span_98 = static_cast<float>(height) / texture_height;
    float left = 0.0f / texture_width;
    gage->vertices_08[0].u = left;
    float top = 0.0f / texture_height;
    gage->vertices_08[0].v = top;
    float right = static_cast<float>(width) / texture_width;
    gage->vertices_08[1].u = right;
    gage->vertices_08[1].v = top;
    gage->vertices_08[2].u = left;
    float bottom = static_cast<float>(height) / texture_height;
    gage->vertices_08[2].v = bottom;
    gage->vertices_08[3].v = bottom;
    gage->vertices_08[3].u = right;
    gage->vertices_08[0].color = gage->vertices_08[1].color =
        gage->vertices_08[2].color = gage->vertices_08[3].color = ~0u;
    gage->vertices_08[0].z = gage->vertices_08[1].z =
        gage->vertices_08[2].z = gage->vertices_08[3].z = 0.5f;
    gage->vertices_08[0].rhw = gage->vertices_08[1].rhw =
        gage->vertices_08[2].rhw = gage->vertices_08[3].rhw = 1;
    gage->scale_x_88 = gage->scale_y_8c = 1;
    gage->angle_90 = 0;
}

void CDesignBase::load(const char *path)
{
    FileReaderOwner file;
    file.open(path);
    char directory[260], filename[260], texture_path[260];
    _splitpath_s(path, 0, 0, directory, 260, 0, 0, filename, 256);
    CFileReader *reader = file.reader;
    unsigned int signature, texture_count;
    reader->read(&signature, 4);
    reader->read(&texture_count, 4);
    DesignTextureRectangle zero_rectangle = {0, 0, 0, 0};
    DesignTextureRectangles rectangles(texture_count, zero_rectangle);
    texture_handles_04.assign(texture_count, 0);
    for (unsigned int index = 0; index < texture_count; ++index) {
        memset(filename, 0, sizeof(filename));
        unsigned int filename_size;
        reader->read(&filename_size, 4);
        reader->read(filename, filename_size);
        wsprintfA(texture_path, "%s%s", directory, filename);
        texture_handles_04.at(index) = g_texture_manager.load_texture(texture_path, 0, 0);
        reader->read(&rectangles.at(index).x, 4);
        reader->read(&rectangles.at(index).y, 4);
        reader->read(&rectangles.at(index).width, 4);
        reader->read(&rectangles.at(index).height, 4);
    }
    unsigned int object_count;
    reader->read(&object_count, 4);
    for (unsigned int index = 0; index < object_count; ++index) {
        unsigned int object_id;
        signed char kind;
        reader->read(&object_id, 4);
        reader->read(&kind, 1);
        int coordinate;
        switch (kind) {
        case 0: {
            CDesignSprite *object = new CDesignSprite;
            unsigned int texture;
            reader->read(&texture, 4);
            const DesignTextureRectangle &rectangle = rectangles[texture];
            object->sprite_18.set_texture_options(texture_handles_04[texture],
                rectangle.x, rectangle.y, rectangle.width, rectangle.height,
                -rectangle.x, -rectangle.y);
            reader->read(&coordinate, 4);
            object->x_0c = static_cast<float>(coordinate);
            reader->read(&coordinate, 4);
            object->y_10 = static_cast<float>(coordinate);
            unsigned int flags;
            reader->read(&flags, 4);
            if (flags & 1) {
                object->sprite_18.scale_x_88 = -1;
                object->sprite_18.scale_y_8c = 1;
            }
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id,
                    reinterpret_cast<UiDesignObject *>(object)));
                object->enabled_14 = false;
            }
            objects_14.push_back(reinterpret_cast<UiDesignObject *>(object));
            break;
        }
        case 1: {
            CDesignObjectBase *object = new CDesignObjectBase;
            reader->read(&coordinate, 4);
            object->x_0c = static_cast<float>(coordinate);
            reader->read(&coordinate, 4);
            object->y_10 = static_cast<float>(coordinate);
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id,
                    reinterpret_cast<UiDesignObject *>(object)));
                object->enabled_14 = false;
            }
            objects_14.push_back(reinterpret_cast<UiDesignObject *>(object));
            break;
        }
        case 2: case 3: case 4: case 5: {
            CDesignGage *object = new CDesignGage;
            unsigned int texture;
            reader->read(&texture, 4);
            const DesignTextureRectangle &rectangle = rectangles[texture];
            initialize_design_gage(&object->gage_18, kind - 2,
                texture_handles_04[texture], rectangle.width, rectangle.height);
            reader->read(&coordinate, 4);
            object->x_0c = static_cast<float>(coordinate);
            reader->read(&coordinate, 4);
            object->y_10 = static_cast<float>(coordinate);
            unsigned int flags;
            reader->read(&flags, 4);
            if (flags & 1) {
                object->gage_18.scale_x_88 = -1;
                object->gage_18.scale_y_8c = 1;
            }
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id,
                    reinterpret_cast<UiDesignObject *>(object)));
                object->enabled_14 = false;
            }
            objects_14.push_back(reinterpret_cast<UiDesignObject *>(object));
            break;
        }
        case 6: {
            CDesignNumber *object = new CDesignNumber;
            unsigned int texture;
            reader->read(&texture, 4);
            // The original validates this index even though number dimensions
            // are supplied separately, rather than using the rectangle value.
            static_cast<void>(rectangles[texture]);
            reader->read(&coordinate, 4);
            object->x_0c = static_cast<float>(coordinate);
            reader->read(&coordinate, 4);
            object->y_10 = static_cast<float>(coordinate);
            int width, height, columns, spacing, integer_digits, fractional_digits;
            reader->read(&width, 4);
            reader->read(&height, 4);
            reader->read(&columns, 4);
            reader->read(&spacing, 4);
            reader->read(&integer_digits, 4);
            reader->read(&fractional_digits, 4);
            object->number_18.initialize(texture_handles_04[texture].value, 0, 0,
                width, height, columns, static_cast<float>(spacing),
                integer_digits, fractional_digits, 0);
            if (object_id != 0) {
                object_tree_20.insert(std::make_pair(object_id,
                    reinterpret_cast<UiDesignObject *>(object)));
                object->enabled_14 = false;
            }
            objects_14.push_back(reinterpret_cast<UiDesignObject *>(object));
            break;
        }
        default:
            break;
        }
    }
    current_2c = objects_14.begin();
}

} // namespace th123

#pragma float_control(pop)
