#ifndef __APPLICATION_ADAPTER_CONDUIT__HPP__
#define __APPLICATION_ADAPTER_CONDUIT__HPP__

#include "Message.hpp"

#include <iostream>

namespace furian_dpi {

template<typename T> class PrintType;

class ApplicationAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "ApplicationAdapter.-  [" << this << "] " << __func__ << std::endl;
        auto& emsg = msg.get();
        emsg.append( "ApplicationAdapter" );
        return ! emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }

private:
};

}

#endif  // __APPLICATION_ADAPTER_CONDUIT__HPP__
