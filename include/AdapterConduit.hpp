#ifndef __ADAPTER_CONDUIT__HPP__
#define __ADAPTER_CONDUIT__HPP__

//#include "ConduitCommon.hpp"
#include <iostream>

namespace furian_dpi::conduits {

class Conduit;

class Adapter
{
public:

    constexpr void setSideA(auto&& a) { conduit_to_side_a_ = &a; }
    constexpr void setSideB(auto&&  ) {}

    constexpr auto install_a(Conduit* a)
    {
        setSideA( *a );
        return nullptr;
    }
    constexpr auto install_b(Conduit*  ) { return nullptr; }

    constexpr auto accept(auto&& msg)
    {
        std::cout << "Adapter.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
        return conduit_to_side_a_;
    }

private:

    Conduit* conduit_to_side_a_ = nullptr;
};

}

#endif  // __ADAPTER_CONDUIT__HPP__
