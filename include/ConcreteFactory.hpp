#ifndef __CONCRETE_FACTORY_CONDUIT__HPP__
#define __CONCRETE_FACTORY_CONDUIT__HPP__

#include <iostream>

namespace furian_dpi::conduits {

class Conduit;

class ConcreteFactory
{
public:

    //std::pair<Conduit*, Conduit*> clone();
    //std::pair<Conduit*, Conduit*> clone() { return create(); }

protected:

    //virtual std::pair<Conduit*, Conduit*> create() = 0;
};

}
#endif  // __CONCRETE_FACTORY_CONDUIT__HPP__
