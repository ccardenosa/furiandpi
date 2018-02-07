#ifndef __APPLICATION_ADAPTER_CONDUIT__HPP__
#define __APPLICATION_ADAPTER_CONDUIT__HPP__

#include "Message.hpp"

namespace furian_dpi {

class ApplicationAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "ApplicationAdapter" );
        return ! emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }
};

}

#endif  // __APPLICATION_ADAPTER_CONDUIT__HPP__
