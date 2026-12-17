#pragma once

namespace arc {
namespace sync {

class oneshot {
public:
    void once() {}
    void operator()() { once() }
};

} // namespace sync
} // namespace arc