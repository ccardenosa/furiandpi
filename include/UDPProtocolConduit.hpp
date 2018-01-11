#ifndef __UDPPPROTOCOL_CONDUIT__HPP__
#define __UDPPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class UDPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "UDPProtocol.-  [" << this << "] " << __func__ << std::endl;
    }

private:
};

}

#endif  // __UDPPPROTOCOL_CONDUIT__HPP__
