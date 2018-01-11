#ifndef __CONDUIT_DISPACHER__HPP__
#define __CONDUIT_DISPACHER__HPP__

#include <type_traits>
#include <iostream>

namespace furian_dpi::conduits {

template<typename T> class PrintType;

class Conduit
{
public:

    explicit Conduit(auto&& c) //: conduit_{ new std::decay_t<decltype(c)>{ c } } {}
#if 10
    {
        auto p = new std::decay_t<decltype(c)>{ c };
        conduit_ = p;
        std::cout << "Conduit Cto.- [" << this << "] type_ptr -> ["<< p << "] " << __func__ << ":" << __LINE__ << std::endl;
    }
#endif

    ~Conduit()
    {
        auto delete_conduit = [ & ](auto&& conduit_ptr)
        {
            std::cout << "Conduit Destructor -> [" << this << "] type_ptr -> ["<< conduit_ptr << "] " << __func__ << ":" << __LINE__ << std::endl;
            delete conduit_ptr;
        };
        dispach(conduit_, delete_conduit);
    }

    void setSideA(auto&& a)
    {
        auto set_a = [ &a ](auto&& conduit_ptr) { conduit_ptr->setSideA( a ); };
        dispach(conduit_, set_a);
    }
    void setSideB(auto&& b)
    {
        auto set_b = [ &b ](auto&& conduit_ptr) { conduit_ptr->setSideB( b ); };
        dispach(conduit_, set_b);
    }

    constexpr void install_a(auto&& a)
    {
        Conduit* next = nullptr;
        auto install = [ a, &next ](auto&& conduit_ptr) { next = conduit_ptr->install_a( a ); };
        dispach(conduit_, install);

        //if( next ) next->install_b( a );
    }

    constexpr void install_b(auto&& b)
    {
        Conduit* next = nullptr;
        auto install = [ b, &next ](auto&& conduit_ptr) { next = conduit_ptr->install_b( b ); };
        dispach(conduit_, install);

        //if( next ) next->install_a( b );
    }

    constexpr void accept(auto&& msg)
    {
        Conduit* next = nullptr;
        auto accept = [ &msg, &next ](auto&& conduit_ptr) { 
            //std::cout << "Conduit 2.- [" << conduit_ptr << "] " << __func__ << ":" << __LINE__ << std::endl;
            next = conduit_ptr->accept( msg ); 
            //std::cout << "Conduit 3.- [" << next << "] " << __func__ << ":" << __LINE__ << std::endl;
        };

        //std::cout << "Conduit 1.- [" << next << "] " << __func__ << ":" << __LINE__ << std::endl;
        dispach(conduit_, accept);
        //std::cout << "Conduit 4.- [" << next << "] " << __func__ << ":" << __LINE__ << std::endl;
    
        if( next ) next->accept( msg );
    }

private:

    constexpr void dispach(conduit_type v, auto&& f)
    {
        std::visit([ &f ](auto&& conduit_ptr) { f( conduit_ptr ); }, v);
    }

    conduit_type conduit_;
};

}

#endif  // __CONDUIT_DISPACHER__HPP__
