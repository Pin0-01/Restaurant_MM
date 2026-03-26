#include <iostream>
#include "../include/Restaurant.hpp"

using namespace std;
int main() {
  
  Restaurant myRestaurant(2);
  
  std::shared_ptr<Customer> customer1 = std::make_shared<Customer>("Matteo");
  std::shared_ptr<Customer> customer2 = std::make_shared<Customer>("Elisa");
  std::shared_ptr<Customer> customer3 = std::make_shared<Customer>("Marco");
  std::shared_ptr<Customer> customer4 = std::make_shared<Customer>("Giulia");
  
  std::cout<<"Reserving table for "<<(*customer1).getName() <<" : "<< (myRestaurant.reserveTable(customer1) ? "Good": "Added to waitlist")<<endl;
  myRestaurant.releaseTable(2);
  myRestaurant.printWaitlist();
  return 0;
}