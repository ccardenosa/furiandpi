#ifndef __CONDUIT_POOL__HPP__
#define __CONDUIT_POOL__HPP__

#include "ConduitLogger.hpp"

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
        SPDLOG_DEBUG(getLogger(), "[{}] size(free, is_use)[{}, {}] Type: \"{}\"", static_cast<void*>(this), free_.size(), in_used_.size(), typeid(T).name());
        augmentPoolBy( n );
    }

    ~ConduitsPool()
    {
        SPDLOG_DEBUG(getLogger(), "[{}] size(free, is_use)[{}, {}] Type: \"{}\"", static_cast<void*>(this), free_.size(), in_used_.size(), typeid(T).name());
        for( auto elem_ptr : in_used_ ) elem_ptr->~T();
        for( auto p : pool_ ) free( p );
    }

    template<typename... Args>
    T& get(Args&&... args)
    {
        SPDLOG_DEBUG(getLogger(), "[{}] size(free, is_use)[{}, {}] Type: \"{}\"", static_cast<void*>(this), free_.size(), in_used_.size(), typeid(T).name());
        if( free_.empty() ) augmentPoolBy();
        auto [it, inserted] = in_used_.insert( free_.extract( free_.cbegin() ).value() );
        if( inserted ) return *( new (*it) T{ std::forward<Args>(args)... } );
        throw std::bad_alloc();
    }

    void put(T& elem)
    {
        SPDLOG_DEBUG(getLogger(), "[{}] size(free, is_use)[{}, {}] Type: \"{}\"", static_cast<void*>(this), free_.size(), in_used_.size(), typeid(T).name());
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
        SPDLOG_DEBUG(getLogger(), "[{}] size(free, is_use)[{}, {}] Type: \"{}\"", static_cast<void*>(this), free_.size(), in_used_.size(), typeid(T).name());
    }

    std::unordered_set<T*> in_used_;
    std::unordered_set<T*> free_;
    std::forward_list<T*>  pool_;
};

template<typename T>
inline ConduitsPool<T>& getPoolInstance(std::ptrdiff_t n = 0)
{
    static ConduitsPool<T> pool{ n };
    return pool;
}

template<typename T>
inline T& getFromPool(auto&& value)
{
    return getPoolInstance<T>().get( std::forward<decltype(value)>( value ) );
}

template<typename T>
inline void putToPool(T& value)
{
    return getPoolInstance<T>().put( value );
}

}

#endif //__CONDUIT_POOL__HPP__
