#ifndef __IPPROTOCOL_CONDUIT__HPP__
#define __IPPROTOCOL_CONDUIT__HPP__

#include "Message.hpp"

#include <iostream>

namespace furian_dpi {

class IPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "IPProtocol.-  [" << this << "] " << __func__ << std::endl;
        auto& emsg = msg.get();
        emsg.append( "IPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }

private:
};

}

#endif  // __IPPROTOCOL_CONDUIT__HPP__
