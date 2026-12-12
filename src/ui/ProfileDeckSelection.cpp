#include "ProfileDeckEdit.hpp"
typedef th123::ProfileDeckIteratorDeque SpellIteratorDeque;
extern template SpellIteratorDeque::reference SpellIteratorDeque::operator[](SpellIteratorDeque::size_type);
namespace th123 {
void CProfileDeckEdit::refresh_selected_record()
{
    if(available_count_for_index_448df0(cursor_4b4.selection)) {
        show_record(&filtered_49c[cursor_4b4.selection]->second);
    } else {
        objects_44[17]->enabled=false;
        objects_44[5]->enabled=false;
        objects_44[6]->enabled=false;
        objects_44[12]->enabled=false;
        objects_44[13]->enabled=false;
        objects_44[14]->enabled=false;
        objects_44[15]->enabled=false;
        objects_44[16]->enabled=false;
    }
}
}
