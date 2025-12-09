#include "Box.h"

int Box::get_price() {
    int sum = 0;
    for (IComponent* c : icv) {
        sum += c->get_price();  
    }
    return sum; 
}

void Box::add(IComponent *ic) {
    icv.push_back(ic);
}