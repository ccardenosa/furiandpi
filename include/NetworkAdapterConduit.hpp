#ifndef __NETWORK_ADAPTER_CONDUIT__HPP__
#define __NETWORK_ADAPTER_CONDUIT__HPP__

#include "Message.hpp"

#include <iostream>

namespace furian_dpi {

class NetworkAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "NetworkAdapter.-  [" << this << "] " << __func__ << std::endl;
        auto& emsg = msg.get();
        emsg.append( "NetworkAdapter" );
        return emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }

private:
};

}

#endif  // __NETWORK_ADAPTER_CONDUIT__HPP__
