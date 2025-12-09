#include "Product.h"

Product::Product(int price) : _price(price) {}

int Product::get_price() {
    return _price;
}

void Product::add(IComponent *ic) {
}