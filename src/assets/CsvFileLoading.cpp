#include "CsvReader.hpp"
#include "FileBuffer.hpp"

namespace th123 {

bool CsvReader::load(const char *path)
{
    FileBuffer file;
    if (!file.load_csv(path))
        return false;
    parse(reinterpret_cast<const char *>(file.data_00));
    reset();
    return true;
}
void CsvReader::reset()
{
    row_it_14 = rows_00.begin();
    if (row_it_14 != rows_00.end())
        field_it_20 = row_it_14->begin();
}
void CsvReader::parse(const char *text)
{
    parser_comment_2c = false;
    parser_quote_2d = false;
    clear_rows();
    Row pending;
    String28 value;
    for (const char *cursor = text; *cursor; ++cursor) {
        char character = *cursor;
        switch (character) {
        case '#': parser_comment_2c = true; break;
        case ',':
            if (!parser_comment_2c) {
                pending.push_back(value);
                value.erase(value.begin(), value.end());
            }
            break;
        case '"': parser_quote_2d = !parser_quote_2d; break;
        case '\r':
            if (parser_quote_2d && !parser_comment_2c)
                value.insert(value.end(), character);
            break;
        case '\n':
            if (parser_quote_2d) {
                if (!parser_comment_2c)
                    value.insert(value.end(), character);
            } else {
                if (!parser_comment_2c) {
                    pending.push_back(value);
                    value.erase(value.begin(), value.end());
                    rows_00.push_back(pending);
                    pending.clear();
                }
                parser_comment_2c = false;
            }
            break;
        default:
            if (!parser_comment_2c)
                value.insert(value.end(), character);
            break;
        }
    }
}

} // namespace th123
