#pragma once

#include <string>
using namespace std;

class IComponent {
public:
    virtual int get_price() = 0;

    virtual ~IComponent() = default;
    virtual void add(IComponent* component) = 0;
};