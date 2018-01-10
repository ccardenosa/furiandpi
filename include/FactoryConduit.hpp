#ifndef __FACTORY_CONDUIT__HPP__
#define __FACTORY_CONDUIT__HPP__

//#include "ConduitCommon.hpp"
#include "ConcreteFactory.hpp"
#include <iostream>

namespace furian_dpi::conduits {

class Factory
{
public:

    constexpr void setSideA(auto&& a) { conduit_to_side_a_ = &a; }
    constexpr void setSideB(auto&& b) { conduit_to_side_b_ = &b; }

    constexpr auto install_a(Conduit*) { return nullptr; }
    constexpr auto install_b(Conduit*) { return nullptr; }

    constexpr auto accept(auto&& msg)
    {
        std::cout << "Factory.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b_ << "] " << __func__ << std::endl;
        auto [conduit_to_side_a, conduit_to_side_b] = fact_->clone();

        conduit_to_side_a_->install_b( conduit_to_side_a );
        //conduit_to_side_b_->install_b( conduit_to_side_b );

        conduit_to_side_a->install_a( conduit_to_side_a_ );
        conduit_to_side_b->install_b( conduit_to_side_b_ );

        return conduit_to_side_a_;
    }

private:

    Conduit* conduit_to_side_a_ = nullptr;
    Conduit* conduit_to_side_b_ = nullptr;
    ConcreteFactory* fact_ = nullptr;
};

}

#endif  // __FACTORY_CONDUIT__HPP__
