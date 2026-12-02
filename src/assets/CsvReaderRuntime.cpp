#include "CsvReader.hpp"
#include <stdlib.h>
namespace th123 {
int CsvReader::next_int()
{
    if (row_it_14 == rows_00.end())
        return 0;
    if (field_it_20 == row_it_14->end())
        return 0;
    CsvReader::Row::iterator current = field_it_20;
    ++field_it_20;
    return atoi(current->c_str());
}

void CsvReader::next_string(std::string &out)
{
    if (row_it_14 == rows_00.end()) {
        out = "";
    } else if (field_it_20 == row_it_14->end()) {
        out = "";
    } else {
        Row::iterator current = field_it_20;
        ++field_it_20;
        out = *current;
    }
}

bool CsvReader::advance_row()
{
    if (row_it_14 == rows_00.end())
        return false;
    ++row_it_14;
    if (row_it_14 == rows_00.end())
        return false;
    field_it_20 = row_it_14->begin();
    return true;
}


} // namespace th123
