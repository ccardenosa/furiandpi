#ifndef __UDPPPROTOCOL_CONDUIT__HPP__
#define __UDPPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

class UDPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "UDPProtocol.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "UDPProtocol" );
        return msg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }

private:
};

}

#endif  // __UDPPPROTOCOL_CONDUIT__HPP__
