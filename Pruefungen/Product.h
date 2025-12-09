#pragma once

#include "IComponent.h"

class Product : public IComponent {
    int _price;
public:
    Product(int price);
    int get_price() override;
    void add(IComponent *ic) override;
    ~Product() override = default;
};