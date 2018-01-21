#ifndef __APPLICATION_ADAPTER_CONDUIT__HPP__
#define __APPLICATION_ADAPTER_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi {

class ApplicationAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        std::cout << "ApplicationAdapter.-  [" << this << "] " << __func__ << std::endl;
        msg.append( "ApplicationAdapter" );
        return ! msg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }

private:
};

}

#endif  // __APPLICATION_ADAPTER_CONDUIT__HPP__
