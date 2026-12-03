#include <vector>

// The texture manager's constructor unwind uses the ordinary VC8 receiver
// for this shared specialization. Its native body is already credited.
template std::vector<unsigned>::~vector();
