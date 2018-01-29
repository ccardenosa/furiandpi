#ifndef __CONDUIT_POOL__HPP__
#define __CONDUIT_POOL__HPP__

#include "ConduitLogger.hpp"

#include <memory>
#include <functional>
#include <forward_list>
#include <unordered_set>
#include <cstdint>

template<typename T> class PrintT;

namespace furian_dpi::conduits {

template<typename T>
class ConduitsPool
{
public:

    constexpr ConduitsPool(std::size_t n = 0)
        : in_used_{}
        , free_{}
        , pool_{}
    {
        SPDLOG_DEBUG(getLogger(), "[{}] free is {}empty. in_use {} elements of type \"{}\"", static_cast<void*>(this), (free_.empty()?"":"NO "), in_used_.size(), typeid(T).name());
        augmentPoolBy( n );
    }

    ~ConduitsPool()
    {
        SPDLOG_DEBUG(getLogger(), "[{}] free is {}empty. in_use {} elements of type \"{}\"", static_cast<void*>(this), (free_.empty()?"":"NO "), in_used_.size(), typeid(T).name());
        for( auto elem_ptr : in_used_ ) elem_ptr->~T();
        for( auto p : pool_ ) free( p );
    }

    template<typename... Args>
    T& get(Args&&... args)
    {
        SPDLOG_DEBUG(getLogger(), "[{}] free is {}empty. in_use {} elements of type \"{}\"", static_cast<void*>(this), (free_.empty()?"":"NO "), in_used_.size(), typeid(T).name());
        if( free_.empty() ) augmentPoolBy();
        auto [it, inserted] = in_used_.insert( free_.front() );
        if( inserted ) {
            free_.pop_front();
            return *( new (*it) T{ std::forward<Args>(args)... } );
        }
        throw std::bad_alloc();
    }

    void put(T& elem)
    {
        SPDLOG_DEBUG(getLogger(), "[{}] free is {}empty. in_use {} elements of type \"{}\"", static_cast<void*>(this), (free_.empty()?"":"NO "), in_used_.size(), typeid(T).name());
        elem.~T();
        free_.push_front( in_used_.extract( &elem ).value() );
    }

private:

    auto augmentPoolBy(std::size_t n = 1)
    {
        for( auto i = 0; i < n; ++i )
            free_.push_front( pool_.emplace_front( static_cast<T*>(std::malloc( sizeof(T) )) ) );
        SPDLOG_DEBUG(getLogger(), "[{}] free is {}empty. in_use {} elements of type \"{}\"", static_cast<void*>(this), (free_.empty()?"":"NO "), in_used_.size(), typeid(T).name());
    }

    std::unordered_set<T*> in_used_;
    std::forward_list<T*>  free_;
    std::forward_list<T*>  pool_;
};

template<typename T>
inline ConduitsPool<T>& getPoolInstance(std::size_t n = 0)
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
