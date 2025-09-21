#include <iostream>
#include "Zorato.h"

using namespace std;

int main() {
    //create zoto app facade
    Zorato* zorato = new Zorato();

    //simulate a user comming in (happy flow)
    User*user = new User(101, "Aditya", "Delhi");
    cout << "User: " << user->getName() << " is active." << endl;

    //user searches for restaurant by location
    vector<Restaurant*> restaurantList = zorato->searchRestaurants("Delhi");

    if(restaurantList.empty()) {
        cout << "No restaurant found!!" << endl;
        return 0;
    }

    cout << "Found Restauarnts: " << endl;
    for(auto restauarnt : restaurantList) {
        cout << "-" << restauarnt->getName() << endl;
    }

    // user selects a restaurant
    zorato->selectRestauarnt(user, restaurantList[0]);
    cout << "selected restauarnt: " << restaurantList[0]->getName() << endl;

    //user adds item to cart
    zorato->addToCart(user, "p1");
    zorato->addToCart(user, "p2");

    zorato->printUserCart(user);

    //user checkout the cart
    Order* order = zorato->checkOutNow(user, "Delivery", new UpiPaymentStrategy("1234567890"));

    //user pay for cart.if payment is success, notification is sent
    zorato->payForOrder(user, order);

    //clenup code
    delete zorato;
    delete user;

    return 0;
}