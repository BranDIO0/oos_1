#pragma once

#include <vector>
#include "IComponent.h"

class Box : public IComponent {
    std::vector<IComponent *> icv;
public:
    int get_price() override;
    void add(IComponent *ic) override;
    ~Box() override = default;
};