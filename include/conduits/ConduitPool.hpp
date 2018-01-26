#ifndef __CONDUIT_POOL__HPP__
#define __CONDUIT_POOL__HPP__

#include <memory>
#include <functional>
#include <forward_list>
#include <unordered_set>
#include <cstddef>

template<typename T> class PrintT;

namespace furian_dpi::conduits {

template<typename T>
class ConduitsPool
{
public:

    constexpr ConduitsPool(std::ptrdiff_t n = 0)
        : in_used_{}
        , free_{}
        , pool_{}
    {
        augmentPoolBy( n );
    }

    ~ConduitsPool()
    {
        for( auto elem_ptr : in_used_ ) elem_ptr->~T();
        for( auto p : pool_ ) free( p );
    }

    template<typename... Args>
    T& get(Args&&... args)
    {
        if( free_.empty() ) augmentPoolBy();
        auto [it, inserted] = in_used_.insert( free_.extract( free_.cbegin() ).value() );
        if( inserted ) return *( new (*it) T{ std::forward<Args>(args)... } );
        throw std::bad_alloc();
    }

    void put(T& elem)
    {
        elem.~T();
        auto [it, inserted] = free_.insert( in_used_.extract( &elem ).value() );
        if( ! inserted ) throw std::bad_alloc();
    }

private:

    auto augmentPoolBy(std::ptrdiff_t n = 1)
    {
        for( auto i = 0; i < n; ++i ) {
            auto elem_ptr = pool_.emplace_front( static_cast<T*>(std::malloc( sizeof(T) )) );
            auto [it, inserted] = free_.insert( elem_ptr );
            if( ! inserted ) throw std::bad_alloc();
        }
    }

    std::unordered_set<T*> in_used_;
    std::unordered_set<T*> free_;
    std::forward_list<T*>  pool_;
};

ConduitsPool<Conduit>& getPoolInstance()
{
    static ConduitsPool<Conduit> pool;
    return pool;
}

Conduit& getFromPool(auto&& conduit)
{
    return getPoolInstance().get( std::forward<decltype(conduit)>( conduit ) );
}

void putToPool(Conduit& conduit)
{
    return getPoolInstance().put( conduit );
}

}

#endif //__CONDUIT_POOL__HPP__
