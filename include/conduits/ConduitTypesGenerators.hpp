#ifndef __CONDUIT_TYPES_GENERATORS__HPP__
#define __CONDUIT_TYPES_GENERATORS__HPP__

#include "ConduitCommons.hpp"

#include <variant>
#include <type_traits>

namespace furian_dpi::conduits {

template<typename... T>
using generate_type_from = std::variant<std::add_pointer_t<std::decay_t<T>>...>;

}

#endif //__CONDUIT_TYPES_GENERATORS__HPP__
