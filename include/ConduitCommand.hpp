#ifndef __CONDUIT_COMMAND_HPP__
#define __CONDUIT_COMMAND_HPP__

#include <any>
#include <tuple>

namespace furian_dpi::conduits {

class Command
{
public:

    template<typename... T> 
    explicit Command(std::tuple<T...> t) : cmd_{ std::make_any<decltype(t)>( t ) } {}
    explicit Command(std::any c = std::any{}) : cmd_{ c } {}

    template<typename... T>
    auto getCmd() const { return std::any_cast<std::tuple<T...>>( cmd_ ); }

private:

    std::any cmd_;
};

}

#endif // __CONDUIT_COMMAND_HPP__
