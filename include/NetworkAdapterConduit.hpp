#ifndef __NETWORK_ADAPTER_CONDUIT__HPP__
#define __NETWORK_ADAPTER_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class NetworkAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "NetworkAdapter.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "NetworkAdapter" );
        return msg.isUpLink() ? NextSide::a : NextSide::done;
    }

private:
};

}

#endif  // __NETWORK_ADAPTER_CONDUIT__HPP__
