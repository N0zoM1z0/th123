#include <string>

// Keep the SDK factory-map comparison overload visible at a COFF call boundary.
template int std::string::compare(size_t, size_t, const char *, size_t) const;
