#include <windows.h>

namespace th123 {

void __cdecl show_error_and_throw(const char *message, const char *caption)
{
    MessageBoxA(NULL, message, caption, MB_OK);
    throw 0;
}

} // namespace th123
