#ifndef __UDPPPROTOCOL_CONDUIT__HPP__
#define __UDPPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"

#include <iostream>

namespace furian_dpi {

class UDPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "UDPProtocol.-  [" << this << "] " << __func__ << std::endl;
        auto& emsg = msg.get();
        emsg.append( "UDPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }

private:
};

}

#endif  // __UDPPPROTOCOL_CONDUIT__HPP__
