#ifndef __CONDUIT_POOL__HPP__
#define __CONDUIT_POOL__HPP__

#include <memory>
#include <list>
#include <unordered_set>
#include <cstddef>

template<typename T> class PrintT;

namespace furian_dpi::conduits {

template<typename T>
class ConduitsPool
{
public:

    constexpr ConduitsPool(std::ptrdiff_t n = 0)
        : pool_{}
        , in_used_{}
        , free_{}
        //, prealloc_buffer_{}
        //, prealloc_size_{}
    {
        //auto [b, sz] = std::get_temporary_buffer<T>( n );
        //prealloc_buffer_ = b;
        //prealloc_size_ = sz;
    }

    ~ConduitsPool()
    {
        //std::return_temporary_buffer( prealloc_buffer_ );
    }

    template<typename... Args>
    T& get(Args&&... args)
    {
        if( free_.empty() ) {
            auto& elem = pool_.emplace_front( std::forward<Args>(args)... );
            auto [it, inserted] = in_used_.insert( &elem );
            if( inserted ) return elem;
        } else {
            auto [it, inserted] = in_used_.insert( free_.extract( free_.cbegin() ).value() );
            if( inserted ) {
                (*it)->~T();
                return *( new (*it) T{ std::forward<Args>(args)... } );
            }
        }
        throw "TODO: Undefined behavior";
    }

    void put(T& elem)
    {
        auto [it, inserted] = free_.insert( in_used_.extract( &elem ).value() );
        if( ! inserted ) throw "TODO: Undefined behavior";
    }

private:

    using pool_type = std::list<T>;
    pool_type pool_;
    std::unordered_set<T*> in_used_;
    std::unordered_set<T*> free_;
    T* prealloc_buffer_;
    std::ptrdiff_t prealloc_size_;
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
