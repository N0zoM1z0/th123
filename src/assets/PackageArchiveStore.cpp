#include "assets/PackageArchiveStore.hpp"
namespace th123 {
PackageArchiveStore g_package_archive_store;
PackageArchiveStore::PackageArchiveStore() : count_38(0) {}
PackageArchiveStore::~PackageArchiveStore()
{
    names_1c.clear();
    entries_2c.clear();
    count_38 = 0;
}
}
