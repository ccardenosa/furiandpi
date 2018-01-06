#ifndef __PROTOCOL_CONDUIT__HPP__
#define __PROTOCOL_CONDUIT__HPP__

namespace furian_dpi::conduits {

class Protocol
{
public:

    enum { done, side_a, side_b };

    constexpr void accept(auto&& msg)
    {
        msg();
    }

    auto set_next_conduit(auto&& n) { next_conduit_ = n; }
    auto next_conduit() const { return next_conduit_; }

private:

    decltype(done) next_conduit_ = done;
};

}

#endif  // __PROTOCOL_CONDUIT__HPP__
