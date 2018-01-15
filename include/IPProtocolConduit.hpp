#ifndef __IPPROTOCOL_CONDUIT__HPP__
#define __IPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class IPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "IPProtocol.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "IPProtocol" );
        return msg.isUpLink() ? NextSide::b : NextSide::a;
    }

private:
};

}

#endif  // __IPPROTOCOL_CONDUIT__HPP__
