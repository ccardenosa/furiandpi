#if 0
ndef __PROTOCOL_CONDUIT_DISPACHER__HPP__
#define __PROTOCOL_CONDUIT_DISPACHER__HPP__

#include "ProtocolConduitTypes.hpp"
#include <iostream>

namespace furian_dpi::conduits {

class ProtocolDispacher
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "ProtocolDispacher .-  [" << this << "] " << __func__ << std::endl;

        auto accept = [ &msg ](auto&& protocol_ptr) { protocol_ptr->accept( msg ); };
        dispach(protocol_, accept);
    }

private:

    constexpr void dispach(protocol_type v, auto&& f)
    {
        std::visit([ &f ](auto&& protocol_ptr) { f( protocol_ptr ); }, v);
    }

    protocol_type protocol_;
};

}

#endif  // __PROTOCOL_CONDUIT_DISPACHER__HPP__
