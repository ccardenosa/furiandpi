#ifndef __ADAPTER_CONDUIT__HPP__
#define __ADAPTER_CONDUIT__HPP__

#include "AdapterConduitTypes.hpp"

#include <type_traits>
#include <iostream>

namespace furian_dpi::conduits {

template<typename T> class PrintType;

class Conduit;

class Adapter
{
public:

    explicit Adapter(auto&& a)
    {
        using T = std::decay_t<decltype(a)>;
        if constexpr ( ! std::is_same_v<T, Adapter> ) {
            auto a_ptr = new std::decay_t<decltype(a)>( a );
            adapter_ = a_ptr;
            std::cout << "Adapter.- Cto -> [" << a_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
        }
    }

    ~Adapter()
    {
        auto delete_adapter = [ & ](auto&& adapter_ptr)
        {
            std::cout << "Adapter.- Delete -> [" << adapter_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
            delete adapter_ptr;
        };
        dispach(adapter_, delete_adapter);
    }

    Adapter(const Adapter& rhs)        = delete;
    Adapter& operator=(const Adapter&) = delete;
    Adapter& operator=(Adapter&&)      = delete;
    Adapter(Adapter&& rhs)             = default;

private:

    friend Conduit;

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

    constexpr void dispach(adapter_type v, auto&& f)
    {
        std::visit([ &f ](auto&& adapter_ptr) { f( adapter_ptr ); }, v);
    }

    Conduit* conduit_to_side_a_ = nullptr;
    adapter_type adapter_;
};

}

#endif  // __ADAPTER_CONDUIT__HPP__
#if 0
/*
    Adapter(const Adapter& rhs)
        : conduit_to_side_a_{ rhs.conduit_to_side_a_ }
        , adapter_{}
    {
        auto duplicate_adapter = [ & ](auto&& adapter_ptr)
        {
            auto a_ptr = new std::decay_t<decltype(*adapter_ptr)>( *adapter_ptr );
            this->adapter_ = a_ptr;
            std::cout << "Adapter.- Duplicate -> [" << a_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
            //this->adapter_ = new std::decay_t<decltype(*adapter_ptr)>( *adapter_ptr );
        };
        dispach(rhs.adapter_, duplicate_adapter);
    }
*/

/*
        if constexpr ( std::is_same_v<T, Adapter> ) {
            std::cout << "Adapter.- CopyCto this -> [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
            conduit_to_side_a_ = a.conduit_to_side_a_;
            if constexpr ( std::is_rvalue_reference_v<decltype(a)> ) {
                adapter_             = a.adapter_;
                a.adapter_           = nullptr;
                a.conduit_to_side_a_ = nullptr;
                std::cout << "Adapter.- Move [...] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
            } else {
                auto duplicate_adapter = [ & ](auto&& adapter_ptr)
                {
                    std::cout << "Adapter.- Duplicate -> [" << adapter_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
                    this->adapter_ = new std::decay_t<decltype(a)>( a );
                };
                dispach(adapter_, duplicate_adapter);
            }
        } else {
            auto ad_ptr = new std::decay_t<decltype(a)>( a );
            std::cout << "Adapter.- Create -> [" << ad_ptr << "] conduit_to_ -> [" << conduit_to_side_a_ << "] " << __func__ << std::endl;
            adapter_ = ad_ptr;
            //adapter_ = new std::decay_t<decltype(a)>( a );
        }
*/
#endif

