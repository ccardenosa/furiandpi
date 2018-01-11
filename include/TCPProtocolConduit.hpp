#ifndef __TCPPROTOCOL_CONDUIT__HPP__
#define __TCPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class TCPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "TCPProtocol.-  [" << this << "] " << __func__ << std::endl;
    }

private:
};

}

#endif  // __TCPPROTOCOL_CONDUIT__HPP__
