#ifndef __CONCRETE_FACTORY_CONDUIT__HPP__
#define __CONCRETE_FACTORY_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class Conduit;

struct ConcreteFactory
{
     std::pair<Conduit*, Conduit*> clone();
};

}
#endif  // __CONCRETE_FACTORY_CONDUIT__HPP__
