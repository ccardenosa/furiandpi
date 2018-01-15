#ifndef __FACTORY_CONDUIT__HPP__
#define __FACTORY_CONDUIT__HPP__

#include "FactoryConduitTypes.hpp"

#include <iostream>

namespace furian_dpi::conduits {

class Factory
{
public:

    template<typename T, typename = std::enable_if_t< ! std::is_same_v<std::decay_t<T>, Factory> > >
    explicit Factory(T&& f)
        : conduit_to_side_a_{ nullptr }
        , conduit_to_side_b_{ nullptr }
#if 0
        , factory_{ new std::decay_t<T>{ std::move( f ) } }
    {}
#else
    {
        auto m_ptr = new std::decay_t<T>{ f };
        factory_ = m_ptr;
        std::cout << "Factory.- Cto -> [" << m_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b_ << "] " << __func__ << std::endl;
    }
#endif

    Factory(Factory&& rhs)
        : conduit_to_side_a_{ std::move( rhs.conduit_to_side_a_ ) }
        , conduit_to_side_b_{ std::move( rhs.conduit_to_side_b_ ) }
        , factory_{ std::move( rhs.factory_ ) }
    {
        rhs.conduit_to_side_a_ = rhs.conduit_to_side_b_ = nullptr;
        auto move_factory = [ &rhs ](auto&& factory_ptr)
        {
            rhs.factory_ = static_cast<std::decay_t<decltype(factory_ptr)>>( nullptr );
        };
        dispach(rhs.factory_, move_factory);
    }

    ~Factory()
    {
        auto delete_factory = [ & ](auto&& factory_ptr)
        {
            std::cout << "Factory.- Delete -> [" << factory_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b_ << "] " << __func__ << std::endl;
            delete factory_ptr;
        };
        dispach(factory_, delete_factory);
    }

    Factory(const Factory& rhs)        = delete;
    Factory& operator=(const Factory&) = delete;
    Factory& operator=(Factory&&)      = delete;

private:

    friend Conduit;

    constexpr void setSideA(auto&& a) { conduit_to_side_a_ = &a; }
    constexpr void setSideB(auto&& b) { conduit_to_side_b_ = &b; }

    constexpr auto install_a(Conduit*) { return nullptr; }
    constexpr auto install_b(Conduit*) { return nullptr; }

    constexpr auto accept(auto&& msg)
    {
        std::cout << "Factory.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b_ << "] " << __func__ << std::endl;
        auto accept = [ &msg ](auto&& factory_ptr) { factory_ptr->accept( msg ); };
        dispach(factory_, accept);

        auto create = [ & ](auto&& factory_ptr) { factory_ptr->create(this->conduit_to_side_a_, this->conduit_to_side_b_); };
        dispach(factory_, create);

        Conduit* next_conduit;
        auto next = [ &next_conduit ](auto&& factory_ptr) { next_conduit = factory_ptr->nextConduit(); };
        dispach(factory_, next);

        return next_conduit;
    }

private:

    constexpr void dispach(factory_type v, auto&& f)
    {
        std::visit([ &f ](auto&& factory_ptr) { f( factory_ptr ); }, v);
    }

    Conduit* conduit_to_side_a_ = nullptr;
    Conduit* conduit_to_side_b_ = nullptr;
    factory_type factory_;
};

}

#endif  // __FACTORY_CONDUIT__HPP__
