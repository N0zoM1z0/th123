#pragma once

#include "String28.hpp"
#include <deque>
#include <stddef.h>

namespace th123 {

struct CsvReader {
    typedef std::deque<String28> Row;
    typedef std::deque<Row> Rows;

    Rows rows_00;
    Rows::iterator row_it_14;
    Row::iterator field_it_20;
    unsigned char parser_comment_2c;
    unsigned char parser_quote_2d;

    bool load(const char *path);
    void parse(const char *text);
    void reset();
    int next_int();
    void next_string(String28 &out);
    bool advance_row();
    void clear_rows() throw() { rows_00.clear(); }
    ~CsvReader() throw() {}
};

typedef char CsvReader_size[sizeof(CsvReader) == 0x30 ? 1 : -1];
typedef char CsvReader_row_iterator_offset[
    offsetof(CsvReader, row_it_14) == 0x14 ? 1 : -1];
typedef char CsvReader_field_iterator_offset[
    offsetof(CsvReader, field_it_20) == 0x20 ? 1 : -1];
typedef char CsvReader_flags_offset[
    offsetof(CsvReader, parser_comment_2c) == 0x2c ? 1 : -1];

} // namespace th123
