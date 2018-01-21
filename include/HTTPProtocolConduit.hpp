#ifndef __HTTPPROTOCOL_CONDUIT__HPP__
#define __HTTPPROTOCOL_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

class HTTPProtocol
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "HTTPProtocol.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "HTTPProtocol" );
        return msg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }

private:
};

}

#endif  // __HTTPPROTOCOL_CONDUIT__HPP__
